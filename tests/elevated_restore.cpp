#include "../src/elevated_restore.hpp"
#include <cassert>
#include <iostream>
#include <iterator>
#include <limits>
static std::string bytes(const std::string&p){std::ifstream f(p,std::ios::binary);return std::string(std::istreambuf_iterator<char>(f),{});}
static void safe(const dx::ExteriorPhysics&p,const dx::Player&body){assert(body.grounded&&body.vy==0&&!p.blocked(body.x,body.z,body.y));assert(std::abs(p.support(body.x,body.z,body.y)-body.y)<.002);}
int main(){
 size_t restored=0,moved=0,inside=0;const std::string path="/tmp/dx-elevated-restore-test";
 for(const char*seed:{"Habana","EM250","España🌆"}){
  dx::World w;w.generate(seed);dx::CityElevation city(w);auto physics=city.physics();
  for(int i=0;i<=6;i++)for(int j=0;j<=6;j++){
   dx::Save s;s.seed=seed;s.x=-180+i*60;s.z=-180+j*60;s.visit.outsideX=s.x;s.visit.outsideZ=s.z;s.yaw=123;s.pitch=-32;s.hour=19;s.clock=true;s.quality=1;s.map=false;s.weather.select(dx::Weather::Storm);
   if(w.blocked(s.x,s.z))continue;
   dx::writeSave(path,s);auto before=bytes(path);auto result=dx::restoreElevated(dx::readSave(path),city);assert(bytes(path)==before);
   safe(physics,result.body);safe(physics,result.returnPoint);assert(result.body.x==result.returnPoint.x&&result.body.y==result.returnPoint.y&&result.body.z==result.returnPoint.z);
   assert(result.original.x==s.x&&result.original.z==s.z&&result.original.y==0&&result.original.vy==0&&result.original.yaw==s.yaw&&result.original.pitch==s.pitch&&result.original.hour==s.hour&&result.original.clock&&result.original.quality==1&&!result.original.map&&result.original.weather.mode==s.weather.mode);
   auto again=dx::restoreElevated(s,city);assert(again.body.x==result.body.x&&again.body.z==result.body.z&&again.body.y==result.body.y);
   restored++;if(result.movedBody)moved++;
  }
  for(const auto&bridge:physics.river().bridges){dx::Player spawn;assert(dx::groundPlacement(physics,float(bridge.x),float(bridge.z),spawn));safe(physics,spawn);assert(std::abs(spawn.y-bridge.y)<.002);}
  // Never turn a blocked ground spawn into a rooftop or rail spawn.
  for(size_t i=0;i<std::min(size_t(10),city.volumes.size());i++){const auto&v=city.volumes[i];dx::Player spawn;assert(!dx::groundPlacement(physics,v.shape.x+v.shape.w/2,v.shape.z+v.shape.d/2,spawn));}
  // Old flat positions valid beside the river can become bank barriers.
  for(const auto&b:physics.river().barriers){
   dx::Save s;s.seed=seed;s.x=float(b.x+b.w/2);s.z=float(b.z+b.d/2);if(w.blocked(s.x,s.z))continue;
   auto result=dx::restoreElevated(s,city);safe(physics,result.body);assert(result.movedBody);moved++;restored++;
  }
  for(int variant=0;variant<5;variant++){
   dx::Save s;s.seed=seed;s.visit.inside=true;s.visit.variant=variant;s.x=0;s.z=variant==3?6.f:2.8f;s.y=0;s.vy=0;
   if(variant==2){s.x=-2.75f;s.z=-2.8f;s.y=1.6f;}
   if(variant==1){s.y=.3f;s.vy=2;}
   auto result=dx::restoreElevated(s,city);safe(physics,result.returnPoint);
   assert(result.body.x==s.x&&result.body.y==s.y&&result.body.z==s.z&&result.body.vy==s.vy&&!result.movedBody);
   if(variant==1){assert(!result.body.grounded);}
   inside++;
  }
  // Failed searches leave the caller's player untouched; fallback can reach an access.
  dx::Player output;output.x=99;output.y=88;assert(!dx::recoverExterior(city,physics,std::numeric_limits<float>::quiet_NaN(),0,output));assert(output.x==99&&output.y==88);
  auto blocked=physics;blocked.solids.push_back({-15,-15,30,30,-100,100});assert(dx::recoverExterior(city,blocked,0,0,output));safe(blocked,output);assert(std::max(std::abs(output.x),std::abs(output.z))>15);
 }
 {
  dx::World w;w.generate("Habana");dx::CityElevation city(w);auto physics=city.physics();physics.solids.push_back({-1000,-1000,2000,2000,-100,100});dx::Player output;output.x=123;output.y=456;assert(!dx::recoverExterior(city,physics,0,0,output));assert(output.x==123&&output.y==456);
 }
 // Actual legacy formats retain the bytes on disk; only an in-memory adaptation is produced.
 dx::World w;w.generate("Habana");dx::CityElevation city(w);
 for(int version=1;version<=4;version++){
  std::ofstream f(path);f<<"DXSAVE"<<version<<"\nHabana\n0 0 0 0 0 1 0 0 0 0 0";if(version>=2)f<<" 0 0";if(version>=3)f<<" 18 1";if(version==4)f<<"\n0 0 0 0 4 0 1 0 0 0 0";f<<'\n';f.close();
  auto before=bytes(path);auto result=dx::restoreElevated(dx::readSave(path),city);safe(city.physics(),result.body);assert(bytes(path)==before);
 }
 dx::Save bad;bad.seed="otra";bool rejected=false;try{dx::restoreElevated(bad,city);}catch(const std::exception&){rejected=true;}assert(rejected);
 bad=dx::Save();bad.x=std::numeric_limits<float>::infinity();rejected=false;try{dx::restoreElevated(bad,city);}catch(const std::exception&){rejected=true;}assert(rejected);
 std::remove(path.c_str());assert(restored>100&&moved>0&&inside==15);
 std::cout<<"Restauración elevada: "<<restored<<" exteriores, "<<moved<<" recolocaciones, "<<inside<<" interiores; DXSAVE1–4 intactos, determinismo/regresos/estado/errores correctos (no activada)\n";
}
