// Oracle extracted from the preserved web source, not a reimplementation of its formulas.
const fs=require('fs'),vm=require('vm'),path=require('path');
const web=path.resolve(__dirname,'../../delta-xplorer/src');
const context={window:{}};vm.createContext(context);vm.runInContext(fs.readFileSync(web+'/00-util.js','utf8'),context);context.U=context.window.DX.util;
const source=fs.readFileSync(web+'/40-city.js','utf8');
const start=source.indexOf('      var HC = []'),end=source.indexOf('      /* ---------- boca del metro',start);
const hstart=source.indexOf('      function hash2(a, bb)'),hend=source.indexOf('      var blocksInfo',hstart);
const mstart=source.indexOf('      (function buildTerrain()'),mend=source.indexOf('\n      })();',mstart)+15;
if([start,end,hstart,hend,mstart].some(i=>i<0)||mend<15)throw Error('No se encontraron las cláusulas de referencia');
const body=`function reference(seed,N){var rng=new U.RNG(seed),PITCH=60,BLOCK=44,half=N*30;function streetPos(k){return -half+60*k;}function blockCenter(i){return -half+60*(i+.5);}
${source.slice(start,end)}
${source.slice(hstart,hend)}
var stats={asphalt:0,dirt:0,grass:0,area:0};var b={get:function(key){return {quad:function(a,b,c,d){stats[key]++;stats.area+=(b[0]-a[0])*(a[2]-d[2]);}};}};
${source.slice(mstart,mend)}
return {controls:HC,base:terrainBase,height:terrainH,river:riverX,city:cityHeightAt,stats:stats};}`;
vm.runInContext(body,context);
module.exports={reference:(seed,n)=>context.reference(seed,n)};
if(require.main===module){
const seeds=['Habana','EM250','España🌆'],out=['# Original 40-city.js oracle; C controls, P height samples, M mesh counts/area'];
for(let seed=0;seed<seeds.length;seed++)for(let n of [2,6,12]){
 const r=context.reference(seeds[seed],n),half=n*30;
 r.controls.forEach((c,i)=>out.push(['C',seed,n,i,c].join(',')));
 let coords=[-half-360,-half-20,-half,-half+8,-half+30,-30,0,30,half-30,half-8,half,half+20,half+360];coords=[...new Set(coords)];
 const points=[];for(let x of coords)for(let z of coords)points.push([x,z]);
 for(let z of [-half,0,half])for(let offset of [-7,-4.5,0,4.5,7])points.push([r.river(z)+offset,z]);
 for(let [x,z] of points)out.push(['P',seed,n,x,z,r.base(x,z),r.height(x,z),r.river(z),r.city(x,z)].join(','));
 const s=r.stats;out.push(['M',seed,n,s.asphalt+s.dirt+s.grass,s.asphalt,s.dirt,s.grass,s.area].join(','));
}
fs.writeFileSync(path.resolve(__dirname,'../tests/terrain_reference.csv'),out.join('\n')+'\n');console.log('Oráculo relieve generado:',out.length-1,'registros');

}
