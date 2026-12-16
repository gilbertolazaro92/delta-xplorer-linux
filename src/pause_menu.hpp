#ifndef DX_PAUSE_MENU_HPP
#define DX_PAUSE_MENU_HPP
#include <initializer_list>
namespace dx {
enum class PauseMenuAction {None,Resume,Save,Load,SensitivityDown,SensitivityUp,VolumeDown,VolumeUp,ToggleMute,Quit};
struct PauseMenuPoint {int x,y;PauseMenuPoint(int px=0,int py=0):x(px),y(py){}};
struct PauseMenuRect {double x,y,w,h;};
inline PauseMenuRect pauseMenuRect(PauseMenuAction action,int width,int height){
 const double cx=width/2.,cy=height/2.;
 switch(action){
  case PauseMenuAction::Resume:return {cx-160,cy-125,320,30};
  case PauseMenuAction::Save:return {cx-160,cy-87,320,30};
  case PauseMenuAction::Load:return {cx-160,cy-49,320,30};
  case PauseMenuAction::SensitivityDown:return {cx-180,cy-10,32,32};
  case PauseMenuAction::SensitivityUp:return {cx+148,cy-10,32,32};
  case PauseMenuAction::VolumeDown:return {cx-180,cy+35,32,32};
  case PauseMenuAction::VolumeUp:return {cx+148,cy+35,32,32};
  case PauseMenuAction::ToggleMute:return {cx-160,cy+78,320,30};
  case PauseMenuAction::Quit:return {cx-160,cy+116,320,30};
  default:return {0,0,0,0};
 }
}
inline PauseMenuPoint pauseMenuCenter(PauseMenuAction action,int width,int height){
 const auto r=pauseMenuRect(action,width,height);return {int(r.x+r.w/2),int(r.y+r.h/2)};
}
inline PauseMenuAction pauseMenuNextAction(PauseMenuAction current,int direction){
 const PauseMenuAction actions[]={PauseMenuAction::Resume,PauseMenuAction::Save,PauseMenuAction::Load,PauseMenuAction::SensitivityDown,PauseMenuAction::SensitivityUp,PauseMenuAction::VolumeDown,PauseMenuAction::VolumeUp,PauseMenuAction::ToggleMute,PauseMenuAction::Quit};
 const int count=sizeof(actions)/sizeof(actions[0]);int index=-1;for(int i=0;i<count;i++)if(actions[i]==current){index=i;break;}
 if(direction==0)return current;
 if(index<0)return direction>0?actions[0]:actions[count-1];
 index=(index+(direction>0?1:count-1))%count;return actions[index];
}
inline PauseMenuAction pauseMenuPick(int mouseX,int mouseY,int logicalW,int logicalH,int drawableW,int drawableH){
 if(logicalW<=0||logicalH<=0||drawableW<=0||drawableH<=0||mouseX<0||mouseY<0||mouseX>=logicalW||mouseY>=logicalH||drawableW<420||drawableH<350)return PauseMenuAction::None;
 const double x=double(mouseX)*drawableW/logicalW,y=double(mouseY)*drawableH/logicalH;
 for(auto action:{PauseMenuAction::Resume,PauseMenuAction::Save,PauseMenuAction::Load,PauseMenuAction::SensitivityDown,PauseMenuAction::SensitivityUp,PauseMenuAction::VolumeDown,PauseMenuAction::VolumeUp,PauseMenuAction::ToggleMute,PauseMenuAction::Quit}){
  const auto r=pauseMenuRect(action,drawableW,drawableH);
  if(x>=r.x&&x<r.x+r.w&&y>=r.y&&y<r.y+r.h)return action;
 }
 return PauseMenuAction::None;
}
}
#endif
