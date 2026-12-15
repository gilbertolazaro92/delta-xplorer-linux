#ifndef DX_ELEVATED_METRO_HPP
#define DX_ELEVATED_METRO_HPP
#include "elevated_save.hpp"
#include <memory>
namespace dx {
enum class ElevatedMetroStep {Idle,Paused,Travelling,Arrived,Blocked,InvalidSession};
// Adapter around the existing timed/shared-room service. No 3D train simulation.
class ElevatedMetro {
 std::shared_ptr<const ExteriorPhysics> physics_;MetroService service_;bool ready_=false;std::string seed_;int blocks_=0;Player boarding_;
 int stationOf(const CityElevation&city,const ElevatedVisit&session,const ExteriorPhysics&physics)const{
  if(!session.visit.inside||session.visit.variant!=3)return -1;
  const auto&p=session.returnPoint;if(!std::isfinite(p.x)||!std::isfinite(p.y)||!std::isfinite(p.z)||!p.grounded||std::abs(p.vy)>1e-5)return -1;
  if(physics.blocked(p.x,p.z,p.y)||std::abs(physics.support(p.x,p.z,p.y)-p.y)>.003)return -1;
  return metroStationAt(p.x,p.z,city.terrain().half(),city.terrain().blocks());
 }
 bool compatible(const CityElevation&city,const ElevatedVisit&session)const{return ready_&&seed_==city.seed()&&blocks_==city.terrain().blocks()&&stationOf(city,session,*physics_)==service_.current;}
 public:
 const MetroService& service()const{return service_;}
 bool ready()const{return ready_;}
 bool sync(const CityElevation&city,const ElevatedVisit&session){
  if(service_.riding)return false;
  auto physics=std::make_shared<const ExteriorPhysics>(city.physics());int station=stationOf(city,session,*physics);if(station<0)return false;
  MetroService next;next.reset(station);service_=next;physics_=physics;seed_=city.seed();blocks_=city.terrain().blocks();ready_=true;return true;
 }
 bool cycle(const CityElevation&city,const ElevatedVisit&session){return !service_.riding&&compatible(city,session)&&service_.cycle();}
 bool board(const CityElevation&city,const ElevatedVisit&session){
  const auto&p=session.body;
  if(service_.riding||!compatible(city,session)||!p.grounded||std::abs(p.vy)>1e-5||!MetroService::atPlatform(p.x,p.y,p.z)||Interior(3).physics.blocked(p.x,p.z,p.y))return false;
  if(!service_.board(p.x,p.y,p.z,city.terrain().half(),city.terrain().blocks()))return false;
  boarding_=p;return true;
 }
 bool interact(const World&w,const CityElevation&city,ElevatedVisit&session){
  if(service_.riding)return false;
  auto next=session;if(!next.interact(w,city))return false;
  session=next;ready_=false;if(session.visit.inside&&session.visit.variant==3)sync(city,session);return true;
 }
 ElevatedMetroStep update(double dt,bool paused,const CityElevation&city,ElevatedVisit&session){
  if(!std::isfinite(dt)||dt<0||dt>3600)throw std::runtime_error("Paso de metro elevado no válido");
  if(!service_.riding)return ElevatedMetroStep::Idle;
  if(!compatible(city,session)||session.body.x!=boarding_.x||session.body.y!=boarding_.y||session.body.z!=boarding_.z||session.body.vy!=boarding_.vy||session.body.grounded!=boarding_.grounded)return ElevatedMetroStep::InvalidSession;
  if(paused)return ElevatedMetroStep::Paused;
  auto nextService=service_;
  if(!nextService.update(dt,false)){service_=nextService;return ElevatedMetroStep::Travelling;}
  auto stations=metroStations(city.terrain().half(),city.terrain().blocks());auto station=stations[nextService.current];auto physics=city.physics();Player destination;
  if(!recoverExterior(city,physics,station.x,station.z,destination)||metroStationAt(destination.x,destination.z,city.terrain().half(),city.terrain().blocks())!=nextService.current)return ElevatedMetroStep::Blocked;
  auto nextSession=session;nextSession.returnPoint=destination;nextSession.visit.outsideX=destination.x;nextSession.visit.outsideZ=destination.z;nextSession.visit.outsideYaw=0;
  service_=nextService;session=nextSession;return ElevatedMetroStep::Arrived;
 }
 bool cancel(){if(!service_.riding)return false;service_.reset(service_.current);return true;}
 void save(const std::string&path,const ElevatedSave&state)const{
  if(service_.riding)throw std::runtime_error("Espera a llegar o cancela el viaje antes de guardar");
  writeElevatedSave(path,state);
 }
};
}
#endif
