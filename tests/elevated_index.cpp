#include "../src/city_elevation.hpp"
#include <cassert>
#include <iostream>
#include <limits>
static bool touch(const dx::Solid&s,double x,double z){double a=x-std::max(double(s.x),std::min(x,double(s.x)+s.w)),b=z-std::max(double(s.z),std::min(z,double(s.z)+s.d));return a*a+b*b<double(dx::Physics::radius())*dx::Physics::radius();}
int main(){
 size_t queries=0,full=0,indexed=0,boundaries=0;
 for(const char*seed:{"Habana","EM250","España🌆"})for(int n:{2,6,12}){
  dx::World w;w.generate(seed,n);dx::CityElevation e(w);auto physics=e.physics();const auto&idx=physics.buildingIndex();dx::RNG rng(std::string(seed)+"indice");
  for(int i=0;i<4000;i++){
   float x=float((rng.next()*2-1)*(w.limit+20)),z=float((rng.next()*2-1)*(w.limit+20)),y=float(-2+rng.next()*100);
   const auto&candidates=idx.candidates(x,z);indexed+=candidates.size();full+=idx.volumes().size();queries++;
   bool blocked=physics.river().blockedBank(x,z,dx::Physics::radius());double support=physics.river().support(x,z,y);
   for(const auto&s:physics.solids)if(touch(s,x,z)){if(y<s.top-1e-4&&y+dx::Physics::height()>s.bottom+1e-4)blocked=true;if(s.top<=y+1e-5)support=std::max(support,double(s.top));}
   for(size_t j=0;j<idx.volumes().size();j++){
    const auto&v=idx.volumes()[j];if(!dx::circleVolume(v.shape,x,z,dx::Physics::radius()))continue;
    assert(std::find(candidates.begin(),candidates.end(),j)!=candidates.end());
    if(y<v.base+v.shape.h-1e-4&&y+dx::Physics::height()>v.base+1e-4)blocked=true;
    if(v.base+v.shape.h<=y+1e-5)support=std::max(support,double(v.base+v.shape.h));
   }
   assert(blocked==physics.blocked(x,z,y));assert(std::abs(support-physics.support(x,z,y))<1e-7);
  }
  // Float-rounded edges and both sides of every 16m cell seam near each volume.
  for(size_t j=0;j<idx.volumes().size();j++){
   const auto&v=idx.volumes()[j].shape;
   for(float x:{v.x-.249f,v.x+v.w+.249f,v.x+v.w/2})for(float z:{v.z-.249f,v.z+v.d+.249f,v.z+v.d/2}){
    if(dx::circleVolume(v,x,z,dx::Physics::radius())){const auto&c=idx.candidates(x,z);assert(std::find(c.begin(),c.end(),j)!=c.end());boundaries++;}
   }
   for(int axis=0;axis<2;axis++)for(float offset:{-.0001f,0.f,.0001f}){
    float seam=float(std::floor((axis?v.z:v.x)/16)*16)+offset,x=axis?v.x+v.w/2:seam,z=axis?seam:v.z+v.d/2;
    if(dx::circleVolume(v,x,z,dx::Physics::radius())){const auto&c=idx.candidates(x,z);assert(std::find(c.begin(),c.end(),j)!=c.end());boundaries++;}
   }
  }
  auto copy=physics;physics.setBuildings({});assert(physics.buildingIndex().volumes().empty());assert(copy.buildingIndex().volumes().size()==e.volumes.size());
 }
 assert(indexed*20<full); // Reduction in candidate count, NOT a timing/FPS assertion.
 dx::ElevatedIndex idx;idx.replace({{dx::Volume(-16,-16,16,16,3,8),.18f}});assert(!idx.candidates(0,0).empty());
 for(float bad:{-1.f,0.f,std::numeric_limits<float>::infinity(),std::numeric_limits<float>::quiet_NaN()}){
  bool rejected=false;try{idx.replace({{dx::Volume(0,0,bad,1,3),0}});}catch(const std::exception&){rejected=true;}assert(rejected&&idx.volumes().size()==1&&idx.volumes()[0].shape.x==-16);
 }
 assert(idx.candidates(std::numeric_limits<double>::quiet_NaN(),0).empty());assert(idx.candidates(1e30,0).empty());
 std::cout<<"Índice elevado: "<<queries<<" consultas contra recorrido completo, "<<boundaries<<" casos de borde; "<<indexed<<" candidatos frente a "<<full<<" ("<<100.*indexed/full<<"%); copias/reemplazo/errores correctos, sin medición de FPS\n";
}
