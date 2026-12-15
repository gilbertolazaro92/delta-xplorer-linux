#ifndef DX_TERRAIN_MESH_HPP
#define DX_TERRAIN_MESH_HPP
#include "terrain.hpp"
#include "plan.hpp"
#include "mesh.hpp"
namespace dx {
enum class TerrainMaterial {Asphalt,Dirt,Grass};
struct TerrainPatch {double x0,z0,x1,z1;TerrainMaterial material;};
struct TerrainMesh {std::vector<Vertex> vertices;std::vector<TerrainPatch> patches;};
inline TerrainMesh terrainMesh(const Terrain&terrain,const std::string&seed){
 const double half=terrain.half(),extent=half+360;const int n=terrain.blocks();std::vector<double> cuts={-extent,extent};
 for(double p=-extent;p<extent;p+=20)cuts.push_back(p);
 for(int i=0;i<n;i++){double center=-half+60*(i+.5);cuts.push_back(center-22);cuts.push_back(center+22);}
 std::sort(cuts.begin(),cuts.end());cuts.erase(std::unique(cuts.begin(),cuts.end(),[](double a,double b){return b-a<=.001;}),cuts.end());
 TerrainMesh out;
 auto patch=[&](double x0,double z0,double x1,double z1,TerrainMaterial material){
  out.patches.push_back({x0,z0,x1,z1,material});
  float r=material==TerrainMaterial::Asphalt?.18f:material==TerrainMaterial::Grass?.2f:.36f,g=material==TerrainMaterial::Asphalt?.19f:material==TerrainMaterial::Grass?.32f:.28f,b=material==TerrainMaterial::Asphalt?.21f:material==TerrainMaterial::Grass?.16f:.19f;
  const double x[6]={x0,x1,x1,x0,x1,x0},z[6]={z1,z1,z0,z1,z0,z0};
  for(int i=0;i<6;i++)out.vertices.push_back({float(x[i]),float(terrain.height(x[i],z[i])),float(z[i]),r,g,b});
 };
 for(size_t i=0;i+1<cuts.size();i++)for(size_t j=0;j+1<cuts.size();j++){
  double x0=cuts[i],z0=cuts[j],x1=cuts[i+1],z1=cuts[j+1],x=(x0+x1)/2,z=(z0+z1)/2;
  int bi=int(std::floor((x+half)/60)),bj=int(std::floor((z+half)/60));
  if(bi>=0&&bj>=0&&bi<n&&bj<n&&std::abs(x-(-half+60*(bi+.5)))<22&&std::abs(z-(-half+60*(bj+.5)))<22)continue;
  bool city=std::max(std::abs(x),std::abs(z))<half+12;
  TerrainMaterial material=city?TerrainMaterial::Asphalt:std::abs(x-terrain.riverX(z))<9?TerrainMaterial::Dirt:hash2(seed,uint32_t(int(std::floor(x/20+.5))),uint32_t(int(std::floor(z/20+.5))))<.72?TerrainMaterial::Grass:TerrainMaterial::Dirt;
  if(x1-x0>11&&std::abs(x-terrain.riverX(z))<17){patch(x0,z0,x,z,material);patch(x,z0,x1,z,material);patch(x0,z,x,z1,material);patch(x,z,x1,z1,material);}
  else patch(x0,z0,x1,z1,material);
 }
 return out;
}
}
#endif
