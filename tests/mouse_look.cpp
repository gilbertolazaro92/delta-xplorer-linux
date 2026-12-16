#include "../src/mouse_look.hpp"
#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
int main(){
 float sensitivity=.12f;assert(dx::parseMouseSensitivity("0.25",sensitivity)&&sensitivity==.25f);int badSettings=0;for(const char*value:{"","0","0.009","1.01","nan","inf","0.2x","1e999"}){float before=sensitivity;assert(!dx::parseMouseSensitivity(value,sensitivity)&&sensitivity==before);badSettings++;}
 float yaw=359,pitch=0;dx::applyMouseLook(yaw,pitch,20,10);assert(std::abs(yaw-1.4f)<1e-4f&&std::abs(pitch-1.2f)<1e-4f);
 dx::applyMouseLook(yaw,pitch,-40,-20);assert(std::abs(yaw-356.6f)<1e-3f&&std::abs(pitch+1.2f)<1e-4f);
 dx::applyMouseLook(yaw,pitch,0,100000);assert(pitch==75);dx::applyMouseLook(yaw,pitch,0,-100000);assert(pitch==-75);yaw=0;dx::applyMouseLook(yaw,pitch,-1,0,1e-9f);assert(yaw>=0&&yaw<360);
 float beforeYaw=yaw,beforePitch=pitch;dx::applyMouseLook(yaw,pitch,100,-100,0);assert(yaw==beforeYaw&&pitch==beforePitch);
 yaw=0;pitch=0;for(int i=0;i<10000;i++)dx::applyMouseLook(yaw,pitch,1,1);assert(yaw>=0&&yaw<360&&pitch==75);
 int rejected=0;for(int i=0;i<3;i++){float y=0,p=0;bool failed=false;try{if(i==0)dx::applyMouseLook(y,p,1,1,std::numeric_limits<float>::quiet_NaN());else if(i==1){p=76;dx::applyMouseLook(y,p,1,1);}else{y=std::numeric_limits<float>::infinity();dx::applyMouseLook(y,p,1,1);}}catch(const std::runtime_error&){failed=true;}assert(failed);rejected++;}
 std::cout<<"Ratón: acumulación relativa, wrap de yaw, inversión vertical, topes de inclinación, sensibilidad configurable, "<<badSettings<<" textos rechazados y "<<rejected<<" estados inválidos correctos\n";
}
