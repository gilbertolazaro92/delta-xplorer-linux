#include "../src/interior.hpp"
#include <cassert>
#include <iostream>
#include <limits>
int main(){
 dx::Interior room(2);const auto& physics=room.physics;dx::Player p;p.x=-2.75f;p.z=2.5f;
 // Escalera completa, superficie del altillo y descenso por el mismo recorrido.
 for(int i=0;i<150;i++){physics.update(p,0,-.035f,.01f);assert(!physics.blocked(p.x,p.z,p.y));}
 assert(p.y>1.59f&&p.y<1.61f&&p.z< -2.6f);
 for(int i=0;i<150;i++)physics.update(p,0,.035f,.01f);
 for(int i=0;i<100;i++)physics.update(p,0,0,.01f);
 assert(p.y<.001f&&p.grounded);
 // Estabilidad de la subida con distintas frecuencias de actualización.
 for(float dt:{1.f/15,1.f/30,1.f/60,.1f}){dx::Player q;q.x=-2.75f;q.z=2.5f;for(float t=0;t<1.5f;t+=dt)physics.update(q,0,-3.5f*dt,dt);assert(q.y>1.59f&&!physics.blocked(q.x,q.z,q.y));}
 // No se puede atravesar el costado alto de los peldaños.
 p=dx::Player();p.x=-1.5f;p.z=-1.7f;
 for(int i=0;i<60;i++)physics.update(p,-.04f,0,.01f);
 assert(p.x> -1.8f&&p.y==0);
 // Caída desde un borde y aterrizaje.
 p=dx::Player();p.x=-.5f;p.z=-2.8f;p.y=1.6f;
 for(int i=0;i<45;i++)physics.update(p,.04f,0,.01f);
 for(int i=0;i<150;i++)physics.update(p,0,0,.01f);
 assert(p.y<.001f&&p.grounded);
 // Salto, sin doble salto, techo y aterrizaje.
 dx::Physics low;low.ceiling=2.1f;p=dx::Player();low.jump(p);float vy=p.vy;low.jump(p);assert(vy==p.vy);
 float maxY=0;for(int i=0;i<200;i++){low.update(p,0,0,.01f);maxY=std::max(maxY,p.y);assert(p.y+dx::Physics::height()<=low.ceiling+.001f);}
 assert(maxY>.3f&&p.grounded&&p.y==0);
 // Un bloque por encima intercepta la cabeza.
 low.ceiling=4.2f;low.solids.push_back({-.6f,2.2f,1.2f,1.2f,1.9f,2.1f});p=dx::Player();low.jump(p);maxY=0;for(int i=0;i<150;i++){low.update(p,0,0,.01f);maxY=std::max(maxY,p.y);}assert(maxY<.251f&&p.y==0);
 float prior=p.y;low.update(p,0,0,std::numeric_limits<float>::infinity());assert(p.y==prior);
 for(int v=0;v<3;v++){dx::Interior r(v);assert(!r.physics.blocked(0,2.8f,0));assert(r.physics.blocked(r.tableX,r.tableZ,0));}
 std::cout<<"Física: escalera, altillo, descenso, caída, aterrizaje, salto, doble salto y techo: correcto\n";
}
