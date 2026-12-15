#include "../src/interior.hpp"
#include "../src/mesh.hpp"
#include <cassert>
#include <fstream>
#include <iostream>
static void rejects(const std::vector<unsigned char>&data){
 const char* file="/tmp/dx-recurso-invalido.dxm";{std::ofstream f(file,std::ios::binary);f.write(reinterpret_cast<const char*>(data.data()),data.size());}
 bool rejected=false;try{dx::loadMesh(file);}catch(const std::exception&){rejected=true;}std::remove(file);assert(rejected);
}
int main(){
 auto mesa=dx::loadMesh("assets/mesa.dxm"),silla=dx::loadMesh("assets/silla.dxm");assert(mesa.size()==2412&&silla.size()==3894);
 rejects({});rejects({'X','X','X','X',3,0,0,0});rejects({'D','X','M','1',255,255,255,255});rejects({'D','X','M','1',3,0,0,0});
 std::vector<unsigned char> data(80,0);data[0]='D';data[1]='X';data[2]='M';data[3]='1';data[4]=3;data[10]=128;data[11]=127;rejects(data); // infinito
 data[10]=0;data[11]=0;data.push_back(0);rejects(data); // datos sobrantes
 for(int seed=0;seed<30;seed++){
  dx::World world;world.generate(std::to_string(seed));
  for(size_t i=0;i<world.buildings.size();i++){
   float x,z;dx::entrance(world,i,x,z);assert(!world.blocked(x,z));float ex=x,ez=z,yaw=37;
   dx::Visit visit;assert(visit.interact(world,x,z,yaw));assert(visit.inside&&x==0&&std::abs(z-2.8f)<1e-5f);
   assert(visit.interact(world,x,z,yaw));assert(!visit.inside&&std::abs(x-ex)<1e-5f&&std::abs(z-ez)<1e-5f&&yaw==37);
  }
 }
 for(int v=0;v<3;v++){dx::Interior layout(v);assert(layout.collision.blocked(layout.tableX,layout.tableZ));for(float z=-3;z<=3;z+=.1f)assert(!layout.collision.blocked(0,z));}
 dx::Interior room;assert(!room.collision.blocked(0,2.8f));float x=0,z=0;room.move(x,z,3,0);assert(x<.71f);assert(!room.collision.blocked(x,z));
 dx::World w;w.generate("Habana");dx::Visit visit;x=z=0;float yaw=0;assert(!visit.interact(w,x,z,yaw));visit.inside=true;assert(!visit.interact(w,x,z,yaw));
 std::cout<<"Recursos: mesa/silla, rechazo de archivos inválidos; portales de 30 ciudades, retorno exacto y colisiones interiores: correcto\n";
}
