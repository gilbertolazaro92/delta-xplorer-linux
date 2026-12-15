#include "../src/soundscape.hpp"
#include <cassert>
#include <vector>
#include <limits>
#include <iostream>
static bool silent(const std::vector<int16_t>&v){for(auto s:v)if(s)return false;return true;}
static void limits(const std::vector<int16_t>&v){for(auto s:v)assert(std::abs(int(s))<=26214);}
int main(){
 dx::AudioControl c;c.indoors=true;dx::MetroService m;
 dx::metroSoundscape(c,true,0,m);assert(c.station==0&&c.train==0);
 dx::metroSoundscape(c,true,-1.2f,m);assert(c.station==.5f);
 dx::metroSoundscape(c,true,-2.4f,m);assert(c.station==1&&c.train==0);
 assert(m.board(0,-2.4f,-5,180,6));c.moving=true;c.speed=4;
 dx::metroSoundscape(c,true,-2.4f,m);assert(c.train==1&&c.trainSpeed==0&&!c.moving&&c.speed==0);
 m.duration=20;m.elapsed=1;dx::metroSoundscape(c,true,-2.4f,m);assert(c.trainSpeed==.5f);
 m.elapsed=m.duration/2;dx::metroSoundscape(c,true,-2.4f,m);assert(c.trainSpeed==1);
 m.elapsed=m.duration-1;dx::metroSoundscape(c,true,-2.4f,m);assert(c.trainSpeed==.5f);
 m.elapsed=m.duration;dx::metroSoundscape(c,true,-2.4f,m);assert(c.trainSpeed==0);
 m.update(0,false);dx::metroSoundscape(c,true,-2.4f,m);assert(c.train==0&&c.station==1);
 dx::metroSoundscape(c,false,-2.4f,m);assert(c.station==0&&c.train==0&&c.trainSpeed==0);
 m.riding=true;m.duration=std::numeric_limits<double>::quiet_NaN();dx::metroSoundscape(c,true,-2.4f,m);assert(c.trainSpeed==0);
 std::vector<int16_t>a(22050*3),b(a.size());
 dx::AudioEngine whole,parts;whole.control.indoors=parts.control.indoors=true;
 whole.control.station=parts.control.station=1;whole.control.train=parts.control.train=1;whole.control.trainSpeed=parts.control.trainSpeed=1;
 whole.render(a.data(),a.size());size_t pos=0;while(pos<b.size()){size_t n=std::min(size_t(317),b.size()-pos);parts.render(b.data()+pos,n);pos+=n;}
 assert(a==b&&!silent(a)&&whole.footsteps==0);limits(a);
 dx::AudioEngine station;station.control.indoors=true;station.control.station=1;station.render(b.data(),b.size());assert(!silent(b)&&a!=b);limits(b);
 dx::AudioEngine outside;outside.control.station=outside.control.train=outside.control.trainSpeed=1;outside.render(b.data(),b.size());assert(silent(b));
 for(int mode=0;mode<3;mode++){
  whole.control.paused=mode==0;whole.control.enabled=mode!=1;whole.control.volume=mode==2?0:.35f;whole.render(b.data(),b.size());
  // Volume smoothing needs a tail; pause and mute are immediate.
  if(mode==2){whole.render(b.data(),b.size());}assert(silent(b));
 }
 whole.control=dx::AudioControl();whole.control.indoors=true;whole.control.station=whole.control.train=whole.control.trainSpeed=100;whole.control.volume=1;whole.control.moving=true;whole.control.speed=12;
 whole.render(b.data(),b.size());assert(!silent(b));limits(b);
 whole.control.station=whole.control.train=whole.control.trainSpeed=std::numeric_limits<float>::quiet_NaN();whole.control.moving=false;
 whole.render(b.data(),b.size());whole.render(b.data(),b.size());assert(silent(b));
 dx::AudioEngine fading;fading.control.indoors=true;fading.control.train=fading.control.station=fading.control.trainSpeed=1;fading.render(b.data(),b.size());
 fading.control.indoors=false;fading.control.train=fading.control.station=fading.control.trainSpeed=0;fading.render(b.data(),b.size());fading.render(b.data(),b.size());assert(silent(b));
 // One-shot serial survives callback splitting but does not repeat or queue under pause/mute.
 dx::AudioEngine bell;bell.control.indoors=true;bell.control.arrival=1;bell.render(b.data(),b.size());assert(!silent(b));
 bell.render(b.data(),b.size());assert(silent(b));bell.control.arrival=2;bell.render(b.data(),b.size());assert(!silent(b));
 bell.control.paused=true;bell.control.arrival=3;bell.render(b.data(),b.size());assert(silent(b));bell.control.paused=false;bell.render(b.data(),b.size());assert(silent(b));
 bell.control.enabled=false;bell.control.arrival=4;bell.render(b.data(),b.size());bell.control.enabled=true;bell.render(b.data(),b.size());assert(silent(b));
 bell.control.arrival=0;bell.render(b.data(),b.size());assert(!silent(b)); // serial wrap/change
 dx::AudioEngine bellWhole,bellParts;bellWhole.control.indoors=bellParts.control.indoors=true;bellWhole.control.arrival=bellParts.control.arrival=1;
 bellWhole.render(a.data(),a.size());pos=0;while(pos<b.size()){size_t n=std::min(size_t(73),b.size()-pos);bellParts.render(b.data()+pos,n);pos+=n;}assert(a==b);
 std::cout<<"Audio metro: profundidad, aceleración/frenado, llegada, bloques equivalentes, mezcla PCM, exterior, pausa/silencio/volumen, datos inválidos y desvanecimiento correctos\n";
}
