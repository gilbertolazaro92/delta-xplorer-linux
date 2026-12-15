#ifndef DX_TERRAIN_HPP
#define DX_TERRAIN_HPP
#include "rng.hpp"
#include <array>
#include <algorithm>
#include <cmath>
namespace dx {
// Port of hCtrl/NH/terrainBase/riverX/terrainH/BE/cityHeightAt in 40-city.js.
// Not yet connected to the playable World's flat ground or bridge floors.
class Terrain {
 int count_;double half_;std::array<double,16> controls_;std::array<double,169> nodes_;
 static double clamp(double x,double low,double high){return std::max(low,std::min(high,x));}
 static void coordinate(double x){if(!std::isfinite(x)||std::abs(x)>10000)throw std::runtime_error("Coordenada de relieve no válida");}
 double control(double u,double v)const{
  u=clamp(u,0,.999)*3;v=clamp(v,0,.999)*3;int i=int(std::floor(u)),j=int(std::floor(v));double fu=u-i,fv=v-j;
  auto at=[&](int a,int b){return controls_[size_t(std::max(0,std::min(3,j+b)))*4+std::max(0,std::min(3,i+a))];};
  return (at(0,0)*(1-fu)+at(1,0)*fu)*(1-fv)+(at(0,1)*(1-fu)+at(1,1)*fu)*fv;
 }
 void initialize(){
  if(count_<2||count_>12)throw std::runtime_error("Tamaño de relieve fuera de rango");
  for(double c:controls_)if(!std::isfinite(c)||c< -1||c>1)throw std::runtime_error("Control de relieve fuera de rango");
  nodes_.fill(0);
  for(int i=0;i<=count_;i++)for(int j=0;j<=count_;j++){
   double x=-half_+60*i,z=-half_+60*j,rad=std::max(std::abs(x),std::abs(z))/half_,fade=clamp((rad-.16)/.55,0,1);
   nodes_[size_t(i)*13+j]=control(double(i)/count_,double(j)/count_)*2.1*fade;
  }
 }
 public:
 Terrain(const std::string&seed,int count=6):count_(count),half_(count*30.){
  RNG rng(seed);for(auto&c:controls_)c=-1+rng.next()*2;initialize();
 }
 Terrain(const std::array<double,16>&controls,int count):count_(count),half_(count*30.),controls_(controls){initialize();}
 int blocks()const{return count_;}double half()const{return half_;}
 const std::array<double,16>& controls()const{return controls_;}
 double base(double x,double z)const{
  coordinate(x);coordinate(z);double gx=clamp((x+half_)/60,0,count_-.001),gz=clamp((z+half_)/60,0,count_-.001);
  int i=int(std::floor(gx)),j=int(std::floor(gz));double fx=gx-i,fz=gz-j;
  auto at=[&](int a,int b){return nodes_[size_t(i+a)*13+j+b];};
  double h=(at(0,0)*(1-fx)+at(1,0)*fx)*(1-fz)+(at(0,1)*(1-fx)+at(1,1)*fx)*fz;
  double outside=std::max(std::abs(x),std::abs(z))-(half_+10);
  if(outside>0)h+=std::pow(std::min(outside/330,1.4),2)*30+std::sin(x*.008+z*.005)*std::min(outside/60,2.5);
  return h;
 }
 double riverX(double z)const{coordinate(z);int street=std::max(1,count_/2-2);return -half_+60*street+std::sin(z*.013+1.7)*3+std::sin(z*.005+.4)*1.5;}
 double height(double x,double z)const{
  double h=base(x,z),distance=std::abs(x-riverX(z));
  if(distance<7){double t=distance<=4.5?1:std::max(0.,(7-distance)/2.5);h-=1.25*(t*t*(3-2*t));}return h;
 }
 double blockElevation(int i,int j)const{
  if(i<0||j<0||i>=count_||j>=count_)throw std::runtime_error("Manzana de relieve no válida");
  return base(-half_+60*(i+.5),-half_+60*(j+.5));
 }
 double cityHeight(double x,double z)const{
  coordinate(x);coordinate(z);int i=int(std::floor((x+half_)/60)),j=int(std::floor((z+half_)/60));
  if(i>=0&&j>=0&&i<count_&&j<count_&&std::abs(x-(-half_+60*(i+.5)))<22&&std::abs(z-(-half_+60*(j+.5)))<22)return blockElevation(i,j)+.18;
  return height(x,z);
 }
};
}
#endif
