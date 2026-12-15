#ifndef DX_VIEW_FRAME_HPP
#define DX_VIEW_FRAME_HPP
#include "mesh.hpp"
#include <array>
#include <algorithm>
namespace dx {
struct ViewVector {double x,y,z;};
inline double viewDot(ViewVector a,ViewVector b){return a.x*b.x+a.y*b.y+a.z*b.z;}
struct ViewBounds {ViewVector low,high;};
inline ViewBounds meshBounds(const std::vector<Vertex>&v,size_t first,size_t count){
 if(!count||first>v.size()||count>v.size()-first)throw std::runtime_error("Rango de sector no válido");
 ViewBounds out={{v[first].x,v[first].y,v[first].z},{v[first].x,v[first].y,v[first].z}};
 for(size_t i=first;i<first+count;i++){
  const auto&p=v[i];if(!std::isfinite(p.x)||!std::isfinite(p.y)||!std::isfinite(p.z))throw std::runtime_error("Sector no finito");
  out.low.x=std::min(out.low.x,double(p.x));out.low.y=std::min(out.low.y,double(p.y));out.low.z=std::min(out.low.z,double(p.z));
  out.high.x=std::max(out.high.x,double(p.x));out.high.y=std::max(out.high.y,double(p.y));out.high.z=std::max(out.high.z,double(p.z));
 }return out;
}
inline ViewBounds mergeBounds(ViewBounds a,ViewBounds b){return {{std::min(a.low.x,b.low.x),std::min(a.low.y,b.low.y),std::min(a.low.z,b.low.z)},{std::max(a.high.x,b.high.x),std::max(a.high.y,b.high.y),std::max(a.high.z,b.high.z)}};}
struct ViewFrame {
 ViewVector eye,right,up,forward;double nearPlane,farPlane,tanY,tanX;
 std::array<double,16> matrix;
 ViewVector project(ViewVector world)const{ViewVector delta={world.x-eye.x,world.y-eye.y,world.z-eye.z};return {viewDot(right,delta),viewDot(up,delta),viewDot(forward,delta)};}
 bool contains(ViewVector point)const{auto p=project(point);return p.z>=nearPlane&&p.z<=farPlane&&std::abs(p.x)<=p.z*tanX&&std::abs(p.y)<=p.z*tanY;}
 // Plane-vs-AABB support test: conservative, including tangencies.
 bool visible(const ViewBounds&b)const{
  for(double v:{b.low.x,b.low.y,b.low.z,b.high.x,b.high.y,b.high.z})if(!std::isfinite(v)||std::abs(v)>100000)return true; // Fail open: never hide invalid bounds silently.
  if(b.low.x>b.high.x||b.low.y>b.high.y||b.low.z>b.high.z)return true;
  ViewVector center={(b.low.x+b.high.x)/2-eye.x,(b.low.y+b.high.y)/2-eye.y,(b.low.z+b.high.z)/2-eye.z},half={(b.high.x-b.low.x)/2,(b.high.y-b.low.y)/2,(b.high.z-b.low.z)/2};
  auto outside=[&](ViewVector normal,double offset){return viewDot(normal,center)+offset+std::abs(normal.x)*half.x+std::abs(normal.y)*half.y+std::abs(normal.z)*half.z< -1e-7;};
  if(outside(forward,-nearPlane)||outside({-forward.x,-forward.y,-forward.z},farPlane))return false;
  for(double sign:{-1.,1.}){
   if(outside({forward.x*tanX+sign*right.x,forward.y*tanX+sign*right.y,forward.z*tanX+sign*right.z},0))return false;
   if(outside({forward.x*tanY+sign*up.x,forward.y*tanY+sign*up.y,forward.z*tanY+sign*up.z},0))return false;
  }return true;
 }
};
inline ViewFrame viewFrame(double x,double feetY,double z,double yaw,double pitch,double aspect,double farPlane,double nearPlane=.1,double fov=60){
 for(double value:{x,feetY,z,yaw,pitch,aspect,farPlane,nearPlane,fov})if(!std::isfinite(value))throw std::runtime_error("Cámara no finita");
 if(std::abs(x)>10000||std::abs(z)>10000||std::abs(feetY)>10000||std::abs(pitch)>75||aspect<=0||aspect>100||nearPlane<=0||farPlane<=nearPlane||farPlane>10000||fov<10||fov>150)throw std::runtime_error("Cámara fuera de rango");
 const double radians=3.14159265358979323846/180,y=std::fmod(yaw,360.)*radians,p=pitch*radians,cy=std::cos(y),sy=std::sin(y),cp=std::cos(p),sp=std::sin(p);
 ViewFrame out;out.eye={x,feetY+1.65,z};out.right={cy,0,sy};out.up={sy*sp,cp,-cy*sp};out.forward={sy*cp,-sp,-cy*cp};out.nearPlane=nearPlane;out.farPlane=farPlane;out.tanY=std::tan(fov*radians/2);out.tanX=out.tanY*aspect;
 const auto&r=out.right;const auto&u=out.up;const auto&f=out.forward;
 out.matrix={{r.x,u.x,-f.x,0,r.y,u.y,-f.y,0,r.z,u.z,-f.z,0,-viewDot(r,out.eye),-viewDot(u,out.eye),viewDot(f,out.eye),1}};return out;
}
}
#endif
