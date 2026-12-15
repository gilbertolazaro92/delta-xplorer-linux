#ifndef DX_ELEVATED_VISIT_HPP
#define DX_ELEVATED_VISIT_HPP
#include "elevated_restore.hpp"
namespace dx {
// Runtime adapter for existing building/station interiors, not train travel.
// State changes commit only after the destination has been checked.
struct ElevatedVisit {
 Visit visit;Player body,returnPoint;float yaw=0,pitch=0;
 ElevatedVisit()=default;
 explicit ElevatedVisit(const RestoredExterior&state):visit(state.original.visit),body(state.body),returnPoint(state.returnPoint),yaw(state.original.yaw),pitch(state.original.pitch){}
 bool interact(const World&w,const CityElevation&city){
  if(w.seed!=city.seed()||w.plan.n!=city.terrain().blocks())return false;
  if(visit.variant<0||visit.variant>=Interior::count||!std::isfinite(visit.outsideYaw)||!std::isfinite(yaw)||!std::isfinite(pitch))return false;
  auto physics=city.physics();
  if(visit.inside){
   Interior room(visit.variant);if(!room.nearExit(body.x,body.z)||room.physics.blocked(body.x,body.z,body.y))return false;
   // Exit proximity must include height; no exits from directly above the door.
   float exitY=room.physics.support(body.x,body.z,0);
   if(!body.grounded||std::abs(body.y-exitY)>.15f)return false;
   Player destination;if(!recoverExterior(city,physics,returnPoint.x,returnPoint.z,destination))return false;
   body=destination;returnPoint=destination;yaw=visit.outsideYaw;visit.outsideX=body.x;visit.outsideZ=body.z;visit.inside=false;return true;
  }
  Player ground;if(!body.grounded||!groundPlacement(physics,body.x,body.z,ground)||std::abs(ground.y-body.y)>.15f||physics.blocked(body.x,body.z,body.y))return false;
  Visit next=visit;float x=body.x,z=body.z,heading=yaw;
  if(!next.interact(w,x,z,heading)||!next.inside)return false;
  Interior room(next.variant);Player destination;destination.x=x;destination.z=z;destination.y=room.physics.support(x,z,0);
  if(room.physics.blocked(x,z,destination.y))return false;
  returnPoint=body;body=destination;visit=next;yaw=heading;return true;
 }
};
}
#endif
