#ifndef DX_FACADE_WINDOWS_HPP
#define DX_FACADE_WINDOWS_HPP
#include "surfaces.hpp"
#include "mesh.hpp"
namespace dx {
struct FacadeWindow {float u,v,w,h;bool lit;};
// Global floor grid across exposed panel fragments; maximum 40 rows x 5 columns.
inline std::vector<FacadeWindow> facadeWindows(const Panel&p){
 if(p.side<0||p.side>4||!std::isfinite(p.plane)||!std::isfinite(p.u)||!std::isfinite(p.v)||!std::isfinite(p.w)||!std::isfinite(p.h)||p.w<=0||p.h<=0||p.w>1000||(p.side!=4&&(p.v<0||double(p.v)+p.h>128)))throw std::runtime_error("Panel de ventanas no válido");
 std::vector<FacadeWindow> out;if(p.side==4)return out;
 int cols=std::min(5,std::max(1,int(p.w/3)));
 for(int row=0;row<40;row++){
  float y=3+row*3.2f;if(y<p.v+.02f||y+1.25f>p.v+p.h-.2f)continue;
  for(int col=0;col<cols;col++){float width=std::min(.9f,p.w/cols*.55f);out.push_back({p.u+(col+.5f)*p.w/cols-width/2,y,width,1.25f,(row+col+p.side)%3!=0});}
 }
 return out;
}
struct OctagonDetails {std::vector<Vertex> faces,lights;size_t windows=0;};
inline OctagonDetails octagonDetails(const Volume&volume){
 if(volume.sides!=8||!std::isfinite(volume.x)||!std::isfinite(volume.z)||!std::isfinite(volume.w)||!std::isfinite(volume.d)||!std::isfinite(volume.h)||volume.w<=0||volume.d<=0||volume.w>1000||volume.d>1000||volume.h<1||volume.h>128)throw std::runtime_error("Fachada octogonal no válida");
 OctagonDetails out;
 for(int edge=0;edge<8;edge++){
  auto a=footprintVertex(volume,edge),b=footprintVertex(volume,edge+1);float length=std::hypot(b.x-a.x,b.z-a.z);if(length<.001f)throw std::runtime_error("Arista octogonal degenerada");
  float tx=(b.x-a.x)/length,tz=(b.z-a.z)/length,nx=tz,nz=-tx;
  auto quad=[&](float u,float y,float width,float height,float offset,float r,float g,float blue,bool lit){
   const float us[6]={u,u,u+width,u,u+width,u+width},ys[6]={y,y+height,y+height,y,y+height,y};
   for(int k=0;k<6;k++){Vertex v={a.x+tx*us[k]+nx*offset,ys[k],a.z+tz*us[k]+nz*offset,r,g,blue};out.faces.push_back(v);if(lit){v.r=1;v.g=.8f;v.b=.38f;out.lights.push_back(v);}}
  };
  quad(0,volume.h-.18f,length,.18f,.008f,.35f,.35f,.34f,false);
  Panel panel={edge%4,0,0,0,length,volume.h};
  for(const auto&w:facadeWindows(panel)){quad(w.u,w.v,w.w,w.h,.015f,.12f,.18f,.23f,w.lit);++out.windows;}
 }
 return out;
}
}
#endif
