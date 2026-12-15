#ifndef DX_NAVIGATION_HPP
#define DX_NAVIGATION_HPP
#include "interior.hpp"
#include <string>
#include <limits>
namespace dx {
struct NavigationReading { double distance=0,turn=0;bool arrived=false; };
inline NavigationReading navigationReading(float x,float z,float yaw,float tx,float tz){
 if(!std::isfinite(x)||!std::isfinite(z)||!std::isfinite(yaw)||!std::isfinite(tx)||!std::isfinite(tz))throw std::runtime_error("Coordenadas de guía no válidas");
 double dx=double(tx)-x,dz=double(tz)-z;
 NavigationReading r;r.distance=std::hypot(dx,dz);r.arrived=r.distance<1.2;
 double bearing=std::atan2(dx,-dz)*180/3.141592653589793;
 r.turn=std::fmod(bearing-std::fmod(double(yaw),360.)+540.,360.)-180.;return r;
}
inline const char* navigationDirection(const NavigationReading&r,bool access=true){
 if(r.arrived)return access?"Llegaste: E para acceder":"Destino alcanzado";
 if(std::abs(r.turn)<=15)return "De frente";
 if(std::abs(r.turn)>=165)return "Detrás";
 return r.turn>0?"Gira a la derecha":"Gira a la izquierda";
}
struct Navigation {
 bool active=false,access=true;int station=-1;float x=0,z=0;std::string label;
 void clear(){active=false;access=true;station=-1;label.clear();}
 void nextStation(const World&w){access=true;station=(station+1)%4;const auto s=metroStations(w.limit,w.plan.n)[station];x=s.x;z=s.z;label=std::string("Metro: ")+s.name;active=true;}
 bool point(const World&w,float px,float pz){
  if(w.blocked(px,pz))return false;
  x=px;z=pz;station=-1;access=false;active=true;
  label="Punto del plano ("+std::to_string(int(std::lround(px)))+", "+std::to_string(int(std::lround(pz)))+")";return true;
 }
 bool nearestPark(const World&w,float px,float pz){
  if(!std::isfinite(px)||!std::isfinite(pz))return false;
  const Block*chosen=nullptr;double best=std::numeric_limits<double>::infinity();
  for(const auto&b:w.plan.blocks)if(b.zone=="parque"&&!w.blocked(float(b.x),float(b.z))){double distance=std::hypot(double(px)-b.x,double(pz)-b.z);if(distance<best){best=distance;chosen=&b;}}
  if(!chosen)return false;
  if(!point(w,float(chosen->x),float(chosen->z)))return false;
  label="Parque: "+chosen->name;return true;
 }
 bool nearestEntrance(const World&w,float px,float pz){
  if(!std::isfinite(px)||!std::isfinite(pz))return false;
  double best=std::numeric_limits<double>::infinity();size_t chosen=0;float bx=0,bz=0;bool found=false;
  for(size_t i=0;i<w.buildings.size();i++){float ex,ez;entrance(w,i,ex,ez);double dx=double(ex)-px,dz=double(ez)-pz,d=dx*dx+dz*dz;
   if(d<best){best=d;chosen=i;bx=ex;bz=ez;found=true;}}
  if(!found)return false;
  x=bx;z=bz;station=-1;access=true;active=true;label="Acceso edificio "+std::to_string(chosen+1);return true;
 }
};
}
#endif
