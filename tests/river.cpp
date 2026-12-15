#include "../src/river.hpp"
#include <cassert>
#include <fstream>
#include <sstream>
#include <map>
#include <memory>
#include <iostream>
#include <limits>
static void near(double a,double b,double epsilon=1e-8){assert(std::abs(a-b)<epsilon);}
struct Fixture {dx::Terrain terrain;dx::River river;dx::RiverMesh mesh;Fixture(const std::string&seed,int n):terrain(seed,n),river(terrain),mesh(dx::riverMesh(river)){} };
int main(){
 const char*seeds[]={"Habana","EM250","España🌆"};std::map<std::pair<int,int>,std::unique_ptr<Fixture>> fixtures;
 std::ifstream file("tests/river_reference.csv");assert(file);std::string line;int records=0,supports=0,sets=0;
 while(std::getline(file,line)){
  if(line.empty()||line[0]=='#')continue;
  std::replace(line.begin(),line.end(),',',' ');std::istringstream row(line);char kind;int seed,n;row>>kind>>seed>>n;assert(row&&seed>=0&&seed<3);
  auto key=std::make_pair(seed,n);if(!fixtures.count(key))fixtures[key].reset(new Fixture(seeds[seed],n));const auto&f=*fixtures[key];const auto&r=f.river;const auto&m=f.mesh;
  if(kind=='Q'){
   std::string material;size_t i;row>>material>>i;double p[4][3];for(auto&v:p)for(auto&value:v)row>>value;assert(row);const auto&mesh=material=="water"?m.water:m.banks;assert(i*6+6<=mesh.size());const int indices[6]={0,1,2,0,2,3};
   for(int j=0;j<6;j++){const auto&v=mesh[i*6+j];near(v.x,p[indices[j]][0],1e-4);near(v.y,p[indices[j]][1],1e-4);near(v.z,p[indices[j]][2],1e-4);}
  }else if(kind=='X'){
   size_t i;double x,y,z,w,h,d;row>>i>>x>>y>>z>>w>>h>>d;assert(row&&i*36+36<=m.structures.size());
   for(int j=0;j<36;j++){const auto&v=m.structures[i*36+j];assert(v.x>=x-w/2-1e-4&&v.x<=x+w/2+1e-4&&v.y>=y-h/2-1e-4&&v.y<=y+h/2+1e-4&&v.z>=z-d/2-1e-4&&v.z<=z+d/2+1e-4);}
   for(int j=0;j<36;j+=3){auto a=m.structures[i*36+j],b=m.structures[i*36+j+1],c=m.structures[i*36+j+2];double nx=(b.y-a.y)*(c.z-a.z)-(b.z-a.z)*(c.y-a.y),ny=(b.z-a.z)*(c.x-a.x)-(b.x-a.x)*(c.z-a.z),nz=(b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);assert(nx*(a.x-x)+ny*(a.y-y)+nz*(a.z-z)>0);}
  }else if(kind=='F'){
   size_t i;double x0,z0,x1,z1,y,top;int ramp;row>>i>>x0>>z0>>x1>>z1>>y>>top>>ramp;assert(row&&i<r.floors.size());const auto&a=r.floors[i];near(a.x0,x0);near(a.z0,z0);near(a.x1,x1);near(a.z1,z1);near(a.y,y);near(a.yTop,top);assert(a.ramp==bool(ramp));
  }else if(kind=='B'){
   size_t i;double x,z,y;row>>i>>x>>z>>y;assert(row&&i<r.bridges.size());near(r.bridges[i].x,x);near(r.bridges[i].z,z);near(r.bridges[i].y,y);
  }else if(kind=='C'){
   size_t i;double x0,z0,x1,z1;row>>i>>x0>>z0>>x1>>z1;assert(row&&i<r.barriers.size());const auto&b=r.barriers[i];near(b.x,x0);near(b.z,z0);near(b.x+b.w,x1);near(b.z+b.d,z1);assert(r.blockedBank((x0+x1)/2,(z0+z1)/2));
  }else if(kind=='P'){
   double x,z,y,expected;row>>x>>z>>y>>expected;assert(row);near(r.support(x,z,y),expected);supports++;
  }else if(kind=='M'){
   size_t water,boxes,floors,bridges,barriers;row>>water>>boxes>>floors>>bridges>>barriers;assert(row);assert(r.water.size()==water&&r.bridges.size()==bridges&&r.floors.size()==floors&&r.barriers.size()==barriers);assert(m.water.size()==water*6&&m.banks.size()==water*6&&m.structures.size()==boxes*36+bridges*12);
   for(size_t i=0;i<bridges;i++){
    auto b=r.bridges[i];double y;assert(dx::River::floorHeight(r.floors[i*3+1],b.x-9.5,b.z,y));near(y,b.y);assert(dx::River::floorHeight(r.floors[i*3+2],b.x+9.5,b.z,y));near(y,b.y);
    for(int step=0;step<=136;step++){double x=b.x+(step*.25-17);assert(!r.blockedBank(x,b.z));double expected;auto index=step<30?i*3+1:step>106?i*3+2:i*3;assert(dx::River::floorHeight(r.floors[index],x,b.z,expected));near(r.support(x,b.z,b.y+2),std::max(expected,f.terrain.cityHeight(x,b.z)));}
   }
   for(size_t j=boxes*36;j<m.structures.size();j+=3){const auto&a=m.structures[j];const auto&b=m.structures[j+1];const auto&c=m.structures[j+2];assert((b.z-a.z)*(c.x-a.x)-(b.x-a.x)*(c.z-a.z)>0);}
   sets++;if(seed==0&&n==6)std::cout<<"Río Habana: "<<water<<" segmentos, "<<bridges<<" puentes, "<<floors<<" superficies, "<<barriers<<" barreras; "<<(m.water.size()+m.banks.size()+m.structures.size())/3<<" triángulos, "<<(m.water.size()+m.banks.size()+m.structures.size())*sizeof(dx::Vertex)<<" bytes (no activado)\n";
  }else assert(false);
  records++;
 }
 dx::River river(dx::Terrain("errores",6));double output=123;assert(!dx::River::floorHeight(river.floors[0],10000,10000,output)&&output==123);assert(river.blockedBank(0,0,-1));assert(river.blockedBank(std::numeric_limits<double>::quiet_NaN(),0));
 bool rejected=false;try{river.support(0,0,std::numeric_limits<double>::infinity());}catch(const std::exception&){rejected=true;}assert(rejected);
 assert(sets==9&&records==5508&&supports>2000);
 std::cout<<"Río/puentes: "<<records<<" referencias JS, "<<supports<<" consultas de soporte, nueve conjuntos; agua/orillas/tableros/barandillas/rampas/barreras y continuidad correctos\n";
}
