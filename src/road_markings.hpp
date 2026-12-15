#ifndef DX_ROAD_MARKINGS_HPP
#define DX_ROAD_MARKINGS_HPP
#include "plan.hpp"
#include "mesh.hpp"
namespace dx {
enum class RoadPaint {Center,Edge,Crossing,Stop};
struct RoadMark {Rect bounds;RoadPaint kind;};
struct RoadMarkGroup {float x,z,radius;std::vector<RoadMark> marks;};
// Grid streets are 16 m wide at 60 m intervals. Paint is visual only.
inline std::vector<RoadMarkGroup> roadMarkings(int blocks){
 if(blocks<2||blocks>12)throw std::runtime_error("Cuadrícula vial fuera de rango");
 const double half=blocks*30.;std::vector<RoadMarkGroup> groups;
 for(int axis=0;axis<2;axis++)for(int line=0;line<=blocks;line++)for(int segment=0;segment<blocks;segment++){
  double c=-half+line*60,start=-half+segment*60;
  RoadMarkGroup g;g.x=float(axis?start+30:c);g.z=float(axis?c:start+30);g.radius=32;
  auto add=[&](double across,double along,double w,double d,RoadPaint kind){
   Rect r=axis?Rect{start+along,c+across,d,w}:Rect{c+across,start+along,w,d};
   double right=std::min(half,r.x+r.w),far=std::min(half,r.z+r.d);r.x=std::max(-half,r.x);r.z=std::max(-half,r.z);r.w=right-r.x;r.d=far-r.z;
   if(r.w>0&&r.d>0)g.marks.push_back({r,kind});
  };
  for(int dash=0;dash<5;dash++)add(-.09,14+dash*7,.18,3,RoadPaint::Center);
  for(int side:{-1,1})add(side<0?-6.6:6.45,13,.15,34,RoadPaint::Edge);
  for(int end=0;end<2;end++){
   for(int stripe=0;stripe<6;stripe++)add(-5.5+stripe*2,end?49:9,1,2,RoadPaint::Crossing);
   // Opposing lanes stop before their respective crossings (right-hand layout).
   add((bool(end)!=bool(axis))?-6:.35,end?47.5:12,5.65,.25,RoadPaint::Stop);
  }
  groups.push_back(g);
 }
 return groups;
}
inline std::vector<Vertex> roadPaintMesh(const RoadMarkGroup&g){
 std::vector<Vertex> out;out.reserve(g.marks.size()*6);
 for(const auto&m:g.marks){float x=float(m.bounds.x),z=float(m.bounds.z),w=float(m.bounds.w),d=float(m.bounds.d);
  // Above both road strips (-.03 and -.02); upward-facing triangles.
  float r=m.kind==RoadPaint::Center?.82f:.8f,b=m.kind==RoadPaint::Center?.24f:.72f;
  Vertex a={x,-.014f,z,r,.77f,b},c={x+w,-.014f,z+d,r,.77f,b},p={x,-.014f,z+d,r,.77f,b},q={x+w,-.014f,z,r,.77f,b};
  out.insert(out.end(),{a,p,c,a,c,q});
 }
 return out;
}
}
#endif
