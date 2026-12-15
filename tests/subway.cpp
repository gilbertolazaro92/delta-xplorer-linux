#include "../src/save.hpp"
#include <cassert>
#include <iostream>
int main(){
 dx::Interior station(3);dx::Player p;p.x=0;p.z=6;
 for(int i=0;i<520;i++){station.physics.update(p,0,-.02f,.01f);assert(!station.physics.blocked(p.x,p.z,p.y));}
 for(int i=0;i<100;i++)station.physics.update(p,0,0,.01f);
 assert(p.y< -2.39f&&p.z< -4.3f);
 dx::Save s;s.visit.inside=true;s.visit.variant=3;s.x=p.x;s.z=p.z;s.y=p.y;dx::writeSave("/tmp/dx-estacion-save",s);auto restored=dx::readSave("/tmp/dx-estacion-save");assert(std::abs(restored.y+2.4f)<.001f);std::remove("/tmp/dx-estacion-save");
 for(int i=0;i<520;i++){station.physics.update(p,0,.02f,.01f);assert(!station.physics.blocked(p.x,p.z,p.y));}
 assert(std::abs(p.y)<.001f&&p.z>5.9f&&station.nearExit(p.x,p.z));
 dx::World w;w.generate("Habana");for(float entranceZ:{-12.f,12.f}){dx::Visit v;float x=0,z=entranceZ,yaw=23;assert(!w.blocked(x,z));assert(v.interact(w,x,z,yaw)&&v.inside&&v.variant==3);assert(v.interact(w,x,z,yaw)&&!v.inside&&z==entranceZ&&yaw==23);}
 std::cout<<"Subsuelo: descenso, cotas negativas, guardado, ascenso y dos portales: correcto\n";
}
