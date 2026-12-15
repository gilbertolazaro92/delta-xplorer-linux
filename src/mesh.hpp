#ifndef DX_MESH_HPP
#define DX_MESH_HPP
#include <vector>
#include <fstream>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <string>
namespace dx {
struct Vertex {float x,y,z,r,g,b;};
inline uint32_t read32(std::istream& f){unsigned char b[4];if(!f.read(reinterpret_cast<char*>(b),4))throw std::runtime_error("Recurso truncado");return uint32_t(b[0])|(uint32_t(b[1])<<8)|(uint32_t(b[2])<<16)|(uint32_t(b[3])<<24);}
inline std::vector<Vertex> loadMesh(const std::string& path){
 std::ifstream f(path,std::ios::binary);if(!f)throw std::runtime_error("No se pudo abrir el modelo: "+path);
 char magic[4];if(!f.read(magic,4)||std::memcmp(magic,"DXM1",4))throw std::runtime_error("Cabecera de modelo no válida");
 uint32_t count=read32(f);if(!count||count%3||count>300000)throw std::runtime_error("Número de vértices no válido");
 f.seekg(0,std::ios::end);if(f.tellg()!=std::streamoff(8ull+count*24ull))throw std::runtime_error("Tamaño de modelo no válido");f.seekg(8);
 static_assert(sizeof(float)==4&&std::numeric_limits<float>::is_iec559,"Se requieren flotantes de 32 bits");std::vector<Vertex> result;result.reserve(count);
 for(uint32_t i=0;i<count;i++){float a[6];for(int k=0;k<6;k++){uint32_t bits=read32(f);std::memcpy(&a[k],&bits,4);if(!std::isfinite(a[k])||std::abs(a[k])>1000||(k>=3&&(a[k]<0||a[k]>1)))throw std::runtime_error("Atributo de modelo no válido");}result.push_back({a[0],a[1],a[2],a[3],a[4],a[5]});}
 return result;
}
}
#endif
