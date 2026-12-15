#include "../src/elevated_metro.hpp"
#include <cassert>
#include <iostream>
#include <iterator>
#include <limits>
static std::string bytes(const std::string&p){std::ifstream f(p);return std::string(std::istreambuf_iterator<char>(f),{});}
static dx::ElevatedVisit stationSession(const dx::CityElevation&city,int station){
 auto stations=dx::metroStations(city.terrain().half(),city.terrain().blocks());auto physics=city.physics();dx::ElevatedVisit session;session.visit.inside=true;session.visit.variant=3;session.body.x=0;session.body.y=-2.4f;session.body.z=-5;session.body.grounded=true;session.body.vy=0;session.yaw=17;session.pitch=-12;
 assert(dx::groundPlacement(physics,stations[station].x,stations[station].z,session.returnPoint));session.visit.outsideX=session.returnPoint.x;session.visit.outsideZ=session.returnPoint.z;session.visit.outsideYaw=37;return session;
}
int main(){
 const std::string path="/tmp/dx-elevated-metro-test";std::remove(path.c_str());int trips=0,saves=0;
 for(const char*seed:{"Habana","EM250","España🌆"})for(int n:{2,6,12}){
  dx::World w;w.generate(seed,n);dx::CityElevation city(w);auto physics=city.physics();
  {auto entrance=stationSession(city,0);entrance.visit.inside=false;entrance.body=entrance.returnPoint;dx::ElevatedMetro service;assert(service.interact(w,city,entrance)&&entrance.visit.inside&&service.ready());assert(!service.board(city,entrance));}
  for(int origin=0;origin<4;origin++)for(int destination=0;destination<4;destination++)if(origin!=destination){
   auto session=stationSession(city,origin);dx::ElevatedMetro metro;assert(metro.sync(city,session)&&metro.ready()&&metro.service().current==origin);
   while(metro.service().destination!=destination)assert(metro.cycle(city,session));
   dx::ElevatedSave checkpoint;checkpoint.seed=seed;checkpoint.player=session;
   if(n==6){metro.save(path,checkpoint);}
   const auto before=bytes(path);auto air=session;air.body.grounded=false;assert(!metro.board(city,air));assert(metro.board(city,session));assert(!metro.board(city,session));assert(!metro.cycle(city,session));assert(!metro.interact(w,city,session));
   bool rejected=false;try{metro.save(path,checkpoint);}catch(const std::exception&){rejected=true;}assert(rejected&&bytes(path)==before);
   assert(metro.update(1,false,city,session)==dx::ElevatedMetroStep::Travelling);double elapsed=metro.service().elapsed;assert(metro.update(100,true,city,session)==dx::ElevatedMetroStep::Paused&&metro.service().elapsed==elapsed);
   auto body=session.body;assert(metro.update(3600,false,city,session)==dx::ElevatedMetroStep::Arrived);assert(!metro.service().riding&&metro.service().current==destination);assert(session.body.x==body.x&&session.body.y==body.y&&session.body.z==body.z&&session.yaw==17&&session.pitch==-12);
   assert(dx::metroStationAt(session.returnPoint.x,session.returnPoint.z,w.limit,n)==destination);assert(!physics.blocked(session.returnPoint.x,session.returnPoint.z,session.returnPoint.y));assert(std::abs(physics.support(session.returnPoint.x,session.returnPoint.z,session.returnPoint.y)-session.returnPoint.y)<.003);assert(session.visit.outsideYaw==0);
   assert(metro.update(1,false,city,session)==dx::ElevatedMetroStep::Idle);
   if(n==6){checkpoint.player=session;metro.save(path,checkpoint);auto loaded=dx::readElevatedSave(path);dx::ElevatedMetro fresh;assert(fresh.sync(city,loaded.player)&&fresh.service().current==destination&&!fresh.service().riding);saves++;}
   session.body.x=0;session.body.z=6.5f;session.body.y=0;session.body.grounded=true;session.body.vy=0;auto returned=session.returnPoint;assert(metro.interact(w,city,session)&&!session.visit.inside&&!metro.ready());assert(session.body.x==returned.x&&session.body.y==returned.y&&session.body.z==returned.z&&session.yaw==0);trips++;
  }
 }
 dx::World w;w.generate("Habana");dx::CityElevation city(w);auto session=stationSession(city,0);dx::ElevatedMetro metro;assert(metro.sync(city,session));while(metro.service().destination!=3)assert(metro.cycle(city,session));assert(metro.board(city,session));
 auto boarding=session;session.body.z+=.1f;double elapsed=metro.service().elapsed;assert(metro.update(1,false,city,session)==dx::ElevatedMetroStep::InvalidSession&&metro.service().elapsed==elapsed);session=boarding;
 // Block the destination station, including the local recovery rings.
 auto station=dx::metroStations(w.limit,w.plan.n)[3];city.volumes.push_back({dx::Volume(station.x-20,station.z-20,40,40,100),-20});
 auto originalReturn=session.returnPoint;assert(metro.update(3600,false,city,session)==dx::ElevatedMetroStep::Blocked);assert(metro.service().riding&&metro.service().current==0&&metro.service().elapsed==elapsed&&session.returnPoint.x==originalReturn.x&&session.returnPoint.z==originalReturn.z);
 assert(metro.cancel()&&!metro.service().riding&&metro.service().current==0);assert(!metro.cancel());
 for(double dt:{-1.,3601.,std::numeric_limits<double>::infinity()}){bool rejected=false;try{metro.update(dt,false,city,session);}catch(const std::exception&){rejected=true;}assert(rejected);}
 auto unknown=stationSession(city,0);unknown.returnPoint.x=70;unknown.returnPoint.z=70;dx::ElevatedMetro fresh;assert(!fresh.sync(city,unknown)&&!fresh.ready());
 std::remove(path.c_str());assert(trips==108&&saves==36);std::cout<<"Metro elevado: "<<trips<<" viajes dirigidos en nueve ciudades, "<<saves<<" guardados V5 tras llegada; cotas/regreso/pausa/bloqueo/cancelación/errores correctos (no activado)\n";
}
