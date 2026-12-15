// Genera pruebas desde las funciones reales del proyecto web, no desde una copia traducida.
const fs=require('fs'),vm=require('vm'),path=require('path');
const root=path.resolve(__dirname,'../../delta-xplorer/src');
let c={window:{}};vm.createContext(c);vm.runInContext(fs.readFileSync(root+'/00-util.js','utf8'),c);c.DX=c.window.DX;
vm.runInContext(fs.readFileSync(root+'/38-world-plan.js','utf8'),c);
const source=fs.readFileSync(root+'/40-city.js','utf8');
function extract(name){const start=source.indexOf('function '+name+'(');let a=source.indexOf('{',start),depth=1,b=a+1;for(;depth;b++){if(source[b]==='{')depth++;if(source[b]==='}')depth--;}return source.slice(start,b);}
const out=['// Referencias obtenidas ejecutando el JavaScript original.',' #include "../src/plan.hpp"','#include <cassert>','#include <iostream>','int main(){'];
for(const seed of ['Habana','Miami','Aurora','España','🌴']){
 c.seed=seed;c.N=6;c.half=180;c.U=c.DX.util;
 vm.runInContext('function blockCenter(i){return -half+60*(i+.5);}\n'+extract('hash2')+'\n'+extract('zoneFor')+'\n'+extract('subdivide'),c);
 out.push('{const std::string seed='+JSON.stringify(seed)+';');
 for(let i=0;i<6;i++)for(let j=0;j<6;j++)out.push(`assert(dx::zoneFor(seed,${i},${j},6)=="${c.zoneFor(i,j)}");`);
 c.rng=c.DX.WorldPlan.stream(seed,'2,3','parcels');let lots=[];c.subdivide(-48,12,36,36,3,lots);
 out.push('dx::RNG r=dx::stream(seed,"2,3","parcels");std::vector<dx::Rect> lots;dx::subdivide({-48,12,36,36},3,r,lots);');out.push(`assert(lots.size()==${lots.length});`);
 lots.forEach((l,i)=>['x','z','w','d'].forEach(k=>out.push(`assert(std::abs(lots[${i}].${k}-(${l[k]}))<1e-10);`)));
 out.push('}');
}
out.push('std::cout<<"Referencia JS: zonas de 180 manzanas y parcelas de 5 semillas coinciden\\n";}');
fs.writeFileSync(path.resolve(__dirname,'../tests/plan.cpp'),out.join('\n'));
