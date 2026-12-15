#ifndef DX_FACADE_MESH_HPP
#define DX_FACADE_MESH_HPP
#include "world.hpp"
#include <array>
#include "prism_mesh.hpp"
#include "facade_windows.hpp"
namespace dx {
struct FacadeMesh {std::vector<Vertex> faces,lights;size_t panels=0;};
inline void facadePanel(std::vector<Vertex>&out,const Panel&p,float r,float g,float b,float offset=0){
 const float u=p.u,v=p.v,w=p.w,h=p.h,plane=p.plane+(p.side==0||p.side==2?-offset:offset);std::array<Vertex,4> q;
 const float shade[5]={.7f,.95f,.8f,.85f,1};
 if(p.side<0||p.side>4)throw std::runtime_error("Cara de fachada no válida");
 auto vertex=[&](float x,float y,float z){return Vertex{x,y,z,r*shade[p.side],g*shade[p.side],b*shade[p.side]};};
 if(p.side==0)q={{vertex(u,v,plane),vertex(u,v+h,plane),vertex(u+w,v+h,plane),vertex(u+w,v,plane)}};
 if(p.side==1)q={{vertex(u,v,plane),vertex(u+w,v,plane),vertex(u+w,v+h,plane),vertex(u,v+h,plane)}};
 if(p.side==2)q={{vertex(plane,v,u),vertex(plane,v,u+w),vertex(plane,v+h,u+w),vertex(plane,v+h,u)}};
 if(p.side==3)q={{vertex(plane,v,u),vertex(plane,v+h,u),vertex(plane,v+h,u+w),vertex(plane,v,u+w)}};
 if(p.side==4)q={{vertex(u,plane,v),vertex(u,plane,v+h),vertex(u+w,plane,v+h),vertex(u+w,plane,v)}};
 for(int i:{0,1,2,0,2,3})out.push_back(q[i]);
}
inline FacadeMesh facadeMesh(const Building&b,const std::vector<Volume>&volumes){
 FacadeMesh out;
 if(volumes.size()==1&&volumes[0].sides==8){out.faces=prismMesh(volumes[0],b.r,b.g,b.b);auto details=octagonDetails(volumes[0]);out.faces.insert(out.faces.end(),details.faces.begin(),details.faces.end());out.lights.swap(details.lights);out.panels=9;return out;}
 auto panels=exposedPanels(volumes);out.panels=panels.size();
 for(const auto&p:panels){
  facadePanel(out.faces,p,b.r,b.g,b.b);if(p.side==4)continue;
  auto cornice=p;cornice.h=std::min(.18f,p.h);cornice.v=p.v+p.h-cornice.h;facadePanel(out.faces,cornice,.35f,.35f,.34f,.008f);
  for(const auto&w:facadeWindows(p)){
   size_t first=out.faces.size();facadePanel(out.faces,{p.side,p.plane,w.u,w.v,w.w,w.h},.12f,.18f,.23f,.015f);
   if(w.lit)for(size_t i=first;i<out.faces.size();i++){auto v=out.faces[i];v.r=1;v.g=.8f;v.b=.38f;out.lights.push_back(v);}
  }
 }return out;
}
}
#endif
