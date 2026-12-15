#ifndef DX_ELEVATED_ROUTE_HPP
#define DX_ELEVATED_ROUTE_HPP
#include "elevated_restore.hpp"
#include "walk_clearance.hpp"
#include <queue>
#include <limits>
namespace dx {
struct ElevatedPoint {float x,y,z;};
inline double elevatedDistance(ElevatedPoint a,ElevatedPoint b){double x=double(a.x)-b.x,y=double(a.y)-b.y,z=double(a.z)-b.z;return std::sqrt(x*x+y*y+z*z);}
inline bool dryFooting(const ExteriorPhysics&p,const Player&body){
 for(const auto&w:p.river().water)if(body.z>=w.z0&&body.z<=w.z1){double t=(body.z-w.z0)/(w.z1-w.z0),x=w.xa+(w.xb-w.xa)*t,y=w.ya+(w.yb-w.ya)*t;if(std::abs(body.x-x)<4.4&&body.y<y+.02)return false;}
 return true;
}
// Conservative directed walking test, not an analytic continuous-physics proof.
inline bool elevatedWalkClear(const ExteriorPhysics&physics,ElevatedPoint from,ElevatedPoint to){
 for(float value:{from.x,from.y,from.z,to.x,to.y,to.z})if(!std::isfinite(value)||std::abs(value)>1000)return false;
 double length=std::hypot(double(to.x)-from.x,double(to.z)-from.z);if(length>1600)return false;
 Player body;body.x=from.x;body.y=from.y;body.z=from.z;
 if(physics.blocked(body.x,body.z,body.y)||std::abs(physics.support(body.x,body.z,body.y)-body.y)>.003||!dryFooting(physics,body))return false;
 int steps=std::max(1,int(std::ceil(length/.05)));
 auto swept=[&](Player a,Player b){
  if(a.x==b.x&&a.z==b.z)return physics.blocked(b.x,b.z,b.y);
  RoutePoint start={a.x,a.z},end={b.x,b.z};double low=std::min(a.y,b.y),high=std::max(a.y,b.y)+Physics::height();
  auto away=[&](const Volume&v){double r=Physics::radius();return (a.x<=v.x-r&&b.x<a.x)||(a.x>=double(v.x)+v.w+r&&b.x>a.x)||(a.z<=v.z-r&&b.z<a.z)||(a.z>=double(v.z)+v.d+r&&b.z>a.z);};
  for(const auto&point:{start,end})for(size_t id:physics.buildingIndex().candidates(point.x,point.z)){const auto&v=physics.buildingIndex().volumes()[id];if(!away(v.shape)&&!(a.y>=v.base+v.shape.h-1e-4&&!circleVolume(v.shape,b.x,b.z,Physics::radius()))&&low<v.base+v.shape.h-1e-4&&high>v.base+1e-4&&sweptCircleVolume(v.shape,start,end))return true;}
  for(const auto&s:physics.solids)if(!away(Volume(s.x,s.z,s.w,s.d,s.top-s.bottom))&&!(a.y>=s.top-1e-4&&!circleVolume(Volume(s.x,s.z,s.w,s.d,s.top-s.bottom),b.x,b.z,Physics::radius()))&&low<s.top-1e-4&&high>s.bottom+1e-4&&sweptCircleVolume(Volume(s.x,s.z,s.w,s.d,s.top-s.bottom),start,end))return true;
  for(const auto&r:physics.river().barriers)if(sweptCircleVolume(Volume(float(r.x),float(r.z),float(r.w),float(r.d),1),start,end))return true;
  return false;
 };
 for(int i=1;i<=steps;i++){
  float x=float(from.x+(double(to.x)-from.x)*i/steps),z=float(from.z+(double(to.z)-from.z)*i/steps);Player before=body;
  double nextGround=physics.support(x,z,body.y+Physics::step());
  if(nextGround-body.y>Physics::step()+1e-4||body.y-nextGround>.21)return false;
  if(!physics.update(body,x-body.x,z-body.z,.01f)||std::abs(body.x-x)>.002||std::abs(body.z-z)>.002||!dryFooting(physics,body))return false;
  // Include the X-before-Z intermediate position used by the controller.
  Player middle=before;middle.x=body.x;middle.y=body.y;
  if(swept(before,middle)||swept(middle,body))return false;
 }
 for(int i=0;i<60&&!body.grounded;i++)if(!physics.update(body,0,0,.01f))return false;
 return body.grounded&&std::abs(body.y-to.y)<.015&&!physics.blocked(to.x,to.z,to.y)&&dryFooting(physics,body);
}
struct ElevatedRoute {bool found=false;std::vector<ElevatedPoint> points;double length=0;};
class ElevatedRouteGraph {
 ExteriorPhysics physics_;std::vector<ElevatedPoint> nodes_;std::vector<std::vector<std::pair<size_t,double>>> edges_;
 public:
 explicit ElevatedRouteGraph(const CityElevation&city):physics_(city.physics()){
  int n=city.terrain().blocks();double half=city.terrain().half();std::vector<int> grid(size_t(n+1)*(n+1),-1);
  for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
   Player body;float x=float(-half+i*60),z=float(-half+j*60);
   if(groundPlacement(physics_,x,z,body)&&dryFooting(physics_,body)){grid[size_t(i)*(n+1)+j]=int(nodes_.size());nodes_.push_back({body.x,body.y,body.z});edges_.emplace_back();}
  }
  auto edge=[&](int a,int b){if(a<0||b<0)return;if(elevatedWalkClear(physics_,nodes_[a],nodes_[b]))edges_[a].push_back({size_t(b),elevatedDistance(nodes_[a],nodes_[b])});};
  for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
   int a=grid[size_t(i)*(n+1)+j];if(i<n){int b=grid[size_t(i+1)*(n+1)+j];edge(a,b);edge(b,a);}if(j<n){int b=grid[size_t(i)*(n+1)+j+1];edge(a,b);edge(b,a);}
  }
 }
 size_t nodes()const{return nodes_.size();}size_t connections()const{size_t count=0;for(const auto&v:edges_)count+=v.size();return count;}
 ElevatedRoute plan(ElevatedPoint from,ElevatedPoint to)const{
  ElevatedRoute result;if(!elevatedWalkClear(physics_,from,from)||!elevatedWalkClear(physics_,to,to))return result;
  if(elevatedWalkClear(physics_,from,to)){result.found=true;result.points={to};result.length=elevatedDistance(from,to);return result;}
  auto nodes=nodes_;auto edges=edges_;size_t source=nodes.size(),target=source+1;nodes.push_back(from);nodes.push_back(to);edges.resize(nodes.size());
  for(size_t endpoint:{source,target}){
   std::vector<size_t> order(nodes_.size());for(size_t i=0;i<order.size();i++)order[i]=i;
   std::stable_sort(order.begin(),order.end(),[&](size_t a,size_t b){return elevatedDistance(nodes[endpoint],nodes[a])<elevatedDistance(nodes[endpoint],nodes[b]);});
   for(size_t k=0;k<std::min(size_t(8),order.size());k++){size_t i=order[k];double d=elevatedDistance(nodes[i],nodes[endpoint]);if(elevatedWalkClear(physics_,nodes[endpoint],nodes[i]))edges[endpoint].push_back({i,d});if(elevatedWalkClear(physics_,nodes[i],nodes[endpoint]))edges[i].push_back({endpoint,d});}
  }
  const double inf=std::numeric_limits<double>::infinity();std::vector<double>distance(nodes.size(),inf);std::vector<size_t>previous(nodes.size(),nodes.size());
  using Entry=std::pair<double,size_t>;std::priority_queue<Entry,std::vector<Entry>,std::greater<Entry>> queue;distance[source]=0;queue.push({0,source});
  while(!queue.empty()){auto item=queue.top();queue.pop();size_t a=item.second;if(item.first!=distance[a])continue;if(a==target)break;for(const auto&e:edges[a])if(distance[a]+e.second<distance[e.first]){distance[e.first]=distance[a]+e.second;previous[e.first]=a;queue.push({distance[e.first],e.first});}}
  if(!std::isfinite(distance[target]))return result;
  for(size_t i=target;i!=source;i=previous[i]){if(i>=nodes.size()||previous[i]>=nodes.size())return ElevatedRoute();result.points.push_back(nodes[i]);}
  std::reverse(result.points.begin(),result.points.end());result.found=true;result.length=distance[target];return result;
 }
};
}
#endif
