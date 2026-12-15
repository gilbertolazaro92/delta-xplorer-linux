#include "../src/weather.hpp"
#include <cassert>
#include <iostream>
#include <limits>
int main(){
 dx::Weather w=dx::Weather::Clear;
 for(int n=0;n<5;n++){w=dx::nextWeather(w);}
 assert(w==dx::Weather::Clear);
 for(auto name:{"despejado","lluvia","nieve","niebla","tormenta"}){assert(dx::parseWeather(name,w));assert(dx::weatherName(w)[0]);}
 auto before=w;assert(!dx::parseWeather("lluvia fuerte",w)&&w==before);
 size_t checked=0;
 for(auto mode:{dx::Weather::Clear,dx::Weather::Rain,dx::Weather::Snow,dx::Weather::Fog,dx::Weather::Storm})for(int quality=0;quality<2;quality++){
  auto a=dx::atmosphere(mode,quality);assert(a.particles>=0&&a.particles<=240);assert(a.visibility>=30&&a.visibility<=100);assert(a.tint>=.5&&a.tint<=1);
  if(mode==dx::Weather::Clear||mode==dx::Weather::Fog)assert(a.particles==0);
  for(double time:{0.,.1,119.999,120.,3600.,86400.})for(int i=0;i<a.particles;i++){
   auto p=dx::weatherDrop(mode,i,time,137.25f,1.65f,-219.5f),q=dx::weatherDrop(mode,i,time,137.25f,1.65f,-219.5f);
   assert(std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z));assert(p.x==q.x&&p.y==q.y&&p.z==q.z);
   assert(p.x>=123.249f&&p.x<=151.251f&&p.z>=-233.501f&&p.z<=-205.499f&&p.y>=-2.351f&&p.y<=13.651f);
   assert(mode==dx::Weather::Snow?p.length==0:p.length>0);checked++;
  }
 }
 auto p=dx::weatherDrop(dx::Weather::Rain,7,120.,0,0,0),q=dx::weatherDrop(dx::Weather::Rain,7,120.001,0,0,0);assert(std::abs(p.y-q.y)<.02f);
 dx::WeatherState state;assert(state.valid());state.select(dx::Weather::Rain);
 auto start=state.view(1);assert(start.particles==0&&std::abs(start.visibility-100)<1e-5);
 state.advance(2,123);auto halfway=state.view(1);assert(std::abs(halfway.visibility-90)<1e-4&&halfway.particles==90);
 auto weights=state.weights();state.select(dx::Weather::Snow);auto unchanged=state.weights();for(int i=0;i<5;i++)assert(std::abs(weights[i]-unchanged[i])<1e-12);
 state.advance(4,123);assert(state.view(1).particles==140&&state.valid());
 for(int n=0;n<1000;n++){state.manualNext();state.advance(.013,123);assert(state.valid());auto a=state.view(1);assert(a.particles>=0&&a.particles<=240&&a.visibility>=31.19f&&a.visibility<=100.001f);}
 dx::WeatherState fast,small;fast.automatic=small.automatic=true;fast.advance(905.5,723);
 for(int i=0;i<9055;i++)small.advance(.1,723);
 assert(fast.sequence==10&&small.sequence==10&&fast.mode==small.mode&&std::abs(fast.elapsed-small.elapsed)<1e-7);
 for(int i=0;i<5;i++)assert(std::abs(fast.weights()[i]-small.weights()[i])<1e-7);
 for(uint32_t key=0;key<100;key++){dx::WeatherState sample;sample.automatic=true;for(int n=0;n<20;n++){auto previous=sample.mode;sample.advance(90,key);assert(sample.mode!=previous&&sample.valid());}}
 auto frozen=fast;fast.advance(0,723);assert(fast.time==frozen.time&&fast.elapsed==frozen.elapsed);
 fast.manualNext();assert(!fast.automatic&&fast.elapsed==0);fast.toggleAutomatic();assert(fast.automatic);
 for(double bad:{-1.,3601.,std::numeric_limits<double>::infinity(),std::numeric_limits<double>::quiet_NaN()}){bool rejected=false;try{fast.advance(bad,0);}catch(const std::exception&){rejected=true;}assert(rejected);}
 fast.from[0]=2;assert(!fast.valid());
 std::cout<<"Clima: cinco modos, presupuestos, parseo y "<<checked<<" partículas deterministas/acotadas, transición continua y secuencia automática correctas\n";
}
