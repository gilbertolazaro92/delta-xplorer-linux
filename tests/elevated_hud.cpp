#include "../src/elevated_hud.hpp"
#include <cassert>
#include <limits>
#include <iostream>
int main(){
 assert(dx::elevatedControlsHint()=="WASD MOVER | RATON MIRAR | ESPACIO SALTAR | R RECUPERAR | M CAPTURA");
 assert(dx::elevatedStatusHint(true,true)=="RATON: CAPTURADO | TAB MAPA: VISIBLE");
 assert(dx::elevatedStatusHint(false,false)=="RATON: LIBRE | TAB MAPA: OCULTO");
 assert(dx::elevatedReadout(1.24f,2.26f,-3.04f,0,true)=="X 1.2  Y 2.3  Z -3.0  VY 0.00  V 0.00m/s  DY -- | APOYO");
 assert(dx::elevatedReadout(0,4,0,2,false)=="X 0.0  Y 4.0  Z 0.0  VY 2.00  V 0.00m/s  DY -- | SUBIENDO");
 assert(dx::elevatedReadout(0,4,0,-2,false)=="X 0.0  Y 4.0  Z 0.0  VY -2.00  V 0.00m/s  DY -- | CAYENDO");
 assert(dx::elevatedReadout(0,0,0,0,true,7.75f)=="X 0.0  Y 0.0  Z 0.0  VY 0.00  V 7.75m/s  DY -- | APOYO");
 assert(dx::elevatedReadout(0,4,0,-1,false,0,1)=="X 0.0  Y 4.0  Z 0.0  VY -1.00  V 0.00m/s  DY 3.0 | CAYENDO");
 assert(dx::elevatedReadout(0,0,0,0,true,-1)=="POSICION NO DISPONIBLE");
 assert(dx::elevatedReadout(std::numeric_limits<float>::quiet_NaN(),0,0,0,false)=="POSICION NO DISPONIBLE");
 std::cout<<"HUD elevado: coordenadas/cota redondeadas, apoyo/ascenso/caída y finitud correctos\n";
}
