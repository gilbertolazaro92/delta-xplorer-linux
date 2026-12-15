#ifndef DX_PRISM_MESH_HPP
#define DX_PRISM_MESH_HPP
#include "architecture.hpp"
#include "mesh.hpp"
namespace dx {
// Same winding and top fan as Builder.prism/disc in the original 40-city.js.
inline std::vector<Vertex> prismMesh(const Volume&v,float r,float g,float b){
 if(v.sides!=8)throw std::runtime_error("Se requiere prisma octogonal");
 std::vector<Vertex> out;out.reserve(72);
 auto add=[&](FootPoint p,float y,float shade){out.push_back({p.x,y,p.z,r*shade,g*shade,b*shade});};
 FootPoint center={v.x+v.w/2,v.z+v.d/2};
 for(int i=0;i<8;i++){
  auto p0=footprintVertex(v,i),p1=footprintVertex(v,i+1);
  float nx=p1.z-p0.z,nz=p0.x-p1.x,length=std::sqrt(nx*nx+nz*nz);float shade=.65f+.35f*std::max(0.f,(nx*.75f+nz*.5f)/length);
  add(p1,0,shade);add(p0,0,shade);add(p0,v.h,shade);
  add(p1,0,shade);add(p0,v.h,shade);add(p1,v.h,shade);
  add(center,v.h,1);add(p1,v.h,1);add(p0,v.h,1);
 }
 return out;
}
}
#endif
