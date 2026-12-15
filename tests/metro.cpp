#include "../src/save.hpp"
#include <cassert>
#include <iostream>
#include <limits>
int main(){
 dx::World world;world.generate("Habana");auto stations=dx::metroStations(world.limit,world.plan.n);
 for(int i=0;i<4;i++){assert(!world.blocked(stations[i].x,stations[i].z));assert(dx::metroStationAt(stations[i].x,stations[i].z,world.limit,world.plan.n)==i);}
 assert(dx::metroStationAt(100,100,world.limit,world.plan.n)==-1);
 int trips=0;
 for(int origin=0;origin<4;origin++)for(int destination=0;destination<4;destination++)if(origin!=destination){
  dx::Visit visit;float x=stations[origin].x,z=stations[origin].z,yaw=37;
  assert(visit.interact(world,x,z,yaw)&&visit.inside&&visit.variant==3);
  dx::MetroService metro;metro.reset(dx::metroStationAt(visit.outsideX,visit.outsideZ,world.limit,world.plan.n));
  for(int i=0;metro.destination!=destination&&i<4;i++){metro.cycle();}
  assert(metro.destination==destination);
  assert(!metro.board(x,0,z,world.limit,world.plan.n));
  dx::Interior room(3);dx::Player p;p.x=x;p.z=z;
  for(int i=0;i<520;i++)room.physics.update(p,0,-.02f,.01f);
  assert(dx::MetroService::atPlatform(p.x,p.y,p.z));
  assert(metro.board(p.x,p.y,p.z,world.limit,world.plan.n));assert(!metro.board(p.x,p.y,p.z,world.limit,world.plan.n));assert(!metro.cycle());
  assert(!metro.update(1,false));double elapsed=metro.elapsed;assert(!metro.update(20,true)&&metro.elapsed==elapsed);
  bool arrived=false;for(int i=0;i<500&&!arrived;i++){arrived=metro.update(.1,false);assert(metro.progress()>=0&&metro.progress()<=1);}
  assert(arrived&&!metro.riding&&metro.current==destination&&metro.progress()==1);assert(!metro.update(100,false));
  visit.outsideX=stations[metro.current].x;visit.outsideZ=stations[metro.current].z;visit.outsideYaw=0;
  dx::Save save;save.visit=visit;save.x=p.x;save.z=p.z;save.y=p.y;
  const char*path="/tmp/dx-metro-viaje";dx::writeSave(path,save);auto loaded=dx::readSave(path);std::remove(path);
  assert(dx::metroStationAt(loaded.visit.outsideX,loaded.visit.outsideZ,world.limit,world.plan.n)==destination);
  dx::MetroService restored;restored.reset(dx::metroStationAt(loaded.visit.outsideX,loaded.visit.outsideZ,world.limit,world.plan.n));assert(restored.current==destination&&!restored.riding);
  for(int i=0;i<520;i++)room.physics.update(p,0,.02f,.01f);
  x=p.x;z=p.z;assert(std::abs(p.y)<.001f&&visit.interact(world,x,z,yaw)&&!visit.inside);
  assert(x==stations[destination].x&&z==stations[destination].z&&yaw==0&&!world.blocked(x,z));trips++;
 }
 for(int size=2;size<=12;size++){dx::World w;w.generate("terminales",size);auto points=dx::metroStations(w.limit,w.plan.n);for(int i=2;i<4;i++)assert(!w.blocked(points[i].x,points[i].z));}
 dx::MetroService service;service.reset(-1);assert(service.current==0);assert(!dx::MetroService::atPlatform(0,0,-5));
 for(double bad:{-1.,3601.,std::numeric_limits<double>::infinity()}){bool rejected=false;try{service.update(bad,false);}catch(const std::exception&){rejected=true;}assert(rejected);}
 std::cout<<"Metro: "<<trips<<" rutas dirigidas, descenso/pausa/llegada/partida/ascenso/salida y terminales tamaños 2..12 correctos\n";
}
