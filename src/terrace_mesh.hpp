#ifndef DX_TERRACE_MESH_HPP
#define DX_TERRACE_MESH_HPP
#include "terrain_mesh.hpp"
namespace dx {
struct TerraceJoin {int i,j,side;double x0,z0,x1,z1,ground0,ground1,top;};
struct TerraceMesh {std::vector<Vertex> tops,walls;std::vector<TerraceJoin> joins;};
// Replacement terrace caps/skirts, not an overlay over the old sidewalk boxes.
// Segment endpoints come from terrain patches, preserving their boundary cuts.
inline TerraceMesh terraceMesh(const Terrain&t,const TerrainMesh&ground){
 TerraceMesh out;
 if(ground.vertices.size()!=ground.patches.size()*6)throw std::runtime_error("Malla de terreno incompleta");
 for(size_t k=0;k<ground.patches.size();k++){
  const auto&p=ground.patches[k];
  if(!std::isfinite(p.x0)||!std::isfinite(p.x1)||!std::isfinite(p.z0)||!std::isfinite(p.z1)||p.x1<=p.x0||p.z1<=p.z0)throw std::runtime_error("Parche de unión no válido");
  const double xs[6]={p.x0,p.x1,p.x1,p.x0,p.x1,p.x0},zs[6]={p.z1,p.z1,p.z0,p.z1,p.z0,p.z0};
  for(int v=0;v<6;v++){const auto&a=ground.vertices[k*6+v];if(!std::isfinite(a.x)||!std::isfinite(a.z)||!std::isfinite(a.y)||std::abs(a.x-xs[v])>1e-4||std::abs(a.z-zs[v])>1e-4||std::abs(a.y-t.height(xs[v],zs[v]))>1e-4)throw std::runtime_error("Terreno y terraza no coinciden");}
 }

 auto triangle=[](std::vector<Vertex>&target,Vertex a,Vertex b,Vertex c,double nx,double ny,double nz){
  double ux=b.x-a.x,uy=b.y-a.y,uz=b.z-a.z,vx=c.x-a.x,vy=c.y-a.y,vz=c.z-a.z;
  double x=uy*vz-uz*vy,y=uz*vx-ux*vz,z=ux*vy-uy*vx;
  if(x*x+y*y+z*z<1e-16)return;
  if(x*nx+y*ny+z*nz<0)std::swap(b,c);
  target.push_back(a);target.push_back(b);target.push_back(c);
 };
 for(int i=0;i<t.blocks();i++)for(int j=0;j<t.blocks();j++){
  double cx=-t.half()+60*(i+.5),cz=-t.half()+60*(j+.5),top=t.blockElevation(i,j)+.18;
  auto vertex=[](double x,double y,double z,bool cap){return Vertex{float(x),float(y),float(z),cap?.46f:.345f,cap?.45f:.3375f,cap?.42f:.315f};};
  auto a=vertex(cx-22,top,cz-22,true),b=vertex(cx+22,top,cz-22,true),c=vertex(cx+22,top,cz+22,true),d=vertex(cx-22,top,cz+22,true);
  triangle(out.tops,a,c,b,0,1,0);triangle(out.tops,a,d,c,0,1,0);
  double length[4]={0,0,0,0};
  auto join=[&](int side,double x0,double z0,double x1,double z1){
   double h0=t.height(x0,z0),h1=t.height(x1,z1);length[side]+=std::hypot(x1-x0,z1-z0);
   // Split where the sloping terrain edge crosses the horizontal terrace.
   double split[3]={0,1,1};int count=2;
   if((h0<top&&h1>top)||(h0>top&&h1<top)){split[1]=(top-h0)/(h1-h0);count=3;}
   for(int k=0;k<count-1;k++){
    double u=split[k],v=split[k+1],xa=x0+(x1-x0)*u,za=z0+(z1-z0)*u,xb=x0+(x1-x0)*v,zb=z0+(z1-z0)*v,ha=h0+(h1-h0)*u,hb=h0+(h1-h0)*v;
    out.joins.push_back({i,j,side,xa,za,xb,zb,ha,hb,top});
    auto p=vertex(xa,top,za,false),q=vertex(xb,top,zb,false),r=vertex(xb,hb,zb,false),s=vertex(xa,ha,za,false);
    double nx=side==0?-1:side==1?1:0,nz=side==2?-1:side==3?1:0;
    triangle(out.walls,p,q,r,nx,0,nz);triangle(out.walls,p,r,s,nx,0,nz);
   }
  };
  for(const auto&p:ground.patches){
   if(p.z0>=cz-22-1e-8&&p.z1<=cz+22+1e-8){
    if(std::abs(p.x1-(cx-22))<1e-8)join(0,p.x1,p.z0,p.x1,p.z1);
    if(std::abs(p.x0-(cx+22))<1e-8)join(1,p.x0,p.z0,p.x0,p.z1);
   }
   if(p.x0>=cx-22-1e-8&&p.x1<=cx+22+1e-8){
    if(std::abs(p.z1-(cz-22))<1e-8)join(2,p.x0,p.z1,p.x1,p.z1);
    if(std::abs(p.z0-(cz+22))<1e-8)join(3,p.x0,p.z0,p.x1,p.z0);
   }
  }
  for(double value:length)if(std::abs(value-44)>1e-6)throw std::runtime_error("Perímetro de terraza incompleto o duplicado");
 }
 return out;
}
}
#endif
