#ifndef DX_PHYSICS_HPP
#define DX_PHYSICS_HPP
#include <vector>
#include <cmath>
#include <algorithm>
namespace dx {
struct Solid {float x,z,w,d,bottom,top;};
struct Player {float x=0,z=2.8f,y=0,vy=0;bool grounded=true;};
struct Physics {
 float limit=3.75f,ceiling=4.2f,floor=0;
 static float radius(){return .25f;}static float height(){return 1.65f;}static float step(){return .205f;}
 std::vector<Solid> solids;
 bool touches(const Solid&s,float x,float z)const{float dx=x-std::max(s.x,std::min(x,s.x+s.w)),dz=z-std::max(s.z,std::min(z,s.z+s.d));return dx*dx+dz*dz<radius()*radius();}
 bool blocked(float x,float z,float y)const{
  if(!std::isfinite(x)||!std::isfinite(z)||!std::isfinite(y)||x-radius() < -limit||x+radius()>limit||z-radius() < -limit||z+radius()>limit||y<floor-.001f||y+height()>ceiling+.001f)return true;
  for(const auto&s:solids)if(touches(s,x,z)&&y<s.top-.0001f&&y+height()>s.bottom+.0001f)return true;
  return false;
 }
 float support(float x,float z,float y)const{float h=floor;for(const auto&s:solids)if(touches(s,x,z)&&s.top<=y+.001f)h=std::max(h,s.top);return h;}
 void horizontal(Player&p,float x,float z)const{
  float nextY=p.y;
  if(p.grounded)for(const auto&s:solids)if(touches(s,x,z)&&s.top>p.y&&s.top<=p.y+step())nextY=std::max(nextY,s.top);
  if(!blocked(x,z,nextY)){p.x=x;p.z=z;p.y=nextY;}
 }
 void jump(Player&p)const{if(p.grounded){p.vy=4.4f;p.grounded=false;}}
 void update(Player&p,float dx,float dz,float dt)const{
  if(!std::isfinite(dx)||!std::isfinite(dz)||!std::isfinite(dt)||dt<=0||dt>.25f||std::abs(dx)>2||std::abs(dz)>2)return;
  int n=std::max(1,int(std::ceil(std::max(std::max(std::abs(dx),std::abs(dz))/.08f,dt/.01f))));float h=dt/n;
  for(int i=0;i<n;i++){
   horizontal(p,p.x+dx/n,p.z);horizontal(p,p.x,p.z+dz/n);
   float next=p.y+p.vy*h-6*h*h;p.vy-=12*h;
   if(p.vy<=0){float floor=support(p.x,p.z,p.y);if(next<=floor){next=floor;p.vy=0;p.grounded=true;}else p.grounded=false;}
   else {for(const auto&s:solids)if(touches(s,p.x,p.z)&&p.y+height()<=s.bottom+.0001f&&next+height()>s.bottom){next=s.bottom-height();p.vy=0;}}
   if(next+height()>ceiling){next=ceiling-height();p.vy=0;}
   p.y=std::max(floor,next);
  }
 }
};
}
#endif
