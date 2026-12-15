#include "../src/city_map.hpp"
#include "../src/weather.hpp"
#include "../src/metro.hpp"
#include <cassert>
#include <iostream>
#include <limits>
int main(){
 int layouts=0;
 for(int w:{0,1,39,120,320,640,800,1024,1920,std::numeric_limits<int>::max()})for(int h:{0,1,39,120,240,480,600,1080,std::numeric_limits<int>::max()})for(bool expanded:{false,true}){
  auto v=dx::cityMapViewport(w,h,expanded);assert(v.size>=0);
  if(v.size){assert(v.size>=40&&v.x>=0&&v.y>=0&&v.x+v.size<=w&&v.y+v.size<=h);if(expanded)assert(h-v.y-v.size>=140&&v.y>=40);}
  layouts++;
 }
 for(auto resolution:{std::pair<int,int>{640,480},{800,600},{1024,600}}){auto small=dx::cityMapViewport(resolution.first,resolution.second,false),large=dx::cityMapViewport(resolution.first,resolution.second,true);assert(large.size>small.size&&large.x>=148);}
 dx::CityMapState map;bool paused=false;
 assert(!map.toggle(true,paused)&&!map.open&&!paused);
 assert(map.toggle(false,paused)&&map.open&&paused&&map.canSelect(false,paused)&&!map.canSelect(true,paused));
 assert(!map.togglePause(paused)&&paused);assert(map.toggle(false,paused)&&!map.open&&!paused);
 paused=true;assert(map.toggle(false,paused));map.close(paused);assert(paused&&!map.open);
 paused=false;map.toggle(false,paused);map.loseFocus(paused);map.close(paused);assert(paused);
 assert(map.togglePause(paused)&&!paused);assert(map.canSelect(false,paused));
 map.loseFocus(paused);assert(paused&&!map.canSelect(false,paused));
 map.close(paused);assert(paused); // idempotent
 paused=false;map.toggle(false,paused);
 dx::WeatherState weather;weather.automatic=true;dx::MetroService metro;assert(metro.board(0,-2.4f,-5,180,6));
 for(int i=0;i<100;i++){if(!paused)weather.advance(.1,0);metro.update(.1,paused);}assert(weather.time==0&&metro.elapsed==0);
 map.close(paused);assert(!paused);weather.advance(.1,0);metro.update(.1,paused);assert(weather.time>.09&&metro.elapsed>.09);
 std::cout<<"Plano: "<<layouts<<" distribuciones, tamaños objetivo, apertura exterior, pausa previa/foco, selección, cierre idempotente y tiempo congelado correctos\n";
}
