#ifndef DX_THUNDER_HPP
#define DX_THUNDER_HPP
#include "weather.hpp"
namespace dx {
// Simulation-thread scheduler. No city RNG, wall clock, files, or queued events.
struct ThunderState {
 bool initialized=false;double previous=0;uint32_t key=0,serial=0;float strength=0;uint64_t events=0;
 static double eventTime(uint32_t seed,uint32_t slot){return double(slot)*18+3+(weatherHash(seed^(slot*0x9e3779b9u))%1000)/100.;}
 void reset(){initialized=false;strength=0;++serial;}
 bool update(const WeatherState&weather,uint32_t seed,bool indoors,bool paused,bool enabled){
  if(!weather.valid())throw std::runtime_error("Estado de trueno no válido");
  double now=weather.time;
  if(!initialized||seed!=key||now<previous||now-previous>1){if(initialized){strength=0;++serial;}previous=now;key=seed;initialized=true;return false;}
  double from=previous;previous=now;
  if(paused||indoors||!enabled||now<=from)return false;
  double storm=weather.weights()[4];if(storm<.2)return false;
  uint32_t first=uint32_t(from/18),last=uint32_t(now/18);
  for(uint32_t slot=first;slot<=last;slot++){
   double event=eventTime(seed,slot);
   if(event>from&&event<=now){strength=float(storm*(.45+.4*weatherUnit(seed^slot^0x7468756eu)));++serial;++events;return true;}
  }
  return false;
 }
};
}
#endif
