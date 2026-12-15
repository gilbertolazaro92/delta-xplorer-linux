#include "../src/settings.hpp"
#include <cassert>
#include <sstream>
#include <iterator>
#include <utility>
#include <iostream>
static std::string bytes(const std::string&path){std::ifstream f(path);return std::string(std::istreambuf_iterator<char>(f),{});}
int main(){
 const std::string path="/tmp/dx-ajustes-prueba";std::remove(path.c_str());std::remove((path+".tmp").c_str());
 dx::Settings settings;settings.volume=17;auto before=settings;assert(!dx::readSettings(path,settings)&&dx::sameSettings(before,settings));
 int cases=0;
 for(auto size:{std::pair<int,int>(640,480),{800,600},{1024,600}})for(int quality=0;quality<2;quality++)for(int volume:{0,35,100})for(int bits=0;bits<4;bits++){
  dx::Settings s;s.width=size.first;s.height=size.second;s.quality=quality;s.volume=volume;s.map=bits&1;s.muted=bits&2;
  dx::writeSettings(path,s);dx::Settings loaded;assert(dx::readSettings(path,loaded)&&dx::sameSettings(s,loaded));assert(!std::ifstream(path+".tmp").good());cases++;
 }
 dx::Settings valid;dx::writeSettings(path,valid);auto original=bytes(path);
 for(int kind=0;kind<5;kind++){
  auto s=valid;switch(kind){case 0:s.width=123;break;case 1:s.height=0;break;case 2:s.quality=2;break;case 3:s.volume=-1;break;default:s.volume=101;}
  bool rejected=false;try{dx::writeSettings(path,s);}catch(const std::exception&){rejected=true;}assert(rejected&&bytes(path)==original);
 }
 for(auto bad:{"", "DXCFG2 800 600 0 35 1 0", "DXCFG1 800 600 0 35 2 0", "DXCFG1 800 600 0 35 1 -1", "DXCFG1 640 600 0 35 1 0", "DXCFG1 800 600 0 35 1", "DXCFG1 800 600 0 nan 1 0", "DXCFG1 800 600 0 35 1 0 EXTRA"}){
  {std::ofstream f(path);f<<bad;}auto s=before;bool rejected=false;try{dx::readSettings(path,s);}catch(const std::exception&){rejected=true;}assert(rejected&&dx::sameSettings(s,before)&&bytes(path)==bad);
 }
 {std::ofstream f(path);f<<std::string(257,'x');}bool oversized=false;try{dx::readSettings(path,settings);}catch(const std::exception&){oversized=true;}assert(oversized);
 dx::Settings stored,command;stored.width=1024;stored.height=600;stored.quality=1;stored.volume=80;stored.map=false;stored.muted=true;
 command.width=640;command.height=480;command.quality=0;command.volume=12;
 for(int bits=0;bits<8;bits++){dx::SettingsOverrides flags;flags.resolution=bits&1;flags.quality=bits&2;flags.volume=bits&4;auto result=dx::mergeSettings(stored,command,flags);
  assert(result.width==((bits&1)?640:1024)&&result.height==((bits&1)?480:600));assert(result.quality==((bits&2)?0:1)&&result.volume==((bits&4)?12:80)&&!result.map&&result.muted);
 }
 bool failed=false;try{dx::writeSettings("/no/such/dx-directory/settings.cfg",valid);}catch(const std::exception&){failed=true;}assert(failed);
 std::remove(path.c_str());std::remove((path+".tmp").c_str());std::cout<<"Ajustes: "<<cases<<" roundtrips, archivo ausente/corrupto/sobredimensionado, precedencia CLI y conservación ante fallo correctos\n";
}
