#include "../src/sky_objects.hpp"
#include <cassert>
#include <iostream>
#include <limits>
static double norm(dx::SkyDirection p){return std::sqrt(p.x*p.x+p.y*p.y+p.z*p.z);}
int main(){
 dx::WeatherState clear;
 const auto&stars=dx::skyStars();assert(&stars==&dx::skyStars());
 for(const auto&s:stars){assert(std::abs(norm(s.direction)-1)<1e-12&&s.direction.y>=.08&&s.direction.y<=.98);assert(s.brightness>=.45&&s.brightness<=.95);}
 auto dawn=dx::celestialFrame(6,clear,0),noon=dx::celestialFrame(12,clear,0),dusk=dx::celestialFrame(18,clear,0),night=dx::celestialFrame(0,clear,1);
 assert(dawn.sun.x>.99&&dusk.sun.x<-.99&&noon.sun.y>.95);
 assert(noon.sunVisibility==1&&noon.moonVisibility==0&&noon.starVisibility==0);
 assert(night.sunVisibility==0&&night.moonVisibility==1&&night.starVisibility==1&&night.stars==96&&noon.stars==48);
 int frames=0;
 for(int quality:{0,1})for(int step=-240;step<=480;step++){
  double hour=step*.1;auto f=dx::celestialFrame(hour,clear,quality),periodic=dx::celestialFrame(hour+24,clear,quality);
  assert(std::abs(norm(f.sun)-1)<1e-12&&std::abs(norm(f.moon)-1)<1e-12);
  assert(std::abs(f.sun.x+f.moon.x)<1e-12&&std::abs(f.sun.y+f.moon.y)<1e-12);
  assert(std::abs(f.sun.x-periodic.sun.x)<1e-12&&std::abs(f.sunVisibility-periodic.sunVisibility)<1e-6);
  assert(f.sunVisibility>=0&&f.sunVisibility<=1&&f.moonVisibility>=0&&f.moonVisibility<=1&&f.starVisibility>=0&&f.starVisibility<=1);
  assert(f.sunVisibility*f.moonVisibility==0);
  for(const auto&direction:{f.sun,f.moon}){
   auto disc=dx::skyDisc(direction,.035,f.discSegments);assert(disc.count==(quality?20:12));
   for(int i=0;i<disc.count;i++){auto p=disc.rim[i];assert(std::abs(norm(p)-1)<1e-12);double dot=p.x*direction.x+p.y*direction.y+p.z*direction.z;assert(std::abs(dot-std::cos(.035))<1e-12);}
  }
  frames++;
 }
 for(int mode=0;mode<5;mode++){
  dx::WeatherState weather;weather.mode=dx::Weather(mode);auto f=dx::celestialFrame(0,weather,0);assert(f.starVisibility>=0&&f.starVisibility<=1);if(mode==3)assert(f.starVisibility==0&&f.moonVisibility==0);
 }
 dx::WeatherState transition;transition.select(dx::Weather::Fog);float previous=1;
 for(int i=0;i<=40;i++){auto f=dx::celestialFrame(0,transition,0);assert(f.starVisibility<=previous+1e-6&&previous-f.starVisibility<.05);previous=f.starVisibility;transition.advance(.1,0);}assert(previous<1e-6);
 for(double hour:{std::numeric_limits<double>::infinity(),std::numeric_limits<double>::quiet_NaN()}){bool rejected=false;try{dx::celestialFrame(hour,clear,0);}catch(const std::exception&){rejected=true;}assert(rejected);}
 bool rejected=false;try{dx::skyDisc({0,0,0},.03,12);}catch(const std::exception&){rejected=true;}assert(rejected);
 for(int bad:{-1,2}){rejected=false;try{dx::celestialFrame(0,clear,bad);}catch(const std::exception&){rejected=true;}assert(rejected);}
 for(const dx::SkyDirection p:{dx::SkyDirection{0,1,0},dx::SkyDirection{0,-1,0}}){auto d=dx::skyDisc(p,.03,24);assert(norm(d.rim[0])>.99);}
 std::cout<<"Cielo: "<<frames<<" estados horarios/calidades, 96 estrellas, órbitas/período, discos, presupuestos, niebla/transición y datos inválidos correctos\n";
}
