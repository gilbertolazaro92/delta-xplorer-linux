#include "../src/thunder.hpp"
#include "../src/audio.hpp"
#include <cassert>
#include <vector>
#include <iostream>
#include <limits>
static bool silent(const std::vector<int16_t>&v){for(auto x:v)if(x)return false;return true;}
static void limit(const std::vector<int16_t>&v){for(auto x:v)assert(std::abs(int(x))<=26214);}
static std::vector<float> schedule(double dt){
 dx::ThunderState s;dx::WeatherState w;w.mode=dx::Weather::Storm;s.update(w,123,false,false,true);std::vector<float> result;
 for(int i=0;i<int(180/dt);i++){w.advance(dt,0);if(s.update(w,123,false,false,true))result.push_back(s.strength);}assert(s.events==10);return result;
}
int main(){
 assert(schedule(.1)==schedule(.05));
 for(uint32_t seed:{0u,1u,123u,0xffffffffu})for(uint32_t slot=0;slot<20;slot++){
  double event=dx::ThunderState::eventTime(seed,slot);assert(event>=slot*18+3&&event<slot*18+13);
  for(int suppression=0;suppression<4;suppression++){
   dx::ThunderState s;dx::WeatherState w;w.mode=dx::Weather::Storm;w.time=event-.01;s.update(w,seed,false,false,true);w.time=event+.01;
   bool fired=s.update(w,seed,suppression==1,suppression==2,suppression!=3);assert(fired==(suppression==0));assert(s.events==uint64_t(suppression==0));
   auto serial=s.serial;w.time+=.1;assert(!s.update(w,seed,false,false,true)&&s.serial==serial);
   s.reset();assert(s.serial!=serial&&s.strength==0);assert(!s.update(w,seed,false,false,true));
  }
 }
 dx::ThunderState s;dx::WeatherState w;w.mode=dx::Weather::Clear;w.time=0;s.update(w,1,false,false,true);
 for(int i=0;i<1000;i++){w.advance(.1,0);assert(!s.update(w,1,false,false,true));}
 w.mode=dx::Weather::Storm;w.time=0;assert(!s.update(w,1,false,false,true));w.time=100;assert(!s.update(w,1,false,false,true)&&s.strength==0);assert(!s.update(w,2,false,false,true));
 w.time=std::numeric_limits<double>::quiet_NaN();bool rejected=false;try{s.update(w,2,false,false,true);}catch(const std::exception&){rejected=true;}assert(rejected);
 std::vector<int16_t>a(22050*5),b(a.size());dx::AudioEngine whole,parts;
 whole.control.thunder=parts.control.thunder=1;whole.control.thunderStrength=parts.control.thunderStrength=.8f;
 whole.render(a.data(),a.size());size_t pos=0;while(pos<b.size()){size_t n=std::min(size_t(317),b.size()-pos);parts.render(b.data()+pos,n);pos+=n;}assert(a==b&&!silent(a)&&whole.thunderStarts==1&&parts.thunderStarts==1);limit(a);
 whole.render(b.data(),b.size());assert(silent(b)); // same serial does not retrigger
 whole.control.thunder=2;whole.render(b.data(),b.size());assert(!silent(b));
 for(int mode=0;mode<3;mode++){
  dx::AudioEngine e;e.control.thunder=1;e.control.thunderStrength=1;e.control.paused=mode==0;e.control.enabled=mode!=1;e.control.indoors=mode==2;e.render(b.data(),b.size());assert(silent(b));
  e.control.paused=false;e.control.enabled=true;e.control.indoors=false;e.render(b.data(),b.size());assert(silent(b));
 }
 dx::AudioEngine e;e.control.thunder=1;e.control.thunderStrength=std::numeric_limits<float>::quiet_NaN();e.render(b.data(),b.size());assert(silent(b));
 e.control.thunder=2;e.control.thunderStrength=100;e.control.rain=e.control.wind=1;e.control.moving=true;e.control.speed=12;e.control.volume=1;e.render(b.data(),b.size());limit(b);
 e.control=dx::AudioControl();e.control.thunder=3;e.control.thunderStrength=1;e.render(b.data(),100);e.control.thunder=4;e.control.thunderStrength=0;e.render(b.data(),b.size());assert(silent(b));
 std::cout<<"Truenos: programación determinista, 320 cruces/supresiones, pausa/interior/silencio, saltos/carga, bloques PCM equivalentes, evento único, cola y límites correctos\n";
}
