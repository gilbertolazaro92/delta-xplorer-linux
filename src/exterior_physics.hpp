#ifndef DX_EXTERIOR_PHYSICS_HPP
#define DX_EXTERIOR_PHYSICS_HPP
#include "river.hpp"
#include "physics.hpp"
#include "elevated_index.hpp"
namespace dx {
// Experimental exterior controller. Not wired to main/World or saved games.
// Owns its surface data; solids use the same world-space convention as Physics.
class ExteriorPhysics {
 River river_;ElevatedIndex buildings_;
 bool valid(const Player&p)const{return std::isfinite(p.x)&&std::isfinite(p.z)&&std::isfinite(p.y)&&std::isfinite(p.vy)&&std::abs(p.x)<=limit&&std::abs(p.z)<=limit&&std::abs(p.y)<=1000&&std::abs(p.vy)<=100;}
 bool touches(const Solid&s,float x,float z)const{
  double dx=x-std::max(double(s.x),std::min(double(x),double(s.x)+s.w));
  double dz=z-std::max(double(s.z),std::min(double(z),double(s.z)+s.d));return dx*dx+dz*dz<double(Physics::radius())*Physics::radius();
 }
 void horizontal(Player&p,float x,float z)const{
  double nextY=p.y,ground=support(x,z,p.y+(p.grounded?Physics::step():0));
  if(p.grounded&&ground>nextY){if(ground-nextY>Physics::step()+1e-5)return;nextY=ground;}
  if(!blocked(x,z,float(nextY))){p.x=x;p.z=z;p.y=float(nextY);}
 }
 public:
 double limit;std::vector<Solid> solids;
 explicit ExteriorPhysics(const Terrain&t):river_(t),limit(t.half()+300){
  // Continuous rail colliders. Added native protection, not JS collision parity.
  for(const auto&b:river_.bridges)for(double sign:{-1.,1.})solids.push_back({float(b.x-9.5),float(b.z+sign*6.3-.08),19,.16f,float(b.y+.025),float(b.y+.875)});
 }
 const ElevatedIndex& buildingIndex()const{return buildings_;}
 void setBuildings(const std::vector<ExteriorVolume>&v){buildings_.replace(v);}
 const River& river()const{return river_;}
 double support(double x,double z,double y)const{
  double best=river_.support(x,z,y);
  for(const auto&s:solids)if(touches(s,float(x),float(z))&&s.top<=y+1e-5&&s.top>best)best=s.top;
  for(size_t index:buildings_.candidates(x,z)){const auto&b=buildings_.volumes()[index];if(circleVolume(b.shape,float(x),float(z),Physics::radius())&&b.base+b.shape.h<=y+1e-5)best=std::max(best,double(b.base+b.shape.h));}
  return best;
 }
 bool blocked(float x,float z,float y)const{
  if(!std::isfinite(x)||!std::isfinite(z)||!std::isfinite(y)||std::abs(x)+Physics::radius()>limit||std::abs(z)+Physics::radius()>limit)return true;
  if(river_.blockedBank(x,z,Physics::radius()))return true;
  for(const auto&s:solids)if(touches(s,x,z)&&y<s.top-1e-4&&y+Physics::height()>s.bottom+1e-4)return true;
  for(size_t index:buildings_.candidates(x,z)){const auto&b=buildings_.volumes()[index];if(circleVolume(b.shape,x,z,Physics::radius())&&y<b.base+b.shape.h-1e-4&&y+Physics::height()>b.base+1e-4)return true;}
  return false;
 }
 bool place(Player&p,float x,float z,float currentY)const{
  if(!std::isfinite(x)||!std::isfinite(z)||!std::isfinite(currentY)||std::abs(x)>limit||std::abs(z)>limit||std::abs(currentY)>1000)return false;
  double ground=support(x,z,currentY);if(ground==-40||blocked(x,z,float(ground)))return false;
  Player candidate;candidate.x=x;candidate.z=z;candidate.y=float(ground);candidate.vy=0;candidate.grounded=true;p=candidate;return true;
 }
 void jump(Player&p)const{if(valid(p)&&p.grounded){p.vy=4.4f;p.grounded=false;}}
 bool update(Player&p,float dx,float dz,float dt)const{
  if(!valid(p)||!std::isfinite(limit)||limit<=0||limit>1000||!std::isfinite(dx)||!std::isfinite(dz)||!std::isfinite(dt)||dt<=0||dt>.25f||std::abs(dx)>2||std::abs(dz)>2)return false;
  int n=std::max(1,int(std::ceil(std::max(std::max(std::abs(dx),std::abs(dz))/.05f,dt/.005f))));float h=dt/n;
  for(int i=0;i<n;i++){
   horizontal(p,p.x+dx/n,p.z);horizontal(p,p.x,p.z+dz/n);
   double next=p.y+p.vy*h-6*h*h;p.vy-=12*h;const bool rising=p.vy>0;
   if(p.vy<=0){double floor=support(p.x,p.z,p.y);if(next<=floor){next=floor;p.vy=0;p.grounded=true;}else p.grounded=false;}
   else for(const auto&s:solids)if(touches(s,p.x,p.z)&&p.y+Physics::height()<=s.bottom+1e-4&&next+Physics::height()>s.bottom){next=s.bottom-Physics::height();p.vy=0;}
   if(rising)for(size_t index:buildings_.candidates(p.x,p.z)){const auto&b=buildings_.volumes()[index];if(circleVolume(b.shape,p.x,p.z,Physics::radius())&&p.y+Physics::height()<=b.base+1e-4&&next+Physics::height()>b.base){next=b.base-Physics::height();p.vy=0;}}
   p.y=float(next);
  }
  return true;
 }
};
}
#endif
