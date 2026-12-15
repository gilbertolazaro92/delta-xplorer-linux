#ifndef DX_AUDIO_HPP
#define DX_AUDIO_HPP
#include "foot_material.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
namespace dx {
struct AudioControl {
 bool enabled=true,paused=false,moving=false,indoors=false;
 FootMaterial material=FootMaterial::Paving;uint32_t landing=0;float landingStrength=0;
 float volume=.35f,speed=0,rain=0,wind=0;
 float station=0,train=0,trainSpeed=0;
 uint32_t thunder=0;float thunderStrength=0;
 uint32_t arrival=0; // Event serial, not a repeating boolean.
};
// Mono signed 16-bit, 22050 Hz. Callback core: bounded work, no allocations,
// files, locks, SDL dependencies, or access to the city's RNG/state.
struct AudioEngine {
 static const int rate=22050;
 AudioControl control;
 uint32_t noiseState=0x6ac53f29u;
 double stepClock=0,footAge=1,phase=0;
 float windLow=0,previousNoise=0,gain=0;
 float stationGain=0,trainGain=0,rollingSpeed=0;double motorPhase=0,jointPhase=0;
 bool wasMoving=false;FootTone activeFoot=footTone(FootMaterial::Paving),activeLanding=footTone(FootMaterial::Paving);
 uint32_t lastLanding=0;double landingAge=1,landingPhase=0;float landingGain=0;uint64_t landings=0;
 uint64_t footsteps=0,renderedSamples=0,callbacks=0,thunderStarts=0;
 uint32_t lastThunder=0;double thunderAge=4;float thunderLow=0,thunderGain=0;
 uint32_t lastArrival=0;double bellAge=1,bellPhase=0;
 static float bounded(float value,float low,float high){return std::isfinite(value)?std::max(low,std::min(high,value)):low;}
 void render(int16_t*output,size_t count){
  if(count==0)return;
  renderedSamples+=count;++callbacks;
  if(!control.enabled||control.paused){std::fill(output,output+count,int16_t(0));wasMoving=false;footAge=1;stepClock=0;gain=0;lastLanding=control.landing;landingAge=1;lastThunder=control.thunder;thunderAge=4;thunderLow=0;lastArrival=control.arrival;bellAge=1;stationGain=trainGain=rollingSpeed=0;return;}
  if(control.landing!=lastLanding){lastLanding=control.landing;landingGain=bounded(control.landingStrength,0,1);landingAge=landingGain>0?0:1;landingPhase=0;activeLanding=footTone(control.material);if(landingAge==0)++landings;}
  if(control.thunder!=lastThunder){lastThunder=control.thunder;thunderGain=bounded(control.thunderStrength,0,1);thunderAge=(!control.indoors&&thunderGain>0)?0:4;if(thunderAge==0)++thunderStarts;thunderLow=0;}
  if(control.indoors)thunderAge=4;
  if(control.arrival!=lastArrival){lastArrival=control.arrival;if(control.indoors){bellAge=0;bellPhase=0;}}
  const float volume=bounded(control.volume,0,1),speed=bounded(control.speed,0,12),rain=control.indoors?0:bounded(control.rain,0,1),wind=control.indoors?0:bounded(control.wind,0,1);
  const float station=control.indoors?bounded(control.station,0,1):0,train=control.indoors?bounded(control.train,0,1):0,trainSpeed=bounded(control.trainSpeed,0,1);
  const bool walking=control.moving&&speed>.1f;
  const double period=std::max(.25,.58-double(speed)*.028),dt=1./rate;
  for(size_t i=0;i<count;i++){
   if(walking){if(!wasMoving||stepClock>=period){stepClock=0;footAge=0;activeFoot=footTone(control.material);++footsteps;}stepClock+=dt;}
   else stepClock=0;
   wasMoving=walking;
   noiseState=noiseState*1664525u+1013904223u;
   float noise=float(noiseState>>8)/8388608.f-1.f;
   windLow+=.003f*(noise-windLow);
   float high=noise-previousNoise;previousNoise=noise;
   float value=windLow*wind*1.8f+high*rain*.055f;
   // Smoothed mono ambience; independent oscillators, no trig or allocation.
   if(station>0||train>0||stationGain>1e-6f||trainGain>1e-6f){
   stationGain+=.001f*(station-stationGain);trainGain+=.001f*(train-trainGain);rollingSpeed+=.001f*(trainSpeed-rollingSpeed);
   motorPhase+=(38.+rollingSpeed*72.)*dt;if(motorPhase>=1)motorPhase-=1;
   jointPhase+=(.7+rollingSpeed*5.)*dt;if(jointPhase>=1)jointPhase-=1;
   float motor=1.f-4.f*std::abs(float(motorPhase)-.5f);
   float joint=std::max(0.f,1.f-float(jointPhase)*24.f);
   value+=stationGain*(windLow*.35f+noise*.008f);
   value+=trainGain*(motor*(.018f+.045f*rollingSpeed)+windLow*(.3f+.7f*rollingSpeed)+high*.018f*rollingSpeed+joint*noise*.1f*rollingSpeed);
   }else{stationGain=trainGain=rollingSpeed=0;}
   if(footAge<activeFoot.duration){
    float envelope=float(1-footAge/activeFoot.duration);envelope*=envelope*float(std::min(1.,footAge/.003));
    phase+=activeFoot.frequency*dt;if(phase>=1)phase-=1;
    float triangle=1.f-4.f*std::abs(float(phase)-.5f);
    value+=(triangle*activeFoot.tone+noise*activeFoot.noise)*envelope*activeFoot.gain*(control.indoors?.8f:1.f);
   }
   if(bellAge<.32){
    if(control.indoors){double local=bellAge<.16?bellAge:bellAge-.16;
     bellPhase+=(bellAge<.16?660.:880.)*dt;if(bellPhase>=1)bellPhase-=1;
     float envelope=float(std::min(1.,local/.006)*std::max(0.,1.-local/.16));
     value+=(1.f-4.f*std::abs(float(bellPhase)-.5f))*.09f*envelope;
    }
    bellAge+=dt;
   }
   if(thunderAge<3.5){
    thunderLow+=.015f*(noise-thunderLow);
    float tail=float(1-thunderAge/3.5),attack=float(std::min(1.,thunderAge/.06));
    double pulse=thunderAge*7-std::floor(thunderAge*7);float modulation=.7f+.3f*(1-4*std::abs(float(pulse)-.5f));
    value+=thunderGain*attack*tail*tail*(thunderLow*1.7f*modulation+noise*.07f*float(std::max(0.,1-thunderAge/.12)));
    thunderAge+=dt;
   }
   if(landingAge<.16){
    float envelope=float(std::min(1.,landingAge/.004)*std::max(0.,1-landingAge/.16));envelope*=envelope;
    landingPhase+=activeLanding.frequency*.65*dt;if(landingPhase>=1)landingPhase-=1;
    float triangle=1-4*std::abs(float(landingPhase)-.5f);
    value+=(triangle*.32f+noise*.12f)*landingGain*activeLanding.gain*envelope;landingAge+=dt;
   }
   footAge=std::min(1.,footAge+dt);gain+=.002f*(volume-gain);
   value=bounded(value*gain,-.8f,.8f);
   output[i]=int16_t(value*32767.f);
  }
 }
};
}
#endif
