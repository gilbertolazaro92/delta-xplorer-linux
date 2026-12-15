#ifndef DX_SURFACES_HPP
#define DX_SURFACES_HPP
#include "architecture.hpp"
#include <stdexcept>
namespace dx {
// u/v are x/y (front/back), z/y (left/right), x/z (roof).
struct Panel {int side;float plane,u,v,w,h;};
inline std::vector<Panel> subtractPanel(const Panel&a,float u,float v,float w,float h){
 float l=std::max(a.u,u),r=std::min(a.u+a.w,u+w),b=std::max(a.v,v),t=std::min(a.v+a.h,v+h);
 if(l>=r||b>=t)return {a};
 std::vector<Panel> out;
 auto add=[&](float x,float y,float width,float height){if(width>1e-5f&&height>1e-5f)out.push_back({a.side,a.plane,x,y,width,height});};
 add(a.u,a.v,l-a.u,a.h);add(r,a.v,a.u+a.w-r,a.h);add(l,a.v,r-l,b-a.v);add(l,t,r-l,a.v+a.h-t);return out;
}
inline std::vector<Panel> exposedPanels(const std::vector<Volume>&volumes){
 std::vector<Panel> out;
 for(const auto&v:volumes)if(v.sides!=4)throw std::runtime_error("Paneles rectangulares: se requiere una caja");
 for(size_t i=0;i<volumes.size();i++){
  const auto&a=volumes[i];
  for(int side=0;side<5;side++){
   float plane=side==0?a.z:side==1?a.z+a.d:side==2?a.x:side==3?a.x+a.w:a.h;
   Panel p={side,plane,side<2?a.x:side<4?a.z:a.x,side<4?0:a.z,side<2?a.w:side<4?a.d:a.w,side<4?a.h:a.d};
   std::vector<Panel> pieces={p};
   for(size_t j=0;j<volumes.size();j++)if(j!=i){
    const auto&b=volumes[j];bool cover=false;
    if(side==0)cover=b.z<plane+1e-5f&&b.z+b.d>=plane-1e-5f;
    if(side==1)cover=b.z<=plane+1e-5f&&b.z+b.d>plane-1e-5f;
    if(side==2)cover=b.x<plane+1e-5f&&b.x+b.w>=plane-1e-5f;
    if(side==3)cover=b.x<=plane+1e-5f&&b.x+b.w>plane-1e-5f;
    if(side==4)cover=b.h>plane+1e-5f||(std::abs(b.h-plane)<1e-5f&&j<i);
    // Same-plane exterior faces should have one owner, not disappear twice.
    if(side<4){float bp=side==0?b.z:side==1?b.z+b.d:side==2?b.x:b.x+b.w;if(std::abs(bp-plane)<1e-5f&&j>i)cover=false;}
    if(!cover)continue;
    std::vector<Panel> next;
    for(const auto&q:pieces){auto parts=subtractPanel(q,side<2?b.x:side<4?b.z:b.x,side<4?0:b.z,side<2?b.w:side<4?b.d:b.w,side<4?b.h:b.d);next.insert(next.end(),parts.begin(),parts.end());}
    pieces.swap(next);
   }
   out.insert(out.end(),pieces.begin(),pieces.end());
  }
 }
 return out;
}
}
#endif
