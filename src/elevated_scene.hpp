#ifndef DX_ELEVATED_SCENE_HPP
#define DX_ELEVATED_SCENE_HPP
#include "elevated_restore.hpp"
#include "facade_mesh.hpp"
#include "entrance_facade.hpp"
#include "park.hpp"
#include "road_markings.hpp"
#include "view_frame.hpp"
#include <map>
#include <limits>
namespace dx {
enum class ElevatedLayer {Ground,Building,Water};
struct ElevatedSector {size_t first,count,lightFirst,lightCount;ElevatedLayer layer;ViewBounds bounds;};
struct ElevatedScene {std::vector<Vertex> opaque,lights,water;std::vector<ElevatedSector> sectors;size_t doors=0,panels=0,parks=0,stations=0;};
enum class ElevatedBuffer {Opaque,Water,Lights};
struct ElevatedDrawRange {ElevatedLayer layer;ElevatedBuffer buffer;size_t first,count;};
// Produces bounded client-array draw ranges; keeps water and night lights separate.
inline std::vector<ElevatedDrawRange> elevatedVisibleRanges(const ElevatedScene&scene,const ViewFrame&camera,bool nightLights=true){
 std::vector<ElevatedDrawRange> ranges;ranges.reserve(scene.sectors.size()*2);
 for(const auto&s:scene.sectors){
  const std::vector<Vertex>&geometry=s.layer==ElevatedLayer::Water?scene.water:scene.opaque;
  if(s.layer!=ElevatedLayer::Ground&&s.layer!=ElevatedLayer::Building&&s.layer!=ElevatedLayer::Water)throw std::runtime_error("Capa de escena no válida");
  if(s.count&&(s.first>geometry.size()||s.count>geometry.size()-s.first||s.count%3))throw std::runtime_error("Rango de geometría elevado no válido");
  if(s.lightCount&&(s.lightFirst>scene.lights.size()||s.lightCount>scene.lights.size()-s.lightFirst||s.lightCount%3))throw std::runtime_error("Rango de luces elevado no válido");
  for(double v:{s.bounds.low.x,s.bounds.low.y,s.bounds.low.z,s.bounds.high.x,s.bounds.high.y,s.bounds.high.z})if(!std::isfinite(v))throw std::runtime_error("Cota de sector no finita");
  if(s.bounds.low.x>s.bounds.high.x||s.bounds.low.y>s.bounds.high.y||s.bounds.low.z>s.bounds.high.z)throw std::runtime_error("Cotas de sector invertidas");
  if(!camera.visible(s.bounds))continue;
  if(s.count)ranges.push_back({s.layer,s.layer==ElevatedLayer::Water?ElevatedBuffer::Water:ElevatedBuffer::Opaque,s.first,s.count});
  if(nightLights&&s.lightCount)ranges.push_back({ElevatedLayer::Building,ElevatedBuffer::Lights,s.lightFirst,s.lightCount});
 }
 return ranges;
}
// Adjacent visible sectors can share one glDrawArrays call without crossing hidden data.
inline std::vector<ElevatedDrawRange> coalesceElevatedDrawRanges(const std::vector<ElevatedDrawRange>&input){
 std::vector<ElevatedDrawRange> result;result.reserve(input.size());
 for(const auto&r:input){
  if(!result.empty()){
   auto&last=result.back();
   if(last.buffer==r.buffer&&last.layer==r.layer&&last.count&&r.count&&last.first<=std::numeric_limits<size_t>::max()-last.count&&last.first+last.count==r.first&&last.count<=std::numeric_limits<size_t>::max()-r.count){last.count+=r.count;continue;}
  }
  result.push_back(r);
 }
 return result;
}
struct ElevatedFramePlan {
 std::vector<ElevatedDrawRange> opaque,water,lights;
 size_t visibleSectors=0,unmergedRanges=0;
 size_t drawCalls()const{return opaque.size()+water.size()+lights.size();}
};
inline ElevatedFramePlan elevatedFramePlan(const ElevatedScene&scene,const ViewFrame&camera,bool nightLights=true){
 auto ranges=elevatedVisibleRanges(scene,camera,nightLights);ElevatedFramePlan plan;plan.unmergedRanges=ranges.size();
 for(const auto&r:ranges)if(r.buffer!=ElevatedBuffer::Lights)plan.visibleSectors++;
 auto merged=coalesceElevatedDrawRanges(ranges);
 for(const auto&r:merged)switch(r.buffer){case ElevatedBuffer::Opaque:plan.opaque.push_back(r);break;case ElevatedBuffer::Water:plan.water.push_back(r);break;case ElevatedBuffer::Lights:plan.lights.push_back(r);break;}
 return plan;
}
inline void scenePlane(std::vector<Vertex>&out,const Rect&r,double y,float red,float green,float blue){
 const double xs[6]={r.x,r.x,r.x+r.w,r.x,r.x+r.w,r.x+r.w},zs[6]={r.z,r.z+r.d,r.z+r.d,r.z,r.z+r.d,r.z};
 for(int i=0;i<6;i++)out.push_back({float(xs[i]),float(y),float(zs[i]),red,green,blue});
}
inline void sceneBox(std::vector<Vertex>&out,const Rect&r,double bottom,double height,float red,float green,float blue){
 // No invisible bottom. Same exposed-face winding/shading as the common facade mesh.
 const Panel panels[5]={{0,float(r.z),float(r.x),float(bottom),float(r.w),float(height)},{1,float(r.z+r.d),float(r.x),float(bottom),float(r.w),float(height)},{2,float(r.x),float(r.z),float(bottom),float(r.d),float(height)},{3,float(r.x+r.w),float(r.z),float(bottom),float(r.d),float(height)},{4,float(bottom+height),float(r.x),float(r.z),float(r.w),float(r.d)}};
 for(const auto&p:panels)facadePanel(out,p,red,green,blue);
}
inline ElevatedScene elevatedScene(const World&w){
 CityElevation city(w);auto ground=city.groundMesh();auto river=riverMesh(River(city.terrain()));ElevatedScene out;
 using Cell=std::pair<int,int>;std::map<Cell,std::vector<Vertex>> chunks,waterChunks;
 auto chunk=[&](const std::vector<Vertex>&source,std::map<Cell,std::vector<Vertex>>&target){
  if(source.size()%3)throw std::runtime_error("Malla de escena sin triángulos completos");
  for(size_t i=0;i<source.size();i+=3){double x=(double(source[i].x)+source[i+1].x+source[i+2].x)/3,z=(double(source[i].z)+source[i+1].z+source[i+2].z)/3;auto&v=target[{int(std::floor(x/60)),int(std::floor(z/60))}];v.insert(v.end(),source.begin()+i,source.begin()+i+3);}
 };
 chunk(ground.terrain.vertices,chunks);chunk(ground.terraces.walls,chunks);chunk(river.banks,chunks);chunk(river.structures,chunks);chunk(river.water,waterChunks);
 // Paint follows the same sampled terrain as the road surface instead of remaining at y=-.014.
 for(const auto&group:roadMarkings(w.plan.n)){auto paint=roadPaintMesh(group);for(auto&v:paint)v.y=float(city.terrain().cityHeight(v.x,v.z)+.006);chunk(paint,chunks);}
 // Caps on parks are a ring, not a coplanar full slab under the grass.
 for(size_t i=0;i<w.plan.blocks.size();i++){
  const auto&b=w.plan.blocks[i];double y=city.blockBases[i]+.18;std::vector<Vertex> mesh;
  if(b.zone=="parque"){
   for(const Rect&r:std::array<Rect,4>{{{b.x-22,b.z-22,44,4},{b.x-22,b.z+18,44,4},{b.x-22,b.z-18,4,36},{b.x+18,b.z-18,4,36}}})scenePlane(mesh,r,y,.46f,.45f,.42f);
   scenePlane(mesh,{b.x-18,b.z-18,36,36},y,.2f,.36f,.18f);
   auto paths=CityElevation::translated(parkPathMesh(b),city.parkOffset(i));mesh.insert(mesh.end(),paths.begin(),paths.end());out.parks++;
  }else scenePlane(mesh,{b.x-22,b.z-22,44,44},y,.46f,.45f,.42f);
  chunk(mesh,chunks);
 }
 for(size_t i=0;i<w.buildings.size();i++){
  std::vector<Vertex> mesh;auto path=accessWalkway(w,i);sceneBox(mesh,path,city.buildingOffset(i)+.01,.02,.58f,.55f,.47f);const auto&a=city.accesses[i];sceneBox(mesh,{a.x-.1,a.z-.1,.2,.2},a.y,.18,.12f,.42f,.7f);chunk(mesh,chunks);
 }
 auto physics=city.physics();
 for(const auto&s:metroStations(w.limit,w.plan.n)){
  Player base;if(!groundPlacement(physics,s.x,s.z,base))continue;
  std::vector<Vertex> mesh;sceneBox(mesh,{s.x-.4,s.z-.4,.8,.8},base.y,1.2,.55f,.16f,.65f);chunk(mesh,chunks);out.stations++;
 }
 auto flush=[&](const std::map<Cell,std::vector<Vertex>>&source,ElevatedLayer layer){auto&target=layer==ElevatedLayer::Water?out.water:out.opaque;for(const auto&entry:source){const auto&mesh=entry.second;size_t first=target.size();target.insert(target.end(),mesh.begin(),mesh.end());out.sectors.push_back({first,mesh.size(),0,0,layer,meshBounds(target,first,mesh.size())});}};
 flush(chunks,ElevatedLayer::Ground);flush(waterChunks,ElevatedLayer::Water);
 for(size_t i=0;i<w.buildings.size();i++){
  auto mesh=facadeMesh(w.buildings[i],w.volumes(w.buildings[i]));auto door=facadeDoor(w,i);auto doorway=facadeDoorMesh(door);mesh.faces.insert(mesh.faces.end(),doorway.begin(),doorway.end());if(door.found)out.doors++;out.panels+=mesh.panels;
  auto faces=CityElevation::translated(mesh.faces,city.buildingOffset(i)),lights=CityElevation::translated(mesh.lights,city.buildingOffset(i));size_t first=out.opaque.size(),lightFirst=out.lights.size();
  out.opaque.insert(out.opaque.end(),faces.begin(),faces.end());out.lights.insert(out.lights.end(),lights.begin(),lights.end());auto bounds=meshBounds(out.opaque,first,faces.size());if(!lights.empty())bounds=mergeBounds(bounds,meshBounds(out.lights,lightFirst,lights.size()));
  out.sectors.push_back({first,faces.size(),lightFirst,lights.size(),ElevatedLayer::Building,bounds});
 }return out;
}
}
#endif
