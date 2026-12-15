#include "../src/road_markings.hpp"
#include "../src/world.hpp"
#include <cassert>
#include <set>
#include <tuple>
#include <iostream>
int main(){
 size_t total=0;
 for(int n=2;n<=12;n++){
  auto groups=dx::roadMarkings(n);assert(groups.size()==size_t(2*n*(n+1)));double half=n*30.;
  std::set<std::tuple<double,double,double,double>> unique;
  for(const auto&g:groups){
   assert(g.marks.size()<=21&&!g.marks.empty());auto mesh=dx::roadPaintMesh(g);assert(mesh.size()==g.marks.size()*6);
   int kinds[4]={0,0,0,0};
   for(size_t i=0;i<g.marks.size();i++){
    const auto&m=g.marks[i];auto r=m.bounds;kinds[int(m.kind)]++;
    assert(r.w>0&&r.d>0&&r.x>=-half&&r.z>=-half&&r.x+r.w<=half+1e-8&&r.z+r.d<=half+1e-8);
    assert(unique.insert(std::make_tuple(r.x,r.z,r.w,r.d)).second);
    double x=r.x+r.w/2,z=r.z+r.d/2;
    double gx=std::abs(x-(-half+std::round((x+half)/60)*60)),gz=std::abs(z-(-half+std::round((z+half)/60)*60));
    assert(std::min(gx,gz)<=6.6);assert(!(gx<8&&gz<8)); // no paint in intersection core
    for(size_t j=i+1;j<g.marks.size();j++)assert(!dx::overlap(r,g.marks[j].bounds,-1e-7));
    for(int v=0;v<6;v++){const auto&p=mesh[i*6+v];assert(p.y>-.02f&&p.y<-.01f);assert(p.x>=r.x-1e-4&&p.x<=r.x+r.w+1e-4&&p.z>=r.z-1e-4&&p.z<=r.z+r.d+1e-4);assert(p.r>=0&&p.r<=1&&p.g>=0&&p.g<=1&&p.b>=0&&p.b<=1);assert(std::hypot(p.x-g.x,p.z-g.z)<=g.radius);}
    for(int tri=0;tri<2;tri++){const auto&a=mesh[i*6+tri*3],&b=mesh[i*6+tri*3+1],&c=mesh[i*6+tri*3+2];double ny=(b.z-a.z)*(c.x-a.x)-(b.x-a.x)*(c.z-a.z);assert(ny>0);}
   }
   assert(kinds[0]==5&&kinds[2]>=6&&kinds[3]>=1);
   total+=g.marks.size();
  }
  if(n==6){size_t count=unique.size();assert(count==1572);std::cout<<"Ciudad estándar: "<<groups.size()<<" grupos, "<<count<<" quads, "<<count*2<<" triángulos, "<<count*6*sizeof(dx::Vertex)<<" bytes de vértices\n";}
 }
 // Orthogonal road groups must not paint over one another near intersections.
 auto standard=dx::roadMarkings(6);
 for(size_t a=0;a<standard.size();a++)for(size_t b=a+1;b<standard.size();b++){
  if(std::hypot(standard[a].x-standard[b].x,standard[a].z-standard[b].z)>64)continue;
  for(const auto&x:standard[a].marks)for(const auto&y:standard[b].marks)assert(!dx::overlap(x.bounds,y.bounds,-1e-7));
 }
 for(int bad:{-1,0,1,13}){bool rejected=false;try{dx::roadMarkings(bad);}catch(const std::exception&){rejected=true;}assert(rejected);}
 for(const char*seed:{"Habana","EM250","Pintura"}){
  dx::World w;w.generate(seed);for(const auto&g:dx::roadMarkings(w.plan.n))for(const auto&m:g.marks){auto r=m.bounds;for(float t:{.05f,.5f,.95f}){float x=float(r.x+r.w*t),z=float(r.z+r.d*t);if(std::abs(x)<w.limit-.26&&std::abs(z)<w.limit-.26)assert(!w.blocked(x,z));}}
 }
 std::cout<<"Pintura vial: "<<total<<" superficies en tamaños 2..12, límites, tipos, ausencia de duplicados/solapes locales, calzada libre, winding y presupuesto correctos\n";
}
