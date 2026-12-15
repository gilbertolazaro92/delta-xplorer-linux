#include "../src/rng.hpp"
#include <cassert>
#include <iostream>
int main(){
{ dx::RNG r("Habana");
assert(dx::hash32("Habana")==2830227378u);
assert(r.next_u32()==2712968266u);
assert(r.next_u32()==3812122758u);
assert(r.next_u32()==1187290147u);
assert(r.next_u32()==370637095u);
assert(r.next_u32()==2470640005u);
assert(r.next_u32()==3154517153u);
assert(r.next_u32()==845929950u);
assert(r.next_u32()==2663425312u);
assert(r.next_u32()==4146627846u);
assert(r.next_u32()==2903065985u);
assert(r.next_u32()==2734293045u);
assert(r.next_u32()==308705453u);
assert(r.next_u32()==1132477655u);
assert(r.next_u32()==3410019678u);
assert(r.next_u32()==210205105u);
assert(r.next_u32()==3989354874u);
}
{ dx::RNG r("Miami");
assert(dx::hash32("Miami")==730400616u);
assert(r.next_u32()==2780353380u);
assert(r.next_u32()==2332918294u);
assert(r.next_u32()==1174797021u);
assert(r.next_u32()==1697700197u);
assert(r.next_u32()==2881172020u);
assert(r.next_u32()==3773086259u);
assert(r.next_u32()==2859621766u);
assert(r.next_u32()==2975733124u);
assert(r.next_u32()==1814028860u);
assert(r.next_u32()==1195776512u);
assert(r.next_u32()==948317567u);
assert(r.next_u32()==4262230583u);
assert(r.next_u32()==2974046921u);
assert(r.next_u32()==3226359665u);
assert(r.next_u32()==3150536598u);
assert(r.next_u32()==2615898131u);
}
{ dx::RNG r("Aurora");
assert(dx::hash32("Aurora")==2410706081u);
assert(r.next_u32()==2897672671u);
assert(r.next_u32()==1140974789u);
assert(r.next_u32()==243182300u);
assert(r.next_u32()==4143125462u);
assert(r.next_u32()==857721777u);
assert(r.next_u32()==2221191679u);
assert(r.next_u32()==3843098994u);
assert(r.next_u32()==4170439212u);
assert(r.next_u32()==3969719131u);
assert(r.next_u32()==2764649336u);
assert(r.next_u32()==1477062647u);
assert(r.next_u32()==2475836511u);
assert(r.next_u32()==783235828u);
assert(r.next_u32()==2501277270u);
assert(r.next_u32()==3907156288u);
assert(r.next_u32()==2200779544u);
}
{ dx::RNG r("España");
assert(dx::hash32("España")==2631651396u);
assert(r.next_u32()==2643399309u);
assert(r.next_u32()==660897184u);
assert(r.next_u32()==2584993599u);
assert(r.next_u32()==4061400683u);
assert(r.next_u32()==2224980141u);
assert(r.next_u32()==242650118u);
assert(r.next_u32()==501736890u);
assert(r.next_u32()==818632225u);
assert(r.next_u32()==866100393u);
assert(r.next_u32()==1837676676u);
assert(r.next_u32()==2987288432u);
assert(r.next_u32()==3510748475u);
assert(r.next_u32()==3981739664u);
assert(r.next_u32()==1809840214u);
assert(r.next_u32()==4238306978u);
assert(r.next_u32()==2113752290u);
}
{ dx::RNG r("🌴");
assert(dx::hash32("🌴")==3308208349u);
assert(r.next_u32()==1069957200u);
assert(r.next_u32()==3748147615u);
assert(r.next_u32()==1971572649u);
assert(r.next_u32()==1162894853u);
assert(r.next_u32()==2785043341u);
assert(r.next_u32()==452179179u);
assert(r.next_u32()==2793972600u);
assert(r.next_u32()==1238465176u);
assert(r.next_u32()==3183798930u);
assert(r.next_u32()==513925334u);
assert(r.next_u32()==1758822849u);
assert(r.next_u32()==230683774u);
assert(r.next_u32()==3800737716u);
assert(r.next_u32()==2589211009u);
assert(r.next_u32()==568106773u);
assert(r.next_u32()==2731019063u);
}
std::cout<<"RNG: 5 semillas UTF-8/UTF-16 y 80 valores idénticos a JavaScript\n";}