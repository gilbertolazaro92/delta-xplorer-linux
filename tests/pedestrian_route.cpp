#include "../src/pedestrian_route.hpp"
#include "../src/interior.hpp"
#include <cassert>
#include <iostream>
#include <limits>
static void check(const dx::World&w,dx::PedestrianRoute&r,dx::RoutePoint a,dx::RoutePoint b){
 assert(r.found&&!r.points.empty());assert(r.points.size()<=r.rawPoints);assert(r.remaining(a)<=r.rawLength+1e-4);assert(dx::routeDistance(r.points.back(),b)<1e-4);
 double length=0;auto last=a;
 for(const auto&p:r.points){assert(dx::routeSegmentClear(w,last,p));length+=dx::routeDistance(last,p);
  float x=last.x,z=last.z;int steps=std::max(1,int(std::ceil(dx::routeDistance(last,p)/.08)));
  for(int i=1;i<=steps;i++){float tx=float(last.x+(double(p.x)-last.x)*i/steps),tz=float(last.z+(double(p.z)-last.z)*i/steps);w.move(x,z,tx-x,tz-z);assert(std::hypot(x-tx,z-tz)<.001);}
  last=p;}
 assert(std::abs(r.remaining(a)-length)<1e-4&&length+1e-5>=dx::routeDistance(a,b));
 for(const auto&p:r.points){r.advance(p);assert(!r.offRoute(p));}
 assert(r.next+1==r.points.size()&&r.remaining(b)<1e-4);
}
int main(){
 int routes=0,unavailable=0;size_t removed=0;double saved=0;
 for(const char*seed:{"Habana","EM250","Rutas"}){
  dx::World w;w.generate(seed);auto stations=dx::metroStations(w.limit,w.plan.n);
  for(int a=0;a<4;a++)for(int b=0;b<4;b++)if(a!=b){dx::RoutePoint from={stations[a].x,stations[a].z},to={stations[b].x,stations[b].z};dx::PedestrianRoute r;assert(r.plan(w,from,to));check(w,r,from,to);routes++;}
  // Include entrances on different facades/architectural forms without requiring a universal solver.
  for(size_t i=0;i<w.buildings.size();i+=5){float ex,ez;dx::entrance(w,i,ex,ez);dx::RoutePoint a={0,0},b={ex,ez};dx::PedestrianRoute r;
   if(r.plan(w,a,b)){removed+=r.rawPoints-r.points.size();saved+=r.rawLength-r.remaining(a);check(w,r,a,b);routes++;}else{assert(!r.found&&r.points.empty());unavailable++;}
  }
 }
 dx::World w;w.generate("Habana");dx::PedestrianRoute r;assert(r.plan(w,{0,0},{0,-12}));assert(!r.offRoute({0,-6})&&r.offRoute({8,-6}));r.clear();assert(!r.found&&r.points.empty()&&r.remaining({0,0})==0);
 assert(r.plan(w,{0,0},{0,0}));assert(r.remaining({0,0})==0);
 assert(!r.plan(w,{float(w.limit+1),0},{0,0}));assert(!r.plan(w,{std::numeric_limits<float>::quiet_NaN(),0},{0,0}));
 assert(!dx::routeSegmentClear(w,{0,0},{3000,0}));
 // Force a detour around an actual building, rather than only testing straight roads.
 bool detour=false;
 for(size_t i=0;i<w.buildings.size()&&!detour;i++){const auto&b=w.buildings[i];dx::RoutePoint a={b.x-1,b.z+b.d/2},c={b.x+b.w+1,b.z+b.d/2};
  if(w.blocked(a.x,a.z)||w.blocked(c.x,c.z)||dx::routeSegmentClear(w,a,c))continue;
  if(r.plan(w,a,c)){assert(r.remaining(a)>dx::routeDistance(a,c)+1);removed+=r.rawPoints-r.points.size();saved+=r.rawLength-r.remaining(a);check(w,r,a,c);detour=true;}
 }
 assert(detour);
 // Closed destination: every projection starts in collision, so no misleading route.
 const auto&b=w.buildings.front();assert(!r.plan(w,{0,0},{b.x+b.w/2,b.z+b.d/2}));
 for(int size:{2,12}){dx::World city;city.generate("Extremos",size);auto st=dx::metroStations(city.limit,city.plan.n);dx::RoutePoint a={st[2].x,st[2].z},b={st[3].x,st[3].z};assert(r.plan(city,a,b));check(city,r,a,b);}
 dx::World wall;wall.limit=60;wall.plan.n=2;wall.buildings.push_back({-1,-60,2,120,10,0,0,0,0});wall.geometry.push_back({dx::Volume(-1,-60,2,120,10)});wall.rebuildCollisionIndex();
 assert(!wall.blocked(-20,0)&&!wall.blocked(20,0));assert(!r.plan(wall,{-20,0},{20,0})&&!r.found&&r.points.empty());
 assert(removed>0&&saved>=-1e-4);
 std::cout<<"Simplificación: "<<removed<<" puntos eliminados, "<<saved<<" m de rodeos evitados en la muestra y desvío\n";
 std::cout<<"Rutas peatonales: "<<routes<<" rutas verificadas, "<<unavailable<<" accesos sin ruta declarados; desvío real, segmentos, progreso, distancia, salida de ruta y entradas inválidas correctos\n";
}
