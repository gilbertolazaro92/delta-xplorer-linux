#include "../src/pause_menu.hpp"
#include <cassert>
#include <iostream>
#include <utility>
int main(){
 size_t checks=0;
 for(auto size:{std::pair<int,int>{640,480},{800,600},{1024,600}})for(auto scale:{1.,1.25,1.5,2.}){
  const int lw=size.first,lh=size.second,dw=int(lw*scale),dh=int(lh*scale);
  for(auto action:{dx::PauseMenuAction::Resume,dx::PauseMenuAction::Save,dx::PauseMenuAction::Load,dx::PauseMenuAction::SensitivityDown,dx::PauseMenuAction::SensitivityUp,dx::PauseMenuAction::VolumeDown,dx::PauseMenuAction::VolumeUp,dx::PauseMenuAction::ToggleMute,dx::PauseMenuAction::Quit}){
   auto p=dx::pauseMenuCenter(action,dw,dh);int mx=int(double(p.x)*lw/dw),my=int(double(p.y)*lh/dh);
   assert(dx::pauseMenuPick(mx,my,lw,lh,dw,dh)==action);checks++;
  }
  assert(dx::pauseMenuPick(0,0,lw,lh,dw,dh)==dx::PauseMenuAction::None);assert(dx::pauseMenuPick(-1,lh/2,lw,lh,dw,dh)==dx::PauseMenuAction::None);checks+=2;
 }
 assert(dx::pauseMenuPick(1,1,0,600,800,600)==dx::PauseMenuAction::None);assert(dx::pauseMenuPick(1,1,800,600,200,200)==dx::PauseMenuAction::None);checks+=2;
 const dx::PauseMenuAction actions[]={dx::PauseMenuAction::Resume,dx::PauseMenuAction::Save,dx::PauseMenuAction::Load,dx::PauseMenuAction::SensitivityDown,dx::PauseMenuAction::SensitivityUp,dx::PauseMenuAction::VolumeDown,dx::PauseMenuAction::VolumeUp,dx::PauseMenuAction::ToggleMute,dx::PauseMenuAction::Quit};
 assert(dx::pauseMenuNextAction(dx::PauseMenuAction::None,1)==actions[0]);assert(dx::pauseMenuNextAction(dx::PauseMenuAction::None,-1)==actions[8]);checks+=2;
 for(size_t i=0;i<9;i++){assert(dx::pauseMenuNextAction(actions[i],1)==actions[(i+1)%9]);assert(dx::pauseMenuNextAction(actions[i],-1)==actions[(i+8)%9]);checks+=2;}
 assert(dx::pauseMenuNextAction(actions[3],0)==actions[3]);checks++;
 std::cout<<"Menú pausa: "<<checks<<" selección/HiDPI, navegación y entradas inválidas verificados\n";
}
