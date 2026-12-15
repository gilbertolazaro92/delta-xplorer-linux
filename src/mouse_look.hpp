#ifndef DX_MOUSE_LOOK_HPP
#define DX_MOUSE_LOOK_HPP
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <cerrno>
#include <cstdlib>
namespace dx {
inline bool parseMouseSensitivity(const char*text,float&out){
 if(!text||!*text)return false;
 errno=0;char*end=nullptr;float value=std::strtof(text,&end);
 if(errno==ERANGE||end==text||*end||!std::isfinite(value)||value<.01f||value>1.f)return false;
 out=value;return true;
}
// Relative SDL mouse motion in pixels; positive vertical motion looks downward.
inline void applyMouseLook(float&yaw,float&pitch,int xrel,int yrel,float sensitivity=.12f){
 if(!std::isfinite(yaw)||!std::isfinite(pitch)||!std::isfinite(sensitivity)||sensitivity<0||sensitivity>5||pitch < -75||pitch > 75)
  throw std::runtime_error("Estado de vista del ratón no válido");
 yaw=std::fmod(float(double(yaw)+double(xrel)*sensitivity),360.f);
 if(yaw<0)yaw+=360.f;
 if(yaw>=360.f)yaw=0;
 pitch=std::max(-75.f,std::min(75.f,float(double(pitch)+double(yrel)*sensitivity)));
}
}
#endif
