#include "../src/city_map.hpp"
#include "../src/navigation.hpp"
#include "../src/pedestrian_route.hpp"
#include <cassert>
#include <iostream>
#include <limits>
#include <cstring>
int main(){
 int samples=0;
 for(double scale:{1.,1.25,1.5,2.,3.})for(int w:{640,800,1024}){
  int h=w==640?480:600,dw=int(w*scale),dh=int(h*scale);auto v=dx::cityMapViewport(dw,dh,true);double top=double(dh)-v.y-v.size;
  for(int x=0;x<w;x+=7)for(int y=0;y<h;y+=11){
   dx::MapLocation out;out.x=123;out.z=456;double px=double(x)*dw/w,py=double(y)*dh/h;
   bool inside=px>=v.x&&px<v.x+v.size&&py>=top&&py<top+v.size;
   assert(dx::pickCityMap(x,y,w,h,dw,dh,180,out)==inside);
   if(inside){double ex=((px-v.x)/v.size*2-1)*180,ez=((py-top)/v.size*2-1)*180;assert(std::abs(out.x-ex)<1e-4&&std::abs(out.z-ez)<1e-4);}
   else assert(out.x==123&&out.z==456);
   samples++;
  }
 }
 dx::MapLocation out;out.x=123;out.z=456;
 assert(!dx::pickCityMap(-1,0,800,600,800,600,180,out));assert(!dx::pickCityMap(800,0,800,600,800,600,180,out));
 assert(!dx::pickCityMap(0,0,0,600,800,600,180,out));assert(!dx::pickCityMap(0,0,800,600,0,600,180,out));
 assert(!dx::pickCityMap(0,0,800,600,800,600,std::numeric_limits<double>::quiet_NaN(),out));
 assert(!dx::pickCityMap(0,0,800,600,800,600,-1,out));assert(out.x==123&&out.z==456);
 dx::World w;w.generate("Habana");dx::Navigation n;n.nextStation(w);auto label=n.label;
 assert(!n.point(w,std::numeric_limits<float>::quiet_NaN(),0)&&n.label==label&&n.access);
 assert(!n.point(w,float(w.limit+1),0)&&n.label==label);
 const auto&b=w.buildings.front();assert(!n.point(w,b.x+b.w/2,b.z+b.d/2)&&n.label==label);
 assert(n.point(w,0,-24)&&n.active&&!n.access&&n.station==-1&&n.x==0&&n.z==-24);
 dx::PedestrianRoute route;assert(route.plan(w,{0,0},{n.x,n.z})&&route.found);
 assert(dx::navigationReading(n.x,n.z,0,n.x,n.z).arrived);assert(!std::strcmp(dx::navigationDirection(dx::navigationReading(n.x,n.z,0,n.x,n.z),n.access),"Destino alcanzado"));
 n.nextStation(w);assert(n.access&&n.station==0);assert(n.point(w,0,-24));assert(n.nearestEntrance(w,0,0)&&n.access);n.clear();assert(n.access&&!n.active);
 std::cout<<"Selección en plano: "<<samples<<" píxeles lógicos a escalas 1x/1,25x/1,5x/2x/3x, límites, salida intacta, rechazo de colisiones y ruta a punto libre correctos\n";
}
