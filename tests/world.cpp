#include "../src/world.hpp"
#include <cassert>
#include <iostream>
#include <limits>
int main(){
 for(int i=0;i<250;i++){
  dx::World a,b;a.generate(std::to_string(i));b.generate(std::to_string(i));
  assert(a.plan.blocks.size()==36);assert(a.audit());assert(!a.buildings.empty());assert(a.buildings.size()==b.buildings.size());
  for(size_t j=0;j<a.buildings.size();j++){
   const auto& v=a.buildings[j];const auto& w=b.buildings[j];
   assert(v.h==w.h&&v.r==w.r&&v.g==w.g&&v.b==w.b&&v.x==w.x&&v.z==w.z);
   for(const auto& solid:a.volumes(v))assert(a.blocked(solid.x+solid.w/2,solid.z+solid.d/2));
  }
  for(const auto& block:a.plan.blocks){
   double area=0;for(size_t j=0;j<block.lots.size();j++){
    const auto& r=block.lots[j];assert(r.w>0&&r.d>0);area+=r.w*r.d;
    for(size_t k=j+1;k<block.lots.size();k++)assert(!dx::overlap(r,block.lots[k],-1e-9));
   }
   assert(block.zone=="parque"?area==0:std::abs(area-1296)<1e-8);
  }
 }
 dx::World a;a.limit=123;a.buildings.push_back({5,5,14,14,8,.5,.5,.5,0});
 float x=0,z=10;a.move(x,z,40,0);assert(x>4.6f&&x<4.8f);assert(!a.blocked(x,z));a.move(x,z,4,2);assert(z>11.9f);assert(!a.blocked(x,z));
 x=z=0;a.move(x,z,0,1000);assert(z<=122.75f);assert(!a.blocked(x,z));float prior=z;
 a.move(x,z,0,std::numeric_limits<float>::infinity());assert(z==prior);a.move(x,z,0,1e30f);assert(z==prior);
 for(int n:{4,8}){a.generate("Habana",n);assert(a.plan.blocks.size()==size_t(n*n));assert(a.audit());}
 bool rejected=false;try{a.generate("Habana",100);}catch(const std::exception&){rejected=true;}assert(rejected);
 std::cout<<"Mundo: 250 semillas auditadas, cobertura de parcelas, accesos libres, determinismo y colisiones correctos\n";
}
