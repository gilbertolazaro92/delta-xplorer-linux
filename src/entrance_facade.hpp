#ifndef DX_ENTRANCE_FACADE_HPP
#define DX_ENTRANCE_FACADE_HPP
#include "interior.hpp"
#include "mesh.hpp"
namespace dx {
struct FacadeDoor {bool found=false;float x=0,z=0,tx=0,tz=0,nx=0,nz=0,width=0,height=0;};
inline FacadeDoor facadeDoor(const World&w,size_t building){
 if(building>=w.buildings.size()||building>=w.accesses.size())throw std::runtime_error("Acceso de fachada no válido");
 float ex,ez;entrance(w,building,ex,ez);auto volumes=w.volumes(w.buildings[building]);FacadeDoor result;double best=1e30;
 for(const auto&v:volumes)for(int edge=0;edge<v.sides;edge++){
  auto a=footprintVertex(v,edge),b=footprintVertex(v,edge+1);double dx=double(b.x)-a.x,dz=double(b.z)-a.z,length=std::hypot(dx,dz);if(length<.55)continue;
  float width=float(std::min(1.1,length-.16)),tx=float(dx/length),tz=float(dz/length),nx=tz,nz=-tx;
  double along=std::max(double(width/2+.03f),std::min(length-width/2-.03,double(ex-a.x)*tx+double(ez-a.z)*tz));
  float x=float(a.x+along*tx),z=float(a.z+along*tz);bool exposed=true;
  for(int sample=0;sample<=8&&exposed;sample++){float offset=(sample/8.f-.5f)*width,px=x+tx*offset+nx*.04f,pz=z+tz*offset+nz*.04f;for(const auto&other:volumes)if(footprintContains(other,px,pz)){exposed=false;break;}}
  if(!exposed)continue;
  double distance=std::hypot(double(x)-ex,double(z)-ez);
  if(distance<best){best=distance;result.found=true;result.x=x;result.z=z;result.tx=tx;result.tz=tz;result.nx=nx;result.nz=nz;result.width=width;result.height=std::min(2.25f,v.h-.1f);}
 }
 // Keep the visual entrance close to the existing E interaction point.
 if(best>1.15)result.found=false;
 return result;
}
inline std::vector<Vertex> facadeDoorMesh(const FacadeDoor&door){
 std::vector<Vertex> out;if(!door.found)return out;out.reserve(42);
 auto point=[&](float across,float up,float outward,float r,float g,float b){out.push_back({door.x+door.tx*across+door.nx*outward,up,door.z+door.tz*across+door.nz*outward,r,g,b});};
 auto panel=[&](float left,float bottom,float width,float height,float outward,float r,float g,float b){
  const float u[6]={left,left,left+width,left,left+width,left+width},y[6]={bottom,bottom+height,bottom+height,bottom,bottom+height,bottom};
  for(int i=0;i<6;i++)point(u[i],y[i],outward,r,g,b);
 };
 float half=door.width/2,h=door.height;
 panel(-half,0,door.width,h,.018f,.1f,.24f,.32f);
 panel(-half,0,.075f,h,.023f,.31f,.32f,.3f);panel(half-.075f,0,.075f,h,.023f,.31f,.32f,.3f);
 panel(-half,h-.09f,door.width,.09f,.023f,.31f,.32f,.3f);
 panel(-half+.075f,.85f,door.width-.15f,.055f,.024f,.31f,.32f,.3f);
 panel(half-.17f,.97f,.045f,.16f,.03f,.78f,.67f,.39f);
 // Horizontal threshold, above the existing access walkway (top .03 m).
 const int indices[6]={0,2,1,0,3,2};const float across[4]={-half,-half,half,half},outward[4]={0,.32f,.32f,0};
 for(int i:indices)point(across[i],.036f,outward[i],.58f,.55f,.47f);
 return out;
}
}
#endif
