#include "../src/world.hpp"
#include <cassert>
#include <iostream>
#include <limits>
static void equivalent(const dx::World&w,float x,float z,float r){
 assert(w.blocked(x,z,r)==w.blockedLinear(x,z,r));
 assert(w.coverHeight(x,z)==w.coverHeight(x,z,false));
}
int main(){
 size_t checked=0,candidateCount=0,linearCount=0;
 dx::RNG random("spatial-reference");
 for(int seed=0;seed<30;seed++){
  dx::World w;w.generate(std::to_string(seed));assert(!w.collisionCells.empty());
  for(int i=0;i<2000;i++){
   float x=float((random.next()*2-1)*w.limit),z=float((random.next()*2-1)*w.limit);
   for(float radius:{0.f,.1f,.25f,.8f,2.f}){equivalent(w,x,z,radius);checked++;}
   auto list=w.candidates(x,z,.25f);assert(list);candidateCount+=list->size();linearCount+=w.buildings.size();
  }
  // Expanded hull limits and cell boundaries must never omit a solid.
  for(auto b:w.buildings)for(float x:{b.x-.25f,b.x,b.x+b.w,b.x+b.w+.25f})for(float z:{b.z-.25f,b.z,b.z+b.d,b.z+b.d+.25f}){equivalent(w,x,z,.25f);checked++;}
  for(int cell=0;cell<=12;cell++){float x=float(-w.limit+cell*30);for(float delta:{-.0001f,0.f,.0001f})equivalent(w,x+delta,17,.25f);}
  auto copy=w;w.generate("otra",4);for(int i=0;i<100;i++)equivalent(copy,float(i)-50,4,.25f);
 }
 dx::World moving;moving.generate("Habana");auto linear=moving;linear.collisionCells.clear();float ix=0,iz=0,lx=0,lz=0;
 for(int i=0;i<2000;i++){float dx=float(random.next()*1.6-.8),dz=float(random.next()*1.6-.8);moving.move(ix,iz,dx,dz);linear.move(lx,lz,dx,dz);assert(ix==lx&&iz==lz);}
 dx::World shape;shape.limit=30;shape.buildings={{0,0,10,10,20,.5f,.5f,.5f,0}};
 shape.geometry={dx::architecture(0,0,10,10,20,2)};shape.rebuildCollisionIndex();
 assert(shape.coverHeight(5,8)==0&&shape.coverHeight(1,8)==20&&shape.coverHeight(5,1)==14);
 assert(shape.aboveCover(5,1,8)&&!shape.aboveCover(1,19,8)&&shape.aboveCover(1,20.1f,8));
 assert(!shape.aboveCover(5,-1,8)&&!shape.aboveCover(5,.02f,8));
 shape.geometry={dx::architecture(0,0,10,10,20,4)};
 assert(shape.coverHeight(1,1)==9&&shape.coverHeight(2,5)==16&&shape.coverHeight(5,5)==20);
 // Missing/stale index counts and changed limits use the linear fallback.
 shape.collisionCells.clear();equivalent(shape,5,5,.25f);shape.rebuildCollisionIndex();shape.limit=35;assert(!shape.candidates(5,5));equivalent(shape,5,5,.25f);
 shape.buildings.push_back({15,15,2,2,4,0,0,0,0});assert(!shape.candidates(16,16));equivalent(shape,16,16,.25f);
 shape.rebuildGeometry();assert(shape.blocked(16,16,0));assert(!shape.blocked(15,16,0));
 for(float bad:{std::numeric_limits<float>::infinity(),std::numeric_limits<float>::quiet_NaN()}){assert(shape.blocked(bad,0));assert(shape.blocked(0,bad));assert(shape.blocked(0,0,bad));assert(shape.coverHeight(bad,0)==0);}
 assert(shape.blocked(0,0,-1));
 std::cout<<"Índice: "<<checked<<" colisiones equivalentes y 2000 movimientos idénticos; cubiertas/patios/copia/fallback correctos. Candidatos "<<candidateCount<<" frente a "<<linearCount<<" edificios del barrido completo\n";
}
