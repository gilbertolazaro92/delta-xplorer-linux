#ifndef DX_FOOTSTEPS_HPP
#define DX_FOOTSTEPS_HPP
#include "foot_material.hpp"
#include "world.hpp"
#include "park.hpp"
#include "physics.hpp"
namespace dx {
inline const char* footMaterialName(FootMaterial material){
 switch(material){case FootMaterial::Asphalt:return "ASFALTO";case FootMaterial::Grass:return "GRAMA";case FootMaterial::Wood:return "MADERA";case FootMaterial::Tile:return "BALDOSA";case FootMaterial::Paving:return "PAVIMENTO";}
 return "DESCONOCIDO";
}
// Matches road strips and 36x36 park cores; no scan of buildings per frame.
inline FootMaterial groundMaterial(const World&w,float x,float z,bool inside,int variant){
 if(inside)return variant==1||variant==3?FootMaterial::Tile:FootMaterial::Wood;
 if(!std::isfinite(x)||!std::isfinite(z)||!std::isfinite(w.limit)||w.limit<=0||w.limit>1920||w.plan.n<2||w.plan.n>12||std::abs(x)>w.limit||std::abs(z)>w.limit)return FootMaterial::Paving;
 double dx=std::abs((x+w.limit)-std::round((x+w.limit)/60)*60),dz=std::abs((z+w.limit)-std::round((z+w.limit)/60)*60);
 if(dx<=8||dz<=8)return FootMaterial::Asphalt;
 int i=std::max(0,std::min(w.plan.n-1,int((x+w.limit)/60))),j=std::max(0,std::min(w.plan.n-1,int((z+w.limit)/60)));
 size_t index=size_t(i)*w.plan.n+j;
 if(index<w.plan.blocks.size()){const auto&b=w.plan.blocks[index];if(b.zone=="parque"&&std::abs(x-b.x)<=18&&std::abs(z-b.z)<=18)return parkPaved(b,x,z)?FootMaterial::Paving:FootMaterial::Grass;}
 return FootMaterial::Paving;
}
inline bool landingAudioActive(bool paused,bool inside,bool elevatedPreview,bool metroRiding){
 return !paused&&(inside||elevatedPreview)&&!metroRiding;
}
struct LandingState {
 uint32_t serial=0;float strength=0;
 void reset(){++serial;strength=0;}
 bool update(const Player&before,const Player&after,double dt,bool active){
  if(!active||before.grounded||!after.grounded||!std::isfinite(dt)||dt<=0||dt>.25||!std::isfinite(before.vy))return false;
  double speed=std::max(0.,-double(before.vy)+12*dt);if(speed<1.5)return false;
  strength=float(std::max(.15,std::min(1.,(speed-1.5)/6)));++serial;return true;
 }
};
}
#endif
