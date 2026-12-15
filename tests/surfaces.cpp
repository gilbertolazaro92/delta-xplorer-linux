#include "../src/surfaces.hpp"
#include <cassert>
#include <iostream>
static double area(const std::vector<dx::Panel>&p){double a=0;for(auto q:p){assert(q.w>0&&q.h>0);a+=q.w*q.h;}return a;}
static bool inside(const std::vector<dx::Volume>&v,float x,float y,float z){for(auto b:v)if(x>b.x&&x<b.x+b.w&&z>b.z&&z<b.z+b.d&&y>0&&y<b.h)return true;return false;}
// Referencia independiente: ocupación de celdas y suma de caras expuestas.
static double referenceArea(const std::vector<dx::Volume>&vol){
 std::vector<float>x,z,y={0};for(auto b:vol){x.push_back(b.x);x.push_back(b.x+b.w);z.push_back(b.z);z.push_back(b.z+b.d);y.push_back(b.h);}
 for(auto a:{&x,&z,&y}){std::sort(a->begin(),a->end());a->erase(std::unique(a->begin(),a->end(),[](float p,float q){return std::abs(p-q)<1e-4f;}),a->end());}
 double sum=0;
 auto occupied=[&](int i,int j,int k){return i>=0&&j>=0&&k>=0&&i+1<int(x.size())&&j+1<int(y.size())&&k+1<int(z.size())&&inside(vol,(x[i]+x[i+1])/2,(y[j]+y[j+1])/2,(z[k]+z[k+1])/2);};
 for(int i=0;i+1<int(x.size());i++)for(int j=0;j+1<int(y.size());j++)for(int k=0;k+1<int(z.size());k++)if(occupied(i,j,k)){
  double dx=x[i+1]-x[i],dy=y[j+1]-y[j],dz=z[k+1]-z[k];
  if(!occupied(i-1,j,k))sum+=dy*dz;
  if(!occupied(i+1,j,k))sum+=dy*dz;
  if(!occupied(i,j,k-1))sum+=dx*dy;
  if(!occupied(i,j,k+1))sum+=dx*dy;
  if(!occupied(i,j+1,k))sum+=dx*dz;
 }
 return sum;
}
int main(){
 assert(std::abs(area(dx::exposedPanels({{0,0,10,10,20}}))-900)<.01);
 assert(std::abs(area(dx::exposedPanels({{0,0,5,10,20},{5,0,5,10,20}}))-900)<.01);
 assert(std::abs(area(dx::exposedPanels({{0,0,10,10,20},{2,2,6,6,10}}))-900)<.01);
 auto pieces=dx::subtractPanel({0,0,0,0,10,10},2,3,4,5);assert(std::abs(area(pieces)-80)<.01);
 assert(std::abs(area(dx::exposedPanels({{0,0,10,10,20},{0,0,10,10,20}}))-900)<.01);
 for(int n=0;n<100;n++){std::vector<dx::Volume>v;for(int j=0;j<4;j++)v.push_back({float((n*7+j*3)%9),float((n*3+j*5)%11),float(3+j),float(4+j%2),float(4+(n+j)%5)});assert(std::abs(area(dx::exposedPanels(v))-referenceArea(v))<.02);}
 int checked=0;
 for(int form:{0,1,2,4})for(int n=1;n<=40;n++){
  auto v=dx::architecture(-17.3f,8.7f,3+n*.37f,4+n*.51f,8+n*.8f,form);auto panels=dx::exposedPanels(v);assert(std::abs(area(panels)-referenceArea(v))<.1);
  for(auto p:panels)for(int u=1;u<5;u++)for(int t=1;t<5;t++){
   float a=p.u+p.w*u/5,b=p.v+p.h*t/5,x=p.side<2?a:p.side<4?p.plane:a,y=p.side<4?b:p.plane,z=p.side<2?p.plane:p.side<4?a:b;
   float nx=p.side==2?-1:p.side==3?1:0,nz=p.side==0?-1:p.side==1?1:0,ny=p.side==4?1:0;
   assert(!inside(v,x+nx*.002f,y+ny*.002f,z+nz*.002f));assert(inside(v,x-nx*.002f,y-ny*.002f,z-nz*.002f));checked++;
  }
 }
 std::cout<<"Superficies: áreas analíticas, sustracción y "<<checked<<" muestras interior/exterior correctas\n";
}
