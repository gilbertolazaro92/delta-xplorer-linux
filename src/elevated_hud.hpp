#ifndef DX_ELEVATED_HUD_HPP
#define DX_ELEVATED_HUD_HPP
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>
namespace dx {
inline std::string elevatedControlsHint(){return "WASD MOVER | RATON MIRAR | ESPACIO SALTAR | R RECUPERAR | M CAPTURA";}
inline std::string elevatedStatusHint(bool mouseCaptured,bool mapVisible){return std::string("RATON: ")+(mouseCaptured?"CAPTURADO":"LIBRE")+" | TAB MAPA: "+(mapVisible?"VISIBLE":"OCULTO");}
inline std::string elevatedReadout(float x,float y,float z,float vy,bool grounded,float horizontalSpeed=0,float supportY=-40){
 if(!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(z)||!std::isfinite(vy)||!std::isfinite(horizontalSpeed)||horizontalSpeed<0||!std::isfinite(supportY))return "POSICION NO DISPONIBLE";
 std::ostringstream out;out<<std::fixed<<std::setprecision(1)<<"X "<<x<<"  Y "<<y<<"  Z "<<z<<std::setprecision(2)<<"  VY "<<vy<<"  V "<<horizontalSpeed<<"m/s  DY ";
 if(supportY==-40)out<<"--";else out<<std::setprecision(1)<<y-supportY;
 out<<" | ";
 out<<(grounded?"APOYO":vy>.05f?"SUBIENDO":"CAYENDO");return out.str();
}
}
#endif
