#include "../src/facade_mesh.hpp"
#include <cassert>
#include <iostream>
// Frozen flat-render emitter from main prior to the round47 extraction.
static void oldPanel(std::vector<dx::Vertex>&out,const dx::Panel&p,float r,float g,float b,float offset=0){
 float x=p.side<2?p.u:p.side<4?p.plane+(p.side==2?-offset:offset):p.u,y=p.side<4?p.v:p.plane,z=p.side<2?p.plane+(p.side==0?-offset:offset):p.side<4?p.u:p.v,w=p.side<2||p.side==4?p.w:0,h=p.side<4?p.h:0,d=p.side<2?0:p.side<4?p.w:p.h;
 const float points[8][3]={{x,y,z},{x+w,y,z},{x+w,y+h,z},{x,y+h,z},{x,y,z+d},{x+w,y,z+d},{x+w,y+h,z+d},{x,y+h,z+d}};const int face[5][4]={{0,3,2,1},{4,5,6,7},{0,4,7,3},{1,2,6,5},{3,7,6,2}},indices[6]={0,1,2,0,2,3};const float shade[5]={.7f,.95f,.8f,.85f,1};
 for(int i:indices){const auto*a=points[face[p.side][i]];out.push_back({a[0],a[1],a[2],r*shade[p.side],g*shade[p.side],b*shade[p.side]});}
}
static dx::FacadeMesh reference(const dx::Building&b,const std::vector<dx::Volume>&volumes){
 dx::FacadeMesh out;if(volumes.size()==1&&volumes[0].sides==8){out.faces=dx::prismMesh(volumes[0],b.r,b.g,b.b);auto details=dx::octagonDetails(volumes[0]);out.faces.insert(out.faces.end(),details.faces.begin(),details.faces.end());out.lights=details.lights;out.panels=9;return out;}
 auto panels=dx::exposedPanels(volumes);out.panels=panels.size();for(const auto&p:panels){oldPanel(out.faces,p,b.r,b.g,b.b);if(p.side==4)continue;float band=std::min(.18f,p.h);auto cornice=p;cornice.v=p.v+p.h-band;cornice.h=band;oldPanel(out.faces,cornice,.35f,.35f,.34f,.008f);for(const auto&w:dx::facadeWindows(p)){size_t first=out.faces.size();oldPanel(out.faces,{p.side,p.plane,w.u,w.v,w.w,w.h},.12f,.18f,.23f,.015f);if(w.lit)for(size_t k=first;k<out.faces.size();k++){auto v=out.faces[k];v.r=1;v.g=.8f;v.b=.38f;out.lights.push_back(v);}}}return out;
}
int main(){size_t cases=0,vertices=0;
 for(int form=0;form<5;form++)for(float x:{-179.7f,0.f,181.9f})for(float height:{6.4f,16.f,64.f,108.f}){
  dx::Building b={x,-25.7f,9.3f,13.7f,height,.53f,.42f,.37f,0};auto volumes=dx::architecture(b.x,b.z,b.w,b.d,b.h,form);auto actual=dx::facadeMesh(b,volumes),old=reference(b,volumes);assert(actual.panels==old.panels&&actual.faces.size()==old.faces.size()&&actual.lights.size()==old.lights.size());
  for(int layer=0;layer<2;layer++){const auto&a=layer?actual.lights:actual.faces;const auto&o=layer?old.lights:old.faces;for(size_t i=0;i<a.size();i++){assert(std::abs(a[i].x-o[i].x)<1e-4&&std::abs(a[i].y-o[i].y)<1e-4&&std::abs(a[i].z-o[i].z)<1e-4);assert(std::abs(a[i].r-o[i].r)<1e-6&&std::abs(a[i].g-o[i].g)<1e-6&&std::abs(a[i].b-o[i].b)<1e-6);vertices++;}}
  cases++;
 }
 std::cout<<"Fachada compartida: "<<cases<<" casos y "<<vertices<<" vértices equivalentes al emisor previo (formas/ventanas/cornisas/luces)\n";
}
