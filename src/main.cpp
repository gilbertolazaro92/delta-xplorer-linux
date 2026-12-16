#include "settings.hpp"
#include "view_frame.hpp"
#include "navigation.hpp"
#include "city_map.hpp"
#include "pedestrian_route.hpp"
#include "road_markings.hpp"
#include "park.hpp"
#include "entrance_facade.hpp"
#include "facade_windows.hpp"
#include "facade_mesh.hpp"
#include "prism_mesh.hpp"
#include "soundscape.hpp"
#include "footsteps.hpp"
#include "mouse_look.hpp"
#include "pause_menu.hpp"
#include "elevated_scene.hpp"
#include "elevated_hud.hpp"
#include "thunder.hpp"
#include "weather.hpp"
#include "sky_objects.hpp"
#include "surfaces.hpp"
#include <SDL.h>
#include <SDL_opengl.h>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include "interior.hpp"
#include "mesh.hpp"
#include "hud.hpp"
#include "save.hpp"
#include <sstream>
#include <iomanip>
#include <fstream>
#include <sys/resource.h>
#include <cstdio>
using dx::Vertex;
static std::vector<Vertex> roomVertices[dx::Interior::count];
static size_t roomVertexBytes(){size_t count=0;for(const auto&v:roomVertices)count+=v.size();return count*sizeof(dx::Vertex);}
static dx::Visit visit;
static dx::Interior room;
static dx::Player body;
static std::string assetDirectory;
static std::vector<Vertex> vertices;
static std::vector<Vertex> windowVertices;
static double generationMs=0;
static size_t surfacePanels=0;
static size_t roadPaintQuads=0,facadeDoors=0;
static size_t weatherDrawn=0,weatherHidden=0;
static int skyPointsDrawn=0,skyTrianglesDrawn=0;
static void audioCallback(void*data,Uint8*stream,int bytes){
 if(bytes<=0)return;
 SDL_memset(stream,0,size_t(bytes));
 static_cast<dx::AudioEngine*>(data)->render(reinterpret_cast<int16_t*>(stream),size_t(bytes)/sizeof(int16_t));
}
static void quad(float x,float y,float z,float w,float h,float d,int side,float r,float g,float b){
 const float p[8][3]={{x,y,z},{x+w,y,z},{x+w,y+h,z},{x,y+h,z},{x,y,z+d},{x+w,y,z+d},{x+w,y+h,z+d},{x,y+h,z+d}};
 const int face[6][4]={{0,3,2,1},{4,5,6,7},{0,4,7,3},{1,2,6,5},{3,7,6,2},{0,1,5,4}};
 const int tri[6]={0,1,2,0,2,3};const float shade[6]={.7f,.95f,.8f,.85f,1.f,.5f};
 for(int j:tri){const float* a=p[face[side][j]];vertices.push_back({a[0],a[1],a[2],r*shade[side],g*shade[side],b*shade[side]});}
}
static void box(float x,float y,float z,float w,float h,float d,float r,float g,float b){for(int s=0;s<6;s++)quad(x,y,z,w,h,d,s,r,g,b);}
struct Sector {dx::ViewBounds bounds={{0,0,0},{0,0,0}};size_t first,count;float x,z,radius;float height=0;size_t lightFirst=0,lightCount=0;
 Sector(size_t a,size_t b,float c,float d,float e):first(a),count(b),x(c),z(d),radius(e){}
};
static std::vector<Sector> sectors;
static dx::World world;
static dx::Navigation navigation;
static dx::PedestrianRoute pedestrianRoute;
static void addModel(const std::string& file,float x,float y,float z){
 auto mesh=dx::loadMesh(assetDirectory+"/"+file);for(auto v:mesh){v.x+=x;v.y+=y;v.z+=z;vertices.push_back(v);}
}
static void buildRoom(int variant){
 dx::Interior layout(variant);
 std::vector<Vertex> city;city.swap(vertices);
 if(variant==3){
  box(-8,-2.6f,-8,16,.2f,16,.34f,.35f,.36f);
  box(-8,-2.4f,-8,.2f,5.4f,16,.54f,.55f,.5f);box(7.8f,-2.4f,-8,.2f,5.4f,16,.54f,.55f,.5f);box(-8,-2.4f,-8,16,5.4f,.2f,.54f,.55f,.5f);box(-8,-2.4f,7.8f,16,5.4f,.2f,.54f,.55f,.5f);
  box(-8,3,-8,16,.15f,16,.4f,.42f,.44f);
  for(size_t i=0;i+2<layout.physics.solids.size();i++){const auto&s=layout.physics.solids[i];box(s.x,s.bottom,s.z,s.w,s.top-s.bottom,s.d,.48f,.45f,.39f);}
  box(-.6f,0,7.65f,1.2f,2.2f,.08f,.55f,.16f,.65f);
  // Franjas de orientación a nivel del suelo, sin colisionadores adicionales.
  box(-6,-2.397f,-5,12,.008f,.15f,.85f,.68f,.15f);
  box(-.6f,-2.394f,-5.6f,1.2f,.008f,1.2f,.55f,.16f,.65f);
  addModel("mesa.dxm",4,-2.4f,-4);addModel("silla.dxm",4,-2.4f,-2.955f);
  roomVertices[variant].swap(vertices);vertices.swap(city);return;
 }
 box(-4,-.12f,-4,8,.12f,8,.48f,.38f,.25f);
 box(-4,0,-4,8,4.2f,.15f,.72f,.67f,.55f);box(-4,0,-4,.15f,4.2f,8,.7f,.65f,.52f);box(3.85f,0,-4,.15f,4.2f,8,.7f,.65f,.52f);box(-4,0,3.85f,8,4.2f,.15f,.7f,.65f,.52f);
 box(-.6f,0,3.75f,1.2f,2.2f,.08f,.15f,.4f,.65f);
 box(-4,4.2f,-4,8,.15f,8,.55f,.54f,.5f);
 for(size_t i=2;variant!=4&&i<layout.physics.solids.size();i++){const auto& s=layout.physics.solids[i];box(s.x,s.bottom,s.z,s.w,s.top-s.bottom,s.d,.48f,.44f,.36f);}
 if(variant==4){for(const auto&p:dx::furnishedProps())addModel(p.file,p.x,0,p.z);}
 else{addModel("mesa.dxm",layout.tableX,0,layout.tableZ);addModel("silla.dxm",layout.tableX,0,layout.tableZ+1.045f);}
 roomVertices[variant].swap(vertices);vertices.swap(city);
}
static void buildingSurface(const dx::Building&b,const std::vector<dx::Volume>&volumes){
 auto mesh=dx::facadeMesh(b,volumes);vertices.insert(vertices.end(),mesh.faces.begin(),mesh.faces.end());windowVertices.insert(windowVertices.end(),mesh.lights.begin(),mesh.lights.end());surfacePanels+=mesh.panels;
}
static void scene(const std::string& seed){
 navigation.clear();pedestrianRoute.clear();
 Uint64 generationStart=SDL_GetPerformanceCounter();surfacePanels=0;
 world.generate(seed);facadeDoors=0;vertices.clear();windowVertices.clear();sectors.clear();
 float half=float(world.limit);
 box(-half,-.3f,-half,half*2,.2f,half*2,.18f,.24f,.18f);
 for(int n=0;n<=world.plan.n;n++){float c=-half+n*60;box(c-8,-.09f,-half,16,.06f,half*2,.18f,.19f,.21f);box(-half,-.08f,c-8,half*2,.06f,16,.18f,.19f,.21f);}
 sectors.push_back({0,vertices.size(),0,0,half*1.5f});
 roadPaintQuads=0;
 for(const auto& group:dx::roadMarkings(world.plan.n)){
  size_t first=vertices.size();auto paint=dx::roadPaintMesh(group);vertices.insert(vertices.end(),paint.begin(),paint.end());
  roadPaintQuads+=group.marks.size();sectors.push_back({first,paint.size(),group.x,group.z,group.radius});
 }

 for(const auto& block:world.plan.blocks){
  size_t first=vertices.size();box(float(block.x-22),-.07f,float(block.z-22),44,.06f,44,.46f,.45f,.42f);
  if(block.zone=="parque"){box(float(block.x-18),0,float(block.z-18),36,.02f,36,.2f,.36f,.18f);auto paths=dx::parkPathMesh(block);vertices.insert(vertices.end(),paths.begin(),paths.end());}
  for(const auto& access:world.accesses)if(world.buildings[access.building].block==size_t(&block-world.plan.blocks.data())){auto p=dx::accessWalkway(world,access.building);box(float(p.x),.01f,float(p.z),float(p.w),.02f,float(p.d),.58f,.55f,.47f);}
  sectors.push_back({first,vertices.size()-first,float(block.x),float(block.z),32});
 }
 for(const auto& station:dx::metroStations(world.limit,world.plan.n)){size_t first=vertices.size();box(station.x-.4f,0,station.z-.4f,.8f,1.2f,.8f,.55f,.16f,.65f);sectors.push_back({first,vertices.size()-first,station.x,station.z,1});}
 if(!world.audit())throw std::runtime_error("La auditoría de ciudad ha fallado");
 for(size_t i=0;i<world.buildings.size();i++){const auto& b=world.buildings[i];size_t first=vertices.size();size_t lightFirst=windowVertices.size();buildingSurface(b,world.volumes(b));auto door=dx::facadeDoor(world,i);auto doorMesh=dx::facadeDoorMesh(door);vertices.insert(vertices.end(),doorMesh.begin(),doorMesh.end());if(door.found)++facadeDoors;float ex,ez;dx::entrance(world,i,ex,ez);box(ex-.1f,0,ez-.1f,.2f,.18f,.2f,.12f,.42f,.7f);sectors.push_back({first,vertices.size()-first,b.x+b.w/2,b.z+b.d/2,std::sqrt(b.w*b.w+b.d*b.d)/2+1});sectors.back().height=b.h;sectors.back().lightFirst=lightFirst;sectors.back().lightCount=windowVertices.size()-lightFirst;}
 for(auto&sector:sectors){sector.bounds=dx::meshBounds(vertices,sector.first,sector.count);if(sector.lightCount)sector.bounds=dx::mergeBounds(sector.bounds,dx::meshBounds(windowVertices,sector.lightFirst,sector.lightCount));}
 generationMs=1000.*double(SDL_GetPerformanceCounter()-generationStart)/SDL_GetPerformanceFrequency();
}
// Immediate mode is deliberately bounded to 240 particles; no textures/blending.
static void precipitation(dx::Weather mode,const dx::Atmosphere&a,double time,float x,float eyeY,float z){
 if(!a.particles)return;
 glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT|GL_DEPTH_BUFFER_BIT|GL_POINT_BIT|GL_LINE_BIT);
 glDisable(GL_LIGHTING);glDisable(GL_COLOR_MATERIAL);glDisable(GL_CULL_FACE);glDepthMask(GL_FALSE);
 bool snow=mode==dx::Weather::Snow;
 glColor3f(snow?.85f:.48f,snow?.88f:.6f,snow?.92f:.72f);glPointSize(snow?2.f:1.f);glLineWidth(1.f);
 glBegin(snow?GL_POINTS:GL_LINES);
 for(int i=0;i<a.particles;i++){auto p=dx::weatherDrop(mode,unsigned(i),time,x,eyeY,z);if(!world.aboveCover(p.x,p.y,p.z)){++weatherHidden;continue;}++weatherDrawn;glVertex3f(p.x,p.y,p.z);if(!snow)glVertex3f(p.x-.07f,p.y+p.length,p.z);}
 glEnd();glPopAttrib();
}
// Camera-centered sky drawn before opaque city geometry; no textures or shaders.
static void drawCelestial(float hour,const dx::WeatherState&weather,int quality,float yaw,float pitch,const float*background){
 auto frame=dx::celestialFrame(hour,weather,quality);skyPointsDrawn=skyTrianglesDrawn=0;
 glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT|GL_DEPTH_BUFFER_BIT|GL_POINT_BIT);
 glDisable(GL_DEPTH_TEST);glDepthMask(GL_FALSE);glDisable(GL_FOG);glDisable(GL_LIGHTING);glDisable(GL_COLOR_MATERIAL);glDisable(GL_CULL_FACE);glDisable(GL_TEXTURE_2D);glDisable(GL_BLEND);
 glMatrixMode(GL_MODELVIEW);glPushMatrix();glLoadIdentity();glRotatef(pitch,1,0,0);glRotatef(yaw,0,1,0);
 auto color=[&](float r,float g,float b,float visibility){glColor3f(background[0]+(r-background[0])*visibility,background[1]+(g-background[1])*visibility,background[2]+(b-background[2])*visibility);};
 auto vertex=[](const dx::SkyDirection&p){glVertex3d(p.x*25,p.y*25,p.z*25);};
 if(frame.starVisibility>.001f){glPointSize(1);glBegin(GL_POINTS);const auto&stars=dx::skyStars();for(int i=0;i<frame.stars;i++){color(.8f,.87f,1,frame.starVisibility*stars[i].brightness);vertex(stars[i].direction);++skyPointsDrawn;}glEnd();}
 auto disc=[&](dx::SkyDirection position,float visibility,bool sun){
  if(visibility<=.001f)return;
  auto mesh=dx::skyDisc(position,sun?.035:.03,frame.discSegments);color(sun?1.f:.84f,sun?.87f:.88f,sun?.48f:.94f,visibility);
  glBegin(GL_TRIANGLES);for(int i=0;i<mesh.count;i++){vertex(mesh.center);vertex(mesh.rim[i]);vertex(mesh.rim[(i+1)%mesh.count]);++skyTrianglesDrawn;}glEnd();
 };
 disc(frame.sun,frame.sunVisibility,true);disc(frame.moon,frame.moonVisibility,false);
 glPopMatrix();glPopAttrib();
}
static void minimap(float x,float z,float yaw,int width,int height,bool expanded=false){
 const auto view=dx::cityMapViewport(width,height,expanded);if(!view.size)return;
 if(expanded){glPushAttrib(GL_COLOR_BUFFER_BIT);glClearColor(.035f,.045f,.06f,1);glClear(GL_COLOR_BUFFER_BIT);glPopAttrib();}
 glViewport(view.x,view.y,view.size,view.size);glDisable(GL_DEPTH_TEST);glDisable(GL_CULL_FACE);glDisable(GL_FOG);
 glDisableClientState(GL_VERTEX_ARRAY);glDisableClientState(GL_COLOR_ARRAY);
 glMatrixMode(GL_PROJECTION);glPushMatrix();glLoadIdentity();glOrtho(-world.limit,world.limit,world.limit,-world.limit,-1,1);
 glMatrixMode(GL_MODELVIEW);glPushMatrix();glLoadIdentity();
 glColor3f(.08f,.1f,.12f);glBegin(GL_QUADS);glVertex2d(-world.limit,-world.limit);glVertex2d(world.limit,-world.limit);glVertex2d(world.limit,world.limit);glVertex2d(-world.limit,world.limit);glEnd();
 glBegin(GL_QUADS);for(const auto&block:world.plan.blocks)if(block.zone=="parque"){
  glColor3f(.17f,.32f,.17f);glVertex2d(block.x-18,block.z-18);glVertex2d(block.x+18,block.z-18);glVertex2d(block.x+18,block.z+18);glVertex2d(block.x-18,block.z+18);
  glColor3f(.58f,.55f,.47f);for(const auto&p:dx::parkPaths(block)){glVertex2d(p.x,p.z);glVertex2d(p.x+p.w,p.z);glVertex2d(p.x+p.w,p.z+p.d);glVertex2d(p.x,p.z+p.d);}
 }glEnd();
 glBegin(GL_TRIANGLES);for(size_t i=0;i<world.buildings.size();i++){const auto& b=world.buildings[i];glColor3f(b.r,b.g,b.b);for(const auto&v:world.geometry[i])for(int k=0;k<v.sides;k++){auto p=dx::footprintVertex(v,k),q=dx::footprintVertex(v,k+1);glVertex2f(v.x+v.w/2,v.z+v.d/2);glVertex2f(p.x,p.z);glVertex2f(q.x,q.z);}}glEnd();
 glColor3f(.8f,.2f,.95f);glBegin(GL_QUADS);for(const auto& station:dx::metroStations(world.limit,world.plan.n)){glVertex2f(station.x-2,station.z-2);glVertex2f(station.x+2,station.z-2);glVertex2f(station.x+2,station.z+2);glVertex2f(station.x-2,station.z+2);}glEnd();
 if(navigation.active){
  glColor3f(.15f,1.f,.9f);glBegin(GL_LINES);
  if(pedestrianRoute.found){dx::RoutePoint previous=pedestrianRoute.offRoute({x,z})?pedestrianRoute.anchor:dx::RoutePoint{x,z};for(size_t i=pedestrianRoute.next;i<pedestrianRoute.points.size();i++){auto p=pedestrianRoute.points[i];glVertex2f(previous.x,previous.z);glVertex2f(p.x,p.z);previous=p;}}
  glVertex2f(navigation.x-4,navigation.z);glVertex2f(navigation.x+4,navigation.z);
  glVertex2f(navigation.x,navigation.z-4);glVertex2f(navigation.x,navigation.z+4);glEnd();
 }
 float a=yaw*.01745329252f;glColor3f(1,.85f,.1f);glBegin(GL_TRIANGLES);glVertex2f(x+std::sin(a)*9,z-std::cos(a)*9);glVertex2f(x-std::sin(a)*4-std::cos(a)*4,z+std::cos(a)*4-std::sin(a)*4);glVertex2f(x-std::sin(a)*4+std::cos(a)*4,z+std::cos(a)*4+std::sin(a)*4);glEnd();
 glPopMatrix();glMatrixMode(GL_PROJECTION);glPopMatrix();glMatrixMode(GL_MODELVIEW);
 glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_COLOR_ARRAY);glEnable(GL_DEPTH_TEST);glEnable(GL_CULL_FACE);glEnable(GL_FOG);glViewport(0,0,width,height);
}
int main(int argc,char** argv){
 bool audioWanted=true,audioMuted=false,useSettings=true,map=true;float audioVolume=.35f;dx::SettingsOverrides settingsOverrides;
 float hour=12,mouseSensitivity=.12f;bool clock=false;dx::WeatherState climate;dx::ThunderState thunder;dx::LandingState landing;dx::MetroService metro;uint32_t audioArrival=0;uint32_t weatherKey=0;
 int frames=0;std::string seed="Habana";bool diagnostic=false;int quality=0;int windowWidth=800,windowHeight=600,startVariant=0;bool startInterior=false,routeTest=false,loadAtStart=false,uiTest=false,heightsTest=false,subwayTest=false,integrationTest=false,metroTest=false,mapTest=false,thunderTest=false,landingTest=false,settingsTest=false,mouseTest=false,pauseMenuTest=false,elevatedPreview=false,elevatedPreviewTest=false,elevatedRecoveryTest=false;
 for(int i=1;i<argc;i++){
  if(!std::strcmp(argv[i],"--diagnostico"))diagnostic=true;
  else if(!std::strcmp(argv[i],"--fotogramas")&&i+1<argc){char* end=nullptr;long value=std::strtol(argv[++i],&end,10);if(!end||*end||value<1||value>1000000){std::cerr<<"Número de fotogramas no válido\n";return 1;}frames=int(value); }
  else if(!std::strcmp(argv[i],"--sin-ajustes"))useSettings=false;
  else if(!std::strcmp(argv[i],"--resolucion")&&i+1<argc){settingsOverrides.resolution=true;std::string r=argv[++i];if(r=="640x480"){windowWidth=640;windowHeight=480;}else if(r=="800x600"){windowWidth=800;windowHeight=600;}else if(r=="1024x600"){windowWidth=1024;windowHeight=600;}else{std::cerr<<"Resolución no válida\n";return 1;}}
  else if(!std::strcmp(argv[i],"--sin-audio"))audioWanted=false;
  else if(!std::strcmp(argv[i],"--volumen")){settingsOverrides.volume=true;if(i+1>=argc){std::cerr<<"Falta volumen 0..100\n";return 1;}char* end=nullptr;long n=std::strtol(argv[++i],&end,10);if(!end||end==argv[i]||*end||n<0||n>100){std::cerr<<"Volumen no válido: 0..100\n";return 1;}audioVolume=float(n)/100;}
  else if(!std::strcmp(argv[i],"--sensibilidad-raton")){if(i+1>=argc||!dx::parseMouseSensitivity(argv[++i],mouseSensitivity)){std::cerr<<"Sensibilidad de ratón no válida: use 0.01..1.0 grados/píxel\n";return 1;}settingsOverrides.mouseSensitivity=true;}
  else if(!std::strcmp(argv[i],"--clima")){if(i+1>=argc||!dx::parseWeather(argv[++i],climate.mode)){std::cerr<<"Clima no válido: despejado, lluvia, nieve, niebla o tormenta\n";return 1;}}
  else if(!std::strcmp(argv[i],"--clima-auto"))climate.automatic=true;
  else if(!std::strcmp(argv[i],"--noche"))hour=0;
  else if(!std::strcmp(argv[i],"--semilla")&&i+1<argc)seed=argv[++i];
  else if(!std::strcmp(argv[i],"--prueba-ajustes")){settingsTest=true;frames=3;}
  else if(!std::strcmp(argv[i],"--prueba-raton")){mouseTest=true;frames=5;}
  else if(!std::strcmp(argv[i],"--prueba-menu-pausa")){pauseMenuTest=true;frames=13;}
  else if(!std::strcmp(argv[i],"--vista-elevada"))elevatedPreview=true;
  else if(!std::strcmp(argv[i],"--prueba-vista-elevada")){elevatedPreview=true;elevatedPreviewTest=true;frames=3;}
  else if(!std::strcmp(argv[i],"--prueba-recuperacion-elevada")){elevatedPreview=true;elevatedRecoveryTest=true;frames=1;}
  else if(!std::strcmp(argv[i],"--prueba-salto-sonoro")){landingTest=true;startInterior=true;startVariant=1;frames=120;}
  else if(!std::strcmp(argv[i],"--prueba-truenos")){thunderTest=true;climate.mode=dx::Weather::Storm;frames=160;}
  else if(!std::strcmp(argv[i],"--prueba-plano")){mapTest=true;frames=30;}
  else if(!std::strcmp(argv[i],"--prueba-metro")){metroTest=true;frames=440;}
  else if(!std::strcmp(argv[i],"--prueba-integracion")){integrationTest=true;frames=160;}
  else if(!std::strcmp(argv[i],"--prueba-recorrido")){routeTest=true;frames=35;}
  else if(!std::strcmp(argv[i],"--prueba-interfaz")){uiTest=true;routeTest=true;frames=35;}
  else if(!std::strcmp(argv[i],"--prueba-subsuelo")){subwayTest=true;startInterior=true;startVariant=3;frames=220;}
  else if(!std::strcmp(argv[i],"--prueba-alturas")){heightsTest=true;startInterior=true;startVariant=2;frames=90;}
  else if(!std::strcmp(argv[i],"--sala")&&i+1<argc){std::string v=argv[++i];if(v!="1"&&v!="2"&&v!="3"&&v!="4"&&v!="5"){std::cerr<<"Sala no válida\n";return 1;}startVariant=v[0]-'1';startInterior=true;}
  else if(!std::strcmp(argv[i],"--cargar"))loadAtStart=true;
  else if(!std::strcmp(argv[i],"--interior"))startInterior=true;
  else if(!std::strcmp(argv[i],"--recursos")&&i+1<argc)assetDirectory=argv[++i];
  else if(!std::strcmp(argv[i],"--calidad")&&i+1<argc){settingsOverrides.quality=true;std::string q=argv[++i];if(q=="media")quality=1;else if(q=="baja")quality=0;else {std::cerr<<"Calidad no válida: use baja o media\n";return 1;}}
  else {std::cout<<"Delta Xplorer Linux — prototipo 0.47\nOpciones: --sin-ajustes --sala 1..5 --sin-audio --volumen 0..100 --sensibilidad-raton 0.01..1.0 --clima despejado|lluvia|nieve|niebla|tormenta --clima-auto --diagnostico --fotogramas N --semilla NOMBRE --calidad baja|media --recursos RUTA --interior --cargar --resolucion 640x480|800x600|1024x600\nWASD: mover | Flechas: mirar | R: reiniciar | P: pausa | Ratón: mirar (M: activar/desactivar) | F11: pantalla completa | F1/F2: calidad | Tab: minimapa | O: plano | E: entrar/salir | G: estación | K: acceso cercano | L: parque | U: recalcular ruta | Retroceso: quitar guía | Esc: salir\n";return 0;}
 }
 weatherKey=dx::hash32(seed);
 if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_TIMER)!=0){std::cerr<<"No se pudo iniciar SDL: "<<SDL_GetError()<<'\n';return 1;}
 if(assetDirectory.empty()){char* base=SDL_GetBasePath();assetDirectory=base?std::string(base)+"assets":"assets";SDL_free(base);}
 char* pref=SDL_GetPrefPath("DeltaXplorer","Linux");std::string preferences=pref?pref:"./";SDL_free(pref);
 std::string settingsPath=preferences+"ajustes.cfg",settingsWarning;
 dx::Settings storedSettings;bool settingsFound=false,settingsWritable=true;
 if(useSettings){try{settingsFound=dx::readSettings(settingsPath,storedSettings);}catch(const std::exception&e){settingsWritable=false;settingsWarning=std::string(e.what())+" | F10: reemplazar con ajustes actuales";std::cerr<<settingsWarning<<'\n';}}
 dx::Settings commandSettings;commandSettings.width=windowWidth;commandSettings.height=windowHeight;commandSettings.quality=quality;commandSettings.volume=int(audioVolume*100+.5f);commandSettings.mouseSensitivity=mouseSensitivity;
 auto effective=dx::mergeSettings(storedSettings,commandSettings,settingsOverrides);windowWidth=effective.width;windowHeight=effective.height;quality=effective.quality;audioVolume=effective.volume/100.f;audioMuted=effective.muted;map=effective.map;mouseSensitivity=effective.mouseSensitivity;
 SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);
 SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER,1);SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE,16);
 SDL_Window* win=SDL_CreateWindow("Delta Xplorer — inicio nativo",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,windowWidth,windowHeight,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);
 if(!win){std::cerr<<"No se pudo crear la ventana: "<<SDL_GetError()<<'\n';SDL_Quit();return 1;}
 SDL_GLContext gl=SDL_GL_CreateContext(win);
 if(!gl){std::cerr<<"No se pudo crear OpenGL 1.4: "<<SDL_GetError()<<'\n';SDL_DestroyWindow(win);SDL_Quit();return 1;}
 int major=0,minor=0;const char* version=reinterpret_cast<const char*>(glGetString(GL_VERSION));if(version)std::sscanf(version,"%d.%d",&major,&minor);
 if(major<1||(major==1&&minor<4)){std::cerr<<"Se requiere OpenGL 1.4 o superior\n";SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();return 1;}
 std::cout<<"Sistema: "<<SDL_GetPlatform()<<" | Arquitectura: "<<sizeof(void*)*8<<" bits\nOpenGL: "<<version<<"\nDispositivo: "<<glGetString(GL_RENDERER)<<"\n";
 SDL_GL_SetSwapInterval(1);
 glEnable(GL_DEPTH_TEST);glEnable(GL_CULL_FACE);glFrontFace(GL_CCW);glEnable(GL_FOG);
 GLfloat fog[]={.48f,.61f,.70f,1};glFogfv(GL_FOG_COLOR,fog);glFogi(GL_FOG_MODE,GL_LINEAR);glFogf(GL_FOG_START,35);glFogf(GL_FOG_END,100);
 glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_COLOR_ARRAY);
 std::unique_ptr<dx::CityElevation> previewElevation;std::unique_ptr<dx::ExteriorPhysics> previewPhysics;std::unique_ptr<dx::ElevatedScene> previewScene;dx::ElevatedFramePlan previewPlan;size_t elevatedDepthPixels=0;
 auto rebuildPreview=[&](){if(elevatedPreview){previewElevation.reset(new dx::CityElevation(world));previewPhysics.reset(new dx::ExteriorPhysics(previewElevation->physics()));previewScene.reset(new dx::ElevatedScene(dx::elevatedScene(world)));}};
 try{scene(seed);rebuildPreview();for(int i=0;i<dx::Interior::count;i++)buildRoom(i);}catch(const std::exception& e){std::cerr<<e.what()<<'\n';SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();return 1;}
 dx::HUD hud;hud.init();
 dx::AudioEngine sound;SDL_AudioDeviceID audioDevice=0;
 if(audioWanted){
  if(SDL_InitSubSystem(SDL_INIT_AUDIO)==0){SDL_AudioSpec requested={};requested.freq=dx::AudioEngine::rate;requested.format=AUDIO_S16SYS;requested.channels=1;requested.samples=512;requested.callback=audioCallback;requested.userdata=&sound;
   audioDevice=SDL_OpenAudioDevice(nullptr,0,&requested,nullptr,0);
   if(audioDevice){sound.control.volume=audioVolume;sound.control.enabled=!audioMuted;SDL_PauseAudioDevice(audioDevice,0);}
  }
  if(!audioDevice)std::cerr<<"Audio no disponible; se continúa sin sonido: "<<SDL_GetError()<<'\n';
 }


 std::string message="Ratón: mirar | M: liberar | H: ayuda | E: entrar",reportPath=preferences+"diagnostico.txt",savePath=preferences+"partida.dxsave";
 if(audioMuted)message="Audio silenciado | N: activar | H: ayuda";
 if(!settingsWarning.empty())message=settingsWarning;
 auto currentSettings=[&](){dx::Settings state;state.width=windowWidth;state.height=windowHeight;state.quality=quality;state.volume=int(audioVolume*100+.5f);state.map=map;state.muted=audioMuted;state.mouseSensitivity=mouseSensitivity;return state;};
 auto storeSettings=[&](){if(!useSettings)throw std::runtime_error("Ajustes desactivados por --sin-ajustes");auto state=currentSettings();dx::writeSettings(settingsPath,state);storedSettings=state;settingsFound=true;settingsWritable=true;};
 bool help=false,metrics=false;
 bool paused=false,mouse=true,fullscreen=false;dx::PauseMenuAction pauseHover=dx::PauseMenuAction::None,pauseFocus=dx::PauseMenuAction::None;dx::CityMapState cityMap;
 if(SDL_SetRelativeMouseMode(SDL_TRUE)!=0){mouse=false;message="Ratón no disponible: pulsa M para reintentar";std::cerr<<message<<" | "<<SDL_GetError()<<'\n';}
 bool running=true;float x=0,z=0,yaw=0,pitch=0;int count=0;if(routeTest){dx::entrance(world,0,x,z);}
 if(startInterior){visit.inside=true;visit.variant=startVariant;room=dx::Interior(startVariant);z=startVariant==3?6.f:2.8f;}if(heightsTest){x=-2.75f;z=2.5f;message="Prueba de escalera, altillo y partida en altura";}
 if(elevatedPreview&&!visit.inside){dx::Player spawn;if(dx::groundPlacement(*previewPhysics,x,z,spawn))body=spawn;else message="Sin apoyo para iniciar la previsualización elevada";}
 if(elevatedRecoveryTest){body.y=-9.f;body.vy=0;body.grounded=false;}
 metro.reset(visit.inside&&visit.variant==3?dx::metroStationAt(visit.outsideX,visit.outsideZ,world.limit,world.plan.n):-1);
 auto applySave=[&](const dx::Save& saved){cityMap.close(paused);SDL_SetRelativeMouseMode(mouse&&!paused?SDL_TRUE:SDL_FALSE);scene(saved.seed);rebuildPreview();seed=saved.seed;x=saved.x;z=saved.z;yaw=saved.yaw;pitch=saved.pitch;quality=saved.quality;map=saved.map;hour=saved.hour;clock=saved.clock;climate=saved.weather;thunder.reset();landing.reset();weatherKey=dx::hash32(seed);visit=saved.visit;metro.reset(visit.inside&&visit.variant==3?dx::metroStationAt(visit.outsideX,visit.outsideZ,world.limit,world.plan.n):-1);room=dx::Interior(visit.variant);body=dx::Player();body.y=saved.y;body.vy=saved.vy;body.grounded=std::abs(body.y-room.physics.support(x,z,body.y))<.001f&&std::abs(body.vy)<.001f;};
 auto saveNow=[&](){if(metro.riding)throw std::runtime_error("Espera a llegar para guardar la partida");dx::Save state;state.seed=seed;state.x=x;state.z=z;state.yaw=yaw;state.pitch=pitch;state.quality=quality;state.map=map;state.visit=visit;state.y=body.y;state.vy=body.vy;state.hour=hour;state.clock=clock;state.weather=climate;dx::writeSave(savePath,state);};
 auto activatePauseMenu=[&](dx::PauseMenuAction action){
  if(action==dx::PauseMenuAction::Save){if(elevatedPreview)message="Guardado desactivado en previsualización elevada";else try{saveNow();message="Partida guardada";}catch(const std::exception& ex){message=ex.what();}}
  else if(action==dx::PauseMenuAction::Load){if(elevatedPreview)message="Carga desactivada en previsualización elevada";else try{applySave(dx::readSave(savePath));message="Partida cargada";}catch(const std::exception& ex){message=ex.what();}}
  else if(action==dx::PauseMenuAction::Resume){paused=false;pauseHover=pauseFocus=dx::PauseMenuAction::None;SDL_SetRelativeMouseMode(mouse?SDL_TRUE:SDL_FALSE);message="Juego reanudado";}
  else if(action==dx::PauseMenuAction::SensitivityDown){mouseSensitivity=std::max(.01f,mouseSensitivity-.02f);message="Sensibilidad ratón: "+std::to_string(mouseSensitivity)+" grados/píxel";}
  else if(action==dx::PauseMenuAction::SensitivityUp){mouseSensitivity=std::min(1.f,mouseSensitivity+.02f);message="Sensibilidad ratón: "+std::to_string(mouseSensitivity)+" grados/píxel";}
  else if(action==dx::PauseMenuAction::VolumeDown){audioVolume=std::max(0.f,audioVolume-.1f);if(audioDevice)sound.control.volume=audioVolume;message="Volumen: "+std::to_string(int(audioVolume*100+.5f))+" %";}
  else if(action==dx::PauseMenuAction::VolumeUp){audioVolume=std::min(1.f,audioVolume+.1f);if(audioDevice)sound.control.volume=audioVolume;message="Volumen: "+std::to_string(int(audioVolume*100+.5f))+" %";}
  else if(action==dx::PauseMenuAction::ToggleMute){if(audioDevice){audioMuted=!audioMuted;message=audioMuted?"Audio silenciado":"Audio activado";}else message="Audio no disponible en esta sesión";}
  else if(action==dx::PauseMenuAction::Quit)running=false;
 };
 auto pauseMenuHighlighted=[&](dx::PauseMenuAction action){const auto selected=pauseHover!=dx::PauseMenuAction::None?pauseHover:pauseFocus;return selected==action||(action==dx::PauseMenuAction::ToggleMute&&audioDevice&&!audioMuted);};
 if(loadAtStart){if(elevatedPreview)message="Carga de partida desactivada en previsualización elevada";else try{applySave(dx::readSave(savePath));message="Partida cargada";}catch(const std::exception& e){message=e.what();}}
 dx::WeatherState integrationWeather;double pausedWeatherTime=0,pausedMetroTime=0,savedMetroWeatherTime=0;
 if(integrationTest){for(size_t i=0;i<world.buildings.size();i++)if(world.form(world.buildings[i])==3){dx::entrance(world,i,x,z);const auto&b=world.buildings[i];float ox=x-(b.x+b.w/2),oz=z-(b.z+b.d/2),length=std::sqrt(ox*ox+oz*oz);ox/=length;oz/=length;for(int step=0;step<64;step++){float nx=x+ox*.25f,nz=z+oz*.25f;if(world.blocked(nx,nz))break;x=nx;z=nz;}yaw=std::atan2(b.x+b.w/2-x,-(b.z+b.d/2-z))*57.2957795f;pitch=-15;break;}}
 if(metroTest){visit=dx::Visit();body=dx::Player();x=0;z=-12;yaw=pitch=0;metro.reset(0);}
 Uint64 old=SDL_GetPerformanceCounter();double titleTime=0;Uint64 startTime=old;size_t visible=0,submitted=0;double fps=0;int fpsCount=0;double fpsTime=0;
 while(running){Uint64 now=SDL_GetPerformanceCounter();float dt=std::min(.05f,float(double(now-old)/SDL_GetPerformanceFrequency()));old=now;if(integrationTest||metroTest||thunderTest)dt=.1f;if(landingTest)dt=.01f;
  if(integrationTest){
   if(count==65){dx::entrance(world,6,x,z);body=dx::Player();}
   if(count==90){x=z=yaw=pitch=0;body=dx::Player();}
   SDL_Keycode code=0;switch(count){case 0:case 5:case 25:case 100:case 105:code=SDLK_v;break;case 10:case 50:code=SDLK_b;break;case 15:case 18:code=SDLK_p;break;case 20:case 70:code=SDLK_F5;break;case 30:case 80:code=SDLK_F9;break;case 26:code=SDLK_F7;break;case 29:code=SDLK_F8;break;case 27:case 28:code=SDLK_n;break;case 35:code=SDLK_F2;break;case 40:code=SDLK_F1;break;case 45:case 46:code=SDLK_TAB;break;case 66:case 75:case 85:code=SDLK_e;break;}
   if(code){SDL_Event key={};key.type=SDL_KEYDOWN;key.key.keysym.sym=code;SDL_PushEvent(&key);}
  }
  if(metroTest){
   SDL_Keycode code=0;switch(count){case 0:case 102:case 158:case 426:code=SDLK_e;break;case 100:case 103:case 316:case 430:code=SDLK_F5;break;case 101:case 157:code=SDLK_j;break;case 110:case 115:code=SDLK_p;break;case 155:case 320:case 435:code=SDLK_F9;break;}
   if(code){SDL_Event key={};key.type=SDL_KEYDOWN;key.key.keysym.sym=code;SDL_PushEvent(&key);}
  }
  if(mapTest){
   SDL_Keycode code=0;switch(count){case 0:case 6:case 8:case 9:case 11:case 16:case 19:case 21:case 23:case 27:code=SDLK_o;break;case 1:case 14:code=SDLK_g;break;case 2:case 7:case 10:case 22:code=SDLK_p;break;case 3:code=SDLK_u;break;case 4:code=SDLK_TAB;break;case 5:code=SDLK_h;break;case 12:code=SDLK_k;break;case 13:code=SDLK_BACKSPACE;break;case 15:code=SDLK_r;break;case 17:code=SDLK_F5;break;case 18:code=SDLK_F9;break;case 29:code=SDLK_l;break;}
   if(code){SDL_Event key={};key.type=SDL_KEYDOWN;key.key.keysym.sym=code;SDL_PushEvent(&key);}
   if(count==24||count==25||count==26||count==28){
    SDL_Event click={};click.type=SDL_MOUSEBUTTONDOWN;click.button.button=count==26?SDL_BUTTON_RIGHT:SDL_BUTTON_LEFT;
    if(count==24){int lw,lh,dw,dh;SDL_GetWindowSize(win,&lw,&lh);SDL_GL_GetDrawableSize(win,&dw,&dh);auto view=dx::cityMapViewport(dw,dh,true);
     click.button.x=int((view.x+view.size*.5)*lw/dw);click.button.y=int((dh-view.y-view.size+view.size*(.5-12/world.limit))*lh/dh);
    }
    SDL_PushEvent(&click);
   }
   if(count==20){SDL_Event focus={};focus.type=SDL_WINDOWEVENT;focus.window.event=SDL_WINDOWEVENT_FOCUS_LOST;SDL_PushEvent(&focus);}
  }
  if(landingTest){SDL_Keycode code=0;switch(count){case 0:code=SDLK_F5;break;case 1:code=SDLK_SPACE;break;case 30:case 35:code=SDLK_p;break;case 95:code=SDLK_F9;break;}if(code){SDL_Event key={};key.type=SDL_KEYDOWN;key.key.keysym.sym=code;SDL_PushEvent(&key);}}
  if(settingsTest&&count==1){SDL_Event key={};key.type=SDL_KEYDOWN;key.key.keysym.sym=SDLK_F10;SDL_PushEvent(&key);}
  if(routeTest&&(count==10||count==20)){SDL_Event key={};key.type=SDL_KEYDOWN;key.key.keysym.sym=SDLK_e;SDL_PushEvent(&key);}
  if(uiTest){SDL_Keycode code=0;switch(count){case 2:code=SDLK_h;break;case 3:code=SDLK_F3;break;case 5:code=SDLK_t;break;case 7:code=SDLK_c;break;case 4:code=SDLK_F4;break;case 6:code=SDLK_F6;break;case 8:code=SDLK_F6;break;case 30:code=SDLK_F6;break;case 14:code=SDLK_F5;break;case 25:code=SDLK_F9;break;}if(code){SDL_Event key={};key.type=SDL_KEYDOWN;key.key.keysym.sym=code;SDL_PushEvent(&key);}}
  if(heightsTest&&(count==61||count==65)){SDL_Event key={};key.type=SDL_KEYDOWN;key.key.keysym.sym=count==61?SDLK_F5:SDLK_F9;SDL_PushEvent(&key);}
  if(subwayTest&&(count==100||count==105||count==215)){SDL_Event key={};key.type=SDL_KEYDOWN;key.key.keysym.sym=count==100?SDLK_F5:count==105?SDLK_F9:SDLK_e;SDL_PushEvent(&key);}
  if(mouseTest&&count<5){if(count==1||count==2){SDL_Event key={};key.type=SDL_KEYDOWN;key.key.keysym.sym=SDLK_m;SDL_PushEvent(&key);}if(count==0||count>=3){SDL_Event motion={};motion.type=SDL_MOUSEMOTION;if(count==0){motion.motion.xrel=100;motion.motion.yrel=-50;}else motion.motion.yrel=count==3?2000:-2000;SDL_PushEvent(&motion);}}
  if(elevatedPreviewTest&&count==2){SDL_Event key={};key.type=SDL_KEYDOWN;key.key.keysym.sym=SDLK_SPACE;SDL_PushEvent(&key);}
  if(pauseMenuTest){if(count==0||count==8){SDL_Event key={};key.type=SDL_KEYDOWN;key.key.keysym.sym=SDLK_p;SDL_PushEvent(&key);}else if(count==10||count==11||count==12){SDL_Event key={};key.type=SDL_KEYDOWN;key.key.keysym.sym=count==12?SDLK_SPACE:SDLK_DOWN;SDL_PushEvent(&key);}else if(count>=2&&count<=7){int lw,lh,dw,dh;SDL_GetWindowSize(win,&lw,&lh);SDL_GL_GetDrawableSize(win,&dw,&dh);const dx::PauseMenuAction actions[]={dx::PauseMenuAction::Save,dx::PauseMenuAction::Load,dx::PauseMenuAction::SensitivityUp,dx::PauseMenuAction::VolumeUp,dx::PauseMenuAction::ToggleMute,dx::PauseMenuAction::Resume};auto point=dx::pauseMenuCenter(actions[count-2],dw,dh);SDL_Event motion={};motion.type=SDL_MOUSEMOTION;motion.motion.x=point.x*lw/dw;motion.motion.y=point.y*lh/dh;SDL_PushEvent(&motion);SDL_Event click={};click.type=SDL_MOUSEBUTTONDOWN;click.button.button=SDL_BUTTON_LEFT;click.button.x=motion.motion.x;click.button.y=motion.motion.y;SDL_PushEvent(&click);}}
  SDL_Event e;while(SDL_PollEvent(&e)){
   if(e.type==SDL_QUIT)running=false;
   if(e.type==SDL_WINDOWEVENT&&e.window.event==SDL_WINDOWEVENT_FOCUS_LOST){cityMap.loseFocus(paused);SDL_SetRelativeMouseMode(SDL_FALSE);}
   if(e.type==SDL_MOUSEBUTTONDOWN&&cityMap.open&&!visit.inside){
    if(e.button.button==SDL_BUTTON_RIGHT){navigation.clear();pedestrianRoute.clear();message="Destino del plano eliminado";}
    else if(e.button.button==SDL_BUTTON_LEFT){
     int logicalW,logicalH,drawableW,drawableH;SDL_GetWindowSize(win,&logicalW,&logicalH);SDL_GL_GetDrawableSize(win,&drawableW,&drawableH);dx::MapLocation point;
     if(dx::pickCityMap(e.button.x,e.button.y,logicalW,logicalH,drawableW,drawableH,world.limit,point)){
      if(navigation.point(world,point.x,point.z)){pedestrianRoute.plan(world,{x,z},{navigation.x,navigation.z});message=pedestrianRoute.found?"Destino fijado. O: cerrar y caminar":"Punto libre, pero no se encontró ruta. U: reintentar";}
      else message="Punto bloqueado: elige suelo libre. Se conserva el destino anterior";
     }
    }
   }
   if(e.type==SDL_MOUSEBUTTONDOWN&&e.button.button==SDL_BUTTON_LEFT&&paused&&!cityMap.open){
    int logicalW,logicalH,drawableW,drawableH;SDL_GetWindowSize(win,&logicalW,&logicalH);SDL_GL_GetDrawableSize(win,&drawableW,&drawableH);
    auto action=dx::pauseMenuPick(e.button.x,e.button.y,logicalW,logicalH,drawableW,drawableH);
    if(action!=dx::PauseMenuAction::None){pauseHover=action;pauseFocus=dx::PauseMenuAction::None;activatePauseMenu(action);}
   }
   if(e.type==SDL_MOUSEMOTION&&paused&&!cityMap.open){int logicalW,logicalH,drawableW,drawableH;SDL_GetWindowSize(win,&logicalW,&logicalH);SDL_GL_GetDrawableSize(win,&drawableW,&drawableH);pauseHover=dx::pauseMenuPick(e.motion.x,e.motion.y,logicalW,logicalH,drawableW,drawableH);}
   if(e.type==SDL_MOUSEMOTION&&mouse&&!paused)dx::applyMouseLook(yaw,pitch,e.motion.xrel,e.motion.yrel,mouseSensitivity);
   if(e.type==SDL_KEYDOWN&&!e.key.repeat){switch(e.key.keysym.sym){
    case SDLK_ESCAPE:if(paused&&!cityMap.open){paused=false;pauseHover=pauseFocus=dx::PauseMenuAction::None;SDL_SetRelativeMouseMode(mouse?SDL_TRUE:SDL_FALSE);message="Juego reanudado";}else running=false;break;
    case SDLK_RETURN:if(paused&&!cityMap.open){paused=false;pauseHover=pauseFocus=dx::PauseMenuAction::None;SDL_SetRelativeMouseMode(mouse?SDL_TRUE:SDL_FALSE);message="Juego reanudado";}break;
    case SDLK_UP:if(paused&&!cityMap.open)pauseFocus=dx::pauseMenuNextAction(pauseFocus,-1);break;
    case SDLK_DOWN:if(paused&&!cityMap.open)pauseFocus=dx::pauseMenuNextAction(pauseFocus,1);break;
    case SDLK_SPACE:if(paused&&!cityMap.open){const auto action=pauseFocus!=dx::PauseMenuAction::None?pauseFocus:(pauseHover!=dx::PauseMenuAction::None?pauseHover:dx::PauseMenuAction::Resume);activatePauseMenu(action);}else if(!paused&&!metro.riding&&elevatedPreview&&previewPhysics)previewPhysics->jump(body);else if(!paused&&!metro.riding&&visit.inside)room.physics.jump(body);break;
    case SDLK_r:landing.reset();thunder.reset();cityMap.close(paused);SDL_SetRelativeMouseMode(mouse&&!paused?SDL_TRUE:SDL_FALSE);scene(seed);rebuildPreview();metro.reset(0);visit=dx::Visit();body=dx::Player();x=z=yaw=pitch=0;if(elevatedPreview){dx::Player spawn;if(dx::groundPlacement(*previewPhysics,x,z,spawn))body=spawn;}break;
    case SDLK_u:if(cityMap.canSelect(visit.inside,paused)&&navigation.active){pedestrianRoute.plan(world,{x,z},{navigation.x,navigation.z});message=pedestrianRoute.found?"Ruta recalculada":"No se encontró ruta peatonal";}break;
    case SDLK_g:if(cityMap.canSelect(visit.inside,paused)){navigation.nextStation(world);pedestrianRoute.plan(world,{x,z},{navigation.x,navigation.z});message=navigation.label+(pedestrianRoute.found?" | Ruta peatonal calculada":" | Sin ruta: U para reintentar");}break;
    case SDLK_l:if(cityMap.canSelect(visit.inside,paused)){if(navigation.nearestPark(world,x,z)){pedestrianRoute.plan(world,{x,z},{navigation.x,navigation.z});message=navigation.label+(pedestrianRoute.found?" | Ruta al parque calculada":" | Sin ruta: U para reintentar");}else message="No hay parques disponibles";}break;
    case SDLK_k:if(cityMap.canSelect(visit.inside,paused)){if(navigation.nearestEntrance(world,x,z)){pedestrianRoute.plan(world,{x,z},{navigation.x,navigation.z});message=navigation.label+(pedestrianRoute.found?" | Ruta peatonal calculada":" | Sin ruta: U para reintentar");}else message="No hay accesos disponibles";}break;
    case SDLK_BACKSPACE:if(!paused||cityMap.open){navigation.clear();pedestrianRoute.clear();message="Guía desactivada";}break;
    case SDLK_j:if(!paused&&visit.inside&&visit.variant==3){if(metro.cycle())message=std::string("Destino: ")+dx::metroStations(world.limit,world.plan.n)[metro.destination].name;else message="No se cambia destino durante el trayecto";}break;
    case SDLK_e:if(elevatedPreview)message="Interacciones desactivadas en previsualización elevada";else if(!paused){
     if(metro.riding){message="Viaje en curso; espera a la llegada";break;}
     if(visit.inside&&visit.variant==3&&body.grounded&&dx::MetroService::atPlatform(x,body.y,z)){
      if(metro.board(x,body.y,z,world.limit,world.plan.n)){body.vy=0;body.grounded=true;message="Traslado iniciado. P: pausa";}
      break;
     }
     bool changed=false;if(!visit.inside||std::abs(body.y)<.05f)changed=visit.interact(world,x,z,yaw);
     if(changed){landing.reset();body=dx::Player();if(visit.inside&&visit.variant==3)metro.reset(dx::metroStationAt(visit.outsideX,visit.outsideZ,world.limit,world.plan.n));}
     room=dx::Interior(visit.variant);message=changed?(visit.inside?(visit.variant==3?"Andén: J elige destino, E junto a marca violeta para viajar":"Has entrado. E junto a la puerta azul para salir"):"Has vuelto a la ciudad"):"Salida: vuelve al vestíbulo y acércate a la puerta azul";
    }break;
    case SDLK_t:hour=std::fmod(hour+6,24.f);message="Hora: "+std::to_string(int(hour))+" h | "+dx::weatherName(climate.mode);break;
    case SDLK_c:clock=!clock;message=clock?"Ciclo automático activado":"Ciclo automático detenido";break;
    case SDLK_h:help=!help;break;
    case SDLK_F6:if(!fullscreen){windowWidth=windowWidth==640?800:windowWidth==800?1024:640;windowHeight=windowWidth==640?480:600;SDL_SetWindowSize(win,windowWidth,windowHeight);message="Resolución: "+std::to_string(windowWidth)+"x"+std::to_string(windowHeight);}break;
    case SDLK_F3:metrics=!metrics;break;
    case SDLK_v:climate.manualNext();message=std::string("Clima: ")+dx::weatherName(climate.mode);break;
    case SDLK_n:if(audioDevice){audioMuted=!audioMuted;message=audioMuted?"Audio silenciado":"Audio activado";}else message="Audio no disponible en esta sesión";break;
    case SDLK_F7:audioVolume=std::max(0.f,audioVolume-.1f);message="Volumen: "+std::to_string(int(audioVolume*100+.5f))+" %";break;
    case SDLK_F8:audioVolume=std::min(1.f,audioVolume+.1f);message="Volumen: "+std::to_string(int(audioVolume*100+.5f))+" %";break;
    case SDLK_b:climate.toggleAutomatic();message=climate.automatic?"Clima automático activado":"Clima automático detenido";break;
    case SDLK_F4:{std::ofstream f(reportPath);GLint maxTexture=0,depth=0;glGetIntegerv(GL_MAX_TEXTURE_SIZE,&maxTexture);glGetIntegerv(GL_DEPTH_BITS,&depth);SDL_version sdl;SDL_GetVersion(&sdl);struct rusage usage={};getrusage(RUSAGE_SELF,&usage);f<<"Delta Xplorer Linux 0.47\nSDL: "<<int(sdl.major)<<"."<<int(sdl.minor)<<"."<<int(sdl.patch)<<"\nRAM detectada (MB): "<<SDL_GetSystemRAM()<<"\nPico de memoria residente (KiB): "<<usage.ru_maxrss<<"\nCPU lógicas: "<<SDL_GetCPUCount()<<"\nTextura máxima: "<<maxTexture<<"\nProfundidad: "<<depth<<" bits\nSistema: "<<SDL_GetPlatform()<<"\nArquitectura: "<<sizeof(void*)*8<<" bits\nOpenGL: "<<version<<"\nProveedor: "<<glGetString(GL_VENDOR)<<"\nDispositivo: "<<glGetString(GL_RENDERER)<<"\nSemilla: "<<seed<<"\nManzanas: "<<world.plan.blocks.size()<<"\nEdificios: "<<world.buildings.size()<<"\nAuditoría: "<<(world.audit()?"correcta":"fallida")<<"\nCalidad: "<<quality<<"\nHora: "<<hour<<"\nClima: "<<dx::weatherName(climate.mode)<<"\nClima automático: "<<int(climate.automatic)<<"\nSegundos hasta cambio: "<<(90-climate.elapsed)<<"\nPartículas máximas: "<<climate.view(quality).particles<<"\nCiclo: "<<int(clock)<<"\nVértices de ventanas nocturnas: "<<windowVertices.size()<<"\nVértices de ciudad: "<<vertices.size()<<"\nDispositivo de audio: "<<(audioDevice?"abierto":"no disponible/desactivado")<<"\nAudio silenciado: "<<int(audioMuted)<<"\nVolumen: "<<int(audioVolume*100+.5f)<<" %\nCeldas de colisión: "<<world.collisionCells.size()<<"\nPartículas dibujadas/ocultas último fotograma: "<<weatherDrawn<<"/"<<weatherHidden<<"\nSuperficies de pintura vial: "<<roadPaintQuads<<"\nPaneles exteriores: "<<surfacePanels<<"\nGeneración de ciudad (ms): "<<generationMs<<"\nBytes de vértices ciudad y luces: "<<(vertices.size()+windowVertices.size())*sizeof(Vertex)<<"\nPosición: "<<x<<", "<<body.y<<", "<<z<<"\n";f.close();message=f?"Diagnóstico guardado en la carpeta de usuario":"No se pudo guardar el diagnóstico";std::cout<<"Diagnóstico: "<<reportPath<<'\n';break;}
    case SDLK_F5:if(elevatedPreview)message="Guardado desactivado en previsualización elevada";else try{saveNow();message="Partida guardada";}catch(const std::exception& e){message=e.what();}break;
    case SDLK_F10:try{storeSettings();message="Ajustes guardados";}catch(const std::exception&e){message=e.what();}break;
    case SDLK_F9:if(elevatedPreview)message="Carga desactivada en previsualización elevada";else try{applySave(dx::readSave(savePath));message="Partida cargada";}catch(const std::exception& e){message=e.what();}break;
    case SDLK_o:if(!cityMap.toggle(visit.inside,paused))message="El plano urbano se abre desde el exterior";else message=cityMap.open?"G: estación | K: acceso | L: parque | U: recalcular":"Plano cerrado";SDL_SetRelativeMouseMode(mouse&&!paused?SDL_TRUE:SDL_FALSE);break;
    case SDLK_p:if(!paused)pauseHover=pauseFocus=dx::PauseMenuAction::None;if(!cityMap.togglePause(paused))message="Cierra el plano con O antes de continuar";SDL_SetRelativeMouseMode(mouse&&!paused?SDL_TRUE:SDL_FALSE);break;
    case SDLK_m:mouse=!mouse;if(SDL_SetRelativeMouseMode(mouse&&!paused?SDL_TRUE:SDL_FALSE)!=0){mouse=false;message="No se pudo capturar el ratón";std::cerr<<message<<'\n';}else message=paused?(mouse?"Ratón disponible al reanudar":"Ratón liberado"):(mouse?"Ratón capturado":"Ratón liberado");break;
    case SDLK_LEFTBRACKET:mouseSensitivity=std::max(.01f,mouseSensitivity-.02f);message="Sensibilidad ratón: "+std::to_string(mouseSensitivity)+" grados/píxel";break;
    case SDLK_RIGHTBRACKET:mouseSensitivity=std::min(1.f,mouseSensitivity+.02f);message="Sensibilidad ratón: "+std::to_string(mouseSensitivity)+" grados/píxel";break;
    case SDLK_TAB:map=!map;break;
    case SDLK_F1:quality=0;break;case SDLK_F2:quality=1;break;
    case SDLK_F11:if(SDL_SetWindowFullscreen(win,fullscreen?0:SDL_WINDOW_FULLSCREEN_DESKTOP)==0)fullscreen=!fullscreen;break;
    default:break;
   }}
  }
  if(mouseTest){
   bool failed=count==0&&!mouse;
   if(count==0)failed=failed||std::abs(yaw-100*mouseSensitivity)>.001f||std::abs(pitch+50*mouseSensitivity)>.001f;
   if(count==1)failed=failed||mouse||std::abs(yaw-100*mouseSensitivity)>.001f||std::abs(pitch+50*mouseSensitivity)>.001f;
   if(count==2)failed=failed||!mouse||std::abs(yaw-100*mouseSensitivity)>.001f||std::abs(pitch+50*mouseSensitivity)>.001f;
   if(count==3)failed=failed||pitch!=75.f;
   if(count==4)failed=failed||pitch!=-75.f;
   if(failed){std::cerr<<"Falló prueba de mirada con ratón en fotograma "<<count<<" | yaw="<<yaw<<" pitch="<<pitch<<" capturado="<<mouse<<'\n';hud.destroy();SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();return 11;}
  }
  if(pauseMenuTest){
   bool failed=(count==0&&!paused)||(count==1&&!paused)||(count==2&&(!paused||!std::ifstream(savePath).good()||pauseHover!=dx::PauseMenuAction::Save))||(count==3&&(!paused||!std::ifstream(savePath).good()||pauseHover!=dx::PauseMenuAction::Load))||(count==4&&(!paused||std::abs(mouseSensitivity-.14f)>.001f||pauseHover!=dx::PauseMenuAction::SensitivityUp))||(count==5&&(!paused||std::abs(audioVolume-.45f)>.001f||pauseHover!=dx::PauseMenuAction::VolumeUp))||(count==6&&(!paused||!audioMuted||!audioDevice||pauseHover!=dx::PauseMenuAction::ToggleMute))||(count==7&&(paused||!mouse||pauseHover!=dx::PauseMenuAction::None))||(count==8&&!paused)||(count==9&&!paused)||(count==10&&(!paused||pauseFocus!=dx::PauseMenuAction::Resume))||(count==11&&(!paused||pauseFocus!=dx::PauseMenuAction::Save))||(count==12&&(!paused||message!="Partida guardada"));
   if(failed){std::cerr<<"Falló menú de pausa en fotograma "<<count<<" | pausa="<<paused<<" raton="<<mouse<<" sensibilidad="<<mouseSensitivity<<'\n';hud.destroy();SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();return 12;}
  }
  if(mapTest){
   bool failed=(count==0&&(!cityMap.open||!paused))||((count==1||count==3||count==14)&&(!navigation.active||!pedestrianRoute.found))||(count==2&&!paused)||(count==6&&(cityMap.open||paused))||(count==9&&(cityMap.open||!paused))||(count==10&&paused)||(count==13&&(navigation.active||pedestrianRoute.found))||((count==15||count==18)&&(cityMap.open||paused||navigation.active||pedestrianRoute.found))||(count==21&&(cityMap.open||!paused))||(count==22&&paused)||((count==24||count==25)&&(!navigation.active||navigation.access||!pedestrianRoute.found))||((count==26||count==28)&&(navigation.active||pedestrianRoute.found))||(count==27&&(cityMap.open||paused))||(count==29&&(!navigation.active||navigation.access||!pedestrianRoute.found||navigation.label.find("Parque: ")!=0));
   if(failed){std::cerr<<"Falló prueba de plano en fotograma "<<count<<'\n';hud.destroy();SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();return 9;}
  }
  if(landingTest&&((count==2&&body.grounded)||(count==96&&(!body.grounded||!visit.inside||visit.variant!=1||message!="Partida cargada")))){std::cerr<<"Falló salto/carga sonora en fotograma "<<count<<'\n';hud.destroy();SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();return 10;}
  if(metroTest){
   if(count==100)savedMetroWeatherTime=climate.time;
   if(count==110)pausedMetroTime=metro.elapsed;
   bool failed=(count==1&&(!visit.inside||visit.variant!=3))||(count==104&&(!metro.riding||metro.destination!=2))||(count==115&&metro.elapsed!=pausedMetroTime)||(count==156&&(metro.riding||metro.current!=0||!visit.inside))||((count==315||count==321)&&(metro.riding||metro.current!=2||!visit.inside));
   if(count==104){try{auto saved=dx::readSave(savePath);failed=failed||saved.weather.time!=savedMetroWeatherTime||message!="Espera a llegar para guardar la partida";}catch(const std::exception&){failed=true;}}
   if(count==427||count==436){auto station=dx::metroStations(world.limit,world.plan.n)[2];failed=failed||visit.inside||std::abs(x-station.x)>.001f||std::abs(z-station.z)>.001f;}
   if(failed){std::cerr<<"Falló viaje de metro en fotograma "<<count<<'\n';hud.destroy();SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();return 8;}
  }
  if(integrationTest){
   if(count==15)pausedWeatherTime=climate.time;
   if(count==20)integrationWeather=climate;
   bool failed=(count==18&&climate.time!=pausedWeatherTime)||(count==30&&(climate.time!=integrationWeather.time||climate.mode!=integrationWeather.mode||climate.automatic!=integrationWeather.automatic||climate.from!=integrationWeather.from||climate.age!=integrationWeather.age))||((count==67||count==81)&&(!visit.inside||visit.variant!=4))||((count==76||count==86)&&visit.inside);
   if(failed){std::cerr<<"Falló integración en fotograma "<<count<<'\n';hud.destroy();SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();return 6;}
  }
  if(routeTest&&((count==11&&!visit.inside)||(count==21&&visit.inside)||(uiTest&&count==26&&!visit.inside))){std::cerr<<"Falló la prueba de entrada/salida\n";SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();return 3;}
  float movementStartX=x,movementStartZ=z;const auto movementStartBody=body;
  const Uint8* k=SDL_GetKeyboardState(nullptr);
  if(!paused){
   yaw+=(k[SDL_SCANCODE_RIGHT]-k[SDL_SCANCODE_LEFT])*dt*70;
   pitch+=(k[SDL_SCANCODE_DOWN]-k[SDL_SCANCODE_UP])*dt*60;
  }
  if(!paused&&!metro.riding){
   float a=yaw*.01745329252f,forward=float(k[SDL_SCANCODE_W]-k[SDL_SCANCODE_S]),right=float(k[SDL_SCANCODE_D]-k[SDL_SCANCODE_A]);
   float len=std::max(1.f,std::sqrt(forward*forward+right*right));float speed=k[SDL_SCANCODE_LSHIFT]?8.f:4.f;
   float dx=(std::sin(a)*forward+std::cos(a)*right)*dt*speed/len,dz=(-std::cos(a)*forward+std::sin(a)*right)*dt*speed/len;
   if(metroTest){dx=0;dz=count>=1&&count<=100?-.11f:count>=325&&count<425?.11f:0;}
   if(integrationTest&&count>=90&&count<100){dx=.04f;dz=0;}
   if(heightsTest&&count>=5&&count<55){dx=0;dz=-.105f;}
   if(subwayTest){dx=0;dz=(count<90?-.11f:count>=120&&count<210?.11f:0);}
   if(elevatedPreviewTest&&count==1){dx=0;dz=-.1f;}
   if(visit.inside){body.x=x;body.z=z;room.physics.update(body,dx,dz,dt);x=body.x;z=body.z;}
   else if(elevatedPreview&&previewPhysics){body.x=x;body.z=z;if(dt>0&&!previewPhysics->update(body,dx,dz,dt))message="Física elevada rechazó el paso";if(body.y < -8.f){dx::Player recovered;if(dx::recoverExterior(*previewElevation,*previewPhysics,x,z,recovered)){body=recovered;message="Recuperación exterior: regreso a un apoyo seguro";}else message="Sin apoyo cercano; pulsa R para reiniciar";}x=body.x;z=body.z;}
   else{world.move(x,z,dx,dz);body.y=body.vy=0;}

  }
  if(elevatedRecoveryTest&&count==0&&(!body.grounded||body.y<-.1f||message!="Recuperación exterior: regreso a un apoyo seguro")){std::cerr<<"Falló recuperación exterior elevada: y="<<body.y<<" mensaje="<<message<<'\n';hud.destroy();SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();return 16;}
  if(elevatedPreviewTest&&count==1&&(!body.grounded||z>-.05f||previewPhysics->blocked(x,z,body.y))){std::cerr<<"Fallo en paso físico elevado: "<<x<<", "<<body.y<<", "<<z<<'\n';hud.destroy();SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();return 14;}
  if(elevatedPreviewTest&&count==2&&(body.grounded||body.vy<=0||body.y<=0)){std::cerr<<"Falló salto exterior elevado: y="<<body.y<<" vy="<<body.vy<<'\n';hud.destroy();SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();return 15;}
  landing.update(movementStartBody,body,dt,dx::landingAudioActive(paused,visit.inside,elevatedPreview,metro.riding));
  if(metro.update(dt,paused)){
   ++audioArrival;
   const auto station=dx::metroStations(world.limit,world.plan.n)[metro.current];
   visit.outsideX=station.x;visit.outsideZ=station.z;visit.outsideYaw=0;
   message=std::string("Llegada: ")+station.name+". Sube al vestíbulo para salir";
  }
  if(subwayTest&&((count==110&&(!visit.inside||std::abs(body.y+2.4f)>.01f))||(count==212&&std::abs(body.y)>.01f)||(count==216&&visit.inside))){std::cerr<<"Falló la prueba de subsuelo/retorno\n";hud.destroy();SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();return 5;}
  if(heightsTest&&(count==60||count==70)&&(!visit.inside||visit.variant!=2||std::abs(body.y-1.6f)>.01f)){std::cerr<<"Falló la prueba de escalera/guardado en altura\n";hud.destroy();SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();return 4;}
  pitch=std::max(-75.f,std::min(75.f,pitch));yaw=std::fmod(yaw,360.f);
  if(clock&&!paused)hour=std::fmod(hour+dt*.08f,24.f);
  if(!paused)climate.advance(dt,weatherKey);
  thunder.update(climate,weatherKey,visit.inside,paused,audioDevice&&!audioMuted&&audioVolume>0);
  if(audioDevice){float mx=x-movementStartX,mz=z-movementStartZ;auto control=dx::soundscape(climate,visit.inside,(!visit.inside||body.grounded)&&!metro.riding,std::sqrt(mx*mx+mz*mz),dt,paused,!audioMuted,audioVolume);
   dx::metroSoundscape(control,visit.inside&&visit.variant==3,body.y,metro);
   control.material=dx::groundMaterial(world,x,z,visit.inside,visit.variant);control.landing=landing.serial;control.landingStrength=landing.strength;
   control.arrival=audioArrival;control.thunder=thunder.serial;control.thunderStrength=thunder.strength;
   SDL_LockAudioDevice(audioDevice);sound.control=control;SDL_UnlockAudioDevice(audioDevice);
  }
  auto atmosphere=visit.inside?dx::atmosphere(dx::Weather::Clear,quality):climate.view(quality);
  auto sky=dx::sky(hour);sky.r*=atmosphere.tint;sky.g*=atmosphere.tint;sky.b*=atmosphere.tint;sky.ambient*=atmosphere.tint;fog[0]=sky.r;fog[1]=sky.g;fog[2]=sky.b;glFogfv(GL_FOG_COLOR,fog);
  float distance=atmosphere.visibility;glFogf(GL_FOG_START,distance*.45f);glFogf(GL_FOG_END,distance);
  if(!paused&&!visit.inside)pedestrianRoute.advance({x,z});
  int w,h;SDL_GL_GetDrawableSize(win,&w,&h);if(h<1||w<1){SDL_Delay(20);continue;}glViewport(0,0,w,h);glClearColor(fog[0],fog[1],fog[2],1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);glMatrixMode(GL_PROJECTION);glLoadIdentity();double top=.1*std::tan(60.*3.141592653589793/360.);glFrustum(-top*w/h,top*w/h,-top,top,.1,distance+20);glMatrixMode(GL_MODELVIEW);const double eyeY=elevatedPreview&&!visit.inside?body.y+1.65:body.y;const auto camera=dx::viewFrame(x,eyeY,z,yaw,pitch,double(w)/h,distance+20);glLoadMatrixd(camera.matrix.data());
  skyPointsDrawn=skyTrianglesDrawn=0;if(!visit.inside)drawCelestial(hour,climate,quality,yaw,pitch,fog);
  GLfloat ambient[]={visit.inside?.85f:sky.ambient,visit.inside?.85f:sky.ambient,visit.inside?.85f:sky.ambient,1};glLightModelfv(GL_LIGHT_MODEL_AMBIENT,ambient);glEnable(GL_LIGHTING);glEnable(GL_COLOR_MATERIAL);glColorMaterial(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE);
  const auto& active=visit.inside?roomVertices[visit.variant]:vertices;
  glVertexPointer(3,GL_FLOAT,sizeof(Vertex),&active[0].x);glColorPointer(3,GL_FLOAT,sizeof(Vertex),&active[0].r);visible=0;submitted=0;weatherDrawn=weatherHidden=0;
  if(visit.inside){glDrawArrays(GL_TRIANGLES,0,static_cast<GLsizei>(active.size()));visible=1;submitted=active.size()/3;}
  else if(elevatedPreview&&!visit.inside){
   previewPlan=dx::elevatedFramePlan(*previewScene,camera,sky.ambient<.5f);
   auto drawRanges=[&](const std::vector<Vertex>&buffer,const std::vector<dx::ElevatedDrawRange>&ranges){if(buffer.empty())return;glVertexPointer(3,GL_FLOAT,sizeof(Vertex),&buffer[0].x);glColorPointer(3,GL_FLOAT,sizeof(Vertex),&buffer[0].r);for(const auto&r:ranges){glDrawArrays(GL_TRIANGLES,static_cast<GLint>(r.first),static_cast<GLsizei>(r.count));submitted+=r.count/3;}};
   drawRanges(previewScene->opaque,previewPlan.opaque);glDisable(GL_LIGHTING);glDisable(GL_COLOR_MATERIAL);drawRanges(previewScene->water,previewPlan.water);if(sky.ambient<.5f)drawRanges(previewScene->lights,previewPlan.lights);visible=previewPlan.visibleSectors;
  }
  else{for(const auto& sector:sectors){if(!camera.visible(sector.bounds))continue;glDrawArrays(GL_TRIANGLES,static_cast<GLint>(sector.first),static_cast<GLsizei>(sector.count));visible++;submitted+=sector.count/3;}
   glDisable(GL_LIGHTING);glDisable(GL_COLOR_MATERIAL);
   if(sky.ambient<.5f&&!windowVertices.empty()){
    glDepthFunc(GL_LEQUAL);glVertexPointer(3,GL_FLOAT,sizeof(Vertex),&windowVertices[0].x);glColorPointer(3,GL_FLOAT,sizeof(Vertex),&windowVertices[0].r);
    for(const auto& sec:sectors)if(sec.lightCount&&camera.visible(sec.bounds)){glDrawArrays(GL_TRIANGLES,sec.lightFirst,sec.lightCount);submitted+=sec.lightCount/3;}
    glDepthFunc(GL_LESS);
   }
   auto weatherWeights=climate.weights();
   for(int mode=1;mode<5;mode++){auto layer=dx::atmosphere(dx::Weather(mode),quality);layer.particles=int(layer.particles*weatherWeights[mode]);precipitation(dx::Weather(mode),layer,climate.time,x,1.65f+body.y,z);}
   if(map||cityMap.open)minimap(x,z,yaw,w,h,cityMap.open);}
  if(elevatedPreviewTest&&count==0){glFinish();std::vector<GLfloat> depthPixels(size_t(w)*size_t(h));glReadPixels(0,0,w,h,GL_DEPTH_COMPONENT,GL_FLOAT,depthPixels.data());for(GLfloat depth:depthPixels)if(depth<.9999f)elevatedDepthPixels++;const GLenum error=glGetError();if(previewPlan.drawCalls()==0||previewPlan.visibleSectors==0||elevatedDepthPixels<100||(hour<6.f&&previewPlan.lights.empty())||error!=GL_NO_ERROR){std::cerr<<"Fallo en vista elevada: drawCalls="<<previewPlan.drawCalls()<<" sectores="<<previewPlan.visibleSectors<<" pixeles="<<elevatedDepthPixels<<" GL="<<error<<'\n';hud.destroy();SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();return 13;}}
  glDisable(GL_LIGHTING);glDisable(GL_COLOR_MATERIAL);
  fpsCount++;fpsTime+=dt;
  if(fpsTime>=1){fps=fpsCount/fpsTime;fpsTime=0;fpsCount=0;}
  int nearbyMetro=visit.inside?-1:dx::metroStationAt(x,z,world.limit,world.plan.n);
  std::string outsideTitle=elevatedPreview?std::string("VISTA ELEVADA (previsualización) | ")+seed:nearbyMetro>=0?(std::string("Metro: ")+dx::metroStations(world.limit,world.plan.n)[nearbyMetro].name+" | E: bajar"):("Ciudad | "+seed+" | "+std::to_string(int(hour))+" h | "+dx::weatherName(climate.mode));
  hud.begin(w,h);hud.panel(4,4,float(w-8),elevatedPreview?130:50);hud.text(12,8,cityMap.open?std::string("PLANO URBANO | O: cerrar | Simulación en pausa"):visit.inside?((visit.variant==3?"Acceso subterráneo | Escalera: subir para salir":visit.variant==4?"Sala amueblada | Puerta azul: E para salir":"Interior "+std::to_string(visit.variant+1)+" | Puerta azul: E para salir")):outsideTitle,std::max(1,(w-24)/8));hud.text(12,28,message,std::max(1,(w-24)/8));if(elevatedPreview&&!visit.inside){float horizontalSpeed=dt>1e-6f?std::sqrt((x-movementStartX)*(x-movementStartX)+(z-movementStartZ)*(z-movementStartZ))/dt:0.f;double supportY=previewPhysics?previewPhysics->support(x,z,body.y):-40;hud.text(12,48,dx::elevatedReadout(x,body.y,z,body.vy,body.grounded,horizontalSpeed,float(supportY)),std::max(1,(w-24)/8));hud.text(12,68,dx::elevatedControlsHint(),std::max(1,(w-24)/8));hud.text(12,88,dx::elevatedStatusHint(SDL_GetRelativeMouseMode()==SDL_TRUE,map),std::max(1,(w-24)/8));hud.text(12,108,std::string("SUPERFICIE: ")+dx::footMaterialName(dx::groundMaterial(world,x,z,false,0)),std::max(1,(w-24)/8));}
  if(metrics&&!cityMap.open){std::ostringstream t;t<<"FPS aprox.: "<<int(fps)<<" | Tris enviados: "<<submitted<<" | Lotes: "<<visible<<" | Altura: "<<body.y;float metricsY=elevatedPreview?138.f:58.f;hud.panel(4,metricsY,float(w-8),24);hud.text(12,metricsY+4,t.str(),std::max(1,(w-24)/8));}
  if(paused&&!cityMap.open){
   float cx=w/2.f,cy=h/2.f,left=cx-210,top=cy-175;hud.panel(left,top,420,350);hud.text(cx-24,cy-164,"PAUSA");
   const auto resume=dx::pauseMenuRect(dx::PauseMenuAction::Resume,w,h),down=dx::pauseMenuRect(dx::PauseMenuAction::SensitivityDown,w,h),up=dx::pauseMenuRect(dx::PauseMenuAction::SensitivityUp,w,h),quit=dx::pauseMenuRect(dx::PauseMenuAction::Quit,w,h);
   const auto save=dx::pauseMenuRect(dx::PauseMenuAction::Save,w,h),load=dx::pauseMenuRect(dx::PauseMenuAction::Load,w,h),volumeDown=dx::pauseMenuRect(dx::PauseMenuAction::VolumeDown,w,h),volumeUp=dx::pauseMenuRect(dx::PauseMenuAction::VolumeUp,w,h),mute=dx::pauseMenuRect(dx::PauseMenuAction::ToggleMute,w,h);
   hud.button(float(resume.x),float(resume.y),float(resume.w),float(resume.h),pauseMenuHighlighted(dx::PauseMenuAction::Resume));hud.text(cx-36,cy-118,"CONTINUAR");
   hud.button(float(save.x),float(save.y),float(save.w),float(save.h),pauseMenuHighlighted(dx::PauseMenuAction::Save));hud.text(cx-44,cy-80,"GUARDAR PARTIDA");
   hud.button(float(load.x),float(load.y),float(load.w),float(load.h),pauseMenuHighlighted(dx::PauseMenuAction::Load));hud.text(cx-40,cy-42,"CARGAR PARTIDA");
   hud.button(float(down.x),float(down.y),float(down.w),float(down.h),pauseMenuHighlighted(dx::PauseMenuAction::SensitivityDown));hud.text(float(down.x+11),float(down.y),"-");std::ostringstream sensitivityLabel;sensitivityLabel<<std::fixed<<std::setprecision(2)<<mouseSensitivity;hud.text(cx-96,cy,"RATON "+sensitivityLabel.str());
   hud.button(float(up.x),float(up.y),float(up.w),float(up.h),pauseMenuHighlighted(dx::PauseMenuAction::SensitivityUp));hud.text(float(up.x+11),float(up.y),"+");
   hud.button(float(volumeDown.x),float(volumeDown.y),float(volumeDown.w),float(volumeDown.h),pauseMenuHighlighted(dx::PauseMenuAction::VolumeDown));hud.text(float(volumeDown.x+11),float(volumeDown.y+10),"-");hud.text(cx-96,cy+43,"VOLUMEN "+std::to_string(int(audioVolume*100+.5f))+"%");
   hud.button(float(volumeUp.x),float(volumeUp.y),float(volumeUp.w),float(volumeUp.h),pauseMenuHighlighted(dx::PauseMenuAction::VolumeUp));hud.text(float(volumeUp.x+11),float(volumeUp.y+10),"+");
   hud.button(float(mute.x),float(mute.y),float(mute.w),float(mute.h),pauseMenuHighlighted(dx::PauseMenuAction::ToggleMute));hud.text(cx-72,cy+84,audioDevice?(audioMuted?"ACTIVAR AUDIO":"SILENCIAR AUDIO"):"AUDIO NO DISPONIBLE");
   hud.button(float(quit.x),float(quit.y),float(quit.w),float(quit.h),pauseMenuHighlighted(dx::PauseMenuAction::Quit));hud.text(cx-16,cy+122,"SALIR");hud.text(cx-174,cy+153,"P/Enter/Esc: continuar | [ ] sensibilidad");
  }
  if(help&&!cityMap.open){hud.panel(4,90,float(w-8),292);const char* lines[]={"AYUDA - H para cerrar","WASD: mover | Ratón: mirar | M captura | [ ] sensibilidad","E: acceso azul/violeta | Shift: correr","P: pausa | Tab: minimapa | O: plano | R: reiniciar ciudad","F1: calidad baja | F2: calidad media","F3: métricas | F4: guardar diagnóstico","F5: partida | F9: cargar | F10: ajustes", "F6: resolución de ventana","T: hora | C: reloj | V: clima | B: automático","N: silencio | F7/F8: volumen", "Metro: J destino | E en andén para viajar", "G: estación | K: acceso | L: parque cercano", "U: recalcular ruta | Borrar: quitar destino", "Espacio: saltar (solo interiores)","F11: pantalla completa | Esc: salir"};for(size_t i=0;i<sizeof(lines)/sizeof(lines[0]);i++)hud.text(12,float(96+i*18),lines[i],std::max(1,(w-24)/8));}
  if(visit.inside&&visit.variant==3){
   auto stations=dx::metroStations(world.limit,world.plan.n);
   std::string text=metro.riding?("En trayecto a "+std::string(stations[metro.destination].name)+" | "+std::to_string(int(metro.progress()*100))+" % | "+std::to_string(int(std::ceil(metro.duration-metro.elapsed)))+" s"):(std::string(stations[metro.current].name)+" > "+stations[metro.destination].name+" | J: destino | E en andén: viajar");
   hud.panel(4,float(h-36),float(w-8),32);hud.text(12,float(h-28),text,std::max(1,(w-24)/8));
  }
  if(navigation.active&&!visit.inside&&(!help||cityMap.open)){
   dx::RoutePoint waypoint={navigation.x,navigation.z};if(pedestrianRoute.found)waypoint=pedestrianRoute.points[pedestrianRoute.next];
   auto reading=dx::navigationReading(x,z,yaw,waypoint.x,waypoint.z);
   std::string instruction=!pedestrianRoute.found?"Sin ruta":pedestrianRoute.offRoute({x,z})?"Fuera de ruta: pulsa U":reading.arrived&&pedestrianRoute.next+1<pedestrianRoute.points.size()?"Sigue al siguiente punto":dx::navigationDirection(reading,navigation.access);
   std::string guide=navigation.label+" | "+(pedestrianRoute.found?std::to_string(int(std::ceil(pedestrianRoute.remaining({x,z}))))+" m | ":"")+instruction;
   hud.panel(4,86,float(w-8),50);hud.text(12,92,guide,std::max(1,(w-24)/8));
   hud.text(12,112,"Ruta orientativa | U: recalcular | G/K/L: destino | Borrar: quitar",std::max(1,(w-24)/8));
  }
  if(cityMap.open){
   auto view=dx::cityMapViewport(w,h,true);
   hud.panel(4,58,float(w-8),24);hud.text(12,62,"Clic izq.: destino | Clic der.: quitar | G/K/L/U: guía",std::max(1,(w-24)/8));
   hud.panel(4,float(h-34),float(w-8),30);hud.text(12,float(h-28),"Amarillo: tú | Violeta: metro | Turquesa: ruta | Verde: parque",std::max(1,(w-24)/8));
   if(view.size){float left=float(view.x),top=float(h-view.y-view.size),size=float(view.size);hud.text(left+size/2-4,top+4,"N");hud.text(left+size/2-4,top+size-20,"S");hud.text(left+4,top+size/2,"O");hud.text(left+size-12,top+size/2,"E");
    auto stations=dx::metroStations(world.limit,world.plan.n);
    for(int i=0;i<4;i++){
     float sx=left+float((stations[i].x+world.limit)/(2*world.limit))*size,sy=top+float((stations[i].z+world.limit)/(2*world.limit))*size;
     hud.text(std::min(left+size-12,sx+12),std::max(top+2,std::min(top+size-18,sy-8)),std::to_string(i+1));
     if(left>=148)hud.text(12,float(148+i*20),std::to_string(i+1)+" "+stations[i].name,17);
    }
   }
  }
  hud.end();
  GLenum err=glGetError();if(err!=GL_NO_ERROR){std::cerr<<"Error OpenGL: "<<err<<'\n';SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();return 2;}
  SDL_GL_SwapWindow(win);count++;titleTime+=dt;if(titleTime>=.5){
   std::string district=visit.inside?"Sala de prueba — E junto a la puerta: salir":"Calle";if(!visit.inside)for(const auto& block:world.plan.blocks)if(std::abs(x-block.x)<22&&std::abs(z-block.z)<22){district=block.name;break;}
   std::string t="Delta Xplorer | "+district+" | "+(paused?"PAUSA | ":"")+(quality?"Calidad media":"Calidad baja")+" | Tab: mapa | P: pausa | Esc: salir";SDL_SetWindowTitle(win,t.c_str());titleTime=0;
  }
  if(frames&&count>=frames)running=false;
  double elapsedMs=double(SDL_GetPerformanceCounter()-now)*1000/SDL_GetPerformanceFrequency();
  double targetMs=paused?100.:1000./30.;
  if(elapsedMs<targetMs)SDL_Delay(static_cast<Uint32>(targetMs-elapsedMs));
 }
 if(diagnostic)std::cout<<"Ajustes: "<<windowWidth<<"x"<<windowHeight<<" | Calidad: "<<quality<<" | Mapa: "<<int(map)<<" | Silencio: "<<int(audioMuted)<<" | Volumen: "<<int(audioVolume*100+.5f)<<" % | Perfil: "<<(useSettings?"habilitado":"desactivado")<<'\n';
 if(diagnostic)std::cout<<"Truenos: "<<thunder.events<<" eventos programados audibles (sin confirmar escucha)\n";
 if(diagnostic)std::cout<<"Audio: "<<(audioDevice?(audioMuted?"silenciado":"activado"):"no disponible/desactivado")<<" | Volumen: "<<int(audioVolume*100+.5f)<<" %\n";
 if(diagnostic)std::cout<<"Celdas de colisión: "<<world.collisionCells.size()<<" | Partículas dibujadas/ocultas: "<<weatherDrawn<<"/"<<weatherHidden<<"\n";
 if(diagnostic)std::cout<<"Clima: "<<dx::weatherName(climate.mode)<<" | Partículas máximas exteriores: "<<climate.view(quality).particles<<" | Tiempo meteorológico: "<<climate.time<<" s\n";
 if(diagnostic)std::cout<<"Generación de ciudad: "<<generationMs<<" ms | Paneles exteriores: "<<surfacePanels<<" | Ciudad y luces: "<<(vertices.size()+windowVertices.size())*sizeof(Vertex)<<" bytes de vértices\n";
 if(diagnostic)std::cout<<"Tiempo de prueba: "<<double(SDL_GetPerformanceCounter()-startTime)/SDL_GetPerformanceFrequency()<<" s | Sectores visibles: "<<visible<<"/"<<sectors.size()<<"\n";
 if(diagnostic){int forms[5]={};size_t solids=0;for(size_t i=0;i<world.buildings.size();i++){forms[world.form(world.buildings[i])]++;solids+=world.geometry[i].size();}std::cout<<"Formas: bloque "<<forms[0]<<", L "<<forms[1]<<", U "<<forms[2]<<", octogonales "<<forms[3]<<", retranqueos "<<forms[4]<<" | Volúmenes: "<<solids<<"\n";}
 if(diagnostic)std::cout<<"Cielo último fotograma: "<<skyPointsDrawn<<" estrellas enviadas | "<<skyTrianglesDrawn<<" triángulos celestes\n";
 if(diagnostic)std::cout<<"Ventanas nocturnas: "<<windowVertices.size()/3<<" triángulos | Hora: "<<hour<<" | Ciclo: "<<(clock?"activo":"detenido")<<" | Triángulos enviados último fotograma: "<<submitted<<"\n";
 if(diagnostic)std::cout<<"Interfaz: activa | Recursos de sala: "<<roomVertexBytes()<<" bytes | Carpeta de usuario: "<<preferences<<"\n";
 if(diagnostic)std::cout<<"Interior: "<<(visit.inside?"activo":"inactivo")<<" | Triángulos de sala: "<<roomVertices[visit.variant].size()/3<<" | Altura del jugador: "<<body.y<<"\n";
 if(diagnostic)std::cout<<"Puertas sobre fachada: "<<facadeDoors<<" | Triángulos de accesos: "<<facadeDoors*14<<'\n';
 if(diagnostic)std::cout<<"Manzanas: "<<world.plan.blocks.size()<<" | Edificios: "<<world.buildings.size()<<" | Accesos: "<<world.accesses.size()<<" | Auditoría: "<<(world.audit()?"correcta":"fallida")<<"\n";
 if(diagnostic)std::cout<<"Fotogramas: "<<count<<" | Triángulos: "<<vertices.size()/3<<" | Datos de escena: "<<vertices.size()*sizeof(Vertex)<<" bytes\n";
 bool audioChecked=audioDevice!=0;
 if(audioDevice){
  SDL_PauseAudioDevice(audioDevice,1);
  if(diagnostic)std::cout<<"Audio PCM: "<<sound.renderedSamples<<" muestras | Callbacks: "<<sound.callbacks<<" | Pasos: "<<sound.footsteps<<'\n';
  if(diagnostic)std::cout<<"Aterrizajes callback: "<<sound.landings<<" iniciados\n";
  if(diagnostic)std::cout<<"Truenos callback: "<<sound.thunderStarts<<" iniciados\n";
  bool failed=(integrationTest&&(sound.renderedSamples==0||sound.callbacks==0||sound.footsteps==0))||(thunderTest&&(thunder.events==0||sound.thunderStarts==0))||(landingTest&&sound.landings!=1);
  SDL_CloseAudioDevice(audioDevice);audioDevice=0;
  if(failed){std::cerr<<"Falló callback/pasos de audio\n";hud.destroy();SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();return 7;}
 }
 if(landingTest)std::cout<<"Salto sonoro integración: "<<(audioChecked?"un impacto, pausa y carga comprobados":"omitida sin dispositivo")<<'\n';
 if(thunderTest)std::cout<<"Truenos integración: "<<(audioChecked?"programación y callback comprobados":"omitida sin dispositivo")<<'\n';
 if(mapTest)std::cout<<"Plano: pausa/destino/ruta/cierre/foco/R/F9/clic comprobados\n";
 if(metroTest)std::cout<<"Viaje metro: embarque/pausa/F5 bloqueado/F9/llegada/partida/salida comprobados\n";
 if(mouseTest)std::cout<<"Ratón integración: giro, límites y liberar/recapturar comprobados\n";
 if(pauseMenuTest)std::cout<<"Menú pausa: hover/click SDL, navegación arriba/abajo y activar con Espacio comprobados\n";
 if(elevatedPreviewTest)std::cout<<"Vista elevada GL: "<<previewPlan.drawCalls()<<" lotes compactados, "<<previewPlan.visibleSectors<<" sectores visibles, "<<previewPlan.lights.size()<<" rangos luz, "<<elevatedDepthPixels<<" depth-pixels, física exterior/movimiento/salto validados\n";
 if(elevatedRecoveryTest)std::cout<<"Recuperación elevada: caída bajo -8m, retorno apoyado y diagnóstico validados\n";
 if(integrationTest)std::cout<<"Integración: clima/pausa/partida/sala5/retorno comprobados | Audio: "<<(audioChecked?"callback y pasos comprobados":"prueba omitida (sin dispositivo)")<<'\n';
 if(useSettings&&settingsWritable&&(!settingsFound||!dx::sameSettings(currentSettings(),storedSettings))){try{storeSettings();if(diagnostic)std::cout<<"Ajustes guardados: "<<settingsPath<<'\n';}catch(const std::exception&e){std::cerr<<"No se guardaron ajustes: "<<e.what()<<'\n';}}
 hud.destroy();SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();return 0;
}
