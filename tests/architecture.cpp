#include "../src/interior.hpp"
#include <cassert>
#include <iostream>
int main(){
 auto l=dx::architecture(0,0,10,10,20,1);assert(l.size()==2);assert(std::abs(l[0].x)<1e-5&&std::abs(l[0].w-4)<1e-5);assert(std::abs(l[1].x-4)<1e-5&&std::abs(l[1].d-4)<1e-5&&std::abs(l[1].h-14)<1e-5);
 auto u=dx::architecture(0,0,10,10,20,2);assert(u.size()==3);for(const auto&v:u)assert(!dx::circleVolume(v,5,8,.25));
 auto tiers=dx::architecture(0,0,10,10,20,4);assert(tiers.size()==3&&std::abs(tiers[0].h-9)<1e-5&&std::abs(tiers[2].w-4.2)<1e-5);
 int forms[5]={};
 for(int seed=0;seed<100;seed++){
  dx::World w;w.generate(std::to_string(seed));assert(w.geometry.size()==w.buildings.size());
  for(size_t i=0;i<w.buildings.size();i++){
   const auto& b=w.buildings[i];forms[w.form(b)]++;for(const auto& v:w.geometry[i]){assert(v.x>=b.x-.001f&&v.z>=b.z-.001f&&v.x+v.w<=b.x+b.w+.001f&&v.z+v.d<=b.z+b.d+.001f&&v.h<=b.h+.001f);assert(w.blocked(v.x+v.w/2,v.z+v.d/2));}
   // Desde el marcador hasta el final del acceso: toda la línea debe ser transitable.
   float ex,ez;dx::entrance(w,i,ex,ez);assert(!w.blocked(ex,ez));auto r=w.accesses[i].bounds;float tx=ex,tz=ez;
   if(r.w>r.d)tx=float(r.x>=b.x+b.w-.01?r.x+r.w:r.x);else tz=float(r.z>=b.z+b.d-.01?r.z+r.d:r.z);
   for(int step=0;step<=20;step++){float t=step/20.f;assert(!w.blocked(ex+(tx-ex)*t,ez+(tz-ez)*t));}
  }
 }
 assert(forms[0]>0&&forms[1]>0&&forms[2]>0&&forms[3]>0&&forms[4]>0);
 std::cout<<"Arquitectura: L/U/octágonos/retranqueos, patios, sólidos y accesos de 100 ciudades correctos\n";
}
