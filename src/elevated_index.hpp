#ifndef DX_ELEVATED_INDEX_HPP
#define DX_ELEVATED_INDEX_HPP
#include "architecture.hpp"
#include <map>
#include <stdexcept>
namespace dx {
struct ExteriorVolume {Volume shape;float base;};
// Owns immutable geometry and a derived broad phase. Copies have no borrowed pointers.
class ElevatedIndex {
 std::vector<ExteriorVolume> volumes_;
 std::map<std::pair<int,int>,std::vector<size_t>> cells_;
 static int cell(double x){return int(std::floor(x/16));}
 public:
 const std::vector<ExteriorVolume>& volumes()const{return volumes_;}
 size_t cells()const{return cells_.size();}
 void replace(const std::vector<ExteriorVolume>&source){
  if(source.size()>20000)throw std::runtime_error("Demasiados volúmenes elevados");
  ElevatedIndex next;next.volumes_=source;
  for(size_t i=0;i<source.size();i++){
   const auto&v=source[i];const auto&s=v.shape;
   if(!std::isfinite(s.x)||!std::isfinite(s.z)||!std::isfinite(s.w)||!std::isfinite(s.d)||!std::isfinite(s.h)||!std::isfinite(v.base)||std::abs(s.x)>1920||std::abs(s.z)>1920||s.w<=0||s.d<=0||s.w>128||s.d>128||s.h<=0||s.h>128||std::abs(v.base)>1000||(s.sides!=4&&s.sides!=8))throw std::runtime_error("Volumen de índice no válido");
   for(int z=cell(double(s.z)-.26);z<=cell(double(s.z)+s.d+.26);z++)for(int x=cell(double(s.x)-.26);x<=cell(double(s.x)+s.w+.26);x++)next.cells_[{x,z}].push_back(i);
  }
  volumes_.swap(next.volumes_);cells_.swap(next.cells_);
 }
 const std::vector<size_t>& candidates(double x,double z)const{
  static const std::vector<size_t> empty;
  if(!std::isfinite(x)||!std::isfinite(z)||std::abs(x)>10000||std::abs(z)>10000)return empty;
  auto found=cells_.find({cell(x),cell(z)});return found==cells_.end()?empty:found->second;
 }
};
}
#endif
