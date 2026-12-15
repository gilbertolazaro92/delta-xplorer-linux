#ifndef DX_ELEVATED_RUNTIME_HPP
#define DX_ELEVATED_RUNTIME_HPP
#include "elevated_metro.hpp"
#include "elevated_scene.hpp"
#include "elevated_route.hpp"
#include "view_frame.hpp"
#include "soundscape.hpp"
#include "footsteps.hpp"
#include <mutex>
namespace dx {
struct ElevatedInput {float forward=0,right=0,turn=0,look=0;bool run=false,jump=false;};
struct ElevatedGuideStatus {bool active=false,arrived=false;double remaining=0;ElevatedPoint target={0,0,0};};
struct ElevatedSceneCache {std::once_flag once;std::shared_ptr<const ElevatedScene> value;};
// Headless orchestration. Owns every world-dependent snapshot; no SDL/GL or file IO per tick.
class ElevatedRuntime {
 World world_;CityElevation city_;ExteriorPhysics physics_;ElevatedSave state_;ElevatedMetro metro_;Interior room_;
 std::shared_ptr<const ElevatedRouteGraph> graph_;mutable std::shared_ptr<ElevatedSceneCache> sceneCache_=std::make_shared<ElevatedSceneCache>();ElevatedRoute route_;size_t waypoint_=0;
 bool paused_=false;float distance_=0;double lastDt_=0;LandingState landing_;uint32_t arrival_=0,weatherKey_=0;
 ElevatedMetroStep lastMetro_=ElevatedMetroStep::Idle;
 static World makeWorld(const ElevatedSave&s){validateElevated(s);World w;w.generate(s.seed);return w;}
 void advanceGuide(){
  if(!route_.found)return;
  const auto&b=state_.player.body;
  while(waypoint_+1<route_.points.size()&&elevatedDistance({b.x,b.y,b.z},route_.points[waypoint_])<1)++waypoint_;
 }
 public:
 explicit ElevatedRuntime(const ElevatedSave&s):world_(makeWorld(s)),city_(world_),physics_(city_.physics()),state_(s),room_(s.player.visit.variant){weatherKey_=hash32(s.seed);if(s.player.visit.inside&&s.player.visit.variant==3)metro_.sync(city_,state_.player);}
 const ElevatedSave& state()const{return state_;}const World& world()const{return world_;}const CityElevation& elevation()const{return city_;}
 const MetroService& metro()const{return metro_.service();}ElevatedMetroStep lastMetroStep()const{return lastMetro_;}bool paused()const{return paused_;}
 void pause(bool enabled){paused_=enabled;distance_=0;lastDt_=0;}
 void clock(bool enabled){state_.clock=enabled;}
 void weather(Weather mode){if(int(mode)<0||int(mode)>4)throw std::runtime_error("Clima de sesión no válido");state_.weather.select(mode);}
 bool tick(const ElevatedInput&input,double dt){
  for(float v:{input.forward,input.right,input.turn,input.look})if(!std::isfinite(v)||std::abs(v)>1)return false;
  if(!std::isfinite(dt)||dt<0||dt>.25)return false;
  distance_=0;lastDt_=dt;if(paused_||dt==0){if(paused_&&metro_.service().riding)lastMetro_=ElevatedMetroStep::Paused;return true;}
  auto&session=state_.player;auto before=session.body;
  session.yaw=float(std::remainder(session.yaw+input.turn*dt*70,360.));session.pitch=float(std::max(-75.,std::min(75.,session.pitch+input.look*dt*60)));
  bool riding=metro_.service().riding;
  if(riding){lastMetro_=metro_.update(dt,false,city_,session);if(lastMetro_==ElevatedMetroStep::Arrived)++arrival_;}
  else{
   lastMetro_=ElevatedMetroStep::Idle;
   if(input.jump){if(session.visit.inside)room_.physics.jump(session.body);else physics_.jump(session.body);}
   double length=std::max(1.,std::hypot(double(input.forward),double(input.right))),angle=session.yaw*.017453292519943295,speed=input.run?8:4;
   float dx=float((std::sin(angle)*input.forward+std::cos(angle)*input.right)*dt*speed/length),dz=float((-std::cos(angle)*input.forward+std::sin(angle)*input.right)*dt*speed/length);
   if(session.visit.inside)room_.physics.update(session.body,dx,dz,float(dt));else physics_.update(session.body,dx,dz,float(dt));
  }
  distance_=std::hypot(session.body.x-before.x,session.body.z-before.z);landing_.update(before,session.body,dt,!riding);
  if(state_.clock){state_.hour=float(std::fmod(state_.hour+dt*.08,24.));}
  state_.weather.advance(dt,weatherKey_);advanceGuide();return true;
 }
 bool interact(){
  if(paused_)return false;
  auto&session=state_.player;
  if(session.visit.inside&&session.visit.variant==3&&session.body.grounded&&MetroService::atPlatform(session.body.x,session.body.y,session.body.z))return metro_.board(city_,session);
  if(!metro_.interact(world_,city_,session))return false;
  room_=Interior(session.visit.variant);route_=ElevatedRoute();waypoint_=0;distance_=0;landing_.reset();return true;
 }
 bool cycleMetro(){return !paused_&&metro_.cycle(city_,state_.player);}bool cancelMetro(){return !paused_&&metro_.cancel();}
 void save(const std::string&path)const{metro_.save(path,state_);}
 // Build first, then swap: errors preserve current world/session/trip/pause/guide.
 void load(const std::string&path){ElevatedRuntime next(readElevatedSave(path));swap(next);}
 void swap(ElevatedRuntime&other){using std::swap;swap(world_,other.world_);swap(city_,other.city_);swap(physics_,other.physics_);swap(state_,other.state_);swap(metro_,other.metro_);swap(room_,other.room_);swap(graph_,other.graph_);swap(sceneCache_,other.sceneCache_);swap(route_,other.route_);swap(waypoint_,other.waypoint_);swap(paused_,other.paused_);swap(distance_,other.distance_);swap(lastDt_,other.lastDt_);swap(landing_,other.landing_);swap(arrival_,other.arrival_);swap(weatherKey_,other.weatherKey_);swap(lastMetro_,other.lastMetro_);}
 // Immutable world geometry is assembled once on first request and shared by render consumers.
 const ElevatedScene& scene()const{const auto cache=sceneCache_;std::call_once(cache->once,[this,cache]{cache->value=std::make_shared<const ElevatedScene>(elevatedScene(world_));});return *cache->value;}
 ElevatedScene sceneMesh()const{return scene();}
 ViewFrame camera(double aspect,double farPlane)const{const auto&p=state_.player;return viewFrame(p.body.x,p.body.y,p.body.z,p.yaw,p.pitch,aspect,farPlane);}
 ElevatedFramePlan framePlan(double aspect,double farPlane,bool nightLights=true)const{return elevatedFramePlan(scene(),camera(aspect,farPlane),nightLights);}
 AudioControl audio(bool enabled,float volume)const{
  if(!std::isfinite(volume)||volume<0||volume>1)throw std::runtime_error("Volumen de sesión no válido");
  const auto&p=state_.player;auto control=soundscape(state_.weather,p.visit.inside,p.body.grounded&&!metro_.service().riding,distance_,lastDt_,paused_,enabled,volume);
  metroSoundscape(control,p.visit.inside&&p.visit.variant==3,p.body.y,metro_.service());control.material=groundMaterial(world_,p.body.x,p.body.z,p.visit.inside,p.visit.variant);control.landing=landing_.serial;control.landingStrength=landing_.strength;control.arrival=arrival_;return control;
 }
 bool guideTo(ElevatedPoint to){
  if(paused_||state_.player.visit.inside||metro_.service().riding||!state_.player.body.grounded)return false;
  if(!graph_)graph_=std::make_shared<const ElevatedRouteGraph>(city_);
  const auto&b=state_.player.body;route_=graph_->plan({b.x,b.y,b.z},to);waypoint_=0;return route_.found;
 }
 void clearGuide(){route_=ElevatedRoute();waypoint_=0;}
 ElevatedGuideStatus guide()const{
  ElevatedGuideStatus result;if(!route_.found||waypoint_>=route_.points.size())return result;const auto&b=state_.player.body;
  result.active=true;result.target=route_.points[waypoint_];result.remaining=elevatedDistance({b.x,b.y,b.z},result.target);
  for(size_t i=waypoint_+1;i<route_.points.size();i++)result.remaining+=elevatedDistance(route_.points[i-1],route_.points[i]);
  result.arrived=result.remaining<1.2;return result;
 }
};
}
#endif
