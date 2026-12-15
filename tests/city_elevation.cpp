#include "../src/city_elevation.hpp"
#include "../src/park.hpp"
#include "../src/entrance_facade.hpp"
#include "../src/prism_mesh.hpp"
#include "../src/facade_windows.hpp"
#include <cassert>
#include <iostream>
#include <limits>
static void near(double a,double b,double eps=1e-5){if(std::abs(a-b)>=eps)std::cerr<<"Diferencia "<<a<<" "<<b<<" eps "<<eps<<"\n";assert(std::abs(a-b)<eps);}
int main(){
 size_t buildings=0,volumes=0,parks=0,doors=0,octagons=0;
 for(const char*seed:{"Habana","EM250","España🌆"})for(int n:{2,6,12}){
  dx::World w;w.generate(seed,n);dx::CityElevation e(w);auto f=e.physics();auto ground=e.groundMesh();assert(ground.terraces.tops.size()==size_t(n*n*6)&&!ground.terrain.vertices.empty());
  assert(e.blockBases.size()==w.plan.blocks.size()&&e.buildingBases.size()==w.buildings.size()&&f.buildingIndex().volumes().size()==e.volumes.size());
  for(size_t i=0;i<w.plan.blocks.size();i++){
   const auto&b=w.plan.blocks[i];near(e.sidewalkOffset(i)-.01,e.terrain().cityHeight(b.x,b.z));
   if(b.zone=="parque"){
    auto src=dx::parkPathMesh(b),mesh=dx::CityElevation::translated(src,e.parkOffset(i));assert(src.size()==mesh.size());
    for(size_t j=0;j<src.size();j++){near(mesh[j].y,e.blockBases[i]+.186);near(src[j].y,.026,1e-7);assert(src[j].x==mesh[j].x&&src[j].z==mesh[j].z&&src[j].r==mesh[j].r);}parks++;
   }
  }
  for(size_t i=0;i<w.buildings.size();i++){
   const auto&b=w.buildings[i];const auto&a=e.accesses[i];near(a.y,e.terrain().cityHeight(a.x,a.z));assert(a.building==i);
   dx::Player p;assert(f.place(p,a.x,a.z,a.y+1));near(p.y,a.y);
   for(int step=0;step<20;step++){assert(f.update(p,0,0,.01f));}near(p.y,a.y);
   auto door=dx::facadeDoor(w,i);auto src=dx::facadeDoorMesh(door),mesh=dx::CityElevation::translated(src,e.buildingOffset(i));
   for(size_t j=0;j<mesh.size();j++)near(mesh[j].y-src[j].y,a.y);
   if(door.found)doors++;
   auto shapes=w.volumes(b);for(const auto&v:shapes){
    float x=v.x+v.w/2,z=v.z+v.d/2;assert(f.blocked(x,z,a.y));near(f.support(x,z,a.y+v.h+.01),a.y+v.h,.0001);
    if(v.sides==8){auto base=dx::prismMesh(v,b.r,b.g,b.b);auto lifted=dx::CityElevation::translated(base,a.y);assert(base.size()==lifted.size());auto details=dx::octagonDetails(v);auto day=dx::CityElevation::translated(details.faces,a.y),night=dx::CityElevation::translated(details.lights,a.y);assert(day.size()==details.faces.size()&&night.size()==details.lights.size());for(size_t k=0;k<night.size();k++)near(night[k].y-details.lights[k].y,a.y);octagons++;}
   }
   buildings++;
  }
  for(const auto&v:e.volumes){assert(v.base<5&&v.base> -5);volumes++;}
  // Owning snapshots remain valid after clearing the source world.
  const auto count=f.buildingIndex().volumes().size();w.buildings.clear();w.accesses.clear();assert(f.buildingIndex().volumes().size()==count);
 }
 // Actual octagon footprint: empty corner must not become a rectangular obstacle.
 std::array<double,16> flat;flat.fill(0);dx::ExteriorPhysics p(dx::Terrain(flat,6));p.setBuildings({{dx::Volume(80,20,10,10,4,8),.18f}});
 assert(p.blocked(85,25,.18f));assert(!p.blocked(80.2f,20.2f,.18f));
 dx::Player player;assert(p.place(player,85,25,5));near(player.y,4.18);p.jump(player);for(int i=0;i<200;i++){assert(p.update(player,0,0,.01f));}near(player.y,4.18);assert(player.grounded);
 // Floating volume ceiling must stop the jump at base - player height.
 p.setBuildings({{dx::Volume(80,20,10,10,2),2.1f}});assert(p.place(player,85,25,1));p.jump(player);float peak=player.y;
 for(int i=0;i<200;i++){assert(p.update(player,0,0,.01f));peak=std::max(peak,player.y);}assert(peak<=.451f&&player.grounded);
 dx::World bad;bad.generate("error",2);bad.buildings[0].block=9999;bool rejected=false;try{dx::CityElevation invalid(bad);}catch(const std::exception&){rejected=true;}assert(rejected);
 rejected=false;try{dx::CityElevation::translated({},std::numeric_limits<double>::quiet_NaN());}catch(const std::exception&){rejected=true;}assert(rejected);
 assert(buildings>100&&parks>10&&octagons>0);
 std::cout<<"Cotas urbanas: "<<buildings<<" edificios, "<<volumes<<" volúmenes, "<<parks<<" parques, "<<doors<<" puertas, "<<octagons<<" octógonos; nueve ciudades, apoyo/accesos/mallas/física/copias/errores correctos (no activado)\n";
}
