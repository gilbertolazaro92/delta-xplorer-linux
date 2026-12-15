#include "../src/terrace_mesh.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <tuple>
#include <limits>
static void near(double a,double b,double eps=1e-5){assert(std::abs(a-b)<eps);}
int main(){
 size_t triangles=0,joins=0,crossings=0;
 for(const char*seed:{"Habana","EM250","España🌆"})for(int n:{2,6,12}){
  dx::Terrain t(seed,n);auto ground=dx::terrainMesh(t,seed);auto mesh=dx::terraceMesh(t,ground);
  assert(mesh.tops.size()==size_t(n*n*6));double area=0;
  for(size_t k=0;k<mesh.tops.size();k+=3){auto a=mesh.tops[k],b=mesh.tops[k+1],c=mesh.tops[k+2];double normal=(b.z-a.z)*(c.x-a.x)-(b.x-a.x)*(c.z-a.z);assert(normal>0);area+=normal/2;near(a.y,b.y);near(b.y,c.y);near(a.y,t.cityHeight((a.x+b.x+c.x)/3,(a.z+b.z+c.z)/3));}
  near(area,n*n*44.*44);
  using Key=std::tuple<int,int,int>;std::map<Key,std::vector<std::pair<double,double>>> spans;
  for(const auto&join:mesh.joins){
   double cx=-t.half()+60*(join.i+.5),cz=-t.half()+60*(join.j+.5);near(join.top,t.blockElevation(join.i,join.j)+.18);
   const bool vertical=join.side<2;double start=vertical?join.z0:join.x0,end=vertical?join.z1:join.x1;
   spans[{join.i,join.j,join.side}].push_back({start,end});
   near(vertical?join.x0:join.z0,(vertical?cx:cz)+(join.side%2?22:-22));
   // Ground endpoints must lie on an actual linear edge of a source terrain triangle.
   bool matched=false;
   for(const auto&p:ground.patches){
    if(vertical?((std::abs(join.x0-p.x0)>1e-8&&std::abs(join.x0-p.x1)>1e-8)||start<p.z0-1e-8||end>p.z1+1e-8):((std::abs(join.z0-p.z0)>1e-8&&std::abs(join.z0-p.z1)>1e-8)||start<p.x0-1e-8||end>p.x1+1e-8))continue;
    double low=vertical?p.z0:p.x0,high=vertical?p.z1:p.x1;
    double h0=vertical?t.height(join.x0,low):t.height(low,join.z0),h1=vertical?t.height(join.x0,high):t.height(high,join.z0);
    near(join.ground0,h0+(h1-h0)*(start-low)/(high-low));near(join.ground1,h0+(h1-h0)*(end-low)/(high-low));matched=true;break;
   }
   assert(matched);assert((join.ground0-join.top)*(join.ground1-join.top)>=-1e-9);
   if(std::abs(join.ground0-join.top)<1e-8||std::abs(join.ground1-join.top)<1e-8)crossings++;
   joins++;
  }
  assert(spans.size()==size_t(n*n*4));
  for(auto&entry:spans){auto&list=entry.second;std::sort(list.begin(),list.end());double length=0;for(size_t i=0;i<list.size();i++){assert(list[i].second>list[i].first);length+=list[i].second-list[i].first;if(i)near(list[i-1].second,list[i].first);}near(length,44);}
  for(size_t k=0;k<mesh.walls.size();k+=3){auto a=mesh.walls[k],b=mesh.walls[k+1],c=mesh.walls[k+2];double nx=(b.y-a.y)*(c.z-a.z)-(b.z-a.z)*(c.y-a.y),nz=(b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);assert(nx*nx+nz*nz>1e-16);assert((a.x==b.x&&b.x==c.x)||(a.z==b.z&&b.z==c.z));double x=(double(a.x)+b.x+c.x)/3,z=(double(a.z)+b.z+c.z)/3,cx=-t.half()+60*(std::floor((x+t.half())/60)+.5),cz=-t.half()+60*(std::floor((z+t.half())/60)+.5);assert(nx*(x-cx)+nz*(z-cz)>0);}
  triangles+=(mesh.tops.size()+mesh.walls.size())/3;
  if(n==6&&std::string(seed)=="Habana")std::cout<<"Terrazas Habana: "<<mesh.tops.size()/3<<" triángulos superiores, "<<mesh.walls.size()/3<<" laterales, "<<(mesh.tops.size()+mesh.walls.size())*sizeof(dx::Vertex)<<" bytes (no activado)\n";
 }
 dx::Terrain t("errores",2);auto ground=dx::terrainMesh(t,"errores");bool rejected=false;
 try{dx::terraceMesh(t,{});}catch(const std::exception&){rejected=true;}assert(rejected);
 ground.vertices[0].y+=1;rejected=false;try{dx::terraceMesh(t,ground);}catch(const std::exception&){rejected=true;}assert(rejected);
 assert(crossings>0);
 std::cout<<"Uniones: "<<joins<<" segmentos, "<<triangles<<" triángulos, "<<crossings<<" extremos de cruce; nueve terrenos, cobertura/perímetros/cortes/alturas/errores correctos\n";
}
