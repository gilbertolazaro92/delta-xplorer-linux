#ifndef DX_RNG_HPP
#define DX_RNG_HPP
#include <cstdint>
#include <string>
#include <stdexcept>
namespace dx {
// La fuente JS procesa unidades UTF-16, no bytes UTF-8.
inline uint32_t hash32(const std::string& s) {
 uint32_t h=2166136261u;
 for(size_t i=0;i<s.size();) {
  uint32_t c=static_cast<unsigned char>(s[i++]); unsigned n=0;
  if(c>=0xC2&&c<=0xDF){c&=31;n=1;}
  else if(c>=0xE0&&c<=0xEF){c&=15;n=2;}
  else if(c>=0xF0&&c<=0xF4){c&=7;n=3;}
  else if(c>=128)throw std::runtime_error("Semilla UTF-8 no válida");
  for(unsigned k=0;k<n;k++) {if(i>=s.size())throw std::runtime_error("Semilla UTF-8 incompleta");uint32_t t=static_cast<unsigned char>(s[i++]);if((t&192)!=128)throw std::runtime_error("Semilla UTF-8 no válida");c=(c<<6)|(t&63);}
  if((n==1&&c<128)||(n==2&&c<2048)||(n==3&&c<65536)||c>0x10FFFF||(c>=0xD800&&c<=0xDFFF))throw std::runtime_error("Semilla UTF-8 no válida");
  if(c>65535){c-=65536;h=(h^(0xD800u+(c>>10)))*16777619u;c=0xDC00u+(c&1023);}
  h=(h^c)*16777619u;
 }
 return h;
}
struct RNG {
 uint32_t state;
 explicit RNG(const std::string& seed):state(hash32(seed)^0x9e3779b9u){}
 uint32_t next_u32(){uint32_t t=(state+=0x6D2B79F5u);t=(t^(t>>15))*(1u|t);t=(t+((t^(t>>7))*(61u|t)))^t;return t^(t>>14);}
 double next(){return next_u32()/4294967296.0;}
};
}
#endif
