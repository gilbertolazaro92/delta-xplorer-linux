#include "../src/city_style.hpp"
#include <cassert>
#include <iostream>
int main(){
 int visiblePoints=0;
 for(float yaw:{0.f,45.f,90.f,180.f})for(float pitch:{-45.f,-30.f,0.f,30.f,45.f})for(float aspect:{1.f,4.f/3,16.f/9})for(float cx:{-60.f,-30.f,0.f,30.f,60.f})for(float cz:{-60.f,-30.f,0.f,30.f,60.f})for(float h:{6.4f,16.f,64.f}){
  float radius=10,ya=yaw*.01745329252f,pa=pitch*.01745329252f;
  bool result=dx::visibleSector(cx,cz,radius,h,yaw,pitch,aspect,150);
  for(float x:{cx-7,cx,cx+7})for(float z:{cz-7,cz,cz+7})for(float y:{0.f,h/2,h}){
   float side=x*std::cos(ya)+z*std::sin(ya),f=x*std::sin(ya)-z*std::cos(ya),up=(y-1.65f)*std::cos(pa)+f*std::sin(pa),depth=f*std::cos(pa)-(y-1.65f)*std::sin(pa);
   if(depth>.1f&&std::abs(side)<depth*.57735027f*aspect&&std::abs(up)<depth*.57735027f){visiblePoints++;assert(result);}
  }
 }
 assert(!dx::visibleSector(0,50,1,6,0,0,1.33f,100));assert(dx::visibleSector(0,-50,1,6,0,0,1.33f,100));assert(!dx::visibleSector(0,-200,1,6,0,0,1.33f,100));
 auto day=dx::sky(12),night=dx::sky(0);assert(day.ambient>night.ambient&&night.ambient>=0);for(int h=0;h<24;h++){auto s=dx::sky(h);assert(s.r>=0&&s.r<=1&&s.ambient>=0&&s.ambient<=1);}
 std::cout<<"Visibilidad: "<<visiblePoints<<" puntos proyectados dentro de cámara sin falsos descartes; cielo válido\n";
}
