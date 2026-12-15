#include "../src/settings.hpp"
#include <cassert>
#include <sstream>
#include <iterator>
#include <utility>
#include <iostream>
#include <limits>
static std::string bytes(const std::string&path){std::ifstream f(path);return std::string(std::istreambuf_iterator<char>(f),{});}
int main(){
 const std::string path="/tmp/dx-ajustes-prueba";std::remove(path.c_str());std::remove((path+".tmp").c_str());
 dx::Settings settings;settings.volume=17;auto before=settings;assert(!dx::readSettings(path,settings)&&dx::sameSettings(before,settings));
 int cases=0;
 for(auto size:{std::pair<int,int>(640,480),{800,600},{1024,600}})for(int quality=0;quality<2;quality++)for(int volume:{0,35,100})for(int bits=0;bits<4;bits++)for(float sensitivity:{.01f,.12f,.45f,1.f}){
  dx::Settings s;s.width=size.first;s.height=size.second;s.quality=quality;s.volume=volume;s.map=bits&1;s.muted=bits&2;s.mouseSensitivity=sensitivity;
  dx::writeSettings(path,s);assert(bytes(path).find("DXCFG2\n")==0);dx::Settings loaded;assert(dx::readSettings(path,loaded)&&dx::sameSettings(s,loaded));assert(!std::ifstream(path+".tmp").good());cases++;
 }
 // Read the old format unchanged, default sensitivity, then upgrade atomically to CFG2.
 {std::ofstream f(path);f<<"DXCFG1\n1024 600 1 80 0 1\n";}dx::Settings legacy;assert(dx::readSettings(path,legacy));assert(legacy.width==1024&&legacy.volume==80&&!legacy.map&&legacy.muted&&legacy.mouseSensitivity==.12f);dx::writeSettings(path,legacy);assert(bytes(path).find("DXCFG2\n")==0);dx::Settings upgraded;assert(dx::readSettings(path,upgraded)&&dx::sameSettings(legacy,upgraded));
 dx::Settings valid;dx::writeSettings(path,valid);auto original=bytes(path);
 for(int kind=0;kind<9;kind++){
  auto s=valid;switch(kind){case 0:s.width=123;break;case 1:s.height=0;break;case 2:s.quality=2;break;case 3:s.volume=-1;break;case 4:s.volume=101;break;case 5:s.mouseSensitivity=.009f;break;case 6:s.mouseSensitivity=1.01f;break;case 7:s.mouseSensitivity=std::numeric_limits<float>::quiet_NaN();break;default:s.mouseSensitivity=std::numeric_limits<float>::infinity();}
  bool rejected=false;try{dx::writeSettings(path,s);}catch(const std::exception&){rejected=true;}assert(rejected&&bytes(path)==original);
 }
 for(auto bad:{"", "DXCFG3 800 600 0 35 1 0", "DXCFG2 800 600 0 35 1 0", "DXCFG1 800 600 0 35 2 0", "DXCFG1 800 600 0 35 1 -1", "DXCFG1 640 600 0 35 1 0", "DXCFG1 800 600 0 35 1", "DXCFG1 800 600 0 nan 1 0", "DXCFG1 800 600 0 35 1 0 EXTRA", "DXCFG2 800 600 0 35 1 0 nan", "DXCFG2 800 600 0 35 1 0 0", "DXCFG2 800 600 0 35 1 0 1.1", "DXCFG2 800 600 0 35 1 0 0.2 EXTRA"}){
  {std::ofstream f(path);f<<bad;}auto s=before;bool rejected=false;try{dx::readSettings(path,s);}catch(const std::exception&){rejected=true;}assert(rejected&&dx::sameSettings(s,before)&&bytes(path)==bad);
 }
 {std::ofstream f(path);f<<std::string(257,'x');}bool oversized=false;try{dx::readSettings(path,settings);}catch(const std::exception&){oversized=true;}assert(oversized);
 dx::Settings stored,command;stored.width=1024;stored.height=600;stored.quality=1;stored.volume=80;stored.map=false;stored.muted=true;stored.mouseSensitivity=.8f;
 command.width=640;command.height=480;command.quality=0;command.volume=12;command.mouseSensitivity=.3f;
 for(int bits=0;bits<16;bits++){dx::SettingsOverrides flags;flags.resolution=bits&1;flags.quality=bits&2;flags.volume=bits&4;flags.mouseSensitivity=bits&8;auto result=dx::mergeSettings(stored,command,flags);
  assert(result.width==((bits&1)?640:1024)&&result.height==((bits&1)?480:600));assert(result.quality==((bits&2)?0:1)&&result.volume==((bits&4)?12:80)&&!result.map&&result.muted);assert(result.mouseSensitivity==((bits&8)?.3f:.8f));
 }
 bool failed=false;try{dx::writeSettings("/no/such/dx-directory/settings.cfg",valid);}catch(const std::exception&){failed=true;}assert(failed);
 std::remove(path.c_str());std::remove((path+".tmp").c_str());std::cout<<"Ajustes DXCFG2: "<<cases<<" roundtrips, migración DXCFG1, sensibilidad/límites/corrupción, precedencia CLI y conservación ante fallo correctos\n";
}
