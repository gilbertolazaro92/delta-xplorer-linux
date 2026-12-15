#include "../src/view_frame.hpp"
#include "../src/city_elevation.hpp"
#include <cassert>
#include <iostream>
#include <limits>
static void near(double a,double b,double e=1e-8){assert(std::abs(a-b)<e);}
int main(){
 size_t frames=0,points=0,visible=0;
 for(double yaw:{-720.,-135.,0.,45.,90.,180.,540.})for(double pitch:{-75.,-45.,0.,30.,75.})for(double aspect:{.6,1.,1.7066666667,2.4})for(double feet:{-3.,0.,1.6,10.,80.}){
  auto camera=dx::viewFrame(12,feet,-7,yaw,pitch,aspect,150);frames++;
  near(dx::viewDot(camera.right,camera.forward),0);near(dx::viewDot(camera.up,camera.forward),0);near(dx::viewDot(camera.right,camera.up),0);near(dx::viewDot(camera.forward,camera.forward),1);
  const auto&m=camera.matrix;
  for(double x:{-30.,12.,60.})for(double y:{-5.,feet,feet+1.65,90.})for(double z:{-100.,-7.,30.}){
   auto projected=camera.project({x,y,z});near(m[0]*x+m[4]*y+m[8]*z+m[12],projected.x);near(m[1]*x+m[5]*y+m[9]*z+m[13],projected.y);near(m[2]*x+m[6]*y+m[10]*z+m[14],-projected.z);
   double ya=yaw*3.14159265358979323846/180,pa=pitch*3.14159265358979323846/180,dx=x-12,dz=z+7,dy=y-feet-1.65,side=dx*std::cos(ya)+dz*std::sin(ya),forward=dx*std::sin(ya)-dz*std::cos(ya);
   near(projected.x,side);near(projected.y,dy*std::cos(pa)+forward*std::sin(pa));near(projected.z,forward*std::cos(pa)-dy*std::sin(pa));points++;
  }
  for(double cx:{-40.,12.,40.})for(double cz:{-80.,0.,40.}){
   dx::ViewBounds box={{cx-4,-2,cz-4},{cx+4,60,cz+4}};bool result=camera.visible(box);auto raised=dx::viewFrame(12,feet+43.25,-7,yaw,pitch,aspect,150);auto translated=box;translated.low.y+=43.25;translated.high.y+=43.25;assert(result==raised.visible(translated));
   for(double x:{box.low.x,cx,box.high.x})for(double y:{box.low.y,29.,box.high.y})for(double z:{box.low.z,cz,box.high.z})if(camera.contains({x,y,z})){assert(result);visible++;}
  }
 }
 auto camera=dx::viewFrame(0,0,0,0,0,1,100);assert(camera.visible({{-1,0,-10},{1,3,-8}}));assert(!camera.visible({{-1,0,10},{1,3,12}}));assert(!camera.visible({{-1,0,-110},{1,3,-108}}));assert(!camera.visible({{-1,100,-10},{1,102,-8}}));assert(camera.visible({{std::numeric_limits<double>::quiet_NaN(),0,0},{1,1,1}}));
 // Exact near/far tangencies are retained, as is geometry enclosing the camera.
 assert(camera.visible({{0,1.65,-.1},{0,1.65,-.1}}));assert(camera.visible({{0,1.65,-100},{0,1.65,-100}}));assert(camera.visible({{-10,-10,-10},{10,10,10}}));
 size_t terrainVertices=0;
 for(const char*seed:{"Habana","EM250","España🌆"}){
  dx::World world;world.generate(seed);dx::CityElevation city(world);auto ground=city.groundMesh();
  auto bounds=dx::mergeBounds(dx::meshBounds(ground.terrain.vertices,0,ground.terrain.vertices.size()),dx::meshBounds(ground.terraces.tops,0,ground.terraces.tops.size()));
  bounds=dx::mergeBounds(bounds,dx::meshBounds(ground.terraces.walls,0,ground.terraces.walls.size()));
  for(const auto&v:ground.terrain.vertices){assert(v.x>=bounds.low.x&&v.x<=bounds.high.x&&v.y>=bounds.low.y&&v.y<=bounds.high.y&&v.z>=bounds.low.z&&v.z<=bounds.high.z);terrainVertices++;}
  for(const auto&access:city.accesses){auto c=dx::viewFrame(access.x,access.y,access.z,0,0,1.7,100);near(c.eye.y,access.y+1.65);}
 }
 int rejected=0;for(int i=0;i<7;i++){bool fail=false;try{switch(i){case 0:dx::viewFrame(0,0,0,0,76,1,100);break;case 1:dx::viewFrame(0,0,0,0,0,0,100);break;case 2:dx::viewFrame(0,0,0,0,0,1,.01);break;case 3:dx::viewFrame(0,0,0,0,0,1,100,.1,180);break;case 4:dx::viewFrame(0,0,0,std::numeric_limits<double>::infinity(),0,1,100);break;case 5:dx::meshBounds({},0,1);break;default:dx::meshBounds({{0,0,0,0,0,0}},1,1);}}catch(const std::exception&){fail=true;}assert(fail);rejected++;}
 std::cout<<"Cámara: "<<frames<<" vistas, "<<points<<" proyecciones equivalentes a OpenGL, "<<visible<<" muestras visibles sin descarte falso; "<<terrainVertices<<" vértices de relieve contenidos, "<<rejected<<" errores rechazados\n";
}
