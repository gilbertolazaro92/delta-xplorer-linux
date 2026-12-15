#ifndef DX_CITY_ELEVATION_HPP
#define DX_CITY_ELEVATION_HPP
#include "world.hpp"
#include "interior.hpp"
#include "exterior_physics.hpp"
#include "terrace_mesh.hpp"
namespace dx {
struct ElevatedGround {TerrainMesh terrain;TerraceMesh terraces;};
struct ElevatedAccess {float x,y,z;size_t building;};
// Snapshot adapter: never mutates World, meshes, or save data.
class CityElevation {
 Terrain terrain_;std::string seed_;
 public:
 std::vector<double> blockBases,buildingBases;
 std::vector<ExteriorVolume> volumes;
 std::vector<ElevatedAccess> accesses;
 explicit CityElevation(const World&w):terrain_(w.seed,w.plan.n),seed_(w.seed){
  if(w.plan.blocks.size()!=size_t(w.plan.n*w.plan.n)||std::abs(w.limit-terrain_.half())>1e-5||w.accesses.size()!=w.buildings.size())throw std::runtime_error("Ciudad incompatible con cotas");
  blockBases.reserve(w.plan.blocks.size());
  for(const auto&b:w.plan.blocks){
   double x=-terrain_.half()+60*(b.i+.5),z=-terrain_.half()+60*(b.j+.5);
   if(!std::isfinite(b.x)||!std::isfinite(b.z)||std::abs(x-b.x)>1e-5||std::abs(z-b.z)>1e-5)throw std::runtime_error("Manzana desplazada en cotas");
   blockBases.push_back(terrain_.blockElevation(b.i,b.j));
  }
  for(size_t i=0;i<w.buildings.size();i++){
   const auto&b=w.buildings[i];if(b.block>=blockBases.size())throw std::runtime_error("Edificio sin manzana de cotas");
   double y=blockBases[b.block]+.18;buildingBases.push_back(y);
   for(const auto&v:w.volumes(b)){
    if(!std::isfinite(v.x)||!std::isfinite(v.z)||!std::isfinite(v.w)||!std::isfinite(v.d)||!std::isfinite(v.h)||v.w<=0||v.d<=0||v.h<=0||(v.sides!=4&&v.sides!=8))throw std::runtime_error("Volumen elevado no válido");
    volumes.push_back({v,float(y)});
   }
   float x,z;entrance(w,i,x,z);
   // The native access path lies on its block terrace, not on the road grid.
   if(std::abs(terrain_.cityHeight(x,z)-y)>1e-5)throw std::runtime_error("Acceso fuera de terraza");
   accesses.push_back({x,float(y),z,i});
  }
 }
 ElevatedGround groundMesh()const{ElevatedGround out;out.terrain=terrainMesh(terrain_,seed_);out.terraces=terraceMesh(terrain_,out.terrain);return out;}
 const std::string& seed()const{return seed_;}
 const Terrain& terrain()const{return terrain_;}
 // Geometry-specific offsets retain native local details without accumulating translations.
 double sidewalkOffset(size_t block)const{return blockBases.at(block)+.19;} // old top -.01 -> terrace +.18
 double parkOffset(size_t block)const{return blockBases.at(block)+.16;} // old grass top .02 -> terrace +.18
 double buildingOffset(size_t building)const{return buildingBases.at(building);}
 static std::vector<Vertex> translated(const std::vector<Vertex>&source,double offset){
  if(!std::isfinite(offset)||std::abs(offset)>1000)throw std::runtime_error("Desplazamiento de malla no válido");
  auto result=source;
  for(auto&v:result){if(!std::isfinite(v.y)||std::abs(double(v.y)+offset)>2000)throw std::runtime_error("Altura de vértice no válida");v.y=float(v.y+offset);}return result;
 }
 ExteriorPhysics physics()const{ExteriorPhysics result(terrain_);result.setBuildings(volumes);return result;}
};
}
#endif
