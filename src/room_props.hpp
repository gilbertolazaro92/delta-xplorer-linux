#ifndef DX_ROOM_PROPS_HPP
#define DX_ROOM_PROPS_HPP
#include <array>
namespace dx {
// Centered in x/z and grounded in y. Same dimensions as exported DXM meshes.
struct RoomProp {const char* file;float x,z,w,h,d;};
inline std::array<RoomProp,4> furnishedProps(){return {{
 {"cama.dxm",-2.3f,-2.1f,1.5f,.85f,2.f},
 {"sofa.dxm",2.1f,-.3f,1.9f,1.02f,.85f},
 {"planta.dxm",-2.6f,2.15f,.6f,.92f,.6f},
 {"lampara.dxm",2.8f,-2.55f,.34f,1.71f,.34f}
}};}
}
#endif
