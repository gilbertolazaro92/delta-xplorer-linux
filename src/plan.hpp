#ifndef DX_PLAN_HPP
#define DX_PLAN_HPP
#include "rng.hpp"
#include <vector>
#include <cmath>
#include <algorithm>
namespace dx {
struct Rect {double x,z,w,d;};
inline bool overlap(const Rect&a,const Rect&b,double m=0){return a.x<b.x+b.w+m&&a.x+a.w>b.x-m&&a.z<b.z+b.d+m&&a.z+a.d>b.z-m;}
inline RNG stream(const std::string&s,const std::string&id,const std::string&layer){return RNG(s+"|"+id+"|"+layer);}
inline double hash2(const std::string&s,uint32_t a,uint32_t b){uint32_t h=hash32(s)^((a+0x9e37u)*0x85ebca6bu)^((b+0x7f4au)*0xc2b2ae35u);h^=h>>15;h*=0x2545f491u;h^=h>>13;h*=0x9e3779b1u;h^=h>>16;return h/4294967296.;}
inline std::string zoneFor(const std::string&s,int i,int j,int n){double half=n*30.,x=-half+60*(i+.5),z=-half+60*(j+.5),d=std::max(std::abs(x),std::abs(z))/half;double roll=hash2(s,i*31+7,j*17+3),cr=n<=5?.55:n<=7?.42:.34;if(d<=cr)return roll<.90?"centro":"parque";if(d<=.60)return roll<.62?"barrio":roll<.86?"centro":"parque";if(d<=.83)return roll<.66?"suburbio":roll<.88?"parque":"barrio";return roll<.58?"afueras":roll<.80?"parque":"suburbio";}
inline void subdivide(Rect r,int depth,RNG& rng,std::vector<Rect>& out){
 if(depth<=0||(r.w<15&&r.d<15)||(r.w<26&&r.d<26&&rng.next()<.35)){out.push_back(r);return;}
 bool vert=r.w>r.d?true:r.d>r.w?false:rng.next()<.5;double t=.36+rng.next()*.28;
 if(vert){double w=r.w*t;subdivide({r.x,r.z,w,r.d},depth-1,rng,out);subdivide({r.x+w,r.z,r.w-w,r.d},depth-1,rng,out);}
 else {double d=r.d*t;subdivide({r.x,r.z,r.w,d},depth-1,rng,out);subdivide({r.x,r.z+d,r.w,r.d-d},depth-1,rng,out);}
}
struct Block {int i,j;double x,z;std::string id,zone,family,name;std::vector<Rect> lots;};
struct Plan {
 int n=6;std::vector<Block> blocks;
 void generate(const std::string&seed,int size=6){
  if(size<2||size>12)throw std::runtime_error("Tamaño de ciudad fuera de rango");
  n=size;blocks.clear();double half=n*30.;
  for(int i=0;i<n;i++)for(int j=0;j<n;j++){
   Block b;b.i=i;b.j=j;b.x=-half+60*(i+.5);b.z=-half+60*(j+.5);b.id=std::to_string(i)+","+std::to_string(j);b.zone=zoneFor(seed,i,j,n);
   RNG dr=stream(seed,std::to_string(i/3)+","+std::to_string(j/3),"district");double district=dr.next(),rad=std::max(std::abs(b.x),std::abs(b.z))/half;
   b.family=b.zone=="afueras"?"industrial":b.zone=="suburbio"?"residencial":district<.23?"deteriorado":rad<.4?(district<.6?"moderno":"historico"):rad<.65?"historico":"residencial";
   b.name=b.family=="industrial"?"Los Talleres":b.family=="residencial"?"Las Terrazas":b.family=="deteriorado"?"Barrio de la Estación":b.family=="moderno"?"Distrito de Cristal":"Barrio Viejo";
   if(b.zone!="parque"){RNG rng=stream(seed,b.id,"parcels");subdivide({b.x-18,b.z-18,36,36},3,rng,b.lots);}
   blocks.push_back(b);
  }
 }
};
}
#endif
