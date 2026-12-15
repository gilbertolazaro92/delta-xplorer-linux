#include "../src/navigation.hpp"
#include <cassert>
#include <iostream>
#include <limits>
#include <cstring>
int main(){
 const float coords[][2]={{0,-10},{10,0},{0,10},{-10,0}};
 for(int i=0;i<4;i++){
  auto r=dx::navigationReading(0,0,float(i*90),coords[i][0],coords[i][1]);assert(std::abs(r.turn)<.001&&r.distance==10&&!r.arrived);
  for(int turns=-4;turns<=4;turns++){auto q=dx::navigationReading(0,0,float(i*90+turns*360),coords[i][0],coords[i][1]);assert(std::abs(q.turn)<.001);}
 }
 assert(dx::navigationReading(0,0,0,10,0).turn==90);
 assert(dx::navigationReading(0,0,0,-10,0).turn==-90);
 assert(!std::strcmp(dx::navigationDirection(dx::navigationReading(0,0,0,0,10)),"Detrás"));
 assert(dx::navigationReading(0,0,0,0,0).arrived);
 assert(dx::navigationReading(0,0,0,1.19f,0).arrived);
 assert(!dx::navigationReading(0,0,0,1.21f,0).arrived);
 assert(!std::strcmp(dx::navigationDirection(dx::navigationReading(0,0,0,0,0)),"Llegaste: E para acceder"));
 for(int field=0;field<5;field++)for(float bad:{std::numeric_limits<float>::infinity(),std::numeric_limits<float>::quiet_NaN()}){
  float a[5]={0,0,0,0,0};a[field]=bad;bool threw=false;try{dx::navigationReading(a[0],a[1],a[2],a[3],a[4]);}catch(const std::exception&){threw=true;}assert(threw);
 }
 auto huge=dx::navigationReading(std::numeric_limits<float>::max(),0,0,-std::numeric_limits<float>::max(),0);assert(std::isfinite(huge.distance));
 int accesses=0;
 for(const char* seed:{"Habana","EM250","Navegacion"})for(int size:{2,6,12}){
  dx::World w;w.generate(seed,size);dx::Navigation n;
  for(int i=0;i<12;i++){n.nextStation(w);assert(n.active&&n.station==i%4);auto st=dx::metroStations(w.limit,w.plan.n)[i%4];assert(n.x==st.x&&n.z==st.z);}
  for(size_t i=0;i<w.buildings.size();i++){
   float ex,ez;dx::entrance(w,i,ex,ez);assert(n.nearestEntrance(w,ex,ez)&&n.active&&n.station==-1);assert(n.x==ex&&n.z==ez);
   auto r=dx::navigationReading(ex,ez,0,n.x,n.z);assert(r.arrived);
   dx::Visit visit;float x=ex,z=ez,yaw=0;assert(visit.interact(w,x,z,yaw)&&visit.inside);accesses++;
  }
  assert(n.nearestEntrance(w,0,0));double best=std::hypot(double(n.x),double(n.z));
  for(size_t i=0;i<w.buildings.size();i++){float ex,ez;dx::entrance(w,i,ex,ez);assert(best<=std::hypot(double(ex),double(ez))+1e-6);}
  const auto label=n.label;assert(!n.nearestEntrance(w,std::numeric_limits<float>::quiet_NaN(),0)&&n.label==label);
  n.clear();assert(!n.active&&n.station==-1&&n.label.empty());n.nextStation(w);assert(n.station==0);
 }
 dx::World empty;dx::Navigation n;assert(!n.nearestEntrance(empty,0,0)&&!n.active);
 std::cout<<"Navegación: direcciones, vueltas, llegada, valores inválidos, 9 ciudades y "<<accesses<<" accesos correctos\n";
}
