#ifndef DX_PARK_HPP
#define DX_PARK_HPP
#include "plan.hpp"
#include "mesh.hpp"
#include <array>
namespace dx {
// Cross-shaped paths meet the 44 m sidewalk block edges; central 6x6 m plaza.
inline std::array<Rect,5> parkPaths(const Block&b){
 if(b.zone!="parque"||!std::isfinite(b.x)||!std::isfinite(b.z)||std::abs(b.x)>1920||std::abs(b.z)>1920)throw std::runtime_error("Parque no válido");
 return {{{b.x-3,b.z-3,6,6},{b.x-22,b.z-1.2,19,2.4},{b.x+3,b.z-1.2,19,2.4},{b.x-1.2,b.z-22,2.4,19},{b.x-1.2,b.z+3,2.4,19}}};
}
inline bool parkPaved(const Block&b,float x,float z){
 if(b.zone!="parque"||!std::isfinite(x)||!std::isfinite(z))return false;
 double dx=std::abs(double(x)-b.x),dz=std::abs(double(z)-b.z);
 return (dx<=3&&dz<=3)||(dx<=22&&dz<=1.2)||(dx<=1.2&&dz<=22);
}
inline std::vector<Vertex> parkPathMesh(const Block&b){
 std::vector<Vertex> out;out.reserve(30);
 for(const auto&r:parkPaths(b)){
  const float x=float(r.x),z=float(r.z),w=float(r.w),d=float(r.d);
  const float xs[6]={x,x,x+w,x,x+w,x+w},zs[6]={z,z+d,z+d,z,z+d,z};
  for(int i=0;i<6;i++)out.push_back({xs[i],.026f,zs[i],.58f,.55f,.47f});
 }
 return out;
}
}
#endif
