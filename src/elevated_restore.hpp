#ifndef DX_ELEVATED_RESTORE_HPP
#define DX_ELEVATED_RESTORE_HPP
#include "city_elevation.hpp"
#include "save.hpp"
namespace dx {
struct RestoredExterior {
 Save original;Player body,returnPoint;
 bool movedBody=false,movedReturn=false;
};
// In-memory, one-way preparation of a validated legacy flat-world save.
// Never writes a file or passes elevated coordinates to the legacy serializer.
inline bool groundPlacement(const ExteriorPhysics&physics,float x,float z,Player&out){
 if(!std::isfinite(x)||!std::isfinite(z)||std::abs(x)>physics.limit||std::abs(z)>physics.limit)return false;
 // Use river/terrain only to choose height: never promote a spawn onto a roof/rail.
 double base=physics.river().support(x,z,999);
 return physics.place(out,x,z,float(base+.001));
}
inline bool recoverExterior(const CityElevation&city,const ExteriorPhysics&physics,float x,float z,Player&out){
 if(!std::isfinite(x)||!std::isfinite(z)||std::abs(x)>physics.limit||std::abs(z)>physics.limit)return false;
 Player candidate;if(groundPlacement(physics,x,z,candidate)){out=candidate;return true;}
 // Deterministic bounded rings, NOT a nearest-path or nearest-Euclidean guarantee.
 for(int ring=1;ring<=24;ring++)for(int sample=0;sample<32;sample++){
  double angle=sample*6.283185307179586/32,radius=ring*.5;
  if(groundPlacement(physics,float(x+radius*std::cos(angle)),float(z+radius*std::sin(angle)),candidate)){out=candidate;return true;}
 }
 // Last resort: existing access points, ordered by distance with stable ties.
 std::vector<size_t> order(city.accesses.size());for(size_t i=0;i<order.size();i++)order[i]=i;
 auto distance=[&](size_t i){double dx=city.accesses[i].x-x,dz=city.accesses[i].z-z;return dx*dx+dz*dz;};
 std::stable_sort(order.begin(),order.end(),[&](size_t a,size_t b){return distance(a)<distance(b);});
 for(size_t i:order){const auto&a=city.accesses[i];if(groundPlacement(physics,a.x,a.z,candidate)){out=candidate;return true;}}
 return false;
}
inline RestoredExterior restoreElevated(const Save&source,const CityElevation&city){
 validate(source);
 if(city.seed()!=source.seed||city.terrain().blocks()!=6)throw std::runtime_error("Partida y ciudad elevada no coinciden");
 auto physics=city.physics();RestoredExterior result;result.original=source;
 if(!recoverExterior(city,physics,source.visit.outsideX,source.visit.outsideZ,result.returnPoint))throw std::runtime_error("Sin regreso exterior seguro");
 result.movedReturn=result.returnPoint.x!=source.visit.outsideX||result.returnPoint.z!=source.visit.outsideZ;
 if(source.visit.inside){
  result.body.x=source.x;result.body.z=source.z;result.body.y=source.y;result.body.vy=source.vy;
  Interior room(source.visit.variant);result.body.grounded=std::abs(source.vy)<1e-5&&std::abs(source.y-room.physics.support(source.x,source.z,source.y))<.002;
 }else{
  if(!recoverExterior(city,physics,source.x,source.z,result.body))throw std::runtime_error("Sin posición exterior segura");
  result.movedBody=result.body.x!=source.x||result.body.z!=source.z;
 }
 return result;
}
}
#endif
