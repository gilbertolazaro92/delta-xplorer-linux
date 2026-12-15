#ifndef DX_FOOT_MATERIAL_HPP
#define DX_FOOT_MATERIAL_HPP
namespace dx {
enum class FootMaterial {Asphalt,Paving,Grass,Wood,Tile};
struct FootTone {float frequency,tone,noise,duration,gain;};
inline FootTone footTone(FootMaterial material){
 switch(material){
  case FootMaterial::Asphalt:return {92,.19f,.085f,.08f,.9f};
  case FootMaterial::Grass:return {65,.08f,.11f,.065f,.55f};
  case FootMaterial::Wood:return {135,.29f,.045f,.11f,.9f};
  case FootMaterial::Tile:return {185,.2f,.095f,.06f,1.05f};
  default:return {105,.25f,.075f,.085f,1};
 }
}
}
#endif
