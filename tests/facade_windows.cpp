#include "../src/facade_windows.hpp"
#include "../src/world.hpp"
#include <cassert>
#include <set>
#include <tuple>
#include <iostream>
#include <limits>
static void panelCheck(const dx::Panel&p){
 auto windows=dx::facadeWindows(p);assert(windows.size()<=200);
 for(const auto&w:windows){assert(w.u>=p.u-1e-4&&w.u+w.w<=p.u+p.w+1e-4);assert(w.v>=p.v+.0199&&w.v+w.h<=p.v+p.h-.1999);assert(w.v>=3&&w.w>0&&w.w<=.90001f&&w.h==1.25f);}
 for(size_t i=0;i<windows.size();i++)for(size_t j=i+1;j<windows.size();j++){auto a=windows[i],b=windows[j];assert(!(a.u<b.u+b.w-1e-5&&a.u+a.w>b.u+1e-5&&a.v<b.v+b.h-1e-5&&a.v+a.h>b.v+1e-5));}
}
int main(){
 for(float h:{6.4f,16.f,25.6f,54.4f,108.8f,128.f})for(float width:{.3f,3.f,8.f,20.f})for(int side=0;side<4;side++){
  dx::Panel p={side,0,-12,0,width,h};panelCheck(p);if(h>40){bool upper=false;for(const auto&w:dx::facadeWindows(p))if(w.v>28)upper=true;assert(upper);}
 }
 for(float bottom:{3.2f,14.4f,32.f})panelCheck({0,0,-3,bottom,9,16});
 assert(dx::facadeWindows({4,0,-5,-5,10,10}).empty());
 for(int h=6;h<=108;h+=3){
  dx::Volume v(-5,-5,10,10,float(h),8);auto mesh=dx::octagonDetails(v);assert(mesh.windows>0&&mesh.faces.size()==48+mesh.windows*6&&mesh.lights.size()%6==0);
  std::set<std::tuple<float,float,float>> positions;
  for(const auto&p:mesh.faces){assert(std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z)&&p.y>=3&&p.y<=v.h+.001);assert(!dx::footprintContains(v,p.x,p.z));positions.insert(std::make_tuple(p.x,p.y,p.z));}
  for(size_t i=0;i<mesh.faces.size();i+=3){auto a=mesh.faces[i],b=mesh.faces[i+1],c=mesh.faces[i+2];double nx=(b.y-a.y)*(c.z-a.z)-(b.z-a.z)*(c.y-a.y),nz=(b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);assert(nx*(a.x+b.x+c.x)+nz*(a.z+b.z+c.z)>0);}
  for(const auto&p:mesh.lights)assert(positions.count(std::make_tuple(p.x,p.y,p.z))&&p.r==1&&std::abs(p.g-.8f)<1e-6&&std::abs(p.b-.38f)<1e-6);
 }
 size_t total=0,standardWindows=0,standardLights=0,octagons=0,standardOld=0,standardBands=0;
 for(const char*seed:{"Habana","EM250","Ventanas"}){
  dx::World w;w.generate(seed);
  size_t windows=0,lights=0,old=0,bands=0;
  for(size_t i=0;i<w.buildings.size();i++){
   const auto&volumes=w.geometry[i];
   if(volumes.size()==1&&volumes[0].sides==8){auto d=dx::octagonDetails(volumes[0]);windows+=d.windows;lights+=d.lights.size()/6;octagons++;bands+=8;}
   else for(const auto&p:dx::exposedPanels(volumes))if(p.side!=4){panelCheck(p);for(const auto&win:dx::facadeWindows(p)){windows++;if(win.v<28)old++;if(win.lit)lights++;}}
  }
  total+=windows;if(w.seed=="Habana"){standardWindows=windows;standardLights=lights;standardOld=old;standardBands=bands;}
  assert(w.audit());
 }
 for(float bad:{0.f,-1.f,std::numeric_limits<float>::quiet_NaN()}){bool rejected=false;try{dx::facadeWindows({0,0,0,0,1,bad});}catch(const std::exception&){rejected=true;}assert(rejected);}
 bool rejected=false;try{dx::octagonDetails(dx::Volume(0,0,5,5,10,4));}catch(const std::exception&){rejected=true;}assert(rejected);
 std::cout<<"Ventanas: "<<total<<" en tres ciudades, "<<octagons<<" octágonos; rejilla/alturas/fragmentos, separación puertas, winding y luces correctos\n";
 std::cout<<"Incremento estándar frente a ocho filas y octágonos sin ventanas: "<<(standardWindows-standardOld+standardBands)*2<<" triángulos diurnos, "<<(standardWindows-standardOld+standardBands)*6*sizeof(dx::Vertex)<<" bytes de vértices diurnos\n";
 std::cout<<"Habana estándar: "<<standardWindows<<" ventanas ("<<standardWindows*2<<" triángulos), "<<standardLights<<" iluminables ("<<standardLights*2<<" triángulos adicionales nocturnos)\n";
}
