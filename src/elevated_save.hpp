#ifndef DX_ELEVATED_SAVE_HPP
#define DX_ELEVATED_SAVE_HPP
#include "elevated_visit.hpp"
#include <locale>
namespace dx {
struct ElevatedSave {
 std::string seed="Habana";int quality=0;bool map=true;float hour=12;bool clock=false;WeatherState weather;ElevatedVisit player;
 bool importedLegacy=false; // Runtime provenance, not persisted.
};
inline ElevatedSave importElevated(const Save&legacy){
 World world;world.generate(legacy.seed);CityElevation city(world);auto restored=restoreElevated(legacy,city);
 ElevatedSave out;out.seed=legacy.seed;out.quality=legacy.quality;out.map=legacy.map;out.hour=legacy.hour;out.clock=legacy.clock;out.weather=legacy.weather;out.player=ElevatedVisit(restored);out.importedLegacy=true;return out;
}
inline void validateElevated(const ElevatedSave&s){
 if(s.seed.empty()||s.seed.size()>128||s.seed.find_first_of("\r\n")!=std::string::npos)throw std::runtime_error("Semilla elevada no válida");
 hash32(s.seed);
 if(s.quality<0||s.quality>1||!std::isfinite(s.hour)||s.hour<0||s.hour>=24||!s.weather.valid())throw std::runtime_error("Opciones elevadas no válidas");
 const auto&p=s.player;
 if(p.visit.variant<0||p.visit.variant>=Interior::count||!std::isfinite(p.yaw)||std::abs(p.yaw)>10000||!std::isfinite(p.pitch)||std::abs(p.pitch)>75||!std::isfinite(p.visit.outsideYaw)||std::abs(p.visit.outsideYaw)>10000)throw std::runtime_error("Orientación/visita elevada no válida");
 auto finite=[](const Player&b){for(float v:{b.x,b.y,b.z,b.vy})if(!std::isfinite(v))return false;return std::abs(b.x)<1000&&std::abs(b.z)<1000&&std::abs(b.y)<1000&&std::abs(b.vy)<=100;};
 if(!finite(p.body)||!finite(p.returnPoint))throw std::runtime_error("Cuerpo elevado no válido");
 World world;world.generate(s.seed);CityElevation city(world);auto physics=city.physics();
 auto exterior=[&](const Player&b){return !physics.blocked(b.x,b.z,b.y)&&b.y>=city.terrain().cityHeight(b.x,b.z)-.003&&(!b.grounded||(std::abs(b.vy)<1e-5&&std::abs(physics.support(b.x,b.z,b.y)-b.y)<.003));};
 if(!p.returnPoint.grounded||std::abs(p.returnPoint.vy)>1e-5||!exterior(p.returnPoint))throw std::runtime_error("Regreso elevado no válido");
 if(p.visit.inside){Interior room(p.visit.variant);if(room.physics.blocked(p.body.x,p.body.z,p.body.y)||(p.body.grounded&&(std::abs(p.body.vy)>1e-5||std::abs(room.physics.support(p.body.x,p.body.z,p.body.y)-p.body.y)>.003)))throw std::runtime_error("Interior elevado no válido");}
 else if(!exterior(p.body))throw std::runtime_error("Exterior elevado bloqueado o sin apoyo");
}
inline void writeElevatedSave(const std::string&path,const ElevatedSave&s){
 validateElevated(s);
 {std::ifstream existing(path);if(existing){std::string header;std::getline(existing,header);if(header!="DXSAVE5")throw std::runtime_error("Usa otro archivo: no se sobrescribe una partida antigua o desconocida");}}
 const std::string tmp=path+".tmp";
 {std::ofstream f(tmp,std::ios::trunc);f.imbue(std::locale::classic());const auto&p=s.player;
 f<<"DXSAVE5\n"<<s.seed<<"\n6 "<<s.quality<<' '<<int(s.map)<<' '<<std::setprecision(9)<<s.hour<<' '<<int(s.clock)<<' '<<p.yaw<<' '<<p.pitch<<' '<<int(p.visit.inside)<<' '<<p.visit.variant<<' '<<p.visit.outsideYaw<<'\n';
 for(const auto&b:{p.body,p.returnPoint})f<<b.x<<' '<<b.y<<' '<<b.z<<' '<<b.vy<<' '<<int(b.grounded)<<'\n';
 f<<std::setprecision(17)<<int(s.weather.mode)<<' '<<int(s.weather.automatic)<<' '<<s.weather.time<<' '<<s.weather.elapsed<<' '<<s.weather.age<<' '<<s.weather.sequence;for(double v:s.weather.from)f<<' '<<v;f<<'\n';
 f.close();if(!f){std::remove(tmp.c_str());throw std::runtime_error("No se pudo escribir la partida elevada");}}
 if(std::rename(tmp.c_str(),path.c_str())){std::remove(tmp.c_str());throw std::runtime_error("No se pudo reemplazar la partida elevada");}
}
inline ElevatedSave readElevatedSave(const std::string&path){
 std::ifstream f(path);f.imbue(std::locale::classic());if(!f)throw std::runtime_error("No hay partida elevada");f.seekg(0,std::ios::end);if(f.tellg()>4096)throw std::runtime_error("Partida elevada demasiado grande");f.seekg(0);
 std::string header;std::getline(f,header);
 if(header!="DXSAVE5"){
  if(header!="DXSAVE1"&&header!="DXSAVE2"&&header!="DXSAVE3"&&header!="DXSAVE4")throw std::runtime_error("Cabecera elevada desconocida");
  return importElevated(readSave(path));
 }
 ElevatedSave s;std::getline(f,s.seed);auto&p=s.player;int n,map,clock,inside;
 if(!(f>>n>>s.quality>>map>>s.hour>>clock>>p.yaw>>p.pitch>>inside>>p.visit.variant>>p.visit.outsideYaw)||n!=6||map<0||map>1||clock<0||clock>1||inside<0||inside>1)throw std::runtime_error("Opciones de partida elevada dañadas");
 s.map=map;s.clock=clock;p.visit.inside=inside;
 for(auto*b:{&p.body,&p.returnPoint}){int grounded;if(!(f>>b->x>>b->y>>b->z>>b->vy>>grounded)||grounded<0||grounded>1)throw std::runtime_error("Altura/apoyo de partida elevada dañados");b->grounded=grounded;}
 int mode,automatic;long long sequence;
 if(!(f>>mode>>automatic>>s.weather.time>>s.weather.elapsed>>s.weather.age>>sequence)||mode<0||mode>4||automatic<0||automatic>1||sequence<0||sequence>4294967295LL)throw std::runtime_error("Clima elevado dañado");
 s.weather.mode=Weather(mode);s.weather.automatic=automatic;s.weather.sequence=uint32_t(sequence);for(auto&v:s.weather.from)if(!(f>>v))throw std::runtime_error("Transición elevada dañada");
 f>>std::ws;if(!f.eof())throw std::runtime_error("Datos sobrantes en partida elevada");
 p.visit.outsideX=p.returnPoint.x;p.visit.outsideZ=p.returnPoint.z;validateElevated(s);return s;
}
}
#endif
