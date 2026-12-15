const fs=require('fs'),vm=require('vm'),path=require('path');const root=path.resolve(__dirname,'../../delta-xplorer/src');let c={window:{}};vm.createContext(c);vm.runInContext(fs.readFileSync(root+'/00-util.js','utf8'),c);c.U=c.window.DX.util;
const s=fs.readFileSync(root+'/40-city.js','utf8');const start=s.indexOf('        var dist =',s.indexOf('      function building(')),end=s.indexOf('        var family=activeBlock.family;',start);let h=s.slice(start,end);
h+="if(family==='historico')h=Math.min(h,16);if(family==='deteriorado')h=Math.min(h,19.2);return h;";
vm.runInContext('function height(rng,x,z,half,zone,family){'+h+'}',c);
let out=['#include "../src/city_style.hpp"','#include <cassert>','#include <iostream>','int main(){'];let count=0;
for(let seed of ['Habana','Miami','España'])for(let pos of [[0,0],[30,30],[150,-150]])for(let zone of ['centro','barrio'])for(let family of ['moderno','historico','deteriorado']){let r=new c.window.DX.util.RNG(seed),value=c.height(r,...pos,180,zone,family);out.push(`{dx::RNG r("${seed}");assert(std::abs(dx::buildingHeight(r,${pos[0]},${pos[1]},180,"${zone}","${family}")-(${value}))<1e-8);assert(r.next_u32()==${r.next()*4294967296}u);}`);count++;}
out.push(`std::cout<<"Alturas: ${count} referencias del JavaScript original correctas\\n";}`);fs.writeFileSync(path.resolve(__dirname,'../tests/heights.cpp'),out.join('\n'));
