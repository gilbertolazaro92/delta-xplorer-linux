#ifndef DX_ARCHITECTURE_HPP
#define DX_ARCHITECTURE_HPP
#include <vector>
#include <algorithm>
#include <cmath>
namespace dx {
struct Volume {
 float x,z,w,d,h;int sides;
 Volume(float x_,float z_,float w_,float d_,float h_,int sides_=4):x(x_),z(z_),w(w_),d(d_),h(h_),sides(sides_){}
};
struct FootPoint {float x,z;};
inline FootPoint footprintVertex(const Volume&v,int i){
 if(v.sides==8){static const float ux[8]={1,.7071067811865475f,0,-.7071067811865475f,-1,-.7071067811865475f,0,.7071067811865475f};static const float uz[8]={0,.7071067811865475f,1,.7071067811865475f,0,-.7071067811865475f,-1,-.7071067811865475f};i&=7;return {v.x+v.w/2+ux[i]*v.w/2,v.z+v.d/2+uz[i]*v.d/2};}
 i&=3;return {v.x+((i==1||i==2)?v.w:0),v.z+(i>=2?v.d:0)};
}
inline bool footprintContains(const Volume&v,float x,float z){
 if(x<v.x||x>v.x+v.w||z<v.z||z>v.z+v.d)return false;
 if(v.sides!=8)return true;
 for(int i=0;i<8;i++){auto a=footprintVertex(v,i),b=footprintVertex(v,i+1);if((double(b.x)-a.x)*(double(z)-a.z)-(double(b.z)-a.z)*(double(x)-a.x)<0)return false;}
 return true;
}
// Coordenadas inferiores; las proporciones y alturas de formas 1/2/4
// proceden de building() en 40-city.js. Forma 3: prisma de radio min(w,d)*.49.
inline std::vector<Volume> architecture(float x,float z,float w,float d,float h,int form){
 float cx=x+w/2,cz=z+d/2;std::vector<Volume> result;
 auto add=[&](float vx,float vz,float vw,float vd,float vh){result.push_back({vx-vw/2,vz-vd/2,vw,vd,vh});};
 if(form==1){add(cx-w*.3f,cz,w*.4f,d,h);add(cx+w*.2f,cz-d*.3f,w*.6f,d*.4f,h*.7f);}
 else if(form==2){add(cx-w*.34f,cz,w*.32f,d,h);add(cx+w*.34f,cz,w*.32f,d,h);add(cx,cz-d*.34f,w*.36f,d*.32f,h*.7f);}
 else if(form==3){float radius=std::min(w,d)*.49f;result.push_back({cx-radius,cz-radius,2*radius,2*radius,h,8});}
 else if(form==4){add(cx,cz,w,d,h*.45f);add(cx,cz,w*.72f,d*.72f,h*.8f);add(cx,cz,w*.42f,d*.42f,h);}
 else add(cx,cz,w,d,h);
 return result;
}
inline bool circleVolume(const Volume&b,float x,float z,float radius){
 if(b.sides==8){
  if(x<b.x-radius||x>b.x+b.w+radius||z<b.z-radius||z>b.z+b.d+radius)return false;
  bool inside=true,strict=true;double best=1.e30;
  for(int i=0;i<8;i++){auto a=footprintVertex(b,i),p=footprintVertex(b,i+1);double ex=double(p.x)-a.x,ez=double(p.z)-a.z,px=double(x)-a.x,pz=double(z)-a.z;
   double cross=ex*pz-ez*px;if(cross<0)inside=false;if(cross<=0)strict=false;
   double denominator=ex*ex+ez*ez,t=denominator>0?std::max(0.,std::min(1.,(px*ex+pz*ez)/denominator)):0;double dx=px-t*ex,dz=pz-t*ez;best=std::min(best,dx*dx+dz*dz);
  }
  return radius==0?strict:inside||best<double(radius)*radius;
 }
 if(radius==0)return x>b.x&&x<b.x+b.w&&z>b.z&&z<b.z+b.d;
 float dx=x-std::max(b.x,std::min(x,b.x+b.w)),dz=z-std::max(b.z,std::min(z,b.z+b.d));return dx*dx+dz*dz<radius*radius;}
}
#endif
