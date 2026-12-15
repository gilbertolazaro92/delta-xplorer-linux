#include "../src/architecture.hpp"
#include <cassert>
#include <iostream>
int main(){
{auto v=dx::architecture(4-10/2.f,-7-10/2.f,10,10,20,1);assert(v.size()==2);
assert(std::abs(v[0].x-(-1))<1e-4);
assert(std::abs(v[0].z-(-12))<1e-4);
assert(std::abs(v[0].w-(4))<1e-4);
assert(std::abs(v[0].d-(10))<1e-4);
assert(std::abs(v[0].h-(20))<1e-4);
assert(std::abs(v[1].x-(3))<1e-4);
assert(std::abs(v[1].z-(-12))<1e-4);
assert(std::abs(v[1].w-(6))<1e-4);
assert(std::abs(v[1].d-(4))<1e-4);
assert(std::abs(v[1].h-(14))<1e-4);
}
{auto v=dx::architecture(4-7/2.f,-7-13/2.f,7,13,32,1);assert(v.size()==2);
assert(std::abs(v[0].x-(0.4999999999999998))<1e-4);
assert(std::abs(v[0].z-(-13.5))<1e-4);
assert(std::abs(v[0].w-(2.8000000000000003))<1e-4);
assert(std::abs(v[0].d-(13))<1e-4);
assert(std::abs(v[0].h-(32))<1e-4);
assert(std::abs(v[1].x-(3.3000000000000003))<1e-4);
assert(std::abs(v[1].z-(-13.5))<1e-4);
assert(std::abs(v[1].w-(4.2))<1e-4);
assert(std::abs(v[1].d-(5.2))<1e-4);
assert(std::abs(v[1].h-(22.4))<1e-4);
}
{auto v=dx::architecture(4-18/2.f,-7-8/2.f,18,8,16,1);assert(v.size()==2);
assert(std::abs(v[0].x-(-5))<1e-4);
assert(std::abs(v[0].z-(-11))<1e-4);
assert(std::abs(v[0].w-(7.2))<1e-4);
assert(std::abs(v[0].d-(8))<1e-4);
assert(std::abs(v[0].h-(16))<1e-4);
assert(std::abs(v[1].x-(2.2))<1e-4);
assert(std::abs(v[1].z-(-11))<1e-4);
assert(std::abs(v[1].w-(10.799999999999999))<1e-4);
assert(std::abs(v[1].d-(3.2))<1e-4);
assert(std::abs(v[1].h-(11.2))<1e-4);
}
{auto v=dx::architecture(4-10/2.f,-7-10/2.f,10,10,20,2);assert(v.size()==3);
assert(std::abs(v[0].x-(-1.0000000000000004))<1e-4);
assert(std::abs(v[0].z-(-12))<1e-4);
assert(std::abs(v[0].w-(3.2))<1e-4);
assert(std::abs(v[0].d-(10))<1e-4);
assert(std::abs(v[0].h-(20))<1e-4);
assert(std::abs(v[1].x-(5.800000000000001))<1e-4);
assert(std::abs(v[1].z-(-12))<1e-4);
assert(std::abs(v[1].w-(3.2))<1e-4);
assert(std::abs(v[1].d-(10))<1e-4);
assert(std::abs(v[1].h-(20))<1e-4);
assert(std::abs(v[2].x-(2.2))<1e-4);
assert(std::abs(v[2].z-(-12))<1e-4);
assert(std::abs(v[2].w-(3.5999999999999996))<1e-4);
assert(std::abs(v[2].d-(3.2))<1e-4);
assert(std::abs(v[2].h-(14))<1e-4);
}
{auto v=dx::architecture(4-7/2.f,-7-13/2.f,7,13,32,2);assert(v.size()==3);
assert(std::abs(v[0].x-(0.49999999999999956))<1e-4);
assert(std::abs(v[0].z-(-13.5))<1e-4);
assert(std::abs(v[0].w-(2.24))<1e-4);
assert(std::abs(v[0].d-(13))<1e-4);
assert(std::abs(v[0].h-(32))<1e-4);
assert(std::abs(v[1].x-(5.260000000000001))<1e-4);
assert(std::abs(v[1].z-(-13.5))<1e-4);
assert(std::abs(v[1].w-(2.24))<1e-4);
assert(std::abs(v[1].d-(13))<1e-4);
assert(std::abs(v[1].h-(32))<1e-4);
assert(std::abs(v[2].x-(2.74))<1e-4);
assert(std::abs(v[2].z-(-13.5))<1e-4);
assert(std::abs(v[2].w-(2.52))<1e-4);
assert(std::abs(v[2].d-(4.16))<1e-4);
assert(std::abs(v[2].h-(22.4))<1e-4);
}
{auto v=dx::architecture(4-18/2.f,-7-8/2.f,18,8,16,2);assert(v.size()==3);
assert(std::abs(v[0].x-(-5))<1e-4);
assert(std::abs(v[0].z-(-11))<1e-4);
assert(std::abs(v[0].w-(5.76))<1e-4);
assert(std::abs(v[0].d-(8))<1e-4);
assert(std::abs(v[0].h-(16))<1e-4);
assert(std::abs(v[1].x-(7.240000000000001))<1e-4);
assert(std::abs(v[1].z-(-11))<1e-4);
assert(std::abs(v[1].w-(5.76))<1e-4);
assert(std::abs(v[1].d-(8))<1e-4);
assert(std::abs(v[1].h-(16))<1e-4);
assert(std::abs(v[2].x-(0.7600000000000002))<1e-4);
assert(std::abs(v[2].z-(-11))<1e-4);
assert(std::abs(v[2].w-(6.4799999999999995))<1e-4);
assert(std::abs(v[2].d-(2.56))<1e-4);
assert(std::abs(v[2].h-(11.2))<1e-4);
}
{auto v=dx::architecture(4-10/2.f,-7-10/2.f,10,10,20,4);assert(v.size()==3);
assert(std::abs(v[0].x-(-1))<1e-4);
assert(std::abs(v[0].z-(-12))<1e-4);
assert(std::abs(v[0].w-(10))<1e-4);
assert(std::abs(v[0].d-(10))<1e-4);
assert(std::abs(v[0].h-(9))<1e-4);
assert(std::abs(v[1].x-(0.40000000000000036))<1e-4);
assert(std::abs(v[1].z-(-10.6))<1e-4);
assert(std::abs(v[1].w-(7.199999999999999))<1e-4);
assert(std::abs(v[1].d-(7.199999999999999))<1e-4);
assert(std::abs(v[1].h-(16))<1e-4);
assert(std::abs(v[2].x-(1.9))<1e-4);
assert(std::abs(v[2].z-(-9.1))<1e-4);
assert(std::abs(v[2].w-(4.2))<1e-4);
assert(std::abs(v[2].d-(4.2))<1e-4);
assert(std::abs(v[2].h-(20))<1e-4);
}
{auto v=dx::architecture(4-7/2.f,-7-13/2.f,7,13,32,4);assert(v.size()==3);
assert(std::abs(v[0].x-(0.5))<1e-4);
assert(std::abs(v[0].z-(-13.5))<1e-4);
assert(std::abs(v[0].w-(7))<1e-4);
assert(std::abs(v[0].d-(13))<1e-4);
assert(std::abs(v[0].h-(14.4))<1e-4);
assert(std::abs(v[1].x-(1.48))<1e-4);
assert(std::abs(v[1].z-(-11.68))<1e-4);
assert(std::abs(v[1].w-(5.04))<1e-4);
assert(std::abs(v[1].d-(9.36))<1e-4);
assert(std::abs(v[1].h-(25.6))<1e-4);
assert(std::abs(v[2].x-(2.5300000000000002))<1e-4);
assert(std::abs(v[2].z-(-9.73))<1e-4);
assert(std::abs(v[2].w-(2.94))<1e-4);
assert(std::abs(v[2].d-(5.46))<1e-4);
assert(std::abs(v[2].h-(32))<1e-4);
}
{auto v=dx::architecture(4-18/2.f,-7-8/2.f,18,8,16,4);assert(v.size()==3);
assert(std::abs(v[0].x-(-5))<1e-4);
assert(std::abs(v[0].z-(-11))<1e-4);
assert(std::abs(v[0].w-(18))<1e-4);
assert(std::abs(v[0].d-(8))<1e-4);
assert(std::abs(v[0].h-(7.2))<1e-4);
assert(std::abs(v[1].x-(-2.4799999999999995))<1e-4);
assert(std::abs(v[1].z-(-9.879999999999999))<1e-4);
assert(std::abs(v[1].w-(12.959999999999999))<1e-4);
assert(std::abs(v[1].d-(5.76))<1e-4);
assert(std::abs(v[1].h-(12.8))<1e-4);
assert(std::abs(v[2].x-(0.2200000000000002))<1e-4);
assert(std::abs(v[2].z-(-8.68))<1e-4);
assert(std::abs(v[2].w-(7.56))<1e-4);
assert(std::abs(v[2].d-(3.36))<1e-4);
assert(std::abs(v[2].h-(16))<1e-4);
}
std::cout<<"Volúmenes: 9 casos contra cláusulas JS originales correctos\n";}