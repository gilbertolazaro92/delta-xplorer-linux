#include "../src/save.hpp"
#include "../src/mesh.hpp"
#include <cassert>
#include <iostream>
int main(){
 dx::Interior room(4);assert(dx::Interior::count==5&&room.physics.solids.size()==4);
 size_t triangles=0;
 for(const auto&p:dx::furnishedProps()){
  auto mesh=dx::loadMesh(std::string("assets/")+p.file);triangles+=mesh.size()/3;
  for(auto v:mesh){assert(v.x>=-p.w/2-.001f&&v.x<=p.w/2+.001f&&v.z>=-p.d/2-.001f&&v.z<=p.d/2+.001f&&v.y>=-.001f&&v.y<=p.h+.001f);}
  assert(room.physics.blocked(p.x,p.z,0)&&room.collision.blocked(p.x,p.z));
  assert(!room.physics.blocked(p.x,p.z,p.h+.01f));
  assert(p.x-p.w/2> -3.5&&p.x+p.w/2<3.5&&p.z-p.d/2> -3.5&&p.z+p.d/2<3.5);
 }
 assert(triangles==713);
 for(auto license:{"LICENSE-bed.txt","LICENSE-sofa.txt","LICENSE-houseplant.txt","LICENSE-floor-lamp.txt"}){std::ifstream f(std::string("assets/")+license);assert(f&&f.peek()!=std::char_traits<char>::eof());}
 dx::Player player;player.x=0;player.z=2.8f;
 for(int i=0;i<580;i++){room.physics.update(player,0,-.01f,.01f);assert(!room.physics.blocked(player.x,player.z,player.y));}
 assert(player.z< -2.99f);
 for(int i=0;i<580;i++){room.physics.update(player,0,.01f,.01f);assert(!room.physics.blocked(player.x,player.z,player.y));}
 assert(room.nearExit(player.x,player.z));
 dx::Save state;state.visit.inside=true;state.visit.variant=4;state.x=0;state.z=2.8f;
 const char* file="/tmp/dx-sala-amueblada";dx::writeSave(file,state);auto loaded=dx::readSave(file);assert(loaded.visit.variant==4&&loaded.visit.inside);std::remove(file);
 state.x=-2.3f;state.z=-2.1f;bool rejected=false;try{dx::validate(state);}catch(const std::exception&){rejected=true;}assert(rejected);
 int furnished=0;
 for(int seed=0;seed<10;seed++){
  dx::World w;w.generate(std::to_string(seed));
  for(size_t i=0;i<w.buildings.size();i++){
   float x,z;dx::entrance(w,i,x,z);float ex=x,ez=z,yaw=37;
   dx::Visit visit;assert(visit.interact(w,x,z,yaw)&&visit.inside);
   int expected=i%7==6?4:int(i%3);assert(visit.variant==expected);if(visit.variant==4)furnished++;
   assert(visit.interact(w,x,z,yaw)&&!visit.inside&&x==ex&&z==ez&&yaw==37);
  }
 }
 assert(furnished>0);
 std::cout<<"Sala 5: "<<triangles<<" triángulos originales, cuatro licencias, mallas/proxies, pasillo, partida y "<<furnished<<" portales amueblados correctos\n";
}
