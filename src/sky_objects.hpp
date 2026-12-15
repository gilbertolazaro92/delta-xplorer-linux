#ifndef DX_SKY_OBJECTS_HPP
#define DX_SKY_OBJECTS_HPP
#include "weather.hpp"
#include <array>
namespace dx {
struct SkyDirection {double x,y,z;};
struct SkyStar {SkyDirection direction;float brightness;};
inline const std::array<SkyStar,96>& skyStars(){
 static const std::array<SkyStar,96> stars=[](){
  std::array<SkyStar,96> out;
  for(unsigned i=0;i<out.size();i++){
   double angle=weatherUnit(i*3+9101)*6.283185307179586,y=.08+weatherUnit(i*3+9102)*.9,r=std::sqrt(1-y*y);
   out[i]={{r*std::cos(angle),y,r*std::sin(angle)},.45f+.5f*weatherUnit(i*3+9103)};
  }return out;
 }();return stars;
}
struct CelestialFrame {SkyDirection sun,moon;float sunVisibility,moonVisibility,starVisibility;int stars,discSegments;};
inline CelestialFrame celestialFrame(double hour,const WeatherState&weather,int quality){
 if(!std::isfinite(hour)||!weather.valid()||(quality!=0&&quality!=1))throw std::runtime_error("Estado de cielo no válido");
 hour=std::fmod(hour,24.);if(hour<0)hour+=24.;double angle=(hour-6)*3.141592653589793/12;
 double x=std::cos(angle),y=std::sin(angle),z=-.3*y,length=std::sqrt(x*x+y*y+z*z);SkyDirection sun={x/length,y/length,z/length};
 auto weights=weather.weights();double clear=weights[0]+.2*weights[1]+.15*weights[2]+.03*weights[4];
 auto horizon=[](double elevation){double t=std::max(0.,std::min(1.,elevation/.12));return t*t*(3-2*t);};
 return {sun,{-sun.x,-sun.y,-sun.z},float(clear*horizon(sun.y)),float(clear*horizon(-sun.y)),float(clear*std::max(0.,std::min(1.,-sun.y/.25))),quality?96:48,quality?20:12};
}
struct SkyDisc {SkyDirection center;std::array<SkyDirection,24> rim;int count;};
inline SkyDisc skyDisc(SkyDirection direction,double radius,int segments){
 double length=std::sqrt(direction.x*direction.x+direction.y*direction.y+direction.z*direction.z);
 if(!std::isfinite(length)||length<.99||length>1.01||!std::isfinite(radius)||radius<=0||radius>.15||segments<8||segments>24)throw std::runtime_error("Disco celeste no válido");
 direction={direction.x/length,direction.y/length,direction.z/length};
 SkyDirection reference=std::abs(direction.y)<.95?SkyDirection{0,1,0}:SkyDirection{1,0,0};
 SkyDirection u={direction.y*reference.z-direction.z*reference.y,direction.z*reference.x-direction.x*reference.z,direction.x*reference.y-direction.y*reference.x};
 double ul=std::sqrt(u.x*u.x+u.y*u.y+u.z*u.z);u={u.x/ul,u.y/ul,u.z/ul};
 SkyDirection v={direction.y*u.z-direction.z*u.y,direction.z*u.x-direction.x*u.z,direction.x*u.y-direction.y*u.x};
 double c=std::cos(radius),s=std::sin(radius);SkyDisc out={};out.center={direction.x*c,direction.y*c,direction.z*c};out.count=segments;
 for(int i=0;i<segments;i++){double a=i*6.283185307179586/segments,cu=s*std::cos(a),sv=s*std::sin(a);out.rim[i]={out.center.x+u.x*cu+v.x*sv,out.center.y+u.y*cu+v.y*sv,out.center.z+u.z*cu+v.z*sv};}
 return out;
}
}
#endif
