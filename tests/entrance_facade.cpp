#include "../src/entrance_facade.hpp"
#include <cassert>
#include <iostream>
int main(){
 size_t found=0,skipped=0,octagons=0;size_t standardDoors=0;
 for(const char*seed:{"Habana","EM250","Fachadas"})for(int size:{2,6,12}){
  dx::World w;w.generate(seed,size);assert(w.audit());auto buildings=w.buildings.size();
  for(size_t i=0;i<buildings;i++){
   auto door=dx::facadeDoor(w,i);auto mesh=dx::facadeDoorMesh(door);float ex,ez;dx::entrance(w,i,ex,ez);
   if(!door.found){assert(mesh.empty());skipped++;continue;}
   found++;if(size==6&&w.seed=="Habana")standardDoors++;if(w.form(w.buildings[i])==3)octagons++;
   assert(mesh.size()==42&&door.width>.3f&&door.width<=1.10001f&&door.height>2&&door.height<=2.25f);
   assert(std::abs(door.tx*door.tx+door.tz*door.tz-1)<1e-5&&std::abs(door.nx*door.tx+door.nz*door.tz)<1e-5);
   assert(std::hypot(door.x-ex,door.z-ez)<=1.151);
   for(const auto&v:mesh){assert(std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z));assert(v.y>=0&&v.y<=door.height+.001);assert(v.r>=0&&v.r<=1&&v.g>=0&&v.g<=1&&v.b>=0&&v.b<=1);}
   for(size_t triangle=0;triangle<14;triangle++){
    const auto&a=mesh[triangle*3],&b=mesh[triangle*3+1],&c=mesh[triangle*3+2];
    double bx=b.x-a.x,by=b.y-a.y,bz=b.z-a.z,cx=c.x-a.x,cy=c.y-a.y,cz=c.z-a.z;
    double nx=by*cz-bz*cy,ny=bz*cx-bx*cz,nz=bx*cy-by*cx;
    if(triangle<12)assert(nx*door.nx+nz*door.nz>0);else assert(ny>0);
   }
   // Door panels are slightly outside the union of facade volumes, not hidden inside them.
   auto volumes=w.volumes(w.buildings[i]);
   for(int sample=0;sample<=8;sample++){float across=(sample/8.f-.5f)*door.width;for(const auto&v:volumes)assert(!dx::footprintContains(v,door.x+door.tx*across+door.nx*.04f,door.z+door.tz*across+door.nz*.04f));}
   dx::Visit visit;float yaw=0,x=ex,z=ez;assert(visit.interact(w,x,z,yaw)&&visit.inside);
  }
  assert(w.audit()&&w.buildings.size()==buildings);
 }
 assert(found>0&&octagons>0);
 bool rejected=false;try{dx::World empty;dx::facadeDoor(empty,0);}catch(const std::exception&){rejected=true;}assert(rejected);
 std::cout<<"Accesos: "<<found<<" puertas, "<<skipped<<" omisiones conservadoras, "<<octagons<<" octogonales en 9 ciudades; fachada expuesta, winding, interacción y mundo intactos\n";
 std::cout<<"Habana estándar: "<<standardDoors<<" puertas, "<<standardDoors*14<<" triángulos, "<<standardDoors*42*sizeof(dx::Vertex)<<" bytes de vértices\n";
}
