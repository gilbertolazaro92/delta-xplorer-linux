#include "../src/walk_clearance.hpp"
#include "../src/rng.hpp"
#include <cassert>
#include <iostream>
#include <limits>
int main(){
 dx::Volume box(-1,-1,2,2,10),octagon(-1,-1,2,2,10,8);
 assert(dx::sweptCircleVolume(box,{-3,0},{3,0}));
 assert(dx::sweptCircleVolume(box,{-3,1.25f},{3,1.25f})); // tangent is conservatively blocked
 assert(!dx::sweptCircleVolume(box,{-3,1.251f},{3,1.251f}));
 assert(dx::sweptCircleVolume(box,{0,0},{0,0}));assert(!dx::sweptCircleVolume(box,{2,2},{2,2}));
 assert(!dx::sweptCircleVolume(octagon,{.95f,.95f},{.95f,.95f},0));
 assert(dx::sweptCircleVolume(box,{.95f,.95f},{.95f,.95f},0));
 dx::Volume thin(.049f,-1,.001f,2,1);assert(dx::sweptCircleVolume(thin,{0,0},{1,0},0));
 assert(dx::routeSegmentsIntersect({0,0},{1,0},{.5f,0},{2,0}));
 assert(!dx::routeSegmentsIntersect({0,0},{1,0},{2,0},{3,0}));
 assert(dx::segmentDistance2({0,0},{0,0},{2,0},{2,0})==4);
 assert(dx::sweptCircleVolume(box,{std::numeric_limits<float>::quiet_NaN(),0},{0,0}));
 assert(dx::sweptCircleVolume(box,{0,0},{0,0},-1));
 dx::Volume invalid(0,0,0,1,1);assert(dx::sweptCircleVolume(invalid,{4,4},{5,5}));
 dx::RNG rng("capsula-oraculo");int cases=0;
 for(int sides:{4,8})for(int i=0;i<1200;i++){
  dx::Volume v(float(rng.next()*10-5),float(rng.next()*10-5),float(.1+rng.next()*4),float(.1+rng.next()*4),10,sides);
  dx::RoutePoint a={float(rng.next()*20-10),float(rng.next()*20-10)},b={float(rng.next()*20-10),float(rng.next()*20-10)};
  bool hit=dx::sweptCircleVolume(v,a,b);assert(hit==dx::sweptCircleVolume(v,b,a));
  bool sampled=false;
  for(int k=0;k<=2048;k++){double t=double(k)/2048;float x=float(a.x+(double(b.x)-a.x)*t),z=float(a.z+(double(b.z)-a.z)*t);if(dx::circleVolume(v,x,z,.25f)){sampled=true;break;}}
  assert(!sampled||hit);
  // With no contact in the dense sample, analytic tangency/short contacts may still block.
  cases++;
 }
 std::cout<<"Barrido peatonal: "<<cases<<" segmentos con oráculo denso, cajas/octágonos, simetría, tangencias, degenerados, pared fina y datos inválidos correctos\n";
}
