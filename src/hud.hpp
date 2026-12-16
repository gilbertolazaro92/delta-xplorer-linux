#ifndef DX_HUD_HPP
#define DX_HUD_HPP
#include <SDL_opengl.h>
#include <string>
#include <vector>
#include "font_data.hpp"
namespace dx {
struct HUD {
 GLuint texture=0;
 void init(){std::vector<unsigned char> pixels(128*256,0);for(int c=0;c<224;c++)for(int y=0;y<16;y++)for(int x=0;x<8;x++)if(fontRows[c*16+y]&(1<<x))pixels[((c/16)*16+y)*128+(c%16)*8+x]=255;
 glGenTextures(1,&texture);glBindTexture(GL_TEXTURE_2D,texture);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);glTexImage2D(GL_TEXTURE_2D,0,GL_ALPHA,128,256,0,GL_ALPHA,GL_UNSIGNED_BYTE,pixels.data());}
 void begin(int w,int h){glDisable(GL_DEPTH_TEST);glDisable(GL_CULL_FACE);glDisable(GL_FOG);glDisableClientState(GL_VERTEX_ARRAY);glDisableClientState(GL_COLOR_ARRAY);glMatrixMode(GL_PROJECTION);glPushMatrix();glLoadIdentity();glOrtho(0,w,h,0,-1,1);glMatrixMode(GL_MODELVIEW);glPushMatrix();glLoadIdentity();}
 void panel(float x,float y,float w,float h){glDisable(GL_TEXTURE_2D);glColor3f(.045f,.065f,.085f);glBegin(GL_QUADS);glVertex2f(x,y);glVertex2f(x+w,y);glVertex2f(x+w,y+h);glVertex2f(x,y+h);glEnd();}
 void button(float x,float y,float w,float h,bool active=false){glDisable(GL_TEXTURE_2D);glColor3f(active?.22f:.11f,active?.34f:.16f,active?.38f:.2f);glBegin(GL_QUADS);glVertex2f(x,y);glVertex2f(x+w,y);glVertex2f(x+w,y+h);glVertex2f(x,y+h);glEnd();}
 void text(float x,float y,const std::string&s,int maxChars=90){glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,texture);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glColor3f(.94f,.94f,.85f);glBegin(GL_QUADS);int count=0;
 for(size_t i=0;i<s.size()&&count<maxChars;count++){unsigned c=static_cast<unsigned char>(s[i++]);if(c>=192&&c<224&&i<s.size()){c=((c&31)<<6)|(static_cast<unsigned char>(s[i++])&63);}else if(c>=224){while(i<s.size()&&(static_cast<unsigned char>(s[i])&192)==128)i++;c='?';}if(c<32||c>255)c='?';unsigned k=c-32;float u=(k%16)*8/128.f,v=(k/16)*16/256.f;glTexCoord2f(u,v);glVertex2f(x,y);glTexCoord2f(u+8/128.f,v);glVertex2f(x+8,y);glTexCoord2f(u+8/128.f,v+16/256.f);glVertex2f(x+8,y+16);glTexCoord2f(u,v+16/256.f);glVertex2f(x,y+16);x+=8;}
 glEnd();glDisable(GL_TEXTURE_2D);glDisable(GL_BLEND);}
 void end(){glPopMatrix();glMatrixMode(GL_PROJECTION);glPopMatrix();glMatrixMode(GL_MODELVIEW);glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_COLOR_ARRAY);glEnable(GL_DEPTH_TEST);glEnable(GL_CULL_FACE);glEnable(GL_FOG);}
 void destroy(){if(texture)glDeleteTextures(1,&texture);texture=0;}
};
}
#endif
