const fs=require('fs'),vm=require('vm'),path=require('path');const file=path.resolve(__dirname,'../../delta-xplorer/src/40-city.js'),s=fs.readFileSync(file,'utf8');
const start=s.indexOf('          if(form===1) {'),end=s.indexOf('          stats.buildings++;',start);const source=s.slice(start,end);
let out=['#include "../src/architecture.hpp"','#include <cassert>','#include <iostream>','int main(){'];let count=0;
for(const form of [1,2,4])for(const size of [[10,10,20],[7,13,32],[18,8,16]]){
 let ref=[];let context={form,x:4,z:-7,w:size[0],d:size[1],h:size[2],volume:(x,z,w,d,h)=>ref.push([x-w/2,z-d/2,w,d,h])};vm.runInNewContext(source,context);
 out.push(`{auto v=dx::architecture(4-${size[0]}/2.f,-7-${size[1]}/2.f,${size[0]},${size[1]},${size[2]},${form});assert(v.size()==${ref.length});`);
 ref.forEach((v,i)=>v.forEach((n,k)=>out.push(`assert(std::abs(v[${i}].${['x','z','w','d','h'][k]}-(${n}))<1e-4);`)));out.push('}');count++;
}
out.push(`std::cout<<"Volúmenes: ${count} casos contra cláusulas JS originales correctos\\n";}`);fs.writeFileSync(path.resolve(__dirname,'../tests/architecture_reference.cpp'),out.join('\n'));
