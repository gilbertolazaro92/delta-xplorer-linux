#ifndef DX_SETTINGS_HPP
#define DX_SETTINGS_HPP
#include <fstream>
#include <string>
#include <stdexcept>
#include <cstdio>
#include <cerrno>
#include <cmath>
#include <iomanip>
#include <limits>
namespace dx {
struct Settings {
 int width=800,height=600,quality=0,volume=35;
 bool map=true,muted=false;float mouseSensitivity=.12f;
};
inline void validateSettings(const Settings&s){
 if(!((s.width==640&&s.height==480)||(s.width==800&&s.height==600)||(s.width==1024&&s.height==600))||s.quality<0||s.quality>1||s.volume<0||s.volume>100||!std::isfinite(s.mouseSensitivity)||s.mouseSensitivity<.01f||s.mouseSensitivity>1.f)throw std::runtime_error("Ajustes fuera de rango");
}
inline bool sameSettings(const Settings&a,const Settings&b){return a.width==b.width&&a.height==b.height&&a.quality==b.quality&&a.volume==b.volume&&a.map==b.map&&a.muted==b.muted&&a.mouseSensitivity==b.mouseSensitivity;}
struct SettingsOverrides {bool resolution=false,quality=false,volume=false,mouseSensitivity=false;};
inline Settings mergeSettings(const Settings&stored,const Settings&command,const SettingsOverrides&flags){
 Settings next=stored;
 if(flags.resolution){next.width=command.width;next.height=command.height;}
 if(flags.quality)next.quality=command.quality;
 if(flags.volume)next.volume=command.volume;
 if(flags.mouseSensitivity)next.mouseSensitivity=command.mouseSensitivity;
 validateSettings(next);return next;
}
// Missing file is normal. Malformed/unreadable files throw without changing out.
inline bool readSettings(const std::string&path,Settings&out){
 errno=0;std::ifstream f(path);if(!f){if(errno==ENOENT)return false;throw std::runtime_error("No se pudieron abrir los ajustes");}
 f.seekg(0,std::ios::end);auto size=f.tellg();if(size<0||size>256)throw std::runtime_error("Tamaño de ajustes no válido");f.seekg(0);
 std::string magic;Settings next;int map,muted;
 if(!(f>>magic)||(magic!="DXCFG1"&&magic!="DXCFG2")||!(f>>next.width>>next.height>>next.quality>>next.volume>>map>>muted)||map<0||map>1||muted<0||muted>1)throw std::runtime_error("Formato de ajustes no válido");
 if(magic=="DXCFG2"&&!(f>>next.mouseSensitivity))throw std::runtime_error("Falta sensibilidad del ratón en ajustes");
 next.map=map;next.muted=muted;validateSettings(next);f>>std::ws;if(!f.eof())throw std::runtime_error("Datos sobrantes en ajustes");out=next;return true;
}
inline void writeSettings(const std::string&path,const Settings&s){
 validateSettings(s);std::string temp=path+".tmp";
 {std::ofstream f(temp,std::ios::trunc);f<<"DXCFG2\n"<<s.width<<' '<<s.height<<' '<<s.quality<<' '<<s.volume<<' '<<int(s.map)<<' '<<int(s.muted)<<' '<<std::setprecision(std::numeric_limits<float>::max_digits10)<<s.mouseSensitivity<<'\n';f.close();if(!f){std::remove(temp.c_str());throw std::runtime_error("No se pudieron escribir los ajustes");}}
 if(std::rename(temp.c_str(),path.c_str())){std::remove(temp.c_str());throw std::runtime_error("No se pudieron reemplazar los ajustes");}
}
}
#endif
