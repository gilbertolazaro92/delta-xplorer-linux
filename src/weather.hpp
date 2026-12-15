#ifndef DX_WEATHER_HPP
#define DX_WEATHER_HPP
#include <cmath>
#include <algorithm>
#include <string>
#include <cstdint>
#include <array>
#include <stdexcept>
namespace dx {
enum class Weather {Clear,Rain,Snow,Fog,Storm};
inline const char* weatherName(Weather w){switch(w){case Weather::Rain:return "Lluvia";case Weather::Snow:return "Nieve";case Weather::Fog:return "Niebla";case Weather::Storm:return "Tormenta";default:return "Despejado";}}
inline bool parseWeather(const std::string&s,Weather&w){if(s=="despejado")w=Weather::Clear;else if(s=="lluvia")w=Weather::Rain;else if(s=="nieve")w=Weather::Snow;else if(s=="niebla")w=Weather::Fog;else if(s=="tormenta")w=Weather::Storm;else return false;return true;}
inline Weather nextWeather(Weather w){return Weather((int(w)+1)%5);}
struct Atmosphere {float visibility,tint;int particles;};
inline Atmosphere atmosphere(Weather w,int quality){float distance=quality?100.f:65.f;switch(w){case Weather::Rain:return {distance*.8f,.78f,quality?180:80};case Weather::Snow:return {distance*.75f,.9f,quality?140:60};case Weather::Fog:return {distance*.48f,.82f,0};case Weather::Storm:return {distance*.6f,.58f,quality?240:100};default:return {distance,1,0};}}
inline uint32_t weatherHash(uint32_t n){n^=n>>16;n*=0x7feb352du;n^=n>>15;n*=0x846ca68bu;n^=n>>16;return n;}
// Four-second interpolation keeps interrupted manual changes continuous.
struct WeatherState {
 Weather mode=Weather::Clear;bool automatic=false;
 double time=0,elapsed=0,age=4;uint32_t sequence=0;
 std::array<double,5> from={{1,0,0,0,0}};
 std::array<double,5> weights()const{
  double t=std::max(0.,std::min(1.,age/4));t=t*t*(3-2*t);
  auto out=from;for(int i=0;i<5;i++)out[i]=from[i]*(1-t)+(i==int(mode)?t:0);return out;
 }
 void select(Weather next){from=weights();mode=next;age=0;}
 void manualNext(){select(nextWeather(mode));automatic=false;elapsed=0;}
 void toggleAutomatic(){automatic=!automatic;elapsed=0;}
 void advance(double dt,uint32_t key){
  if(!std::isfinite(dt)||dt<0||dt>3600)throw std::runtime_error("Paso meteorológico no válido");
  time=std::min(1.e9,time+dt);
  while(dt>0){double step=automatic?std::min(dt,90-elapsed):dt;age=std::min(4.,age+step);if(automatic)elapsed+=step;dt-=step;
   if(automatic&&elapsed>=90){elapsed=0;++sequence;unsigned offset=1+weatherHash(key^sequence)%4;select(Weather((unsigned(mode)+offset)%5));}
  }
 }
 Atmosphere view(int quality)const{
  auto w=weights();double visibility=0,tint=0;int count=0;
  for(int i=0;i<5;i++){auto a=atmosphere(Weather(i),quality);visibility+=a.visibility*w[i];tint+=a.tint*w[i];count+=int(a.particles*w[i]);}
  return {float(visibility),float(tint),count};
 }
 bool valid()const{
  if(int(mode)<0||int(mode)>4||!std::isfinite(time)||time<0||time>1.e9||!std::isfinite(elapsed)||elapsed<0||elapsed>=90||!std::isfinite(age)||age<0||age>4)return false;
  double total=0;for(double v:from){if(!std::isfinite(v)||v<0||v>1)return false;total+=v;}return std::abs(total-1)<1.e-8;
 }
};
struct Drop {float x,y,z,length;};
inline float weatherUnit(uint32_t n){return float(weatherHash(n)&0xffffff)/16777216.f;}
inline double weatherWrap(double x,double size){return x-std::floor(x/size)*size;}
// Analytic particles: no allocations, no city RNG, no accumulation of frame errors.
// World-space lattice follows the camera by wrapping, rather than rotating with it.
inline Drop weatherDrop(Weather mode,unsigned index,double time,float eyeX,float eyeY,float eyeZ){
 double t=std::max(0.,time);bool snow=mode==Weather::Snow;
 float wind=snow?.18f:mode==Weather::Storm?2.4f:.65f,speed=snow?.65f:mode==Weather::Storm?16.f:11.f;
 float a=weatherUnit(index*3+1),b=weatherUnit(index*3+2),c=weatherUnit(index*3+3);
 double x=a*28+wind*t,z=b*28,y=c*16-speed*t;
 if(snow)x+=std::sin(t*.8f+b*6.28f)*.4f;
 return {float(eyeX+weatherWrap(x-eyeX+14,28)-14),float(eyeY+weatherWrap(y,16)-4),float(eyeZ+weatherWrap(z-eyeZ+14,28)-14),snow?0.f:mode==Weather::Storm?.85f:.55f};
}
}
#endif
