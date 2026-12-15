#include "../src/save.hpp"
#include <cassert>
#include <limits>
#include <iostream>
static void rejects(dx::Save s){bool fail=false;try{dx::validate(s);}catch(const std::exception&){fail=true;}assert(fail);}
int main(){
 const std::string path="/tmp/dx-save-prueba";dx::Save s;dx::writeSave(path,s);auto t=dx::readSave(path);assert(t.seed==s.seed&&!t.visit.inside);
 for(int v=0;v<3;v++){s.visit.inside=true;s.visit.variant=v;s.x=0;s.z=2.8f;s.seed="España";dx::writeSave(path,s);t=dx::readSave(path);assert(t.visit.inside&&t.visit.variant==v&&std::abs(t.z-s.z)<1e-5f);}
 s.visit.variant=2;s.x=-2.75f;s.z=-2.8f;s.y=1.6f;dx::writeSave(path,s);t=dx::readSave(path);assert(std::abs(t.y-1.6f)<1e-5f&&t.visit.variant==2);
 {std::ofstream f(path);f<<"DXSAVE1\nHabana\n0 0 0 0 0 1 0 0 0 0 0\n";}t=dx::readSave(path);assert(t.y==0&&t.vy==0&&!t.visit.inside);
 {std::ofstream f(path);f<<"DXSAVE2\nHabana\n0 2.8 0 0 0 1 1 0 0 0 0 .3 2\n";}t=dx::readSave(path);assert(t.hour==12&&!t.clock&&std::abs(t.y-.3f)<1e-5f);
 s.y=0;s.x=0;s.z=2.8f;dx::writeSave(path,s);
 s.hour=0;s.clock=true;dx::writeSave(path,s);t=dx::readSave(path);assert(t.hour==0&&t.clock);
 auto good=s;s.seed=std::string(300,'A');rejects(s);s=good;s.x=std::numeric_limits<float>::infinity();rejects(s);s=good;s.visit.variant=9;rejects(s);s=good;s.quality=-1;rejects(s);s=good;s.x=10;rejects(s);s=good;s.x=1.5f;s.z=0; s.visit.variant=0;rejects(s);
 s=good;s.y=.3f;s.vy=2.f;dx::writeSave(path,s);t=dx::readSave(path);assert(std::abs(t.y-.3f)<1e-5f&&t.vy==2.f);s=good;dx::writeSave(path,s);s.x=1.5f;s.z=0;s.visit.variant=0;
 // Una validación fallida no modifica la partida previa.
 try{dx::writeSave(path,s);}catch(const std::exception&){}assert(dx::readSave(path).seed==good.seed);
 for(const std::string bad:{"", "DXSAVE9\nHabana\n", "DXSAVE1\nHabana\n0 0 0 0 0 0 0 0 0 0 0 EXTRA", "DXSAVE1\nHabana\n0 0 0 0 0 2 0 0 0 0 0"}){
  {std::ofstream f(path);f<<bad;}bool fail=false;try{dx::readSave(path);}catch(const std::exception&){fail=true;}assert(fail);
 }
 // V3 retains time and migrates weather to clear/manual.
 {std::ofstream f(path);f<<"DXSAVE3\nHabana\n0 0 0 0 0 1 0 0 0 0 0 0 0 18 1\n";}
 t=dx::readSave(path);assert(t.hour==18&&t.clock&&t.weather.mode==dx::Weather::Clear&&!t.weather.automatic);
 s=dx::Save();s.weather.select(dx::Weather::Storm);s.weather.automatic=true;s.weather.advance(91.25,dx::hash32(s.seed));
 s.weather.select(dx::Weather::Snow);s.weather.advance(.73,dx::hash32(s.seed));dx::writeSave(path,s);t=dx::readSave(path);
 assert(t.weather.mode==s.weather.mode&&t.weather.automatic&&t.weather.time==s.weather.time&&t.weather.elapsed==s.weather.elapsed&&t.weather.sequence==s.weather.sequence&&t.weather.age==s.weather.age);
 for(int i=0;i<5;i++)assert(t.weather.from[i]==s.weather.from[i]);
 s.weather.advance(180,dx::hash32(s.seed));t.weather.advance(180,dx::hash32(t.seed));assert(t.weather.mode==s.weather.mode&&t.weather.sequence==s.weather.sequence&&t.weather.time==s.weather.time);
 auto valid=s;for(int kind=0;kind<6;kind++){s=valid;switch(kind){case 0:s.weather.mode=dx::Weather(8);break;case 1:s.weather.age=-1;break;case 2:s.weather.elapsed=90;break;case 3:s.weather.time=std::numeric_limits<double>::infinity();break;case 4:s.weather.from[0]=.7;break;default:s.weather.from[0]=std::numeric_limits<double>::quiet_NaN();}rejects(s);}
 for(auto tail:{"9 0 0 0 4 0 1 0 0 0 0", "0 2 0 0 4 0 1 0 0 0 0", "0 0 0 0 4 -1 1 0 0 0 0", "0 0 0 0 4 4294967296 1 0 0 0 0", "0 0 0 90 4 0 1 0 0 0 0", "0 0 0 0 4 0 .2 0 0 0 0", "0 0 0 0 4 0 1 0 0 0", "0 0 0 0 4 0 1 0 0 0 0 EXTRA"}){
  {std::ofstream f(path);f<<"DXSAVE4\nHabana\n0 0 0 0 0 1 0 0 0 0 0 0 0 12 0\n"<<tail<<'\n';}
  bool rejected=false;try{dx::readSave(path);}catch(const std::exception&){rejected=true;}assert(rejected);
 }
 // Invalid meteorology must leave the previous valid save untouched.
 s=dx::Save();dx::writeSave(path,s);s.weather.age=5;try{dx::writeSave(path,s);}catch(const std::exception&){}assert(dx::readSave(path).weather.age==4);
 std::remove(path.c_str());std::cout<<"Partidas: DXSAVE4, migración V1/V2/V3, clima y tres interiores, UTF-8, validación, datos dañados y conservación del archivo previo: correcto\n";
}
