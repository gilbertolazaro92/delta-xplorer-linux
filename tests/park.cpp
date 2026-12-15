#include "../src/park.hpp"
#include "../src/footsteps.hpp"
#include "../src/navigation.hpp"
#include "../src/pedestrian_route.hpp"
#include <cassert>
#include <iostream>
#include <limits>
int main(){
 size_t parks=0,routes=0;int standard=0;
 for(const char*seed:{"Habana","EM250","Parques"})for(int size:{2,6,12}){
  dx::World w;w.generate(seed,size);dx::Navigation n;
  for(const auto&b:w.plan.blocks)if(b.zone=="parque"){
   auto paths=dx::parkPaths(b);auto mesh=dx::parkPathMesh(b);assert(mesh.size()==30);double area=0;
   for(size_t i=0;i<paths.size();i++){const auto&p=paths[i];area+=p.w*p.d;assert(p.w>0&&p.d>0&&p.x>=b.x-22&&p.z>=b.z-22&&p.x+p.w<=b.x+22+.00001&&p.z+p.d<=b.z+22+.00001);
    for(size_t j=i+1;j<paths.size();j++)assert(!dx::overlap(p,paths[j],-1e-8));
    for(float t:{.01f,.5f,.99f}){float x=float(p.x+p.w*t),z=float(p.z+p.d*t);assert(!w.blocked(x,z)&&dx::parkPaved(b,x,z));assert(dx::groundMaterial(w,x,z,false,0)==dx::FootMaterial::Paving);}
   }
   assert(std::abs(area-218.4)<1e-8);assert(dx::parkPaved(b,float(b.x),float(b.z)));assert(!dx::parkPaved(b,float(b.x+8),float(b.z+8)));
   assert(dx::groundMaterial(w,float(b.x+8),float(b.z+8),false,0)==dx::FootMaterial::Grass);
   for(size_t i=0;i<mesh.size();i+=3){auto a=mesh[i],c=mesh[i+1],d=mesh[i+2];assert(a.y>.02f&&a.y<.03f);assert((double(c.z)-a.z)*(d.x-a.x)-(double(c.x)-a.x)*(d.z-a.z)>0);}
   dx::PedestrianRoute route;assert(route.plan(w,{0,0},{float(b.x),float(b.z)}));auto previous=dx::RoutePoint{0,0};for(auto p:route.points){assert(dx::routeSegmentClear(w,previous,p));previous=p;}routes++;
   parks++;if(size==6&&w.seed=="Habana")standard++;
  }
  if(n.nearestPark(w,0,0)){
   assert(n.active&&!n.access&&n.station==-1);double best=std::hypot(n.x,n.z);
   for(const auto&b:w.plan.blocks)if(b.zone=="parque")assert(best<=std::hypot(b.x,b.z)+1e-4);
   auto label=n.label;assert(!n.nearestPark(w,std::numeric_limits<float>::quiet_NaN(),0)&&n.label==label);
  }
  assert(w.audit());
 }
 dx::World empty;dx::Navigation n;assert(n.point(empty,0,0));auto label=n.label;assert(!n.nearestPark(empty,0,0)&&n.label==label);
 bool rejected=false;try{dx::Block b;b.zone="centro";dx::parkPaths(b);}catch(const std::exception&){rejected=true;}assert(rejected);
 assert(parks>0&&routes==parks);
 std::cout<<"Parques: "<<parks<<" parques/rutas en nueve ciudades; senderos/plaza sin solapes, área, calzada/acera, materiales, destino cercano y colisiones correctos\n";
 std::cout<<"Habana estándar: "<<standard<<" parques, "<<standard*10<<" triángulos nuevos, "<<standard*30*sizeof(dx::Vertex)<<" bytes\n";
}
