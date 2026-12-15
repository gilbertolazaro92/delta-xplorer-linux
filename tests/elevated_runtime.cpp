#include "../src/elevated_runtime.hpp"
#include <cassert>
#include <iostream>
#include <iterator>
#include <limits>
#include <atomic>
#include <thread>
static std::string bytes(const std::string&p){std::ifstream f(p);return std::string(std::istreambuf_iterator<char>(f),{});}
int main(){
 const std::string path="/tmp/dx-elevated-runtime-test",badpath=path+"-bad";std::remove(path.c_str());int ticks=0,visits=0,trips=0;
 for(const char*seed:{"Habana","EM250","España🌆"}){
  dx::Save old;old.seed=seed;auto initial=dx::importElevated(old);dx::ElevatedRuntime runtime(initial);runtime.clock(true);runtime.weather(dx::Weather::Rain);
  dx::ElevatedInput forward;forward.forward=1;
  auto original=runtime.state().player.body;for(int i=0;i<50;i++){assert(runtime.tick(forward,.01));ticks++;}assert(runtime.state().player.body.z<original.z-1.9f);assert(runtime.audio(true,.35f).moving);assert(runtime.state().weather.time>.49&&runtime.state().hour>12);
  auto camera=runtime.camera(1.7,100);assert(std::abs(camera.eye.y-runtime.state().player.body.y-1.65)<1e-8);
  auto frozen=runtime.state();runtime.pause(true);dx::ElevatedInput jump;jump.jump=true;jump.turn=1;for(int i=0;i<20;i++){assert(runtime.tick(jump,.1));ticks++;}assert(runtime.state().player.body.z==frozen.player.body.z&&runtime.state().hour==frozen.hour&&runtime.state().weather.time==frozen.weather.time&&runtime.state().player.yaw==frozen.player.yaw);assert(runtime.audio(true,.35f).paused);assert(!runtime.interact());runtime.pause(false);
  jump.turn=0;assert(runtime.tick(jump,.01));assert(!runtime.state().player.body.grounded);for(int i=0;i<150;i++){assert(runtime.tick({},.01));ticks++;}assert(runtime.state().player.body.grounded);
  runtime.save(path);auto expected=runtime.state();auto copy=runtime;assert(copy.tick(forward,.01));assert(copy.state().player.body.z!=runtime.state().player.body.z);
  for(int i=0;i<30;i++){runtime.tick(forward,.01);ticks++;}runtime.load(path);assert(runtime.state().player.body.z==expected.player.body.z&&runtime.state().weather.time==expected.weather.time&&!runtime.paused());
  {std::ofstream f(badpath);f<<"DXSAVE5\nbasura\n";}runtime.pause(true);auto before=runtime.state();bool failed=false;try{runtime.load(badpath);}catch(const std::exception&){failed=true;}assert(failed&&runtime.paused()&&runtime.state().player.body.z==before.player.body.z&&runtime.state().weather.time==before.weather.time);runtime.pause(false);
  auto invalid=forward;invalid.forward=std::numeric_limits<float>::quiet_NaN();before=runtime.state();assert(!runtime.tick(invalid,.01));assert(!runtime.tick(forward,.26));assert(runtime.state().player.body.z==before.player.body.z&&runtime.state().weather.time==before.weather.time);
  // Building interaction, interior physics, and return are orchestrated through one owner.
  dx::World world;world.generate(seed);dx::CityElevation city(world);auto physics=city.physics();auto building=initial;const auto&a=city.accesses[0];assert(dx::groundPlacement(physics,a.x,a.z,building.player.body));dx::ElevatedRuntime house(building);assert(house.interact()&&house.state().player.visit.inside);assert(house.tick({},.01));house.save(path);house.load(path);dx::ElevatedInput back;back.forward=-1;for(int i=0;i<10;i++){house.tick(back,.01);ticks++;}assert(house.interact()&&!house.state().player.visit.inside);assert(std::abs(house.state().player.body.y-a.y)<.003);visits++;
  // Enter station, physically descend the shared stairs, board, pause, arrive, save/reload, ascend/exit.
  auto station=initial;auto entrance=dx::metroStations(world.limit,6)[0];assert(dx::groundPlacement(physics,entrance.x,entrance.z,station.player.body));dx::ElevatedRuntime metro(station);assert(metro.interact()&&metro.state().player.visit.variant==3);
  for(int i=0;i<260;i++){assert(metro.tick(forward,.01));ticks++;}assert(dx::MetroService::atPlatform(metro.state().player.body.x,metro.state().player.body.y,metro.state().player.body.z));metro.save(path);auto file=bytes(path);assert(metro.interact()&&metro.metro().riding);
  failed=false;try{metro.save(path);}catch(const std::exception&){failed=true;}assert(failed&&bytes(path)==file);auto body=metro.state().player.body;double elapsed=metro.metro().elapsed;metro.pause(true);assert(metro.tick(forward,.25)&&metro.metro().elapsed==elapsed&&metro.lastMetroStep()==dx::ElevatedMetroStep::Paused);metro.pause(false);
  for(int i=0;i<500&&metro.metro().riding;i++){assert(metro.tick(forward,.05));assert(metro.state().player.body.x==body.x&&metro.state().player.body.y==body.y&&metro.state().player.body.z==body.z);ticks++;}assert(!metro.metro().riding&&metro.lastMetroStep()==dx::ElevatedMetroStep::Arrived&&metro.audio(true,.35f).arrival==1);
  metro.save(path);metro.load(path);assert(metro.metro().current==1&&!metro.metro().riding);for(int i=0;i<260;i++){assert(metro.tick(back,.01));ticks++;}assert(metro.interact()&&!metro.state().player.visit.inside);assert(dx::metroStationAt(metro.state().player.body.x,metro.state().player.body.z,world.limit,6)==1);trips++;
 }
 // Guide uses the same immutable world snapshot and never moves the player.
 auto initial=dx::importElevated(dx::Save());dx::ElevatedRuntime guided(initial);dx::ElevatedRuntime parallel(initial);std::atomic<const dx::ElevatedScene*> canonical(nullptr);std::atomic<bool> same(true);std::vector<std::thread> workers;for(int i=0;i<8;i++)workers.emplace_back([&]{const auto*scene=&parallel.scene();const dx::ElevatedScene*expected=nullptr;if(!canonical.compare_exchange_strong(expected,scene)&&expected!=scene)same=false;});for(auto&t:workers)t.join();assert(same);const auto&cached=guided.scene();assert(&cached==&guided.scene());auto assembled=guided.sceneMesh();assert(assembled.doors==guided.world().buildings.size()&&!assembled.sectors.empty());auto physics=guided.elevation().physics();dx::Player destination;assert(dx::groundPlacement(physics,0,-4,destination));auto before=guided.state().player.body;
 assert(guided.guideTo({destination.x,destination.y,destination.z}));assert(guided.guide().active&&guided.guide().remaining>3.9&&guided.state().player.body.z==before.z);dx::ElevatedInput input;input.forward=1;for(int i=0;i<90;i++){assert(guided.tick(input,.01));ticks++;}assert(guided.guide().arrived);guided.clearGuide();assert(!guided.guide().active);
 // Replacing a live world must also replace cached seed-dependent climate data.
 auto replacement=dx::importElevated(dx::Save());replacement.seed="EM250";dx::Save legacy;legacy.seed="EM250";replacement=dx::importElevated(legacy);dx::writeElevatedSave(path,replacement);guided.load(path);assert(guided.world().seed=="EM250"&&guided.state().seed=="EM250"&&!guided.guide().active);const auto&reloadedScene=guided.scene();assert(&reloadedScene==&guided.scene()&&reloadedScene.doors==guided.world().buildings.size());dx::ElevatedRuntime reference(replacement);guided.tick({},.1);reference.tick({},.1);assert(guided.state().weather.time==reference.state().weather.time&&guided.state().player.body.y==reference.state().player.body.y);
 bool badVolume=false;try{guided.audio(true,std::numeric_limits<float>::quiet_NaN());}catch(const std::exception&){badVolume=true;}assert(badVolume);
 std::remove(path.c_str());std::remove(badpath.c_str());std::cout<<"Sesión elevada: "<<ticks<<" ticks, "<<visits<<" edificios y "<<trips<<" viajes completos; física/pausa/clima/cámara/audio/guía/guardado/carga fallida/copia correctos (sin bucle gráfico)\n";
}
