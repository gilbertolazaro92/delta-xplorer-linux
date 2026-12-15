#ifndef DX_INTERIOR_HPP
#define DX_INTERIOR_HPP
#include "world.hpp"
#include "physics.hpp"
#include "room_props.hpp"
#include "metro.hpp"
namespace dx {
struct Interior {
 enum { count=5 };
 World collision;Physics physics;
 int variant;float tableX,tableZ;
 Interior(int v=0):variant(v),tableX(v==0?1.5f:-1.5f),tableZ(v==2?-1.f:0.f){
  if(v<0||v>=count)throw std::runtime_error("Sala no válida");
  if(v==4){
   collision.limit=3.75;
   for(const auto&p:furnishedProps()){
    float x=p.x-p.w/2,z=p.z-p.d/2;
    physics.solids.push_back({x,z,p.w,p.d,0,p.h});
    collision.buildings.push_back({x,z,p.w,p.d,p.h,0,0,0,0});
   }
   return;
  }
  if(v==3){
   physics.floor=-2.4f;physics.limit=7.75f;physics.ceiling=3.f;collision.limit=7.75f;tableX=4;tableZ=-4;
   physics.solids.push_back({-7.5f,3.2f,15,4.3f,-2.6f,0});
   for(int i=0;i<12;i++)physics.solids.push_back({-1.f,3.2f-(i+1)*.45f,2,.45f,-2.6f,-(i+1)*.2f});
   physics.solids.push_back({-7.5f,-7.5f,6.1f,10.7f,-.2f,0});
   physics.solids.push_back({1.4f,-7.5f,6.1f,10.7f,-.2f,0});
   physics.solids.push_back({-1.4f,-7.5f,2.8f,4.8f,-.2f,0});
   physics.solids.push_back({3.45f,-4.4f,1.1f,.8f,-2.4f,-1.65f});
   physics.solids.push_back({3.77f,-3.2f,.46f,.49f,-2.4f,-1.405f});return;
  }
collision.limit=3.75;collision.buildings.push_back({tableX-.55f,tableZ-.4f,1.1f,.8f,.75f,0,0,0,0});collision.buildings.push_back({tableX-.23f,tableZ+.8f,.46f,.49f,.995f,0,0,0,0});
  for(const auto& b:collision.buildings)physics.solids.push_back({b.x,b.z,b.w,b.d,0,b.h});
  if(v==2){
   // Reserva el lado izquierdo para la escalera; muebles a la derecha.
   tableX=1.5f;for(auto& b:collision.buildings)b.x+=3;for(auto& s:physics.solids)s.x+=3;
   for(int i=0;i<8;i++)physics.solids.push_back({-3.5f,1.6f-(i+1)*.45f,1.5f,.45f,0,(i+1)*.2f});
   physics.solids.push_back({-3.5f,-3.5f,3.2f,1.5f,1.4f,1.6f});
  }
 }
 bool nearExit(float x,float z)const{float exitZ=variant==3?6.5f:3.2f;return x*x+(z-exitZ)*(z-exitZ)<1.44f;}
 void move(float&x,float&z,float dx,float dz)const{collision.move(x,z,dx,dz);}
};
inline void entrance(const World&w,size_t i,float&x,float&z){
 const auto& b=w.buildings.at(i);const auto& r=w.accesses.at(i).bounds;
 // Incluir el radio del jugador (0.25 m) al buscar alas laterales próximas.
 float cx=b.x+b.w/2,cz=b.z+b.d/2;
 if(w.geometry.size()>i&&w.geometry[i].size()==1&&w.geometry[i][0].sides==8){
  const auto&v=w.geometry[i][0];
  if(r.w>r.d){bool east=r.x>=b.x+b.w-.01;z=cz;x=(east?v.x+v.w:v.x)+(east?.65f:-.65f);}
  else{bool south=r.z>=b.z+b.d-.01;x=cx;z=(south?v.z+v.d:v.z)+(south?.65f:-.65f);}
  return;
 }
 if(r.w>r.d){bool east=r.x>=b.x+b.w-.01;z=float(r.z+r.d/2);float edge=east?b.x:b.x+b.w;
  for(const auto&v:w.volumes(b))if(cz>=v.z-.26f&&cz<=v.z+v.d+.26f)edge=east?std::max(edge,v.x+v.w):std::min(edge,v.x);
  x=edge+(east?.65f:-.65f);
 }else{bool south=r.z>=b.z+b.d-.01;x=float(r.x+r.w/2);float edge=south?b.z:b.z+b.d;
  for(const auto&v:w.volumes(b))if(cx>=v.x-.26f&&cx<=v.x+v.w+.26f)edge=south?std::max(edge,v.z+v.d):std::min(edge,v.z);
  z=edge+(south?.65f:-.65f);
 }
}
inline Rect accessWalkway(const World&w,size_t i){
 const auto& b=w.buildings.at(i);auto r=w.accesses.at(i).bounds;float ex,ez;entrance(w,i,ex,ez);
 if(r.w>r.d){double x0=r.x>=b.x+b.w-.01?ex-.65:r.x,x1=r.x>=b.x+b.w-.01?r.x+r.w:ex+.65;r.x=x0;r.w=x1-x0;}
 else{double z0=r.z>=b.z+b.d-.01?ez-.65:r.z,z1=r.z>=b.z+b.d-.01?r.z+r.d:ez+.65;r.z=z0;r.d=z1-z0;}
 return r;
}
struct Visit {
 int variant=0;
 bool inside=false;float outsideX=0,outsideZ=0,outsideYaw=0;
 bool interact(const World&w,float&x,float&z,float&yaw){
  if(inside){Interior room(variant);if(!room.nearExit(x,z))return false;x=outsideX;z=outsideZ;yaw=outsideYaw;inside=false;return true;}
  for(const auto&station:metroStations(w.limit,w.plan.n))if((x-station.x)*(x-station.x)+(z-station.z)*(z-station.z)<1.44f){outsideX=x;outsideZ=z;outsideYaw=yaw;variant=3;x=0;z=6; yaw=0;inside=true;return true;}
  for(size_t i=0;i<w.buildings.size();i++){float ex,ez;entrance(w,i,ex,ez);if((x-ex)*(x-ex)+(z-ez)*(z-ez)<1.44f){outsideX=x;outsideZ=z;outsideYaw=yaw;variant=i%7==6?4:int(i%3);x=0;z=2.8f;yaw=0;inside=true;return true;}}
  return false;
 }
};
}
#endif
