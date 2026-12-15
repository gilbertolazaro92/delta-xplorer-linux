#ifndef DX_WALK_CLEARANCE_HPP
#define DX_WALK_CLEARANCE_HPP
#include "architecture.hpp"
namespace dx {
struct RoutePoint {float x,z;};
inline double routeDistance(RoutePoint a,RoutePoint b){return std::hypot(double(a.x)-b.x,double(a.z)-b.z);}
inline double pointSegmentDistance2(RoutePoint p,RoutePoint a,RoutePoint b){
 double x=double(b.x)-a.x,z=double(b.z)-a.z,px=double(p.x)-a.x,pz=double(p.z)-a.z,d=x*x+z*z;
 double t=d>0?std::max(0.,std::min(1.,(px*x+pz*z)/d)):0;px-=t*x;pz-=t*z;return px*px+pz*pz;
}
inline double routeCross(RoutePoint a,RoutePoint b,RoutePoint p){return (double(b.x)-a.x)*(double(p.z)-a.z)-(double(b.z)-a.z)*(double(p.x)-a.x);}
inline bool routeSegmentsIntersect(RoutePoint a,RoutePoint b,RoutePoint c,RoutePoint d){
 if(std::max(a.x,b.x)<std::min(c.x,d.x)||std::max(c.x,d.x)<std::min(a.x,b.x)||std::max(a.z,b.z)<std::min(c.z,d.z)||std::max(c.z,d.z)<std::min(a.z,b.z))return false;
 double u=routeCross(a,b,c),v=routeCross(a,b,d),s=routeCross(c,d,a),t=routeCross(c,d,b);
 return ((u<=0&&v>=0)||(v<=0&&u>=0))&&((s<=0&&t>=0)||(t<=0&&s>=0));
}
inline double segmentDistance2(RoutePoint a,RoutePoint b,RoutePoint c,RoutePoint d){
 if(routeSegmentsIntersect(a,b,c,d))return 0;
 return std::min(std::min(pointSegmentDistance2(a,c,d),pointSegmentDistance2(b,c,d)),std::min(pointSegmentDistance2(c,a,b),pointSegmentDistance2(d,a,b)));
}
// Capsule versus convex footprint, including tangency (conservative guide).
// Double intermediates; 1e-9 m² guard is numerical tolerance, not extra gameplay radius.
inline bool sweptCircleVolume(const Volume&v,RoutePoint a,RoutePoint b,double radius=.25){
 if(!std::isfinite(v.x)||!std::isfinite(v.z)||!std::isfinite(v.w)||!std::isfinite(v.d)||v.w<=0||v.d<=0||(v.sides!=4&&v.sides!=8)||!std::isfinite(radius)||radius<0||!std::isfinite(a.x)||!std::isfinite(a.z)||!std::isfinite(b.x)||!std::isfinite(b.z))return true;
 if(std::max(a.x,b.x)+radius<v.x||std::min(a.x,b.x)-radius>double(v.x)+v.w||std::max(a.z,b.z)+radius<v.z||std::min(a.z,b.z)-radius>double(v.z)+v.d)return false;
 if(footprintContains(v,a.x,a.z)||footprintContains(v,b.x,b.z))return true;
 for(int i=0;i<v.sides;i++){
  auto p=footprintVertex(v,i),q=footprintVertex(v,i+1);
  if(segmentDistance2(a,b,{p.x,p.z},{q.x,q.z})<=radius*radius+1e-9)return true;
 }
 return false;
}
}
#endif
