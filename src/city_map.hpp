#ifndef DX_CITY_MAP_HPP
#define DX_CITY_MAP_HPP
#include <algorithm>
#include <cmath>
namespace dx {
struct MapViewport {int x=0,y=0,size=0;};
// OpenGL bottom-left viewport coordinates. Expanded reserves HUD and legend.
inline MapViewport cityMapViewport(int width,int height,bool expanded){
 MapViewport v;if(width<=0||height<=0)return v;
 if(expanded){v.size=std::max(0,std::min(width-32,height-180));v.x=(width-v.size)/2;v.y=40+(height-180-v.size)/2;}
 else{v.size=std::min(160,std::min(width,height)/3);v.x=width-v.size-8;v.y=8;}
 if(v.size<40||v.x<0||v.y<0||v.x+v.size>width||v.y+v.size>height)v.size=0;
 return v;
}
struct MapLocation {float x=0,z=0;};
// SDL event coordinates are logical/top-left; GL viewport is drawable/bottom-left.
// Invalid input or a click outside the square leaves the output unchanged.
inline bool pickCityMap(int mouseX,int mouseY,int logicalWidth,int logicalHeight,int drawableWidth,int drawableHeight,double limit,MapLocation&out){
 if(logicalWidth<=0||logicalHeight<=0||drawableWidth<=0||drawableHeight<=0||mouseX<0||mouseY<0||mouseX>=logicalWidth||mouseY>=logicalHeight||!std::isfinite(limit)||limit<=0||limit>1920)return false;
 auto v=cityMapViewport(drawableWidth,drawableHeight,true);if(!v.size)return false;
 double px=double(mouseX)*drawableWidth/logicalWidth,py=double(mouseY)*drawableHeight/logicalHeight;
 double top=double(drawableHeight)-v.y-v.size;
 if(px<v.x||px>=double(v.x)+v.size||py<top||py>=top+v.size)return false;
 MapLocation result;result.x=float(((px-v.x)/v.size*2-1)*limit);result.z=float(((py-top)/v.size*2-1)*limit);out=result;return true;
}
struct CityMapState {
 bool open=false,previousPause=false;
 bool toggle(bool inside,bool&paused){
  if(open){close(paused);return true;}
  if(inside)return false;
  previousPause=paused;open=true;paused=true;return true;
 }
 void close(bool&paused){if(open){open=false;paused=previousPause;}}
 void loseFocus(bool&paused){paused=true;if(open)previousPause=true;}
 bool canSelect(bool inside,bool paused)const{return !inside&&(!paused||open);}
 bool togglePause(bool&paused)const{if(open)return false;paused=!paused;return true;}
};
}
#endif
