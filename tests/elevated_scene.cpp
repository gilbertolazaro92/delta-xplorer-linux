#include "../src/elevated_scene.hpp"
#include <cassert>
#include <iostream>
static void contains(const dx::ViewBounds&b,const dx::Vertex&v){assert(v.x>=b.low.x&&v.x<=b.high.x&&v.y>=b.low.y&&v.y<=b.high.y&&v.z>=b.low.z&&v.z<=b.high.z);}
int main(){
 size_t cities=0,triangles=0,buildings=0,parks=0;for(const char*seed:{"Habana","EM250","España🌆"})for(int n:{2,6,12}){
  dx::World w;w.generate(seed,n);dx::CityElevation elevation(w);auto scene=dx::elevatedScene(w);assert(scene.doors==w.buildings.size()&&scene.stations==4);auto camera=dx::viewFrame(0,20,0,0,0,1.4,double(w.limit*3));auto visible=dx::elevatedVisibleRanges(scene,camera,true),day=dx::elevatedVisibleRanges(scene,camera,false);for(const auto&r:visible){const auto&buffer=r.layer==dx::ElevatedLayer::Water?scene.water:scene.opaque;assert(r.count&&r.count%3==0&&r.first+r.count<=buffer.size());}for(const auto&r:day)assert(r.first+r.count<=((r.layer==dx::ElevatedLayer::Water)?scene.water.size():scene.opaque.size()));size_t dayLights=0;for(const auto&s:scene.sectors)if(s.lightCount&&camera.visible(s.bounds))dayLights++;assert(visible.size()>=day.size()&&visible.size()-day.size()==dayLights);auto malformed=scene;malformed.sectors[0].first=std::numeric_limits<size_t>::max();bool rejected=false;try{dx::elevatedVisibleRanges(malformed,camera);}catch(const std::runtime_error&){rejected=true;}assert(rejected);malformed=scene;malformed.sectors[0].bounds.low.x=std::numeric_limits<double>::quiet_NaN();rejected=false;try{dx::elevatedVisibleRanges(malformed,camera);}catch(const std::runtime_error&){rejected=true;}assert(rejected);assert(scene.opaque.size()%3==0&&scene.water.size()%3==0&&scene.lights.size()%3==0);std::vector<unsigned char>covered(scene.opaque.size()),wet(scene.water.size()),lit(scene.lights.size());size_t index=0;
  for(const auto&sector:scene.sectors){
   const auto&v=sector.layer==dx::ElevatedLayer::Water?scene.water:scene.opaque;auto&used=sector.layer==dx::ElevatedLayer::Water?wet:covered;assert(sector.count&&sector.first+sector.count<=v.size()&&sector.count%3==0);for(size_t i=sector.first;i<sector.first+sector.count;i++){assert(used[i]++==0);contains(sector.bounds,v[i]);}
   assert(sector.lightFirst+sector.lightCount<=scene.lights.size());for(size_t i=sector.lightFirst;i<sector.lightFirst+sector.lightCount;i++){assert(lit[i]++==0);contains(sector.bounds,scene.lights[i]);}
   if(sector.layer==dx::ElevatedLayer::Building){
    auto source=dx::facadeMesh(w.buildings[index],w.volumes(w.buildings[index]));auto door=dx::facadeDoorMesh(dx::facadeDoor(w,index));assert(sector.count==source.faces.size()+door.size()&&sector.lightCount==source.lights.size());
    for(size_t i=0;i<source.faces.size();i++){auto a=scene.opaque[sector.first+i],b=source.faces[i];assert(a.x==b.x&&a.z==b.z&&a.r==b.r);assert(std::abs(a.y-b.y-elevation.buildingOffset(index))<1e-5);}
    for(size_t i=0;i<source.lights.size();i++)assert(std::abs(scene.lights[sector.lightFirst+i].y-source.lights[i].y-elevation.buildingOffset(index))<1e-5);
    index++;
   }
  }
  assert(index==w.buildings.size());
  size_t painted=0;double paintRange=0,paintMin=1e9,paintMax=-1e9;for(const auto&s:scene.sectors)if(s.layer==dx::ElevatedLayer::Ground)for(size_t i=s.first;i<s.first+s.count;i++){const auto&v=scene.opaque[i];if((std::abs(v.r-.82f)<1e-6&&std::abs(v.b-.24f)<1e-6)||(std::abs(v.r-.8f)<1e-6&&std::abs(v.b-.72f)<1e-6)){assert(std::abs(v.y-elevation.terrain().cityHeight(v.x,v.z)-.006)<2e-5);paintMin=std::min(paintMin,double(v.y));paintMax=std::max(paintMax,double(v.y));painted++;}}assert(painted>0);paintRange=paintMax-paintMin;assert(n==2||paintRange>0.05);
  for(auto value:covered)assert(value==1);
  for(auto value:wet)assert(value==1);
  for(auto value:lit)assert(value==1);
  for(const auto&v:scene.opaque)assert(std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z)&&v.r>=0&&v.r<=1&&v.g>=0&&v.g<=1&&v.b>=0&&v.b<=1);
  // No duplicate horizontal terrace underneath grass: total ground-colored cap area=44²-36² per park.
  double sidewalk=0,grass=0;for(const auto&s:scene.sectors)if(s.layer==dx::ElevatedLayer::Ground)for(size_t i=s.first;i<s.first+s.count;i+=3){const auto&a=scene.opaque[i];const auto&b=scene.opaque[i+1];const auto&c=scene.opaque[i+2];if(a.y!=b.y||a.y!=c.y)continue;double area=std::abs((double(b.x)-a.x)*(double(c.z)-a.z)-(double(b.z)-a.z)*(double(c.x)-a.x))/2;if(std::abs(a.r-.46)<1e-6&&std::abs(a.g-.45)<1e-6)sidewalk+=area;if(std::abs(a.r-.2)<1e-6&&std::abs(a.g-.36)<1e-6)grass+=area;}
  size_t parkCount=0;for(const auto&block:w.plan.blocks)if(block.zone=="parque")parkCount++;assert(scene.parks==parkCount);assert(std::abs(grass-parkCount*36.*36)<1e-4);assert(std::abs(sidewalk-(n*n*44.*44-parkCount*36.*36))<1e-4);
  triangles+=(scene.opaque.size()+scene.water.size()+scene.lights.size())/3;buildings+=w.buildings.size();parks+=scene.parks;cities++;
  if(n==6&&std::string(seed)=="Habana")std::cout<<"Escena Habana: "<<scene.sectors.size()<<" sectores, "<<(scene.opaque.size()+scene.water.size()+scene.lights.size())/3<<" triángulos, "<<(scene.opaque.size()+scene.water.size()+scene.lights.size())*sizeof(dx::Vertex)<<" bytes de vértices (no activada)\n";
 }
 assert(cities==9);std::cout<<"Escena elevada: "<<cities<<" ciudades, "<<buildings<<" edificios, "<<parks<<" parques, "<<triangles<<" triángulos; sectores/cotas/fachadas/luces/cobertura/capas correctos (sin prueba gráfica)\n";
}
