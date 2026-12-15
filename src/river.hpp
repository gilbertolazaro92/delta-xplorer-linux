#ifndef DX_RIVER_HPP
#define DX_RIVER_HPP
#include "terrain.hpp"
#include "mesh.hpp"
#include "plan.hpp"
namespace dx {
struct RiverFloor {double x0,z0,x1,z1,y,yTop;bool ramp;};
struct RiverBridge {double x,z,y;};
struct RiverWater {double z0,z1,xa,xb,ya,yb;};
class River {
 Terrain terrain_;
 public:
 std::vector<RiverWater> water;std::vector<RiverBridge> bridges;std::vector<RiverFloor> floors;std::vector<Rect> barriers;
 explicit River(const Terrain&terrain):terrain_(terrain){
  double extent=terrain_.half()+340;
  for(double z=-extent;z<extent;z+=15){double xa=terrain_.riverX(z),xb=terrain_.riverX(z+15);water.push_back({z,z+15,xa,xb,terrain_.base(xa,z)-.52,terrain_.base(xb,z+15)-.52});}
  double riverStreet=-terrain_.half()+60*std::max(1,terrain_.blocks()/2-2);
  for(int j=0;j<terrain_.blocks();j++){
   double z=-terrain_.half()+60*(j+.5),x=terrain_.riverX(z);
   for(double center:{std::max(x-6.3,riverStreet-6),std::min(x+6.3,riverStreet+6)})barriers.push_back({center-.45,z-22,.9,44});
  }
  for(int j=0;j<=terrain_.blocks();j++){
   double z=-terrain_.half()+60*j,x=terrain_.riverX(z),deck=terrain_.base(x,z)+.55;
   bridges.push_back({x,z,deck});
   floors.push_back({x-9.5,z-6.4,x+9.5,z+6.4,deck,deck,false});
   floors.push_back({x-17,z-6.4,x-9.5,z+6.4,terrain_.base(x-17,z),deck,true});
   floors.push_back({x+9.5,z-6.4,x+17,z+6.4,deck,terrain_.base(x+17,z),true});
  }
 }
 static bool floorHeight(const RiverFloor&f,double x,double z,double&out){
  if(!std::isfinite(f.x0)||!std::isfinite(f.x1)||!std::isfinite(f.z0)||!std::isfinite(f.z1)||!std::isfinite(f.y)||!std::isfinite(f.yTop)||f.x1<=f.x0||f.z1<=f.z0)return false;
  if(!std::isfinite(x)||!std::isfinite(z)||x<f.x0||x>f.x1||z<f.z0||z>f.z1)return false;
  out=f.ramp?f.y+(f.yTop-f.y)*std::max(0.,std::min(1.,(x-f.x0)/(f.x1-f.x0))):f.y;return true;
 }
 // Subset of P.groundAt: terrain + river floors only, not metro/towers.
 double support(double x,double z,double currentY)const{
  if(!std::isfinite(currentY)||std::abs(currentY)>10000)throw std::runtime_error("Altura de soporte de río no válida");
  double base=terrain_.cityHeight(x,z),tolerance=currentY+.62,best=base<=tolerance?base:-999;
  for(const auto&f:floors){double y;if(floorHeight(f,x,z,y)&&y<=tolerance&&y>best)best=y;}
  return best== -999?-40:best;
 }
 bool blockedBank(double x,double z,double radius=.25)const{
  if(!std::isfinite(x)||!std::isfinite(z)||!std::isfinite(radius)||radius<0||radius>10)return true;
  for(const auto&b:barriers){double dx=x-std::max(b.x,std::min(x,b.x+b.w)),dz=z-std::max(b.z,std::min(z,b.z+b.d));if(dx*dx+dz*dz<radius*radius||(radius==0&&x>b.x&&x<b.x+b.w&&z>b.z&&z<b.z+b.d))return true;}
  return false;
 }
};
struct RiverMesh {std::vector<Vertex> water,banks,structures;};
inline RiverMesh riverMesh(const River&river){
 RiverMesh out;
 auto quad=[](std::vector<Vertex>&target,const std::array<Vertex,4>&p){for(int i:{0,1,2,0,2,3})target.push_back(p[i]);};
 auto box=[&](double cx,double cy,double cz,double w,double h,double d,bool rail){
  const double x=cx-w/2,y=cy-h/2,z=cz-d/2;const double v[8][3]={{x,y,z},{x+w,y,z},{x+w,y+h,z},{x,y+h,z},{x,y,z+d},{x+w,y,z+d},{x+w,y+h,z+d},{x,y+h,z+d}};
  const int faces[6][4]={{0,3,2,1},{4,5,6,7},{0,4,7,3},{1,2,6,5},{3,7,6,2},{0,1,5,4}};
  for(int face=0;face<6;face++){std::array<Vertex,4> p;for(int i=0;i<4;i++){auto a=v[faces[face][i]];float shade=face==4?1:.75f;p[i]={float(a[0]),float(a[1]),float(a[2]),(rail?.18f:.43f)*shade,(rail?.2f:.44f)*shade,(rail?.22f:.45f)*shade};}if(!rail&&face==4)for(auto&vertex:p){vertex.r=.18f;vertex.g=.19f;vertex.b=.21f;}quad(out.structures,p);}
 };
 for(const auto&w:river.water){
  for(int layer=0;layer<2;layer++){
   double width=layer?4.4:6.8,offset=layer?0:-.1;float r=layer?.12f:.36f,g=layer?.3f:.28f,b=layer?.4f:.19f;
   quad(layer?out.water:out.banks,{{{float(w.xb-width),float(w.yb+offset),float(w.z1),r,g,b},{float(w.xb+width),float(w.yb+offset),float(w.z1),r,g,b},{float(w.xa+width),float(w.ya+offset),float(w.z0),r,g,b},{float(w.xa-width),float(w.ya+offset),float(w.z0),r,g,b}}});
  }
 }
 for(const auto&b:river.bridges){
  box(b.x,b.y-.18,b.z,19,.36,13,false);
  for(double sign:{-1.,1.})box(b.x,b.y+.45,b.z+sign*6.3,19,.85,.16,true);
  for(double post=-7.5;post<=7.5;post+=3.75)for(double sign:{-1.,1.})box(b.x+post,b.y+.2,b.z+sign*6.3,.14,.5,.14,true);
 }
 // Visible ramp tops are a native addition; original cityFloors defines their support.
 for(const auto&f:river.floors)if(f.ramp)quad(out.structures,{{{float(f.x0),float(f.y),float(f.z1),.18f,.19f,.21f},{float(f.x1),float(f.yTop),float(f.z1),.18f,.19f,.21f},{float(f.x1),float(f.yTop),float(f.z0),.18f,.19f,.21f},{float(f.x0),float(f.y),float(f.z0),.18f,.19f,.21f}}});
 return out;
}
}
#endif
