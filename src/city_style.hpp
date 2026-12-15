#ifndef DX_CITY_STYLE_HPP
#define DX_CITY_STYLE_HPP
#include "plan.hpp"
namespace dx {
// Subrutina de alturas de 40-city.js, sin presupuestos ni generación de fachada.
inline double buildingHeight(RNG& rng,double x,double z,double half,const std::string&zone,const std::string&family){
 double dist=std::max(std::abs(x)/half,std::abs(z)/half),center=std::max(0.,std::min(1.,1-dist*1.15));
 double first=8+rng.next()*7,extra=rng.next()*30;double h=first+center*extra;
 if(rng.next()<.05+center*.28)h=30+rng.next()*55*(.35+center);
 if(zone=="barrio")h*=.62;
 h=std::max(6.4,std::floor(std::min(h,108.)/3.2+.5)*3.2);
 if(family=="historico")h=std::min(h,16.);
 if(family=="deteriorado")h=std::min(h,19.2);
 return h;
}
struct Sky {float r,g,b,ambient;};
inline Sky sky(float hour){float daylight=std::max(0.f,std::min(1.f,(std::cos((hour-12)*3.14159265f/12)+.15f)/.75f));return {.035f+.445f*daylight,.055f+.555f*daylight,.105f+.595f*daylight,.18f+.82f*daylight};}
// Frustum horizontal conservador: válido para planos verticales, incluso con pitch.
// Con mirada vertical se desactiva; radio incorpora altura para no recortar torres.
inline bool visibleSector(float dx,float dz,float radius,float height,float yaw,float pitch,float aspect,float distance){
 float d2=dx*dx+dz*dz;if(d2>(distance+radius)*(distance+radius))return false;
 if(std::abs(pitch)>45)return true;
 float a=yaw*.01745329252f,p=pitch*.01745329252f,forward=dx*std::sin(a)-dz*std::cos(a),side=dx*std::cos(a)+dz*std::sin(a);
 float tangent=.57735027f*aspect,c=std::cos(p),sn=std::sin(p),y=sn>=0?-1.65f:height-1.65f;
 float maximumForward=forward*c-y*sn;
 return std::abs(side)<=tangent*maximumForward+radius*std::sqrt(1+tangent*tangent*c*c);
}
}
#endif
