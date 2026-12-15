#ifndef DX_PEDESTRIAN_ROUTE_HPP
#define DX_PEDESTRIAN_ROUTE_HPP
#include "world.hpp"
#include "walk_clearance.hpp"
#include <limits>
#include <utility>
namespace dx {
// Capsule/footprint check covers the full segment; discrete X/Z tests additionally
// match the movement solver's axis order at <=10 cm increments.
inline bool routeSegmentClear(const World&w,RoutePoint a,RoutePoint b){
 double length=routeDistance(a,b);if(!std::isfinite(length)||length>2200)return false;
 const double radius=.25;
 if(w.blocked(a.x,a.z)||w.blocked(b.x,b.z))return false;
 for(size_t i=0;i<w.buildings.size();i++){
  const auto&building=w.buildings[i];
  if(std::max(a.x,b.x)+radius<building.x||std::min(a.x,b.x)-radius>double(building.x)+building.w||std::max(a.z,b.z)+radius<building.z||std::min(a.z,b.z)-radius>double(building.z)+building.d)continue;
  if(i<w.geometry.size()){for(const auto&v:w.geometry[i])if(sweptCircleVolume(v,a,b,radius))return false;}
  else for(const auto&v:w.volumes(building))if(sweptCircleVolume(v,a,b,radius))return false;
 }
 int steps=std::max(1,int(std::ceil(length/.1)));
 float previousZ=a.z;
 for(int i=0;i<=steps;i++){double t=double(i)/steps;float x=float(a.x+(double(b.x)-a.x)*t),z=float(a.z+(double(b.z)-a.z)*t);
  // The movement solver resolves X before Z: test that intermediate position too.
  if(w.blocked(x,z)||w.blocked(x,previousZ))return false;
  previousZ=z;
 }
 return true;
}
struct PedestrianRoute {
 std::vector<RoutePoint> points;size_t next=0,rawPoints=0;double rawLength=0;bool found=false;RoutePoint anchor={0,0};
 void clear(){points.clear();next=0;rawPoints=0;rawLength=0;found=false;}
 bool plan(const World&w,RoutePoint from,RoutePoint to){
  clear();anchor=from;
  int n=w.plan.n;if(n<2||n>12||!std::isfinite(w.limit)||std::abs(w.limit-n*30.)>.01||w.blocked(from.x,from.z)||w.blocked(to.x,to.z))return false;
  if(routeSegmentClear(w,from,to)){points.push_back(to);rawPoints=1;rawLength=routeDistance(from,to);found=true;return true;}
  std::vector<RoutePoint> nodes;
  std::vector<std::vector<std::pair<int,double>>> edges;
  auto node=[&](RoutePoint p){nodes.push_back(p);edges.emplace_back();return int(nodes.size()-1);};
  auto edge=[&](int a,int b){if(routeSegmentClear(w,nodes[a],nodes[b])){double d=routeDistance(nodes[a],nodes[b]);edges[a].push_back({b,d});edges[b].push_back({a,d});}};
  auto coord=[&](int i){return float(std::max(-w.limit+.5,std::min(w.limit-.5,-w.limit+i*60.)));};
  for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)node({coord(i),coord(j)});
  for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){int a=i*(n+1)+j;if(i<n)edge(a,a+n+1);if(j<n)edge(a,a+1);}
  int source=node(from),target=node(to);
  for(int endpoint:{source,target})for(int axis=0;axis<2;axis++)for(int line=0;line<=n;line++){
   RoutePoint p=nodes[endpoint];if(axis==0)p.x=coord(line);else p.z=coord(line);
   if(!routeSegmentClear(w,nodes[endpoint],p))continue;
   int projection=node(p);edge(endpoint,projection);
   double along=axis==0?p.z:p.x;int segment=std::max(0,std::min(n-1,int(std::floor((along+w.limit)/60))));
   int a=axis==0?line*(n+1)+segment:segment*(n+1)+line;
   edge(projection,a);edge(projection,a+(axis==0?1:n+1));
  }
  const double inf=std::numeric_limits<double>::infinity();std::vector<double> dist(nodes.size(),inf);std::vector<int> previous(nodes.size(),-1);std::vector<bool> visited(nodes.size(),false);dist[source]=0;
  for(size_t iteration=0;iteration<nodes.size();iteration++){
   int best=-1;for(size_t i=0;i<nodes.size();i++)if(!visited[i]&&(best<0||dist[i]<dist[best]))best=int(i);
   if(best<0||!std::isfinite(dist[best]))break;
   if(best==target)break;
   visited[best]=true;
   for(const auto&e:edges[best])if(dist[best]+e.second<dist[e.first]){dist[e.first]=dist[best]+e.second;previous[e.first]=best;}
  }
  if(!std::isfinite(dist[target]))return false;
  for(int i=target;i!=source;i=previous[i]){if(i<0){clear();return false;}points.push_back(nodes[i]);}
  std::reverse(points.begin(),points.end());rawPoints=points.size();
  auto previousPoint=from;for(const auto&p:points){rawLength+=routeDistance(previousPoint,p);previousPoint=p;}
  std::vector<RoutePoint> simplified;size_t first=0;RoutePoint current=from;
  while(first<points.size()){
   size_t chosen=points.size()-1;while(chosen>first&&!routeSegmentClear(w,current,points[chosen]))--chosen;
   simplified.push_back(points[chosen]);current=points[chosen];first=chosen+1;
  }
  points.swap(simplified);found=true;return true;
 }
 void advance(RoutePoint position){
  if(!found)return;
  while(next+1<points.size()&&routeDistance(position,points[next])<1.){anchor=points[next++];}
 }
 double remaining(RoutePoint position)const{
  if(!found||next>=points.size())return 0;
  double d=routeDistance(position,points[next]);for(size_t i=next+1;i<points.size();i++)d+=routeDistance(points[i-1],points[i]);return d;
 }
 bool offRoute(RoutePoint position)const{
  if(!found||next>=points.size())return false;
  auto b=points[next];double x=double(b.x)-anchor.x,z=double(b.z)-anchor.z,length=x*x+z*z;
  double t=length>0?std::max(0.,std::min(1.,((position.x-anchor.x)*x+(position.z-anchor.z)*z)/length)):0;
  return std::hypot(position.x-(anchor.x+t*x),position.z-(anchor.z+t*z))>4.;
 }
};
}
#endif
