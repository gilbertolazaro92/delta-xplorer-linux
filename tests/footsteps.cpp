#include "../src/footsteps.hpp"
#include "../src/audio.hpp"
#include <cassert>
#include <vector>
#include <iostream>
#include <limits>
static bool silent(const std::vector<int16_t>&v){for(auto s:v)if(s)return false;return true;}
static void limits(const std::vector<int16_t>&v){for(auto s:v)assert(std::abs(int(s))<=26214);}
int main(){
 dx::World w;w.generate("Habana");int parks=0;
 assert(std::string(dx::footMaterialName(dx::FootMaterial::Asphalt))=="ASFALTO");assert(std::string(dx::footMaterialName(dx::FootMaterial::Paving))=="PAVIMENTO");
 assert(std::string(dx::footMaterialName(dx::FootMaterial::Grass))=="GRAMA");assert(std::string(dx::footMaterialName(dx::FootMaterial::Wood))=="MADERA");assert(std::string(dx::footMaterialName(dx::FootMaterial::Tile))=="BALDOSA");
 assert(dx::landingAudioActive(false,true,false,false));assert(dx::landingAudioActive(false,false,true,false));
 assert(!dx::landingAudioActive(true,false,true,false)&&!dx::landingAudioActive(false,false,false,false)&&!dx::landingAudioActive(false,true,true,true));
 for(const auto&b:w.plan.blocks){
  assert(dx::groundMaterial(w,float(b.x-24),float(b.z),false,0)==dx::FootMaterial::Asphalt);
  assert(dx::groundMaterial(w,float(b.x-20),float(b.z),false,0)==dx::FootMaterial::Paving);
  if(b.zone=="parque"){assert(dx::groundMaterial(w,float(b.x),float(b.z),false,0)==dx::FootMaterial::Paving);assert(dx::groundMaterial(w,float(b.x+8),float(b.z+8),false,0)==dx::FootMaterial::Grass);parks++;}
 }
 assert(parks>0);assert(dx::groundMaterial(w,std::numeric_limits<float>::quiet_NaN(),0,false,0)==dx::FootMaterial::Paving);
 for(int v=0;v<5;v++)assert(dx::groundMaterial(w,0,0,true,v)==(v==1||v==3?dx::FootMaterial::Tile:dx::FootMaterial::Wood));
 std::vector<int16_t> reference,whole(22050*2),parts(whole.size());uint64_t steps=0;
 for(auto m:{dx::FootMaterial::Asphalt,dx::FootMaterial::Paving,dx::FootMaterial::Grass,dx::FootMaterial::Wood,dx::FootMaterial::Tile}){
  dx::AudioEngine a,b;a.control.material=b.control.material=m;a.control.moving=b.control.moving=true;a.control.speed=b.control.speed=4;
  a.render(whole.data(),whole.size());size_t pos=0;while(pos<parts.size()){size_t n=std::min(size_t(317),parts.size()-pos);b.render(parts.data()+pos,n);pos+=n;}
  assert(whole==parts&&!silent(whole));limits(whole);if(reference.empty()){reference=whole;steps=a.footsteps;}else{assert(reference!=whole&&steps==a.footsteps);}
 }
 dx::LandingState landing;dx::Physics physics;dx::Player p;physics.jump(p);int hits=0;
 for(int i=0;i<200;i++){auto before=p;physics.update(p,0,0,.01f);if(landing.update(before,p,.01,true))hits++;}
 assert(hits==1&&landing.serial==1&&landing.strength>0&&landing.strength<=1);
 auto serial=landing.serial;assert(!landing.update(p,p,.01,true)&&landing.serial==serial);landing.reset();assert(landing.strength==0&&landing.serial!=serial);
 dx::Player before,after;before.grounded=false;before.vy=-.1f;assert(!landing.update(before,after,.01,true));before.vy=-5;assert(!landing.update(before,after,.01,false));assert(!landing.update(before,after,0,true));assert(landing.update(before,after,.01,true));
 dx::AudioEngine a,b;a.control.landing=b.control.landing=1;a.control.landingStrength=b.control.landingStrength=.8f;
 a.render(whole.data(),whole.size());size_t pos=0;while(pos<parts.size()){size_t n=std::min(size_t(73),parts.size()-pos);b.render(parts.data()+pos,n);pos+=n;}
 assert(whole==parts&&!silent(whole)&&a.landings==1&&b.landings==1);limits(whole);a.render(parts.data(),parts.size());assert(silent(parts));
 for(int mode=0;mode<2;mode++){dx::AudioEngine e;e.control.landing=1;e.control.landingStrength=1;e.control.paused=mode==0;e.control.enabled=mode!=1;e.render(parts.data(),parts.size());assert(silent(parts));e.control.paused=false;e.control.enabled=true;e.render(parts.data(),parts.size());assert(silent(parts));}
 dx::AudioEngine e;e.control.landing=1;e.control.landingStrength=1;e.render(parts.data(),100);e.control.landing=2;e.control.landingStrength=0;e.render(parts.data(),parts.size());assert(silent(parts));
 e.control.landing=3;e.control.landingStrength=100;e.control.material=dx::FootMaterial::Tile;e.control.moving=true;e.control.speed=12;e.control.rain=e.control.wind=e.control.volume=1;e.render(parts.data(),parts.size());limits(parts);
 std::cout<<"Pasos: 5 materiales/cadencia/bloques PCM, clasificación exterior/5 salas, salto con un aterrizaje, umbral, pausa/silencio/reset y límites correctos\n";
}
