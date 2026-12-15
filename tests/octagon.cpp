#include "../src/prism_mesh.hpp"
#include "../src/interior.hpp"
#include "../src/surfaces.hpp"
#include "octagon_reference.hpp"
#include <cassert>
#include <iostream>
int main(){
 const float sizes[3][3]={{10,10,20},{7,13,32},{18,8,16}};
 for(int caseId=0;caseId<3;caseId++){
  auto size=sizes[caseId];auto volumes=dx::architecture(4-size[0]/2,-7-size[1]/2,size[0],size[1],size[2],3);
  assert(volumes.size()==1&&volumes[0].sides==8);const auto&v=volumes[0];auto mesh=dx::prismMesh(v,.5f,.6f,.7f);assert(mesh.size()==72);
  for(size_t i=0;i<mesh.size();i++){const float p[]={mesh[i].x,mesh[i].y,mesh[i].z};for(int k=0;k<3;k++)assert(std::abs(p[k]-octagonReference[caseId][i][k])<.00002f);}
  double area=0;
  for(size_t i=0;i<mesh.size();i+=3){auto a=mesh[i],b=mesh[i+1],c=mesh[i+2];double ux=b.x-a.x,uy=b.y-a.y,uz=b.z-a.z,vx=c.x-a.x,vy=c.y-a.y,vz=c.z-a.z;double nx=uy*vz-uz*vy,ny=uz*vx-ux*vz,nz=ux*vy-uy*vx;
   area+=std::sqrt(nx*nx+ny*ny+nz*nz)/2;
   if((i/3)%3==2)assert(ny>0);else assert(nx*((a.x+b.x+c.x)/3-4)+nz*((a.z+b.z+c.z)/3+7)>0);
  }
  double radius=std::min(size[0],size[1])*.49,reference=16*radius*std::sin(3.141592653589793/8)*size[2]+2*std::sqrt(2.)*radius*radius;assert(std::abs(area-reference)<.002);
  assert(dx::circleVolume(v,4,-7,0)&&dx::footprintContains(v,4,-7));assert(!dx::footprintContains(v,v.x+.01f,v.z+.01f));
  for(int side=0;side<8;side++){
   auto a=dx::footprintVertex(v,side),b=dx::footprintVertex(v,side+1);float nx=b.z-a.z,nz=a.x-b.x,length=std::sqrt(nx*nx+nz*nz);nx/=length;nz/=length;float x=(a.x+b.x)/2,z=(a.z+b.z)/2;
   assert(dx::circleVolume(v,x+nx*.24f,z+nz*.24f,.25f));assert(!dx::circleVolume(v,x+nx*.26f,z+nz*.26f,.25f));
   assert(dx::footprintContains(v,x-nx*.01f,z-nz*.01f)&&!dx::footprintContains(v,x+nx*.01f,z+nz*.01f));
  }
  bool rejected=false;try{dx::exposedPanels(volumes);}catch(const std::exception&){rejected=true;}assert(rejected);
 }
 dx::RNG rng("octagon-compatibility");size_t comparisons=0,towers=0;
 for(int seed=0;seed<30;seed++){
  dx::World w;w.generate(std::to_string(seed));
  for(size_t i=0;i<w.buildings.size();i++)if(w.form(w.buildings[i])==3){
   towers++;const auto&b=w.buildings[i];const auto&v=w.geometry[i][0];dx::Volume old(b.x,b.z,b.w,b.d,b.h);
   assert(w.coverHeight(v.x+v.w/2,v.z+v.d/2)==v.h);assert(w.coverHeight(v.x+.001f,v.z+.001f)==0);
   for(int n=0;n<100;n++){float x=b.x-1+float(rng.next())*(b.w+2),z=b.z-1+float(rng.next())*(b.d+2);
    if(!dx::circleVolume(old,x,z,.25f)){assert(!dx::circleVolume(v,x,z,.25f));}
    comparisons++;
   }
   float x,z;dx::entrance(w,i,x,z);assert(!w.blocked(x,z));
  }
 }
 assert(towers>0);std::cout<<"Octágonos: 216 vértices JS, área/orientación, ocho caras, cubiertas y "<<comparisons<<" muestras de compatibilidad en "<<towers<<" torres correctas\n";
}
