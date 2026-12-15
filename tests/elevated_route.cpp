#include "../src/elevated_route.hpp"
#include <cassert>
#include <iostream>
#include <limits>
static dx::ElevatedPoint point(const dx::ExteriorPhysics&p,float x,float z){dx::Player b;assert(dx::groundPlacement(p,x,z,b));return {b.x,b.y,b.z};}
int main(){
 size_t bridges=0,routes=0,nodes=0,edges=0;
 for(const char*seed:{"Habana","EM250","España🌆"})for(int n:{2,6,12}){
  dx::World w;w.generate(seed,n);dx::CityElevation city(w);auto physics=city.physics();dx::ElevatedRouteGraph graph(city);nodes+=graph.nodes();edges+=graph.connections();
  for(const auto&b:physics.river().bridges){auto a=point(physics,float(b.x-16),float(b.z)),c=point(physics,float(b.x+16),float(b.z));assert(dx::elevatedWalkClear(physics,a,c)&&dx::elevatedWalkClear(physics,c,a));bridges++;}
  // Along a dry street outside the river, and a route crossing the river grid.
  auto from=point(physics,float(w.limit-30),float(-w.limit)),to=point(physics,float(w.limit-30),float(w.limit));
  auto route=graph.plan(from,to);assert(route.found&&!route.points.empty());auto current=from;double length=0;
  for(auto next:route.points){assert(dx::elevatedWalkClear(physics,current,next));length+=dx::elevatedDistance(current,next);current=next;}assert(std::abs(length-route.length)<1e-6);routes++;
  from=point(physics,float(-w.limit),0);to=point(physics,float(w.limit),0);route=graph.plan(from,to);assert(route.found);current=from;for(auto next:route.points){assert(dx::elevatedWalkClear(physics,current,next));current=next;}routes++;
  // A diagonal across a block is forced through the directed road graph.
  from=point(physics,float(w.limit-60),float(-w.limit));to=point(physics,float(w.limit),float(-w.limit+60));route=graph.plan(from,to);assert(route.found);current=from;for(auto next:route.points){assert(dx::elevatedWalkClear(physics,current,next));current=next;}routes++;
  auto invalid=to;invalid.y+=3;assert(!graph.plan(from,invalid).found);invalid.x=std::numeric_limits<float>::quiet_NaN();assert(!graph.plan(invalid,to).found);
  // The guide refuses submerged riverbed even if the controller can stand there.
  const auto&b=physics.river().bridges[1];dx::Player wet;float z=float(b.z+25),x=float(city.terrain().riverX(z));
  if(dx::groundPlacement(physics,x,z,wet)){assert(!dx::dryFooting(physics,wet));assert(!dx::elevatedWalkClear(physics,{wet.x,wet.y,wet.z},{wet.x,wet.y,wet.z}));}
 }
 std::array<double,16> flat;flat.fill(0);dx::ExteriorPhysics physics(dx::Terrain(flat,6));auto a=point(physics,99,30),b=point(physics,102,30);
 assert(dx::elevatedWalkClear(physics,a,b));physics.solids.push_back({100,29,.001f,2,0,3});assert(!dx::elevatedWalkClear(physics,a,b)); // Thin wall: continuous footprint sweep.
 physics.solids.clear();physics.setBuildings({{dx::Volume(100,29,.001f,2,3),0}});assert(!dx::elevatedWalkClear(physics,a,b));
 physics.setBuildings({});physics.solids.push_back({100,29,2,2,.18f,.388f});dx::ElevatedPoint high={101,.388f,30},low={99,.18f,30};
 assert(dx::elevatedWalkClear(physics,high,low));assert(!dx::elevatedWalkClear(physics,low,high));
 auto before=physics.buildingIndex().volumes().size();assert(!dx::elevatedWalkClear(physics,{0,0,0},{2000,0,0}));assert(physics.buildingIndex().volumes().size()==before);
 std::cout<<"Rutas elevadas: "<<bridges<<" puentes bidireccionales, "<<routes<<" rutas verificadas, "<<nodes<<" nodos/"<<edges<<" conexiones dirigidas; agua/alturas/desnivel asimétrico/muros finos/errores correctos (no activado)\n";
}
