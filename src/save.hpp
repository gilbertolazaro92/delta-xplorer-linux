#ifndef DX_SAVE_HPP
#define DX_SAVE_HPP
#include "interior.hpp"
#include "weather.hpp"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstdio>
namespace dx {
struct Save {std::string seed="Habana";float x=0,z=0,yaw=0,pitch=0,y=0,vy=0;int quality=0;bool map=true;Visit visit;float hour=12;bool clock=false;WeatherState weather;};
inline void validate(const Save&s){
 if(!s.weather.valid())throw std::runtime_error("Estado meteorológico no válido");
 if(s.seed.empty()||s.seed.size()>128||s.seed.find_first_of("\r\n")!=std::string::npos)throw std::runtime_error("Semilla de partida no válida");
 hash32(s.seed);
 for(float v:{s.x,s.z,s.yaw,s.pitch,s.y,s.vy,s.visit.outsideX,s.visit.outsideZ,s.visit.outsideYaw})if(!std::isfinite(v)||std::abs(v)>10000)throw std::runtime_error("Coordenadas de partida no válidas");
 if(!std::isfinite(s.hour)||s.hour<0||s.hour>=24)throw std::runtime_error("Hora no válida");
 if(s.pitch < -75||s.pitch>75||s.quality<0||s.quality>1||s.visit.variant<0||s.visit.variant>=Interior::count)throw std::runtime_error("Opciones de partida no válidas");
 World w;w.generate(s.seed);Interior room(s.visit.variant);
 if((s.visit.inside?room.physics.blocked(s.x,s.z,s.y):(w.blocked(s.x,s.z)||std::abs(s.y)>.001f||std::abs(s.vy)>.001f))||w.blocked(s.visit.outsideX,s.visit.outsideZ))throw std::runtime_error("La posición guardada está bloqueada");
}
inline void writeSave(const std::string&path,const Save&s){
 validate(s);std::string tmp=path+".tmp";{std::ofstream f(tmp,std::ios::trunc);f<<"DXSAVE4\n"<<s.seed<<'\n'<<std::setprecision(9)<<s.x<<' '<<s.z<<' '<<s.yaw<<' '<<s.pitch<<' '<<s.quality<<' '<<int(s.map)<<' '<<int(s.visit.inside)<<' '<<s.visit.variant<<' '<<s.visit.outsideX<<' '<<s.visit.outsideZ<<' '<<s.visit.outsideYaw<<' '<<s.y<<' '<<s.vy<<' '<<s.hour<<' '<<int(s.clock)<<'\n'<<std::setprecision(17)<<int(s.weather.mode)<<' '<<int(s.weather.automatic)<<' '<<s.weather.time<<' '<<s.weather.elapsed<<' '<<s.weather.age<<' '<<s.weather.sequence;for(double value:s.weather.from)f<<' '<<value;f<<'\n';f.close();if(!f){std::remove(tmp.c_str());throw std::runtime_error("No se pudo escribir la partida");}}
 if(std::rename(tmp.c_str(),path.c_str())){std::remove(tmp.c_str());throw std::runtime_error("No se pudo reemplazar la partida");}
}
inline Save readSave(const std::string&path){
 std::ifstream f(path);if(!f)throw std::runtime_error("No hay partida guardada");f.seekg(0,std::ios::end);if(f.tellg()>2048)throw std::runtime_error("Partida demasiado grande");f.seekg(0);
 std::string magic;Save s;std::getline(f,magic);std::getline(f,s.seed);int map,inside;
 if((magic!="DXSAVE1"&&magic!="DXSAVE2"&&magic!="DXSAVE3"&&magic!="DXSAVE4")||!(f>>s.x>>s.z>>s.yaw>>s.pitch>>s.quality>>map>>inside>>s.visit.variant>>s.visit.outsideX>>s.visit.outsideZ>>s.visit.outsideYaw)||map<0||map>1||inside<0||inside>1)throw std::runtime_error("Formato de partida no válido");
 if((magic=="DXSAVE2"||magic=="DXSAVE3"||magic=="DXSAVE4")&&!(f>>s.y>>s.vy))throw std::runtime_error("Altura de partida no válida");
 if(magic=="DXSAVE3"||magic=="DXSAVE4"){int clock;if(!(f>>s.hour>>clock)||clock<0||clock>1)throw std::runtime_error("Reloj no válido");s.clock=clock;}
 if(magic=="DXSAVE4"){
  int mode,automatic;long long sequence;
  if(!(f>>mode>>automatic>>s.weather.time>>s.weather.elapsed>>s.weather.age>>sequence)||mode<0||mode>4||automatic<0||automatic>1||sequence<0||sequence>4294967295LL)throw std::runtime_error("Clima de partida no válido");
  s.weather.mode=Weather(mode);s.weather.automatic=automatic;s.weather.sequence=uint32_t(sequence);
  for(auto& value:s.weather.from)if(!(f>>value))throw std::runtime_error("Transición meteorológica no válida");
 }
 f>>std::ws;if(!f.eof())throw std::runtime_error("Datos sobrantes en la partida");s.map=map;s.visit.inside=inside;validate(s);return s;
}
}
#endif
