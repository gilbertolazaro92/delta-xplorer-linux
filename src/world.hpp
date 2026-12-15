#ifndef DX_WORLD_HPP
#define DX_WORLD_HPP
#include "city_style.hpp"
#include "architecture.hpp"
#include <vector>
#include <cmath>
#include <algorithm>
#include <cstring>
namespace dx {
struct Building {float x,z,w,d,h,r,g,b;size_t block;};
struct Access {Rect bounds;size_t building;};
struct World {
 Plan plan;std::vector<Building> buildings;std::vector<Access> accesses;
 std::string seed;
 std::vector<std::vector<Volume>> geometry;
 double limit=180;
 // Derived broad phase, indexed by value: copies of World remain independent.
 std::vector<std::vector<size_t>> collisionCells;
 size_t indexedBuildings=0;double indexedLimit=0;int collisionSide=0;
 void rebuildCollisionIndex(){
  collisionCells.clear();indexedBuildings=0;collisionSide=0;indexedLimit=limit;
  if(!std::isfinite(limit)||limit<=0||limit>1920)return;
  collisionSide=std::max(1,int(std::ceil(2*limit/30.)));collisionCells.resize(size_t(collisionSide)*collisionSide);
  auto cell=[&](double p){return std::max(0,std::min(collisionSide-1,int(std::floor((p+limit)/30.))));};
  for(size_t i=0;i<buildings.size();i++){const auto& b=buildings[i];
   // 1 cm guard beyond the supported 25 cm player radius.
   for(int z=cell(b.z-.26);z<=cell(b.z+b.d+.26);z++)for(int x=cell(b.x-.26);x<=cell(b.x+b.w+.26);x++)collisionCells[size_t(z)*collisionSide+x].push_back(i);
  }
  indexedBuildings=buildings.size();
 }
 const std::vector<size_t>* candidates(float x,float z,float radius=0)const{
  if(collisionCells.empty()||indexedBuildings!=buildings.size()||indexedLimit!=limit||radius>.25f||!std::isfinite(x)||!std::isfinite(z))return nullptr;
  double cx=std::floor((double(x)+limit)/30.),cz=std::floor((double(z)+limit)/30.);
  if(cx<0||cz<0||cx>=collisionSide||cz>=collisionSide)return nullptr;
  return &collisionCells[size_t(cz)*collisionSide+size_t(cx)];
 }

 int form(const Building& b)const{
  if(plan.blocks.empty()||b.block>=plan.blocks.size())return 0;
  const auto& block=plan.blocks[b.block];uint32_t bx,bz;std::memcpy(&bx,&b.x,4);std::memcpy(&bz,&b.z,4);unsigned value=hash32(seed+"|"+block.id+"|"+std::to_string(bx)+","+std::to_string(bz)+"|architecture")%4;
  const int forms[]={0,1,2,4};
  // Only shrink previous rectangles; do not alter any prior L/U/stepped footprint.
  if(value==0&&b.h>=25.6f&&std::min(b.w,b.d)>=5&&hash32(seed+"|"+block.id+"|octagon|"+std::to_string(bx)+","+std::to_string(bz))%2==0)return 3;
  return forms[value];
 }
 std::vector<Volume> volumes(const Building& b)const{for(size_t i=0;i<buildings.size();i++)if(&buildings[i]==&b&&i<geometry.size())return geometry[i];return architecture(b.x,b.z,b.w,b.d,b.h,form(b));}
 void rebuildGeometry(){geometry.clear();geometry.reserve(buildings.size());for(const auto&b:buildings)geometry.push_back(architecture(b.x,b.z,b.w,b.d,b.h,form(b)));rebuildCollisionIndex();}
 void generate(const std::string& seed,int size=6){
  this->seed=seed;plan.generate(seed,size);limit=size*30.;buildings.clear();accesses.clear();geometry.clear();collisionCells.clear();
  std::vector<Building> candidates;
  for(size_t bi=0;bi<plan.blocks.size();bi++){
   const auto& block=plan.blocks[bi];RNG rng=stream(seed,block.id,"native-buildings");
   for(const auto& lot:block.lots){float h=float(buildingHeight(rng,lot.x+lot.w/2,lot.z+lot.d/2,limit,block.zone,block.family));
    float r=.45f+float(rng.next())*.25f,g=.4f+float(rng.next())*.2f,b=.35f+float(rng.next())*.2f;
    candidates.push_back({float(lot.x+1.5),float(lot.z+1.5),float(lot.w-3),float(lot.d-3),h,r,g,b,bi});
   }
  }
  for(size_t i=0;i<candidates.size();i++){
   const auto& b=candidates[i];const auto& block=plan.blocks[b.block];double cx=b.x+b.w/2,cz=b.z+b.d/2;
   std::vector<Rect> paths={
    {b.x+b.w,cz-.85,block.x+21-(b.x+b.w),1.7},
    {block.x-21,cz-.85,b.x-(block.x-21),1.7},
    {cx-.85,b.z+b.d,1.7,block.z+21-(b.z+b.d)},
    {cx-.85,block.z-21,1.7,b.z-(block.z-21)}};
   std::stable_sort(paths.begin(),paths.end(),[](const Rect&a,const Rect&b){return a.w*a.d<b.w*b.d;});
   for(const auto& path:paths){bool free=true;
    for(size_t j=0;j<candidates.size();j++){if(i==j)continue;const auto& q=candidates[j];if(overlap(path,{q.x,q.z,q.w,q.d},.26)){free=false;break;}}
    if(free){accesses.push_back({path,buildings.size()});buildings.push_back(b);break;}
   }
  }
  rebuildGeometry();
 }
 bool audit()const{
  if(accesses.size()!=buildings.size()||geometry.size()!=buildings.size()||blocked(0,0))return false;
  for(size_t i=0;i<buildings.size();i++){
   const auto& b=buildings[i];const auto& bl=plan.blocks[b.block];
   for(const auto& v:geometry[i])if((v.sides!=4&&v.sides!=8)||v.w<=0||v.d<=0||v.h<=0||v.x<b.x-.001f||v.z<b.z-.001f||v.x+v.w>b.x+b.w+.001f||v.z+v.d>b.z+b.d+.001f)return false;
   if(b.w<=0||b.d<=0||b.x<bl.x-18.001||b.z<bl.z-18.001||b.x+b.w>bl.x+18.001||b.z+b.d>bl.z+18.001)return false;
   const auto& path=accesses[i];if(path.building!=i||path.bounds.w<=0||path.bounds.d<=0)return false;
   for(size_t j=0;j<buildings.size();j++)if(i!=j){const auto& q=buildings[j];if(overlap(path.bounds,{q.x,q.z,q.w,q.d},.25))return false;}
  }
  return true;
 }
 bool blockedLinear(float x,float z,float radius=.25f)const{return blockedQuery(x,z,radius,false);}
 bool blocked(float x,float z,float radius=.25f)const{return blockedQuery(x,z,radius,true);}
 bool blockedQuery(float x,float z,float radius,bool indexed)const{
  if(!std::isfinite(x)||!std::isfinite(z)||!std::isfinite(radius)||radius<0)return true;
  if(x-radius < -limit || x+radius > limit || z-radius < -limit || z+radius > limit)return true;
  auto hit=[&](size_t i){const auto& b=buildings[i];if(x<b.x-radius||x>b.x+b.w+radius||z<b.z-radius||z>b.z+b.d+radius)return false;
   if(i<geometry.size()){for(const auto&v:geometry[i])if(circleVolume(v,x,z,radius))return true;}
   else for(const auto&v:volumes(b))if(circleVolume(v,x,z,radius))return true;
   return false;
  };
  const auto* list=indexed?candidates(x,z,radius):nullptr;
  if(list){for(size_t i:*list)if(hit(i))return true;}
  else for(size_t i=0;i<buildings.size();i++)if(hit(i))return true;
  return false;
 }
 // Highest vertical cover; ground plane is at y=0. Open courtyards stay uncovered.
 float coverHeight(float x,float z,bool indexed=true)const{
  if(!std::isfinite(x)||!std::isfinite(z))return 0;
  float roof=0;
  auto check=[&](size_t i){const auto& b=buildings[i];if(x<b.x||x>b.x+b.w||z<b.z||z>b.z+b.d)return;
   auto add=[&](const Volume&v){if(footprintContains(v,x,z))roof=std::max(roof,v.h);};
   if(i<geometry.size()){for(const auto&v:geometry[i])add(v);}else for(const auto&v:volumes(b))add(v);
  };
  const auto* list=indexed?candidates(x,z):nullptr;
  if(list){for(size_t i:*list)check(i);}else for(size_t i=0;i<buildings.size();i++)check(i);
  return roof;
 }
 bool aboveCover(float x,float y,float z)const{
  return std::isfinite(x)&&std::isfinite(y)&&std::isfinite(z)&&y>coverHeight(x,z)+.03f;
 }
 void move(float& x,float& z,float dx,float dz)const{
  // Subpasos acotados impiden atravesar muros con desplazamientos grandes.
  if(!std::isfinite(dx)||!std::isfinite(dz)||std::abs(dx)>1000||std::abs(dz)>1000)return;
  int steps=std::max(1,int(std::ceil(std::max(std::abs(dx),std::abs(dz))/.1f)));
  if(steps>10000)return;
  dx/=steps;dz/=steps;
  for(int i=0;i<steps;i++){if(!blocked(x+dx,z))x+=dx;if(!blocked(x,z+dz))z+=dz;}
 }
};
}
#endif
