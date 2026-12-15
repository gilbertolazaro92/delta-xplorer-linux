#ifndef DX_SOUNDSCAPE_HPP
#define DX_SOUNDSCAPE_HPP
#include "audio.hpp"
#include "weather.hpp"
#include "metro.hpp"
namespace dx {
inline AudioControl soundscape(const WeatherState&weather,bool indoors,bool grounded,float distance,double dt,bool paused,bool enabled,float volume){
 AudioControl c;c.enabled=enabled;c.paused=paused;c.indoors=indoors;c.volume=volume;
 c.speed=std::isfinite(dt)&&dt>0&&std::isfinite(distance)&&distance>=0?AudioEngine::bounded(float(distance/dt),0,12):0;
 c.moving=grounded&&c.speed>.15f;
 if(!indoors){auto w=weather.weights();c.rain=float(w[1]*.6+w[4]);c.wind=float(w[0]*.12+w[1]*.4+w[2]*.15+w[3]*.25+w[4]*.9);}
 return c;
}
// Call on the simulation thread; callback only receives this value snapshot.
inline void metroSoundscape(AudioControl&c,bool subway,float height,const MetroService&metro){
 c.station=c.train=c.trainSpeed=0;
 if(!subway||!c.indoors)return;
 c.station=AudioEngine::bounded(-height/2.4f,0,1);
 if(!metro.riding)return;
 c.moving=false;c.speed=0;c.train=1;
 if(!std::isfinite(metro.duration)||!std::isfinite(metro.elapsed)||metro.duration<=0)return;
 double ramp=std::min(2.,metro.duration*.2);
 c.trainSpeed=AudioEngine::bounded(float(std::min(metro.elapsed,metro.duration-metro.elapsed)/ramp),0,1);
}

}
#endif
