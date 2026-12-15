#include "../src/elevated_visit.hpp"
#include <cassert>
#include <iostream>
int main(){
 int visits=0,denied=0,stations=0;
 for(const char*seed:{"Habana","EM250","España🌆"}){
  dx::World w;w.generate(seed);dx::CityElevation city(w);auto physics=city.physics();dx::Save legacy;legacy.seed=seed;auto state=dx::restoreElevated(legacy,city);
  for(size_t i=0;i<std::min(size_t(35),city.accesses.size());i++){
   auto access=city.accesses[i];dx::ElevatedVisit session(state);assert(dx::groundPlacement(physics,access.x,access.z,session.body));session.yaw=127;session.pitch=-15;
   auto outside=session.body;assert(session.interact(w,city));assert(session.visit.inside&&session.body.grounded&&session.body.vy==0);assert(session.returnPoint.x==outside.x&&session.returnPoint.y==outside.y&&session.returnPoint.z==outside.z);assert(session.pitch==-15);
   auto original=session.body;session.body.x=3;session.body.z=-3;assert(!session.interact(w,city));assert(session.visit.inside);denied++;
   session.body=original;session.body.x=0;session.body.z=3.2f;session.body.y=.5f;session.body.grounded=false;assert(!session.interact(w,city));assert(session.visit.inside);denied++;
   session.body.y=0;session.body.vy=0;session.body.grounded=true;assert(session.interact(w,city));assert(!session.visit.inside&&session.yaw==127&&session.pitch==-15);assert(std::abs(session.body.y-outside.y)<.002&&session.body.x==outside.x&&session.body.z==outside.z);
   // A projected 2D access must not permit entering from a roof/air.
   session.body.y+=8;session.body.grounded=true;assert(!session.interact(w,city));assert(!session.visit.inside);denied++;visits++;
  }
  for(const auto&station:dx::metroStations(w.limit,w.plan.n)){
   dx::ElevatedVisit session(state);if(!dx::groundPlacement(physics,station.x,station.z,session.body))continue;
   assert(session.interact(w,city)&&session.visit.inside&&session.visit.variant==3);session.body.x=0;session.body.z=6.5f;session.body.y=0;session.body.grounded=true;assert(session.interact(w,city)&&!session.visit.inside);stations++;
  }
  // Restoring an interior session can leave by the safely elevated return point.
  dx::Save interior;interior.seed=seed;interior.visit.inside=true;interior.x=0;interior.z=3.2f;auto restored=dx::restoreElevated(interior,city);dx::ElevatedVisit session(restored);assert(session.interact(w,city)&&!session.visit.inside);
  auto before=session.body;session.visit.variant=999;assert(!session.interact(w,city));assert(session.body.x==before.x&&session.body.y==before.y);
 }
 assert(visits==105&&stations>0);std::cout<<"Visitas elevadas: "<<visits<<" edificios, "<<stations<<" estaciones, "<<denied<<" interacciones rechazadas; entrada/salida/cotas/retorno/orientación/interior restaurado correctos (no activado)\n";
}
