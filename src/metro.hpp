#ifndef DX_METRO_HPP
#define DX_METRO_HPP
#include <array>
#include <cmath>
#include <algorithm>
#include <stdexcept>
namespace dx {
struct MetroStation {const char* name;float x,z;};
inline std::array<MetroStation,4> metroStations(double limit,int blocks){
 float road=float(-limit+(blocks/2)*60);
 return {{{"Centro Norte",0,-12},{"Centro Sur",0,12},{"Terminal Norte",road,float(-limit+12)},{"Terminal Sur",road,float(limit-12)}}};
}
inline int metroStationAt(float x,float z,double limit,int blocks){
 auto stations=metroStations(limit,blocks);int found=-1;float best=4;
 for(int i=0;i<4;i++){float dx=x-stations[i].x,dz=z-stations[i].z,d=dx*dx+dz*dz;if(d<best){best=d;found=i;}}
 return found;
}
struct MetroService {
 int current=0,destination=1;bool riding=false;double elapsed=0,duration=0;
 void reset(int station){current=station>=0&&station<4?station:0;destination=(current+1)%4;riding=false;elapsed=duration=0;}
 bool cycle(){if(riding)return false;do{destination=(destination+1)%4;}while(destination==current);return true;}
 static bool atPlatform(float x,float y,float z){return std::isfinite(x)&&std::isfinite(y)&&std::isfinite(z)&&std::abs(y+2.4f)<.08f&&x*x+(z+5)*(z+5)<2.25f;}
 bool board(float x,float y,float z,double limit,int blocks){
  if(riding||!atPlatform(x,y,z)||destination==current||current<0||current>3||destination<0||destination>3)return false;
  auto stations=metroStations(limit,blocks);double dx=stations[current].x-stations[destination].x,dz=stations[current].z-stations[destination].z;
  duration=6+std::sqrt(dx*dx+dz*dz)/18;elapsed=0;riding=true;return true;
 }
 // Returns true only on the arrival edge; pauses do not consume simulation time.
 bool update(double dt,bool paused){
  if(!std::isfinite(dt)||dt<0||dt>3600)throw std::runtime_error("Paso de metro no válido");
  if(!riding||paused)return false;
  elapsed=std::min(duration,elapsed+dt);
  if(elapsed<duration)return false;
  current=destination;destination=(current+1)%4;riding=false;return true;
 }
 double progress()const{return duration>0?std::max(0.,std::min(1.,elapsed/duration)):0;}
};
}
#endif
