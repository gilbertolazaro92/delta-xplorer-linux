// Bridge/water/collider/floor oracle executes clauses extracted from original web JS.
const fs=require('fs'),vm=require('vm'),path=require('path');const {reference}=require('./reference_terrain.cjs');
const web=path.resolve(__dirname,'../../delta-xplorer/src'),city=fs.readFileSync(web+'/40-city.js','utf8'),player=fs.readFileSync(web+'/60-player.js','utf8');
const start=city.indexOf('      function buildRiverAndBridges()'),end=city.indexOf('      function roundabout()',start);
const groundStart=player.indexOf('  P.groundAt = function'),groundEnd=player.indexOf('  function blocked(',groundStart);
if([start,end,groundStart,groundEnd].some(x=>x<0))throw Error('Faltan cláusulas de referencia');
const context={window:{}};vm.createContext(context);vm.runInContext(fs.readFileSync(web+'/00-util.js','utf8'),context);context.U=context.window.DX.util;
vm.runInContext(`function build(model,N){var half=N*30,ROAD=16,BLOCK=44,riverX=model.river,terrainBase=model.base;
function streetPos(k){return -half+60*k;}function blockCenter(i){return -half+60*(i+.5);}
var riverSX=streetPos(Math.max(1,Math.floor(N/2)-2)),colliders=[],cityFloors=[],bridgeList=[],stats={props:0},quads=[],boxes=[];
function addCollider(x,z,w,d){colliders.push({x0:x-w/2,x1:x+w/2,z0:z-d/2,z1:z+d/2});}
var b={quad:function(key,a,b,c,d){quads.push({key:key,points:[a,b,c,d]});},box:function(x,y,z,w,h,d){boxes.push([x,y,z,w,h,d]);}};
${city.slice(start,end)}
buildRiverAndBridges();return {quads:quads,boxes:boxes,floors:cityFloors,bridges:bridgeList,colliders:colliders};}`,context);
const seeds=['Habana','EM250','España🌆'],out=['# Original city/player oracle: Q water/bank quads, X boxes, F floors, B bridges, C barriers, P support, M counts'];
for(let seed=0;seed<seeds.length;seed++)for(let n of [2,6,12]){
 const model=reference(seeds[seed],n),r=context.build(model,n);
 context.P={city:{heightAt:model.city,floors:r.floors},y:0};vm.runInContext(player.slice(groundStart,groundEnd),context);
 r.quads.forEach((q,i)=>out.push(['Q',seed,n,q.key,Math.floor(i/2),...q.points.flat()].join(',')));
 r.boxes.forEach((b,i)=>out.push(['X',seed,n,i,...b].join(',')));
 r.floors.forEach((f,i)=>out.push(['F',seed,n,i,f.x0,f.z0,f.x1,f.z1,f.y,f.yTop===undefined?f.y:f.yTop,f.ramp?1:0].join(',')));
 r.colliders.forEach((b,i)=>out.push(['C',seed,n,i,b.x0,b.z0,b.x1,b.z1].join(',')));
 r.bridges.forEach((b,i)=>{
  out.push(['B',seed,n,i,b.x,b.z,b.y].join(','));
  for(let offset of [-17,-13,-9.5,0,9.5,13,17])for(let dz of [0,7])for(let dy of [-1,0,2]){
   const x=b.x+offset,z=b.z+dz,y=b.y+dy;out.push(['P',seed,n,x,z,y,context.P.groundAt(x,z,y)].join(','));
  }
 });
 out.push(['M',seed,n,r.quads.length/2,r.boxes.length,r.floors.length,r.bridges.length,r.colliders.length].join(','));
}
fs.writeFileSync(path.resolve(__dirname,'../tests/river_reference.csv'),out.join('\n')+'\n');console.log('Oráculo río generado:',out.length-1,'registros');
