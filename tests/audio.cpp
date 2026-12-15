#include "../src/soundscape.hpp"
#include <cassert>
#include <vector>
#include <limits>
#include <iostream>
static bool silent(const std::vector<int16_t>&v){for(auto s:v)if(s)return false;return true;}
int main(){
 std::vector<int16_t> buffer(22050);
 dx::AudioEngine engine;engine.render(nullptr,0);engine.control.rain=1;engine.control.wind=1;engine.render(buffer.data(),buffer.size());assert(!silent(buffer));
 for(auto s:buffer)assert(std::abs(int(s))<=26214);
 engine.control.paused=true;engine.render(buffer.data(),buffer.size());assert(silent(buffer));
 engine.control.paused=false;engine.control.enabled=false;engine.render(buffer.data(),buffer.size());assert(silent(buffer));
 engine.control.enabled=true;engine.control.indoors=true;engine.render(buffer.data(),buffer.size());assert(silent(buffer));
 dx::AudioEngine whole,parts;whole.control.moving=parts.control.moving=true;whole.control.speed=parts.control.speed=4;whole.control.rain=parts.control.rain=.6f;
 std::vector<int16_t> a(22050*3),b(a.size());whole.render(a.data(),a.size());
 size_t offset=0;while(offset<b.size()){size_t count=std::min(size_t(317),b.size()-offset);parts.render(b.data()+offset,count);offset+=count;}
 assert(whole.renderedSamples==a.size()&&parts.renderedSamples==a.size()&&whole.callbacks==1&&parts.callbacks>1);
 assert(a==b&&!silent(a)&&whole.footsteps==parts.footsteps&&whole.footsteps>=6&&whole.footsteps<=7);
 dx::AudioEngine running;running.control.moving=true;running.control.speed=8;running.render(a.data(),a.size());assert(running.footsteps>whole.footsteps);
 running.control.moving=false;auto steps=running.footsteps;running.render(buffer.data(),buffer.size());assert(running.footsteps==steps);
 dx::AudioEngine corrupt;corrupt.control.volume=std::numeric_limits<float>::quiet_NaN();corrupt.control.rain=std::numeric_limits<float>::infinity();corrupt.render(buffer.data(),buffer.size());assert(silent(buffer));
 corrupt.control.volume=100;corrupt.control.speed=100;corrupt.control.rain=100;corrupt.control.wind=100;corrupt.control.moving=true;corrupt.render(buffer.data(),buffer.size());for(auto s:buffer)assert(std::abs(int(s))<=26214);
 dx::WeatherState weather;weather.mode=dx::Weather::Storm;
 auto c=dx::soundscape(weather,false,true,.4f,.1,false,true,.35f);assert(c.moving&&c.speed==4&&c.rain==1&&c.wind>.8f);
 c=dx::soundscape(weather,false,false,.4f,.1,false,true,.35f);assert(!c.moving);
 c=dx::soundscape(weather,true,true,0,.1,false,true,.35f);assert(!c.moving&&c.rain==0&&c.wind==0);
 c=dx::soundscape(weather,false,true,0,.1,false,true,.35f);assert(!c.moving);
 c=dx::soundscape(weather,false,true,1,0,false,true,.35f);assert(!c.moving);
 weather.select(dx::Weather::Clear);weather.advance(2,0);c=dx::soundscape(weather,false,true,0,.1,false,true,.35f);assert(std::abs(c.rain-.5f)<1e-5f);
 std::cout<<"Audio: silencio/pausa/interiores, bloques equivalentes, pasos/marcha/carrera, límites PCM, datos inválidos y mezcla meteorológica correctos\n";
}
