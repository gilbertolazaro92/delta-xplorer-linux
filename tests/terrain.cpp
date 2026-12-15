#include "../src/terrain_mesh.hpp"
#include <cassert>
#include <fstream>
#include <sstream>
#include <map>
#include <iostream>
#include <limits>
int main(){
 const char*seeds[]={"Habana","EM250","España🌆"};std::ifstream file("tests/terrain_reference.csv");assert(file);std::string line;int controls=0,samples=0,meshes=0;size_t triangles=0;
 while(std::getline(file,line)){
  if(line.empty()||line[0]=='#')continue;
  std::replace(line.begin(),line.end(),',',' ');std::istringstream row(line);char kind;int seed,n;row>>kind>>seed>>n;assert(row&&seed>=0&&seed<3);dx::Terrain terrain(seeds[seed],n);
  if(kind=='C'){int i;double expected;row>>i>>expected;assert(row&&i>=0&&i<16);assert(std::abs(terrain.controls()[i]-expected)<1e-12);controls++;}
  else if(kind=='P'){double x,z,base,height,river,city;row>>x>>z>>base>>height>>river>>city;assert(row);assert(std::abs(terrain.base(x,z)-base)<1e-8);assert(std::abs(terrain.height(x,z)-height)<1e-8);assert(std::abs(terrain.riverX(z)-river)<1e-8);assert(std::abs(terrain.cityHeight(x,z)-city)<1e-8);samples++;}
  else if(kind=='M'){
   size_t count,a,d,g;double expectedArea;row>>count>>a>>d>>g>>expectedArea;assert(row);auto mesh=dx::terrainMesh(terrain,seeds[seed]);assert(mesh.patches.size()==count&&mesh.vertices.size()==count*6);
   size_t materials[3]={0,0,0};double area=0;std::map<std::pair<float,float>,float> shared;
   for(size_t i=0;i<mesh.patches.size();i++){
    const auto&p=mesh.patches[i];materials[int(p.material)]++;area+=(p.x1-p.x0)*(p.z1-p.z0);assert(p.x1>p.x0&&p.z1>p.z0&&p.x1-p.x0<=20.001&&p.z1-p.z0<=20.001);
    for(int bi=0;bi<n;bi++)for(int bj=0;bj<n;bj++){dx::Rect block={-terrain.half()+bi*60+8,-terrain.half()+bj*60+8,44,44};assert(!dx::overlap({p.x0,p.z0,p.x1-p.x0,p.z1-p.z0},block));}
    for(int k=0;k<6;k++){const auto&v=mesh.vertices[i*6+k];assert(std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z));assert(std::abs(v.y-terrain.height(v.x,v.z))<1e-4);auto key=std::make_pair(v.x,v.z);auto old=shared.find(key);if(old!=shared.end())assert(std::abs(old->second-v.y)<1e-5);else shared[key]=v.y;}
    for(int t=0;t<2;t++){auto v=mesh.vertices[i*6+t*3],b=mesh.vertices[i*6+t*3+1],c=mesh.vertices[i*6+t*3+2];assert((double(b.z)-v.z)*(c.x-v.x)-(double(b.x)-v.x)*(c.z-v.z)>0);}
   }
   assert(materials[0]==a&&materials[1]==d&&materials[2]==g&&std::abs(area-expectedArea)<1e-6);triangles+=mesh.patches.size()*2;meshes++;
   if(seed==0&&n==6)std::cout<<"Relieve Habana: "<<count<<" parches, "<<mesh.vertices.size()/3<<" triángulos, "<<mesh.vertices.size()*sizeof(dx::Vertex)<<" bytes de vértices (módulo aún no activado)\n";
  }else assert(false);
 }
 for(int n:{2,3,6,7,12}){dx::Terrain t("Continuidad",n);for(int z=-180;z<=180;z+=9){double x=t.riverX(z);assert(std::abs(t.base(x,z)-t.height(x,z)-1.25)<1e-10);assert(std::abs(t.height(x+7,z)-t.base(x+7,z))<1e-9);assert(std::abs(t.height(x+7-1e-5,z)-t.height(x+7+1e-5,z))<.001);}
  for(int i=0;i<n;i++)for(int j=0;j<n;j++){double x=-t.half()+60*(i+.5),z=-t.half()+60*(j+.5);assert(std::abs(t.cityHeight(x,z)-t.blockElevation(i,j)-.18)<1e-10);}
 }
 std::array<double,16> flat={{0}};dx::Terrain zero(flat,6);assert(zero.base(0,0)==0&&zero.base(700,700)>0);
 for(int n:{-1,0,1,13}){bool rejected=false;try{dx::Terrain t("error",n);}catch(const std::exception&){rejected=true;}assert(rejected);}
 for(double x:{std::numeric_limits<double>::quiet_NaN(),std::numeric_limits<double>::infinity(),10001.}){bool rejected=false;try{zero.height(x,0);}catch(const std::exception&){rejected=true;}assert(rejected);}
 for(double bad:{-1.01,1.01,std::numeric_limits<double>::quiet_NaN()}){auto values=flat;values[3]=bad;bool rejected=false;try{dx::Terrain t(values,6);}catch(const std::exception&){rejected=true;}assert(rejected);}
 bool badBlock=false;try{zero.blockElevation(6,0);}catch(const std::exception&){badBlock=true;}assert(badBlock);
 assert(controls==144&&meshes==9&&samples>1000);
 std::cout<<"Relieve/río: "<<controls<<" controles, "<<samples<<" alturas y "<<meshes<<" mallas contra JS; "<<triangles<<" triángulos revisados, bordes/cauce/terrazas/áreas/materiales/orientación y errores correctos\n";
}
