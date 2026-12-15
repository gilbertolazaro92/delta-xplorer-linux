#include "../src/exterior_physics.hpp"
#include <cassert>
#include <iostream>
#include <limits>
static void near(double a,double b,double eps=.002){assert(std::abs(a-b)<eps);}
int main(){
 int crossings=0,frames=0;
 for(const char*seed:{"Habana","EM250","España🌆"})for(int n:{2,6,12}){
  dx::Terrain t(seed,n);dx::ExteriorPhysics physics(t);
  for(const auto&bridge:physics.river().bridges)for(int direction:{-1,1}){
   dx::Player p;assert(physics.place(p,float(bridge.x-direction*16.5),float(bridge.z),float(bridge.y+5)));
   for(int frame=0;frame<660;frame++){
    assert(physics.update(p,direction*.05f,0,.01f));assert(std::isfinite(p.y));assert(!physics.blocked(p.x,p.z,p.y));
    // A walking player stays near the highest admissible surface (no deck fall-through).
    double ground=physics.support(p.x,p.z,p.y);assert(p.y>=ground-.002&&p.y-ground<.15);frames++;
   }
   near(p.x,bridge.x+direction*16.5,.008);crossings++;
   dx::Player rail;assert(physics.place(rail,float(bridge.x),float(bridge.z),float(bridge.y+5)));
   for(int i=0;i<160;i++){assert(physics.update(rail,0,direction*.05f,.01f));}
   assert(std::abs(rail.z-bridge.z)<6.01); // cannot walk through either railing

  }
  // Settling and jumping on a block terrace away from the river.
  dx::Player p;float x=float(t.half()-30),z=30;assert(physics.place(p,x,z,10));float base=p.y;
  physics.jump(p);assert(!p.grounded&&p.vy>0);float vy=p.vy;physics.jump(p);assert(p.vy==vy);
  float peak=base;for(int i=0;i<200;i++){assert(physics.update(p,0,0,.01f));peak=std::max(peak,p.y);}
  assert(peak>base+.6f&&p.grounded);near(p.y,base);
 }
 std::array<double,16> flat;flat.fill(0);dx::ExteriorPhysics f(dx::Terrain(flat,6));dx::Player p;assert(f.place(p,100,30,5));
 f.solids.push_back({101,29,1,2,0,.36f});
 for(int i=0;i<40;i++){assert(f.update(p,.05f,0,.01f));}assert(p.x>101.9f);near(p.y,.36);
 for(int i=0;i<100;i++){assert(f.update(p,.05f,0,.01f));}near(p.y,.18); // block terrace
 f.solids.clear();f.solids.push_back({110,29,1,2,0,3});
 for(int i=0;i<100;i++){assert(f.update(p,.05f,.01f,.01f));}assert(p.x<109.76f&&p.z>30.9f); // wall slide
 f.solids.clear();assert(f.place(p,100,30,4));p.y=4;p.grounded=false;
 for(int i=0;i<200;i++){assert(f.update(p,0,0,.01f));}near(p.y,.18);assert(p.grounded);
 // Step taller than native limit, on a terrace; no teleport onto it.
 f.solids.push_back({101,29,1,2,.18f,.5f});
 for(int i=0;i<80;i++){assert(f.update(p,.05f,0,.01f));}assert(p.x<100.76f);near(p.y,.18);
 // Low ceiling stops upward movement without going through it.
 f.solids.clear();assert(f.place(p,100,30,4));f.solids.push_back({99,29,2,2,2.1f,2.3f});f.jump(p);float peak=p.y;
 for(int i=0;i<200;i++){assert(f.update(p,0,0,.01f));peak=std::max(peak,p.y);}assert(peak<=.451f&&p.grounded);
 // Across all four terrace edges: step up .18, descend under gravity.
 f.solids.clear();
 for(int axis=0;axis<2;axis++)for(int sign:{-1,1}){
  float x=axis?90.f:90.f+sign*23.f,z=axis?30.f+sign*23.f:30.f;
  assert(f.place(p,x,z,5));near(p.y,0);
  for(int i=0;i<40;i++){assert(f.update(p,axis?0:-sign*.05f,axis?-sign*.05f:0,.01f));}
  near(p.y,.18);assert(p.grounded);
  for(int i=0;i<80;i++){assert(f.update(p,axis?0:sign*.05f,axis?sign*.05f:0,.01f));}
  near(p.y,0);assert(p.grounded);
 }
 const auto&barrier=f.river().barriers[0];assert(!f.place(p,float(barrier.x+.45),float(barrier.z+22),5));
 dx::Player before=p;assert(!f.update(p,0,0,1));assert(!f.update(p,3,0,.01f));assert(!f.update(p,std::numeric_limits<float>::quiet_NaN(),0,.01f));assert(p.x==before.x&&p.y==before.y&&p.z==before.z&&p.vy==before.vy);
 assert(!f.place(p,10000,0,0));assert(p.x==before.x&&p.y==before.y);assert(f.blocked(float(f.limit),0,0));
 std::cout<<"Física exterior: "<<crossings<<" cruces bidireccionales, "<<frames<<" pasos; pendientes/apoyo/salto/caída/escalones/muros/techo/límites/errores correctos (no activada)\n";
}
