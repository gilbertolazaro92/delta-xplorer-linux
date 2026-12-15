#include "../src/elevated_save.hpp"
#include <cassert>
#include <iostream>
#include <iterator>
#include <limits>
static std::string bytes(const std::string&p){std::ifstream f(p,std::ios::binary);return std::string(std::istreambuf_iterator<char>(f),{});}
static void text(const std::string&p,const std::string&s){std::ofstream f(p);f<<s;}
static std::string corrupt(const std::string&blob,size_t line,size_t field,const std::string&value){
 std::istringstream input(blob);std::vector<std::string> lines;std::string s;while(std::getline(input,s))lines.push_back(s);assert(line<lines.size());std::istringstream fields(lines[line]);std::vector<std::string> tokens;while(fields>>s)tokens.push_back(s);assert(field<tokens.size());tokens[field]=value;lines[line].clear();for(const auto&t:tokens)lines[line]+=t+" ";s.clear();for(const auto&l:lines)s+=l+"\n";return s;
}
static void equal(const dx::ElevatedSave&a,const dx::ElevatedSave&b){
 assert(a.seed==b.seed&&a.quality==b.quality&&a.map==b.map&&a.hour==b.hour&&a.clock==b.clock);assert(a.player.yaw==b.player.yaw&&a.player.pitch==b.player.pitch&&a.player.visit.inside==b.player.visit.inside&&a.player.visit.variant==b.player.visit.variant&&a.player.visit.outsideYaw==b.player.visit.outsideYaw);
 for(int i=0;i<2;i++){const auto&x=i?a.player.returnPoint:a.player.body;const auto&y=i?b.player.returnPoint:b.player.body;assert(x.x==y.x&&x.y==y.y&&x.z==y.z&&x.vy==y.vy&&x.grounded==y.grounded);}
 assert(a.weather.mode==b.weather.mode&&a.weather.automatic==b.weather.automatic&&a.weather.time==b.weather.time&&a.weather.elapsed==b.weather.elapsed&&a.weather.age==b.weather.age&&a.weather.sequence==b.weather.sequence&&a.weather.from==b.weather.from);
}
int main(){
 const std::string path="/tmp/dx-elevated-save-test",old="/tmp/dx-elevated-save-legacy";std::remove(path.c_str());std::remove(old.c_str());int rounds=0,rejections=0;
 for(const char*seed:{"Habana","EM250","España🌆"}){
  dx::Save legacy;legacy.seed=seed;auto s=dx::importElevated(legacy);s.quality=1;s.map=false;s.hour=23.75f;s.clock=true;s.player.yaw=137.125f;s.player.pitch=-61.5f;s.player.visit.outsideYaw=-123;
  s.weather.select(dx::Weather::Storm);s.weather.automatic=true;s.weather.advance(91.25,dx::hash32(seed));s.weather.select(dx::Weather::Snow);s.weather.advance(.73,dx::hash32(seed));
  dx::writeElevatedSave(path,s);auto result=dx::readElevatedSave(path);equal(s,result);assert(!result.importedLegacy);rounds++;
  dx::World w;w.generate(seed);dx::CityElevation city(w);auto physics=city.physics();physics.jump(s.player.body);for(int i=0;i<10;i++){assert(physics.update(s.player.body,0,0,.01f));}assert(!s.player.body.grounded);
  dx::writeElevatedSave(path,s);result=dx::readElevatedSave(path);equal(s,result);auto originalBody=s.player.body,loadedBody=result.player.body;for(int i=0;i<100;i++){physics.update(originalBody,0,0,.01f);physics.update(loadedBody,0,0,.01f);}assert(originalBody.y==loadedBody.y&&originalBody.vy==loadedBody.vy&&loadedBody.grounded);rounds++;
  for(int variant=0;variant<5;variant++){
   legacy.visit.inside=true;legacy.visit.variant=variant;legacy.x=0;legacy.z=variant==3?6.f:2.8f;legacy.y=0;legacy.vy=0;
   if(variant==2){legacy.x=-2.75f;legacy.z=-2.8f;legacy.y=1.6f;}
   if(variant==1){legacy.y=.3f;legacy.vy=2;}
   auto interior=dx::importElevated(legacy);dx::writeElevatedSave(path,interior);equal(interior,dx::readElevatedSave(path));rounds++;
  }
 }
 // Legacy reads import only in memory; attempting to write V5 over V1–4 is refused.
 for(int version=1;version<=4;version++){
  std::ostringstream f;f<<"DXSAVE"<<version<<"\nHabana\n0 0 0 0 0 1 0 0 0 0 0";if(version>=2)f<<" 0 0";if(version>=3)f<<" 18 1";if(version==4)f<<"\n0 0 0 0 4 0 1 0 0 0 0";f<<'\n';text(old,f.str());auto before=bytes(old);auto s=dx::readElevatedSave(old);assert(s.importedLegacy&&bytes(old)==before);bool rejected=false;try{dx::writeElevatedSave(old,s);}catch(const std::exception&){rejected=true;}assert(rejected&&bytes(old)==before);dx::writeElevatedSave(path,s);equal(s,dx::readElevatedSave(path));rounds++;
 }
 auto good=dx::importElevated(dx::Save());dx::writeElevatedSave(path,good);const auto blob=bytes(path);
 auto rejectRead=[&](const std::string&value){text(path,value);bool rejected=false;try{dx::readElevatedSave(path);}catch(const std::exception&){rejected=true;}assert(rejected);rejections++;};
 rejectRead("");rejectRead("DXSAVE9\nHabana\n");rejectRead(blob+"EXTRA");rejectRead(std::string(4097,'a'));rejectRead(blob.substr(0,blob.size()/2));
 for(const auto&item:std::vector<std::tuple<size_t,size_t,std::string>>{{2,0,"12"},{2,1,"2"},{2,2,"2"},{2,3,"24"},{2,4,"2"},{2,5,"nan"},{2,6,"76"},{2,7,"2"},{2,8,"5"},{3,0,"nan"},{3,1,"-100"},{3,3,"101"},{3,4,"2"},{4,3,"1"},{4,4,"0"},{5,0,"5"},{5,1,"2"},{5,2,"inf"},{5,3,"90"},{5,4,"5"},{5,5,"-1"},{5,5,"4294967296"},{5,6,".2"}})rejectRead(corrupt(blob,std::get<0>(item),std::get<1>(item),std::get<2>(item)));
 text(path,blob);
 for(int i=0;i<6;i++){
  auto bad=good;switch(i){case 0:bad.player.body.y=-100;bad.player.body.grounded=false;break;case 1:bad.player.body.vy=std::numeric_limits<float>::infinity();break;case 2:bad.player.returnPoint.grounded=false;break;case 3:bad.weather.age=-1;break;case 4:bad.seed=std::string(129,'x');break;default:bad.player.body.y+=1;}
  bool rejected=false;try{dx::writeElevatedSave(path,bad);}catch(const std::exception&){rejected=true;}assert(rejected&&bytes(path)==blob);rejections++;
 }
 bool rejected=false;try{dx::readSave(path);}catch(const std::exception&){rejected=true;}assert(rejected); // Old game cannot accidentally load V5.
 rejected=false;try{dx::writeElevatedSave(path+"/missing",good);}catch(const std::exception&){rejected=true;}assert(rejected&&bytes(path)==blob);
 std::ifstream temporary(path+".tmp");assert(!temporary);
 std::remove(path.c_str());std::remove(old.c_str());std::cout<<"DXSAVE5: "<<rounds<<" ciclos exterior/salto/interiores/importación, "<<rejections<<" rechazos de corrupción/estado; precisión/clima/retorno/archivo previo intactos (no activado)\n";
}
