#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "UndertowArt.h"
namespace undertow {
using namespace juce;
enum Id {Source,Motion,Shell,Root,Rise,Tail,Seed,Bubbles,Air,FM,Density,Pitch,Bite,Strike,Sub,Size,Room,Echo,Width,
 Level, Mute=Level+6, Solo=Mute+6, Dice=Solo+6, Curve=Dice+6, Gain=Curve+6, Gate,
 BubbleMode, PitchShape, RateStart, RateEnd, PitchDepth, RateCurve, Period, PitchLift,
 WetStart,WetEnd,FeedbackStart,FeedbackEnd,PingTime,PitchOffset,Smoothing,ImpactMode,HitBubbles=ImpactMode+15,HitAir,
 Noise,FreqA,FreqB,Resonance,AirCurve,AirRateA,AirRateB,Flutter,HitNoise,Character=HitNoise+8,RiseMetal,HitMetal,DrumVoice,DrumDamp,ReverseHit,Cut,ReleaseFX,
 RiseFamily,RiseCrash,RiseSplash,RiseTone,RiseDecay,RiseBlend,
 HitFamily,HitCrash,HitSplash,HitTone,HitDecay,HitBlend,Playback,RenderQuality,
 SpaceMode,PreDelay,SpaceDecay,SpaceDamp,SpaceDepth,SpaceDuck,Slam,Count};
using Patch=std::array<int,Count>;
struct Factory{const char* name;Patch patch;};
inline constexpr Factory presets[]={
 { "Black Spring Core", { 6, 1, 0, 10, 4, 4, 7201, 90, 69, 55, 52, 60, 35, 85, 91, 78, 67, 16, 75 } },
 { "Black Spring Feral", { 0, 3, 1, 10, 3, 3, 8934, 96, 73, 65, 67, 68, 52, 94, 84, 65, 57, 21, 77 } },
 { "Black Spring Abyss", { 1, 0, 2, 10, 5, 5, 10667, 87, 74, 44, 42, 50, 23, 79, 96, 88, 80, 22, 78 } },
 { "Swamp Choir Core", { 5, 3, 2, 10, 4, 4, 7314, 92, 55, 80, 40, 47, 45, 68, 95, 93, 76, 26, 79 } },
 { "Swamp Choir Feral", { 7, 5, 3, 10, 3, 3, 9047, 98, 59, 90, 55, 55, 62, 77, 88, 80, 66, 31, 81 } },
 { "Swamp Choir Abyss", { 8, 2, 0, 10, 5, 5, 10780, 89, 60, 69, 30, 37, 33, 62, 100, 100, 89, 32, 82 } },
 { "Glass Rain Core", { 10, 0, 3, 10, 4, 4, 7427, 91, 83, 39, 68, 81, 39, 92, 65, 56, 66, 23, 93 } },
 { "Glass Rain Feral", { 11, 2, 0, 10, 3, 3, 9160, 97, 87, 49, 83, 89, 56, 100, 58, 43, 56, 28, 95 } },
 { "Glass Rain Abyss", { 7, 5, 1, 10, 5, 5, 10893, 88, 88, 28, 58, 71, 27, 86, 70, 66, 79, 29, 96 } },
 { "Fault Line Core", { 14, 4, 1, 10, 4, 4, 7540, 75, 80, 71, 79, 51, 78, 98, 84, 66, 51, 9, 65 } },
 { "Fault Line Feral", { 13, 0, 2, 10, 3, 3, 9273, 81, 84, 81, 94, 59, 95, 100, 77, 53, 41, 14, 67 } },
 { "Fault Line Abyss", { 15, 3, 3, 10, 5, 5, 11006, 72, 85, 60, 69, 41, 66, 92, 89, 76, 64, 15, 68 } },
 { "Ink Bloom Core", { 4, 0, 2, 10, 4, 4, 7653, 100, 66, 42, 30, 62, 24, 64, 96, 98, 90, 35, 90 } },
 { "Ink Bloom Feral", { 10, 2, 3, 10, 3, 3, 9386, 100, 70, 52, 45, 70, 41, 73, 89, 85, 80, 40, 92 } },
 { "Ink Bloom Abyss", { 9, 5, 0, 10, 5, 5, 11119, 97, 71, 31, 20, 52, 12, 58, 100, 100, 100, 41, 93 } },
 { "Pressure Lock Core", { 15, 2, 0, 10, 4, 4, 7766, 84, 73, 71, 58, 66, 70, 100, 94, 83, 55, 10, 72 } },
 { "Pressure Lock Feral", { 16, 4, 1, 10, 3, 3, 9499, 90, 77, 81, 73, 74, 87, 100, 87, 70, 45, 15, 74 } },
 { "Pressure Lock Abyss", { 0, 1, 2, 10, 5, 5, 11232, 81, 78, 60, 48, 56, 58, 94, 99, 93, 68, 16, 75 } },
 { "Tar Geyser Core", { 8, 5, 1, 10, 4, 4, 7879, 96, 76, 68, 57, 38, 66, 88, 98, 64, 54, 24, 65 } },
 { "Tar Geyser Feral", { 1, 1, 2, 10, 3, 3, 9612, 100, 80, 78, 72, 46, 83, 97, 91, 51, 44, 29, 67 } },
 { "Tar Geyser Abyss", { 5, 4, 3, 10, 5, 5, 11345, 93, 81, 57, 47, 28, 54, 82, 100, 74, 67, 30, 68 } },
 { "Orbital Foam Core", { 2, 3, 3, 10, 4, 4, 7992, 89, 89, 52, 64, 72, 48, 81, 80, 73, 81, 29, 100 } },
 { "Orbital Foam Feral", { 6, 5, 0, 10, 3, 3, 9725, 95, 93, 62, 79, 80, 65, 90, 73, 60, 71, 34, 100 } },
 { "Orbital Foam Abyss", { 2, 2, 1, 10, 5, 5, 11458, 86, 94, 41, 54, 62, 36, 75, 85, 83, 94, 35, 100 } },
 { "Acid Flood Core", { 3, 1, 1, 10, 4, 4, 8105, 86, 71, 83, 60, 52, 70, 97, 81, 61, 49, 15, 68 } },
 { "Acid Flood Feral", { 17, 3, 2, 10, 3, 3, 9838, 92, 75, 93, 75, 60, 87, 100, 74, 48, 39, 20, 70 } },
 { "Acid Flood Abyss", { 6, 0, 3, 10, 5, 5, 11571, 83, 76, 72, 50, 42, 58, 91, 86, 71, 62, 21, 71 } },
 { "Deep Current Core", { 9, 5, 2, 10, 4, 4, 8218, 90, 81, 59, 48, 40, 34, 73, 100, 99, 86, 19, 90 } },
 { "Deep Current Feral", { 5, 1, 3, 10, 3, 3, 9951, 96, 85, 69, 63, 48, 51, 82, 93, 86, 76, 24, 92 } },
 { "Deep Current Abyss", { 4, 4, 0, 10, 5, 5, 11684, 87, 86, 48, 38, 30, 22, 67, 100, 100, 99, 25, 93 } },
 { "Rust Cascade Core", { 12, 4, 3, 10, 4, 4, 8331, 71, 90, 70, 82, 72, 88, 93, 77, 82, 68, 7, 82 } },
 { "Rust Cascade Feral", { 14, 0, 0, 10, 3, 3, 10064, 77, 94, 80, 97, 80, 100, 100, 70, 69, 58, 12, 84 } },
 { "Rust Cascade Abyss", { 13, 3, 1, 10, 5, 5, 11797, 68, 95, 59, 72, 62, 76, 87, 82, 92, 81, 13, 85 } },
 { "Maw Ritual Core", { 17, 2, 0, 10, 4, 4, 8444, 87, 66, 75, 47, 50, 53, 100, 96, 95, 85, 20, 85 } },
 { "Maw Ritual Feral", { 3, 4, 1, 10, 3, 3, 10177, 93, 70, 85, 62, 58, 70, 100, 89, 82, 75, 25, 87 } },
 { "Maw Ritual Abyss", { 12, 1, 2, 10, 5, 5, 11910, 84, 71, 64, 37, 40, 41, 94, 100, 100, 98, 26, 88 } }
};
inline const StringArray sourceNames{"Deep","Mud","Swirl","Acid Dialectics","Ink Drop","Swamp Talk","Double Dip","Hollow","Tar Pit","Low Tide","Foam","Triplet","Rust","Grind","Gravel","Knock","Rotor","Maw"},motionNames{"Pearls","Double Dip","Triplets","Whirlpool","Boil","Suction"},shellNames{"Titan","Stone","Abyss","Alloy"},keys{"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"}, lengths{"1/4","1/2","1","2","4","8","16","32"};
inline const StringArray layers{"Bubbles","Air","FM","Drums","Sub","Sample"};
static_assert(BubbleMode==51 && HitBubbles==81 && Character==99 && DrumVoice==102 && ReverseHit==104 && RiseFamily==107 && RenderQuality==120 && SpaceMode==121 && Count==128);
constexpr int bankWidth=ImpactMode-BubbleMode;
inline int localId(int id){return (id>=ImpactMode&&id<HitBubbles)?id-bankWidth:id;}
inline const StringArray modes{"Off","Classic","Pitch LFO","Hybrid"};
inline const StringArray shapes{"Triangle","Sine","Ramp Up","Ramp Down"};
inline const StringArray spans{"Full Length","1/2 bar","1 bar","2 bars","4 bars","8 bars","16 bars","32 bars"};
inline const StringArray pingTimes{"1/16","1/8","1/4","1/2"};
inline constexpr int initialMod[]={1,0,10,240,24,40,0,24,0,42,19,55,1,0,5};
inline constexpr int lowMod[]={0,0,1,1,0,-100,0,-48,0,0,0,0,0,-24,0};
inline constexpr int highMod[]={3,3,640,640,48,100,7,48,100,100,92,92,3,24,100};
constexpr int airWidth=HitNoise-Noise;
inline int airId(int id){return (id>=HitNoise&&id<Character)?id-airWidth:id;}
inline const StringArray noises{"Off","Classic","White","Pink","Brown","Steam","Crackle"};
inline constexpr int noiseMin[]={0,80,80,0,-100,1,1,0};
inline constexpr int noiseMax[]={6,16000,16000,100,100,640,640,100};
inline constexpr int noiseDefaults[]={1,450,10500,25,20,10,160,20};
constexpr int firstBasic=36,programCount=39;
inline const StringArray basics{"Init","Classic Crash","Reverse Riser"};
inline const StringArray characters{"Core","Feral","Abyss"};
// Preserve Shell's four normalized automation positions. The new selector
// routes to Shell at zero, or to one of the separately synthesized voices.
inline const StringArray drumVoices{"Shell","Dry Snare","Fat Snare","Thud","Wood Knock","Low Tom","Clap"};
inline String drumName(const Patch& p){return p[DrumVoice]?drumVoices[p[DrumVoice]]:shellNames[p[Shell]];}
inline const StringArray riseTypes{"Riser","Crash","Splash"},hitTypes{"Impact","Crash","Splash"};
inline const StringArray crashTypes{"Dark Bronze","Thin Silk","Arena","China","Sizzle","Choked"};
inline const StringArray splashTypes{"Glass","Paper","Trash","Micro"};
inline const StringArray qualityNames{"Auto","Studio","Classic"};
inline int familyId(bool hit){return hit?HitFamily:RiseFamily;}
inline int metalModel(const Patch& p,bool hit){int base=familyId(hit);return base+(p[base]==2?2:1);}
inline String voiceLabel(const Patch& p,bool hit){
 int family=p[familyId(hit)];
 if(!family)return hit?"Impact":"Riser";
 int model=p[metalModel(p,hit)];
 return (family==2?splashTypes:crashTypes)[model]+(family==2?" Splash":" Crash");
}
inline Patch program(int index){
 auto p=presets[std::clamp(index,0,35)].patch;
 p[PreDelay]=32;p[SpaceDecay]=44;p[SpaceDamp]=54;p[SpaceDepth]=64;p[SpaceDuck]=58;p[Slam]=58;
 p[RiseTone]=p[RiseDecay]=p[HitTone]=p[HitDecay]=50;
 for(int k=0;k<6;k++){p[Level+k]=100;p[Curve+k]=100;}
 for(int j=BubbleMode;j<HitBubbles;j++)p[j]=initialMod[localId(j)-BubbleMode];
 p[HitBubbles]=p[Bubbles];p[HitAir]=p[Air];
 for(int j=Noise;j<Character;j++)p[j]=noiseDefaults[airId(j)-Noise];
 p[FreqA+airWidth]=10500;p[FreqB+airWidth]=450;p[AirCurve+airWidth]=-20;
 p[AirRateA+airWidth]=160;p[AirRateB+airWidth]=10;
 p[RateStart+bankWidth]=240;p[RateEnd+bankWidth]=10;
 p[PitchLift+bankWidth]=-12;p[RateCurve+bankWidth]=-40;
 if(index>=firstBasic){
  bool crash=index==37,reverse=index==38;
  p[Source]=0;p[Motion]=0;p[Shell]=0;p[Seed]=1701;
  p[Rise]=crash?3:4;p[Tail]=crash?3:2;
  p[Bubbles]=p[HitBubbles]=p[FM]=p[Sub]=p[Strike]=0;
  p[Level+3]=0;p[Air]=p[HitAir]=85;
  p[Size]=reverse?82:50;p[Bite]=crash?56:35;p[Pitch]=50;p[Density]=50;
  p[Width]=80;p[Echo]=p[Room]=0;
  p[Noise]=p[HitNoise]=2;
  p[FreqA]=450;p[FreqB]=9800;p[FreqA+airWidth]=10000;p[FreqB+airWidth]=1800;
  p[Resonance]=p[Resonance+airWidth]=8;p[Flutter]=p[Flutter+airWidth]=0;
  p[RiseMetal]=crash||reverse;p[HitMetal]=crash;
 }
 return p;
}
inline double bars(int i){return .25*(1<<i);}
constexpr double SR=48000,pi=3.14159265358979323846,tau=2*pi;
struct Audio{
 std::vector<float> l,r;
 int length() const{return int(l.size());}
};
struct Imported{Audio sound;String name;};
using Sample=std::shared_ptr<const Imported>;
struct Setup{
 Patch p{};double bpm=120,beats=4;Sample sample;
 bool operator==(const Setup&) const=default;
 double duration(int part)const{return std::min(400.,60*beats/bpm*bars(p[Rise+part]));}
};
// Each side has independent lifetime. Voices and drag exports may still be
// reading the previous settings while the renderer publishes the next bank.
struct Bank{
 Setup setup;
 using Clip=std::shared_ptr<const Audio>;
 Clip audio[2],extended[2];
 const Audio& output(int k)const{
  static const Audio empty;
  return extended[k]?*extended[k]:audio[k]?*audio[k]:empty;
 }
};
// Only ignore controls which cannot contribute to this side. In particular
// solo, seed, root, engine, tempo and meter remain part of both render keys.
inline Setup renderKey(Setup key,bool hit){
 auto& p=key.p;
 auto clear=[&](int a,int b){std::fill(p.begin()+a,p.begin()+b,0);};
 p[Playback]=p[ReleaseFX]=0;
 if(!p[SpaceMode])clear(PreDelay,Count);
 if(hit){
  p[Rise]=p[Bubbles]=p[Air]=p[RiseMetal]=p[Cut]=0;
  clear(Curve,Curve+3);clear(BubbleMode,ImpactMode);clear(Noise,HitNoise);clear(RiseFamily,HitFamily);
 }else{
  key.sample.reset();
  p[Tail]=p[Shell]=p[Strike]=p[Sub]=p[HitMetal]=p[ReverseHit]=p[Slam]=0;
  p[DrumVoice]=p[DrumDamp]=0;
  for(int base:{Level,Mute,Dice,Curve})clear(base+3,base+6);
  clear(ImpactMode,Noise);clear(HitNoise,Character);clear(HitFamily,Playback);
 }
 return key;
}
using BankPtr=std::shared_ptr<const Bank>;
inline double clip(double x){return std::clamp(x,0.,1.);}
// The rate curve controls instantaneous speed. Integrating it preserves pitch-LFO phase.
inline Patch sidePatch(const Patch& p,bool hit){
 Patch side=p;
 if(hit){
  std::copy_n(p.begin()+ImpactMode,bankWidth,side.begin()+BubbleMode);
  side[Rise]=p[Tail];
 }
 return side;
}
struct BubbleMotion {
 const Patch& p;
 double cycles,k,range,base,ratio,phase=0;
 BubbleMotion(const Patch& patch):p(patch){
  cycles=p[Period]?bars(p[Rise])/bars(p[Period]):1.;
  k=p[RateCurve]*.042;
  range=k==0?1.:std::expm1(k);
  base=p[RateStart]*.1;ratio=log(double(p[RateEnd])/p[RateStart]);
 }
 double ramp(double u)const{
  double z=u*cycles;
  if(cycles>1)z-=floor(z);
  return k==0?z:std::expm1(k*z)/range;
 }
 double hz(double y)const{return base*exp(y*ratio);}
 double wave(double x)const{
  switch(p[PitchShape]){
   case 1:return -cos(tau*x);
   case 2:return 2*x-1;
   case 3:return 1-2*x;
   default:return 1-4*abs(x-.5);
  }
 }
 double next(double y,double dt){
  double value=wave(phase);
  phase+=dt*hz(y);phase-=floor(phase);
  return value;
 }
};
inline void modBubbles(Audio& a,const Setup& cfg,double root,double amount,bool hit){
 const auto p=sidePatch(cfg.p,hit);
 int n=a.length(),mode=p[BubbleMode];
 if(mode==1)return;
 if(mode==0){std::fill(a.l.begin(),a.l.end(),0.f);std::fill(a.r.begin(),a.r.end(),0.f);return;}
 BubbleMotion lfo(p);
 const int delay=std::max(1,int(round(SR*60./cfg.bpm*.25*(1<<p[PingTime]))));
 std::vector<double> left(delay),right(delay);
 const double blend=mode==3?.54:0,depth=p[PitchDepth],lift=p[PitchLift];
 const double smoothing=p[Smoothing]?1-exp(-1./(SR*.0005*p[Smoothing])):1.;
 double angle=0,mod=lfo.wave(0);
 // A# at the sketch's MIDI 70 with -24 semitones is 116.54 Hz.
 const double startPitch=2*root*exp2(p[PitchOffset]/12.);
 for(int i=0;i<n;i++){
  const double y=lfo.ramp(double(i)/n);
  mod+=smoothing*(lfo.next(y,1./SR)-mod);
  const double hz=std::clamp(startPitch*exp2((mod*depth+lift*y)/12.),14.,16000.);
  double dry=sin(angle)*amount*.58*(1-blend*.65);
  if(hit)dry*=exp(-4.*i/n);
  angle+=tau*hz/SR;if(angle>=tau)angle-=tau;
  const double mix=.01*std::lerp(double(p[WetStart]),double(p[WetEnd]),y);
  const double fb=.01*std::lerp(double(p[FeedbackStart]),double(p[FeedbackEnd]),y);
  const int j=i%delay;
  double l=left[j],r=right[j];
  left[j]=dry+fb*r;right[j]=fb*l;
  a.l[i]=float(a.l[i]*blend+dry*(1-.45*mix)+mix*l);
  a.r[i]=float(a.r[i]*blend+dry*(1-.45*mix)+mix*r);
 }
}
inline double wavSample(const double* w,double phase){
 auto i=int64_t(phase);return w[i&2047]+(w[(i+1)&2047]-w[i&2047])*(phase-i);
}
inline double crestGain(const Audio& a,bool hit){
 int N=a.length(),n=std::min(N,19200);
 // Only the last 400 ms can contribute to the rolling energy.
 struct Weight {
  double x1=0,x2=0,v1=0,v2=0,y1=0,y2=0;
  float energy(double x){
   double v=1.53512486*x-2.69169619*x1+1.19839281*x2+1.69065929*v1-.73248077*v2;
   double y=v-2*v1+v2+1.99004745*y1-.99007225*y2;
   x2=x1;x1=x;v2=v1;v1=v;y2=y1;y1=y;
   return float(y*y);
  }
 } left,right;
 std::vector<float> e(n);
 double peak=0,sum=0;
 for(int i=0,pos=0;i<N;i++){
  float frame=left.energy(a.l[i])+right.energy(a.r[i]);
  sum+=double(frame)-e[pos];peak=std::max(peak,sum);
  e[pos]=frame;if(++pos==n)pos=0;
 }
 return sqrt(pow(10,((hit?-11.6:-13.6)+.691)/10)*n/std::max(peak,1e-9));
}
// Both channels use the seeded air stream. Changing colour never advances the drum RNG.
struct NoiseChannel {
 double slow=0,medium=0,fast=0,brown=0,previous=0,grit=0,ic1=0,ic2=0;
 double process(double x,int mode,double g,double invQ,double norm){
  double source=x;
  switch(mode){
   case 3: // Pink approximation, overlapping bands separated by three octaves.
    slow+=.003*(x-slow);medium+=.024*(x-medium);fast+=.192*(x-fast);
    source=slow*5.2+medium*1.9+fast*.72+x*.24;break;
   case 4:brown+=.008*(x-brown);source=9*brown;break;
   case 5:source=.64*(x-previous);previous=x;break;
   case 6:grit=.988*grit+(abs(x)>.993?1.4:0.);source=x*std::min(2.5,grit*2.7);break;
  }
  const double v=(ic1+g*(source-ic2))*norm;
  const double low=ic2+g*v;
  ic1=2*v-ic1;ic2=2*low-ic2;
  return v*sqrt(invQ);
 }
};
struct AirSweep {
 int mode;
 double k,den,base,span,speed,rateSpan,invQ,amount,phase=0;
 NoiseChannel left,right;
 AirSweep(const Patch& p,bool hit){
  int d=hit?airWidth:0;
  mode=p[Noise+d];k=p[AirCurve+d]*.04;den=k==0?1.:std::expm1(k);
  base=p[FreqA+d];span=log(p[FreqB+d]/base);
  speed=p[AirRateA+d]*.1;rateSpan=log(p[AirRateB+d]*.1/speed);
  amount=p[Flutter+d]*.01;invQ=2.2*exp(-.034*p[Resonance+d]);
 }
 double ramp(double u)const{return k==0?u:std::expm1(k*u)/den;}
 double frequency(double y)const{return base*exp(y*span);}
 void process(double u,double& l,double& r){
  const double y=ramp(u),wave=sin(phase);
  phase+=tau*speed*exp(rateSpan*y)/SR;if(phase>=tau)phase-=tau;
  const double hz=std::clamp(frequency(y)*exp2(amount*wave*1.2),55.,18000.);
  double g=tan(pi*hz/SR),norm=1./(1.+g*(g+invQ));
  double level=(1.-amount*.48*(1.-wave))*std::min(4.,sqrt(3800./hz));
  l=left.process(l,mode,g,invQ,norm)*level;r=right.process(r,mode,g,invQ,norm)*level;
 }
};
// Short stick excitation, resonant bronze modes, diffuse high-frequency wash.
// The source runs forward once. Destination order reverses the actual samples.
inline void cymbal(Audio& a,const Patch& p,double level,bool hit){
 if(level==0)return;
 const int n=a.length();
 const double size=p[Size]*.01,brightness=p[Bite]*.01;
 uint32_t seed=uint32_t(p[Seed])*2654435761u+uint32_t(p[Dice+1])*2246822519u+17u;
 if(!seed)seed=1;
 auto random=[&](){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed/2147483648.-1.;};
 struct Mode{double c,r2,drive,l=0,r=0,oldL=0,oldR=0;};
 std::array<Mode,18> modes{};
 for(int j=0;j<int(modes.size());j++){
  double freq=830*exp2(j*.209+.064*random())*(1.16-.37*size);
  double q=.012+.067*(1.-double(j)/20.)*(.76+.22*random());
  double r=exp(-1./(SR*q)),w=tau*freq/SR;
  modes[j]={2*r*cos(w),r*r,.33*sqrt(1-r*r)*sin(w)};
 }
 double low[2]{},mid[2]{},high[2]{};
 const double life=.19+.23*size;
 const double hp=.17+.23*brightness;
 for(int i=0;i<n;i++){
  const int dst=hit?i:n-1-i;
  double u=double(i)/n,t=i/SR;
  double env=exp(-u/life)*clip((1.-u)*8.)*(1-exp(-t*4800));
  double stick=exp(-t*95),air=exp(-u*(1.35-.8*brightness));
  double common=random(),x[2]={common*.62+.78*random(),common*.62+.78*random()};
  double ring[2]{};
  for(auto& m:modes){
   double l=m.drive*x[0]+m.c*m.l-m.r2*m.oldL;
   double r=m.drive*x[1]+m.c*m.r-m.r2*m.oldR;
   m.oldL=m.l;m.oldR=m.r;m.l=l;m.r=r;ring[0]+=l;ring[1]+=r;
  }
  for(int ch=0;ch<2;ch++){
   low[ch]+=.145*(x[ch]-low[ch]);
   mid[ch]+=hp*(x[ch]-mid[ch]);
   high[ch]+=.81*(x[ch]-high[ch]);
   double wash=high[ch]-mid[ch],body=mid[ch]-low[ch];
   double s=(.93+brightness)*wash*air+body*.67+ring[ch]*(.18+.08*air)+stick*(x[ch]-low[ch])*1.15;
   (ch?a.r:a.l)[dst]+=float(level*s*env);
  }
 }
}
// Independent cymbal voices. Times are in seconds, so fast splashes keep
// their shape even in long clips. Generate forward, then address in reverse.
struct Bronze {
 double base,spread,life,low,shine,stick,bloom,ring,rattle,choke;
};
inline constexpr Bronze bronzeModels[]={
 // fundamental range, spacing, amplitude decay, wash filters, attack and color
 { 435,4.90,.570, 1460, 9000,.71,.040,1.30,0,0}, // dark bronze
 { 990,3.98,.390, 3500,13700,.62,.019, .62,0,0}, // thin silk
 { 565,4.75,.805, 2200,12500,1.2,.063,1.10,0,0}, // arena
 { 380,4.56,.331, 1150, 8720,1.5,.012,1.72,.45,0}, // china
 { 690,4.34,.645, 3370,14100,.73,.027,.88,1.2,0}, // rivets
 { 610,4.40,.370, 2500,10200,1.3,.019,1.11,0,.19}, // choked
 {1460,3.13,.156, 4900,15400,1.1,.009,1.28,0,0}, // glass
 {1920,2.77,.107, 3290,11000,.84,.005,.42,0,0}, // paper
 { 811,3.68,.181, 1770,12200,1.5,.008,1.74,.81,0}, // trash
 {2550,2.37,.055, 5580,15600,1.6,.002,.81,0,0} // micro
};
inline void bronze(Audio& a,const Patch& p,double level,bool hit){
 if(level==0)return;
 const int b=familyId(hit),index=p[metalModel(p,hit)]+(p[b]==2?6:0);
 const auto& m=bronzeModels[index];
 const double tone=(p[b+3]-50)*.01,tilt=exp2(1.34*tone),length=exp2((p[b+4]-50)*.022);
 const double life=m.life*length;
 uint32_t seed=uint32_t(p[Seed])*2654435761u+uint32_t(p[Dice+1])*2246822519u+uint32_t(index+21);
 if(!seed)seed=1;
 auto rng=[&](){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed/2147483648.-1.;};
 struct Resonator{double c,r2,drive,pan,y=0,z=0;};
 std::array<Resonator,72> modes{};
 for(int j=0;j<int(modes.size());++j){
  double position=(j+.5+.46*rng())/modes.size();
  double hz=std::min(17200.,m.base*exp2(position*m.spread)*sqrt(tilt));
  double ring=(.011+.165*(1-position)*m.ring)*(.87+.25*rng())*sqrt(length);
  double radius=exp(-1./(SR*ring)),w=tau*hz/SR;
  double weight=(.43+.74*position)*(.88+.25*rng())*(index==6&&j%10==0?1.95:1.);
  modes[j]={2*radius*cos(w),radius*radius,.105*weight*sin(w)*sqrt(2*(1-radius*radius)),rng()*.76};
 }
 double lows[2]{},tops[2]{},body[2]{},spark=0;
 const double hp=1-exp(-tau*m.low*tilt/SR),lp=1-exp(-tau*std::min(17000.,m.shine*sqrt(tilt))/SR);
 int n=a.length(),end=std::min(n,int(SR*(m.choke?m.choke*length+.065:life*10.)));
 int fade=std::min(end/4,1440);
 for(int i=0;i<end;i++){
  double t=i/SR,u=t/life;
  double rise=1-exp(-t*7000),stick=exp(-t*230)*m.stick;
  double wash=(1-.84*exp(-t/m.bloom))*exp(-u);
  double choke=m.choke?exp(-std::max(0.,t-m.choke*length)*126.):1.;
  double tail=clip(double(end-i-1)/std::max(1,fade));
  double env=rise*tail*tail*(3-2*tail)*choke;
  // A soft low-frequency wobble briefly modulates the diffuse tail.
  double motion=1+.14*sin(tau*(5.2+.49*index)*t)*exp(-u*.81)+.08*sin(tau*13.8*t);
  double x=rng(),excite=x*(.58+.42*exp(-4*u))+stick*x*1.6;
  double sum[2]{};
  for(auto& q:modes){
   double y=q.drive*excite+q.c*q.y-q.r2*q.z;
   q.z=q.y;q.y=y;sum[0]+=y*(1.-q.pan);sum[1]+=y*(1.+q.pan);
  }
  spark*=.986;
  if(m.rattle&&rng()>.991)spark+=.3+.38*abs(rng());
  for(int ch=0;ch<2;ch++){
   double air=.67*x+.74*rng();
   tops[ch]+=lp*(air-tops[ch]);
   lows[ch]+=hp*(tops[ch]-lows[ch]);
   body[ch]+=.072*(lows[ch]-body[ch]);
   double bright=tops[ch]-lows[ch];
   double band=lows[ch]-body[ch];
   double breath=(1.68+.54*tone)*bright*exp(-u*.29)+(.24-.24*tone)*band;
   double shimmer=wash*breath*exp(-u*.13);
   double ringing=motion*sum[ch]*m.ring*(1.55*wash+.39*exp(-u*.78));
   double y=shimmer+ringing+stick*(bright+.47*band)*.84
            +m.rattle*std::min(1.3,spark)*bright*exp(-u*.8);
   (ch?a.r:a.l)[hit?i:n-1-i]+=float(y*env*level);
  }
 }
}
// Two low-pass sections after saturation tame ultrasonic edge energy.
struct MetalLowPass {
 double b0,b1,b2,a1,a2,z1=0,z2=0;
 explicit MetalLowPass(double q){
  double w=tau*14900/SR,c=cos(w),alpha=sin(w)/(2*q),d=1/(1+alpha);
  b0=b2=(1-c)*.5*d;b1=2*b0;a1=-2*c*d;a2=(1-alpha)*d;
 }
 double tick(double x){double y=b0*x+z1;z1=b1*x-a1*y+z2;z2=b2*x-a2*y;return y;}
};
// Short percussion is generated independently of the noise and FM streams.
// The central skin/body stays focused. Noise, wires and secondary taps spread.
template<class Mix>
inline void shortDrum(const Patch& p,int length,double fundamental,Mix&& mix){
 struct Model{double ratio,decay,bend,drop,wire,noiseDecay,cut,body,attack;};
 static constexpr Model models[]={
  {3.55,.052,.44,.009,.87,.047, 6800,.98, .51}, // dry, tight wires
  {2.65,.105,.39,.014,.70,.090, 4400,1.12,.33}, // broad, low skin
  {1.38,.064,.83,.009,.17,.027,  820,1.23,.17}, // padded thud
  {6.11,.031,.09,.003,.29,.012, 3150,.95, .40}, // hollow knock
  {1.86,.203,.49,.032,.19,.037, 2300,1.14,.28}, // floor tom
  {4.92,.025,.13,.004,1.22,.058,5400,.24, .24}  // offset hand strikes
 };
 int type=p[DrumVoice];
 const auto& m=models[type-1];
 uint32_t seed=(uint32_t(p[Seed])*1597334677u)^(uint32_t(p[Dice+3])*2654435761u)^uint32_t(type);
 if(!seed)seed=1;
 auto rng=[&](){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return double(seed)/2147483648.-1.;};
 double size=p[Size]*.01,attack=p[Strike]*.01,bite=p[Bite]*.01;
 double pitch=fundamental*m.ratio*exp2((.5-size)*.67+.025*rng());
 double scale=.56+size*.87;
 double cutoff=std::min(16500.,m.cut*(.63+1.05*bite));
 double alpha=1.-exp(-tau*cutoff/SR);
 double beta=1.-exp(-tau*(type==3?90.:type==4?350.:type==5?210.:960.)/SR);
 double secondary=type==4?2.667:type==5?1.54:1.824;
 double phase=rng()*.16,broad=.015*rng();
 double lp[2]{},low[2]{},wire[2]{},older[2]{};
 const double res=type==6?1470:type==4?1160:type==3?320:type==5?710:2350;
 const double damp=exp(-tau*res/(SR*(type==6?7:4)));
 const double pole=2*damp*cos(tau*res/SR);
 const double tap1=.009+.0015*rng(),tap2=.018+.002*rng(),tap3=.031+.002*rng();
 const int n=std::min(length,int(SR*(.05+9*scale*std::max(m.decay,m.noiseDecay))));
 for(int i=0;i<n;++i){
  double t=i/SR,u=t/scale;
  double a=tau*pitch*(t+m.bend*m.drop*(.56+.79*attack)*(1-exp(-t/m.drop)));
  double skin=sin(a+phase)*exp(-u/m.decay);
  skin+=(type==4?.76:.36)*sin(secondary*a+.2)*exp(-u/(.61*m.decay));
  skin+=(type==4?.43:.19)*sin((3.47+broad)*a+.9)*exp(-u/(.32*m.decay));
  if(type==2)skin+=.29*sin(1.026*a+.21)*exp(-u/.079);
  if(type==5)skin+=.21*sin(.79*a)*exp(-u/.15);
  double env=exp(-u/m.noiseDecay);
  double pan=0;
  if(type==6){
   auto burst=[&](double start,double life){
    double z=t-start;return z<0?0.:(1-exp(-z*5100))*exp(-z/life);
   };
   env=burst(0,.0048)+.82*burst(tap1,.004)+.94*burst(tap2,.0045)+.78*burst(tap3,m.noiseDecay*scale);
   pan=t<tap1?-.36:t<tap2?.43:t<tap3?-.22:.08;
  }
  double common=rng(),gate=(1.-exp(-t*(type==3?1250.:4800.)))*clip((n-1-i)/120.);
  double knock=m.body*skin*(.78+.38*attack);
  double crack=m.attack*exp(-t/(.002+.0015*size))*(.32+1.22*attack);
  double stereo[2]{};
  for(int ch=0;ch<2;ch++){
   double x=.68*common+.74*rng();
   lp[ch]+=alpha*(x-lp[ch]);low[ch]+=beta*(lp[ch]-low[ch]);
   double noise=lp[ch]-low[ch];
   double reson=pole*wire[ch]-damp*damp*older[ch]+noise*(1.-damp);
   older[ch]=wire[ch];wire[ch]=reson;
   double texture=noise+(type==6?1.45:.46)*reson;
   stereo[ch]=(texture*m.wire*env*(.78+.53*attack)+crack*lp[ch])*(1.+(ch?pan:-pan));
  }
  double v=1.1+.63*attack;
  mix(i,gate*.5*tanh(v*(knock+stereo[0])),-1.);
  mix(i,gate*.5*tanh(v*(knock+stereo[1])),1.);
 }
}
inline const StringArray cutNames{"Off","1/64","1/32","1/16","1/8","1/4","1/2","1 bar"};
inline const StringArray tails{"Off","+ 1 s","+ 2 s","+ 4 s","+ 8 s"};
inline int gapSamples(const Setup& c){
 const int i=c.p[Cut];
 if(i==0)return 0;
 double beats=i==7?c.beats:double(1<<(i-1))/16.;
 return int(round(SR*60.*beats/c.bpm));
}
inline int extraFrames(const Setup& c,bool hit){
 const int i=c.p[ReleaseFX];
 return i>0&&(hit||!c.p[Cut])&&(c.p[Room]||c.p[Echo])?int(SR)*(1<<(i-1)):0;
}
// Four sub-samples per 48 kHz frame. The 193-tap Blackman-windowed sinc
// has a 24-frame radius. Phase zero at the original rate is an exact impulse.
// A rolling buffer keeps memory independent of clip length. These functions
// run in the generator, not in the live voice mixer.
namespace hd {
constexpr int radius=24;
using Frame=std::array<double,4>;
struct Filter {
 std::array<Frame,2*radius> taps{};
 Filter(){
  for(int j=1;j<4;j++){
   double sum=0;
   for(int m=1-radius;m<=radius;++m){
    const double t=pi*(m-.25*j),u=t/radius;
    double v=sin(t)/t*(.42+.5*cos(u)+.08*cos(2*u));
    taps[m+radius-1][j]=v;sum+=v;
   }
   for(auto& row:taps)row[j]/=sum;
  }
 }
 Frame expand(const std::vector<float>& x,int i)const{
  Frame a{x[i],0,0,0};
  for(int k=std::max(0,radius-1-i);k<std::min(2*radius,int(x.size())+radius-1-i);k++){
   const double value=x[i+k-radius+1];
   for(int j=1;j<4;j++)a[j]+=value*taps[k][j];
  }
  return a;
 }
};
inline const Filter filter;
struct Down {
 std::array<Frame,64> ring{};
 double push(int n,const Frame& input){
  ring[n&63]=input;
  const int i=n-radius;
  if(i<0)return 0;
  double y=ring[i&63][0];
  for(int k=0;k<2*radius;k++){
   const auto& row=ring[(i+radius-1-k)&63];
   const auto& taps=filter.taps[k];
   y+=row[1]*taps[1]+row[2]*taps[2]+row[3]*taps[3];
  }
  return y*.25;
 }
};
// Mid and side are expanded before both Feral excitation and output drive.
// Compensate both filter delay and the engine's one-pole time constants.
template<class Fade>
inline double finish(Audio& x,int engine,double drive,Fade fade){
 const int n=x.length();
 double lowM=0,lowS=0,peak=0;
 const double alpha=1-pow(1-(engine==1?.24:.155),.25);
 Down left,right;
 for(int i=0;i<n+radius;++i){
  Frame l{},r{};
  if(i<n){
   auto m=filter.expand(x.l,i),s=filter.expand(x.r,i);
   for(int j=0;j<4;j++){
    if(engine){
     lowM+=alpha*(m[j]-lowM);lowS+=alpha*(s[j]-lowS);
     if(engine==1){
      m[j]+=.66*tanh(2.4*(m[j]-lowM))+.31*m[j];
      s[j]+=.58*tanh(2.4*(s[j]-lowS));
     }else{
      m[j]=lowM*1.52+m[j]*.28;s[j]=lowS*1.38+s[j]*.36;
     }
    }
    l[j]=tanh((m[j]+s[j])*drive);r[j]=tanh((m[j]-s[j])*drive);
   }
  }
  double a=left.push(i,l),b=right.push(i,r);
  int at=i-radius;
  // The next interpolation reads no earlier than at+2.
  if(at>=0){
   double gain=fade(at);
   x.l[at]=float(a*gain);x.r[at]=float(b*gain);
   peak=std::max({peak,abs(double(x.l[at])),abs(double(x.r[at]))});
  }
 }
 return peak;
}
} // namespace hd
// Fixed-rate stereo room. Predelay and perimeter reflections precede the
// diffusers. Each branch has its own -60 dB decay gain. The reflection
// matrix is orthogonal and the two damping filters have gain <= 1.
struct Cinema {
 struct Line {
  std::vector<float> data;
  int pos=0;
  double gain=0,lo=0,hi=0;
  void init(int n){data.resize(n);}
  double read()const{return data[pos];}
  void write(double x){data[pos]=float(x);if(++pos==int(data.size()))pos=0;}
  double diffuse(double x){
   double y=read()-.63*x;write(x+.63*y);return y;
  }
 };
 Line network[8],diff[4],front[2];
 int taps[7]{};
 double tone,depth,duck,slam,mix,body=0,weight=0,env=0;
 double bottom[2]{},roll[2]{},tail[8]{};
 Cinema(const Patch& p,bool hit){
  const int type=p[SpaceMode];
  mix=p[Room]*.01;depth=p[SpaceDepth]*.01;duck=p[SpaceDuck]*.01;
  slam=hit?p[Slam]*.01:0;
  if(!type||!mix)return;
  const double scale=(type==1?.58:type==2?1.:1.48)*(.76+.0048*p[Size]);
  const double decay=(.4+.096*p[SpaceDecay]);
  tone=1.-exp(-tau*(16000.*pow(.12,.01*p[SpaceDamp]))/SR);
  constexpr int time[8]={1399,1613,1867,2081,2347,2557,2791,3121};
  constexpr int blur[4]={179,347,251,421};
  constexpr int walls[7]={0,211,353,613,941,1147,1583};
  for(int i=0;i<8;i++){
   auto& d=network[i];int n=int(time[i]*scale)|1;
   d.init(n);d.gain=exp(-6.907755279*n/(SR*decay));
  }
  for(int i=0;i<4;i++)diff[i].init(int(blur[i]*scale)|1);
  for(int i=0;i<7;i++)taps[i]=48*p[PreDelay]+int(walls[i]*scale);
  for(auto& d:front)d.init(taps[6]+1);
 }
 void process(double& l,double& r){
  const double x=.5*(l+r);
  // A parallel, centred punch band follows the source. Never feed sub
  // or a free-running oscillator into the room.
  weight+=.008*(x-weight);body+=.047*(x-body);
  env=std::max(std::abs(x),env*.99978);
  const double hit=slam*(1.9*(body-weight)+.32*(x-body))*env/(.35+env);
  l+=hit;r+=hit;
  if(!mix)return;
  double feed[2],early[2];
  for(int i=0;i<2;i++){
   auto& d=front[i];double v=i?r:l;
   bottom[i]+=.017*(v-bottom[i]);
   roll[i]+=tone*(v-bottom[i]-roll[i]);
   d.write(roll[i]);
   auto tap=[&](int k){
    int j=d.pos-1-taps[k];if(j<0)j+=int(d.data.size());return double(d.data[j]);
   };
   early[i]=.46*tap(0)+.38*tap(1+i)-.29*tap(4-i)+.25*tap(5+i);
   feed[i]=diff[i+2].diffuse(diff[i].diffuse(tap(0)+.5*early[i]));
  }
  double sum=0;
  for(int i=0;i<8;i++){
   auto& d=network[i];
   d.lo+=.006*(d.read()-d.lo);
   d.hi+=tone*(d.read()-.6*d.lo-d.hi);
   tail[i]=d.hi;sum+=d.hi;
  }
  for(int i=0;i<8;i++){
   auto& d=network[i];
   d.write((i&2?-.31:.31)*feed[i&1]+d.gain*(tail[(i+3)&7]-.25*sum));
  }
  const double wet=mix/(1.+duck*3.4*env);
  const double nearGain=wet*(1.12-.72*depth),farGain=wet*(.36+.84*depth);
  l+=nearGain*early[0]+farGain*(tail[0]+tail[3]-tail[4]+tail[7]);
  r+=nearGain*early[1]+farGain*(tail[1]-tail[2]+tail[5]+tail[6]);
 }
};
inline Audio generate(const Setup& config,bool hit,bool exporting=false){
 const auto& p=config.p;
 const bool highQuality=p[RenderQuality]!=0;
 double dur=config.duration(hit);
 int N=int(round(dur*SR));
 Audio out;auto &L=out.l,&R=out.r;L.resize(N);R.resize(N);
 uint32_t s=uint32_t(p[Seed]*157+(hit?3571:941));
 auto rd=[&](){s^=s<<13;s^=s>>17;s^=s<<5;return s/4294967296.;};
 auto rnd=[&](){return 2*rd()-1;};
 bool solo=false;for(int k=0;k<6;k++)solo|=p[Solo+k]!=0;
 const int side=familyId(hit);
 const bool plate=p[side]!=0,isolated=plate&&!p[side+5];
 auto scale=[&](int k){return (isolated&&k!=1)||p[Mute+k]||(solo&&!p[Solo+k])?0.:.01*p[Level+k];};
 const double bub=p[hit?HitBubbles:Bubbles]*.01*scale(0),hiss=p[hit?HitAir:Air]*.01*scale(1),fm=p[FM]*.01*scale(2),dense=p[Density]*.01,pitch=p[Pitch]*.01,bite=p[Bite]*.01,punch=p[Strike]*.01,sub=p[Sub]*.01*scale(4),size=p[Size]*.01,room=p[Room]*.01,echo=p[Echo]*.01,width=p[Width]*.01;
 int rootKey=p[Root];
 const double f=440*pow(2,((rootKey<5?36:24)+rootKey-69)/12.),beat=60/config.bpm;
 static const auto waves=[](){
  std::array<double,2048*54> data{};
  std::memcpy(data.data(),UndertowArt::waves_bin,sizeof(data));return data;
 }();
 const double *w0=waves.data()+6144*p[Source],*w1=w0+2048,*w2=w1+2048;
 const double stretch=hit?std::max(1.,dur/7):1;
 const int sh=p[Shell],m=p[Motion];
 constexpr double ratios[]={2,1.5,2.5,1,3,2},levels[]={1.2,1.12,1.04,1.1,.81,1.3},falls[]={.59,.32,.94,.52},rootsHz[]={1.8,2.4,1.28,2.17};
 constexpr int counts[]={9,7,5,11};
 double mixGain=1,decayRate=0;
 auto mix=[&](int i,double y,double pan){if(decayRate>0)y*=exp(-i*decayRate);L[i]+=float(y*mixGain*(1-pan));R[i]+=float(y*mixGain*(1+pan));};
 auto variation=[&](int k){return p[Dice+k]*.001;};
 const bool metal=plate||p[hit?HitMetal:RiseMetal]!=0;
 if(!isolated){
 // Overlapping pitched cavities. Each has a separate pressure curve, pan and decay.
 auto bubble=[&](double start,double life,double base,double vol,double pan,int shape){
   double ph=rd()*.35+variation(0)*tau,warp=1.2+rd()*2.5,ratio=ratios[m]; int k=int(round(start*SR)),len=int(round(life*SR));
   double index=.17+rd()*.62+bite*.58;
   if(vol==0)return;
   if(highQuality){
    const int frames=std::min(len,N-k);
    hd::Down down;
    for(int j=0;j<frames+hd::radius;++j){
     hd::Frame high{};
     if(j<frames)for(int q=0;q<4;q++){
      const double u=(j+.25*q)/len,a=u*(2-u),z=shape==5?1-u:a;
      double glide=shape==1?.62+.86*exp(-u*16)+1.85*a*a:shape==3?1.18+.53*sin(tau*(u-.25))+.77*u:shape==4?.94+.62*a:.63+warp*z;
      const double step=tau*base*glide/(4*SR);
      if(!j&&!q)ph+=3*step;
      ph+=step;
      double y=sin(ph+index*(1-u)*sin(ph*ratio))+.21*sin(ph*2.013+1.6*z);
      double env=shape==5?.37*pow(sin(pi*u),1.4):(1-exp(-u*46))*(1-u)*(1-u)*exp(-u*.93);
      high[q]=y*env;
     }
     double sample=down.push(j,high);
     if(j>=hd::radius&&k+j-hd::radius>=0)mix(k+j-hd::radius,sample*vol,pan);
    }
    return;
   }
   for(int j=0;j<len&&k+j<N;j++){
     double u=double(j)/len,a=u*(2-u),z=shape==5?1-u:a;
     double glide=shape==1?.62+.86*exp(-u*16)+1.85*a*a:shape==3?1.18+.53*sin(tau*(u-.25))+.77*u:shape==4?.94+.62*a:.63+warp*z;
     ph+=tau*base*glide/SR;
     double y=sin(ph+index*(1-u)*sin(ph*ratio))+.21*sin(ph*2.013+1.6*z);
     double env=shape==5?0.37*pow(sin(pi*u),1.4):(1-exp(-u*46))*(1-u)*(1-u)*exp(-u*.93);
     if(k+j>=0)mix(k+j,y*env*vol,pan);
   }
 };
 double at=hit?.069:.002,seq=0;
 while(at<dur-.003){
   double u=at/dur,intensity=hit?exp(-at/((.62+size*1.14)*stretch)):u;
   if(hit&&intensity<.012)break;
   double rate=(1.9+dense*6)*(hit?.7+1.9*intensity:.65+2.7*u*u);
   double period=m==2?beat/(u>.69&&!hit?3:1.5):(.72+.62*rd())/rate;
   double base=f*(1+.29*variation(0))*(1.55+rd()*1.35)*pow(2,(hit?.38+intensity*.93:u*(.9+pitch*1.65))+(m==0?.52:m==4?.34:0));
   double life=(.085+.15*rd())*(m==4?.45:m==5?1.5:1)*(hit?.98:1.28-.7*u);
   double vol=bub*(.65+.65*rd())*(hit?1.19*intensity:.46+.59*u)*levels[m];
   double pan=(m==3?sin(seq*1.6):rnd())*.64;
   bubble(at,life,base,vol,pan,m);
   if(m==5)bubble(at+life*.59,life*.55,base*.69,vol*.96,-pan,0);
   if(m==1||m==2)bubble(at+period*.46,life*.77,base*.71,vol*.85,-pan,m);
   if(m==4||m==2)for(int k=1;k<=(m==4?4:1);k++){double d=life*(.6+rd()*.45),fr=base*(.72+rd()*1.24);bubble(at+period*k/(m==4?5:3),d,fr,vol*.66,rnd()*.7,m);}
   at+=period;seq++;
 }
 // Keep the original PRNG sequence for the air, FM and drum layers.
 modBubbles(out,config,f,bub,hit);
 // Dark wavetable undertone, accelerating filter and stereo air jets.
 double ph=variation(2)*2048,lo=0,band=0,pulse=0,n1=0,n2=0,n3=0,n4=0,soft=0,jetA=0,jetB=0;
 hd::Down fmDown;
 AirSweep sweep(p,hit);
 if(metal)sweep.mode=0;
 rd(); const double speed=.7+rd()*.7;
 for(int i=0;i<N;i++){
   double t=i/SR,u=double(i)/N,v=hit?exp(-t/(.26+size*.45)):u;
   double body=0,wig=0;
   if(fm>0||sweep.mode==1){
   double lift=hit?1.4*v:pow(u,1.5)*(.9+pitch*1.8);
   pulse+=tau*(1.4+v*v*(6+dense*12))*speed/SR;
   wig=sin(pulse+.9*sin(pulse*.49));double slope=.5+.5*wig;
   double hz=f*pow(2,lift*.75+.026*wig);
   double blend=slope*.67+.33*v;
   double cutoff=(290+v*v*(2150+2150*pitch))*(.54+1.01*slope);
   double amp=hit?exp(-t/((.22+size*.47)*sqrt(stretch))):(.12+.76*pow(u,1.25));
   if(highQuality){
    if(fm>0){
     hd::Frame frame{};
     const double g=2*sin(pi*std::min(7200.,cutoff)/(4*SR)),step=2048*hz/(4*SR);
     if(!i)ph+=3*step;
     for(auto& y:frame){
      ph+=step;
      double osc=blend<.5?wavSample(w0,ph)*(1-2*blend)+wavSample(w1,ph)*(2*blend):wavSample(w1,ph)*(2-2*blend)+wavSample(w2,ph)*(2*blend-1);
      lo+=g*band;band+=g*(osc-lo-(.86-.43*bite)*band);
      y=fm*(.31+.31*slope)*amp*tanh(band*(.9+1.5*bite));
     }
     double y=fmDown.push(i,frame);
     if(i>=hd::radius){int j=i-hd::radius;
      y*=hit?1.:(1-exp(-j/SR/.16))*(.49+.51*j/double(N));
      L[j]+=float(y);R[j]+=float(y);
     }
    }
   }else if(fm>0){
    ph+=2048*hz/SR;
    double osc=blend<.5?wavSample(w0,ph)*(1-2*blend)+wavSample(w1,ph)*(2*blend):wavSample(w1,ph)*(2-2*blend)+wavSample(w2,ph)*(2*blend-1);
    double g=2*sin(pi*std::min(7200.,cutoff)/SR);
    lo+=g*band;band+=g*(osc-lo-(.86-.43*bite)*band);
    body=fm*(.31+.31*slope)*amp*tanh(band*(.9+1.5*bite));
   }
   }
   double x=rnd(),y=rnd(),hp=.09+.44*v*v+.13*variation(1),lp=.18+.69*v;
   if(sweep.mode!=1){
    if(sweep.mode!=0&&hiss>0){
     sweep.process(u,x,y);
     const double env=hiss*(hit?.98*exp(-t/(.16+.31*size))+.14*exp(-t/1.1):.085+.93*u*u);
     L[i]+=body+env*x;R[i]+=body+env*y;
    }else{L[i]+=body;R[i]+=body;}
   }else{
   n1+=hp*(x-n1);n2+=hp*(y-n2);n3+=lp*(x-n1-n3);n4+=lp*(y-n2-n4);
   soft+=.036*((x+y)*.5-soft);
   double air=hiss*(hit?.74*exp(-t/(.11+.22*size))+.14*exp(-t/1.1):(.052+.97*pow(u,2.25))*(.85+.15*wig));
   double mid=body+air*soft*(hit?1.6:.93);
   double hj=.28+.38*v;
   jetA+=hj*(x-jetA);jetB+=hj*(y-jetB);
   double wind=hiss*(hit?.17*exp(-t/.16):(.095+.62*pow(u,1.58))*(.95+.05*wig));
   L[i]+=wind*(x-jetA);R[i]+=wind*(y-jetB);
   L[i]+=mid+air*(n3*.8+n4*.29);R[i]+=mid+air*(n4*.8+n3*.29);
   }
   if(!hit){
    double a=(1-exp(-t/.16))*(.49+.51*u);
    L[i]*=a;R[i]*=a;
   }
 }
 if(highQuality&&fm>0)for(int i=N;i<N+hd::radius;i++){
  int j=i-hd::radius;double y=fmDown.push(i,{});
  if(j>=0){
   y*=hit?1.:(1-exp(-j/SR/.16))*(.49+.51*j/double(N));
   L[j]+=float(y);R[j]+=float(y);
  }
 }
 }
 if(plate)bronze(out,p,.85*scale(1),hit);
 else if(metal)cymbal(out,p,hiss,hit);
 // Ensemble drumheads and stone/metal debris. The sub is added dry after the room.
 if(hit&&!isolated&&scale(3)>0){
  mixGain=scale(3);
  decayRate=54.*pow(p[DrumDamp]*.01,2)/SR;
  if(p[DrumVoice]>0){
   if(mixGain>0)shortDrum(p,N,f,mix);
  }else{
  s^=uint32_t(p[Dice+3])*2654435761u;
  const int count=counts[sh];double fall=falls[sh]*(.5+size*.83);
  for(int k=0;k<count;k++){
   int start=k==0?0:round((.002+pow(rd(),2)*.048)*(size+.52)*SR);
   double pan=k==0?0:rnd()*.69, root=f*rootsHz[sh]*(k==0?1:.74+.69*rd());
   double gain=(k==0?.97:.47/sqrt(count))*(.5+.65*punch),pf=rd()*.7;
   double len=fall*(.55+rd()*.84);
   for(int i=start;i<N&&i<start+len*5*SR;i++){
    double t=(i-start)/SR;
    double a=tau*root*(t+.042*(1-exp(-t/.031))+.0048*(1-exp(-t/.0017)));
    double y=sin(a+pf)*exp(-t/len)+.53*sin(a*1.596+.8)*exp(-t/(len*.43))+.34*sin(a*2.186)*exp(-t/(len*.25))+.18*sin(a*3.35)*exp(-t/(len*.19));
    mix(i,tanh(y*1.35)*gain*(1-exp(-t*3300)),pan);
   }
  }
  for(int k=0;k<23;k++){
   int start=k==0?0:round((.001+pow(rd(),3)*(sh==1?.26:.13))*SR);
   double pan=rnd()*.73,fr=(270+4400*pow(rd(),2))*(sh==3?1.26:.85);
   double d=(.019+.087*rd())*(sh==3?3.6:sh==1?.53:1.15),s=0;
   double gain=punch*(sh==3?.149:.114)*(.5+rd());
   for(int i=start;i<N&&i<start+SR*d*6;i++){
    double t=(i-start)/SR;
    s+=.46*(rnd()-s);
    mix(i,gain*(sin(tau*fr*(t+.00062*(1-exp(-630*t))))+.89*s)*exp(-t/d)*(1-exp(-t*3400)),pan);
   }
  }
  double lp=0,low=0;
  for(int i=0;i<std::min(N,96000);i++){
   double t=i/SR;
   lp+=.52*(rnd()-lp);low+=.063*(lp-low);
   double crack=(lp-low)*exp(-t/(.022+.033*size))+low*2.2*exp(-t/(.15+size*.18));
   mix(i,punch*crack*(1-exp(-t*4200))*1.78,0);
  }
 }
 }
 // Eight decorrelated, damped feedback paths with a Householder reflection.
 if(hit&&config.sample&&scale(5)>0){
  const auto& a=config.sample->sound;
  double speedSample=pow(2,variation(5)*.6);
  for(int i=0;i<N;i++){
   double pos=i*speedSample;int j=int(pos);
   if(j+1>=a.length())break;
   double env=scale(5)*clip((a.length()-pos)/160.);
   L[i]+=float(std::lerp(a.l[j],a.l[j+1],pos-j)*env);
   R[i]+=float(std::lerp(a.r[j],a.r[j+1],pos-j)*env);
  }
 }
 Cinema cinema(p,hit);
 constexpr double times[]={.0297,.0353,.0411,.0439,.0517,.0593,.0671,.0739};
 std::vector<float> delays[8];double ret[8],buf[8]{},bass[8]{};
 if(!p[SpaceMode]&&room)for(int k=0;k<8;k++){
  delays[k].resize(size_t(round(SR*times[k]*(.62+size*.85))));
  ret[k]=pow(.001,delays[k].size()/SR/(.46+room*(hit?6.6*sqrt(stretch):3.5)));
 }
 int dt=int(round(beat*SR));std::vector<float> dl(echo?dt:0),dr(echo?dt:0);
 const int extra=exporting?extraFrames(config,hit):0;
 const int total=N+extra;
 if(extra){L.resize(total,0);R.resize(total,0);}
 double dc=0,sideLo=0,sp=0,peak=0;
 double lowL=0,lowR=0;
 const int engine=p[Character];
 for(int i=0;i<total;i++){
  double t=i/SR,l=L[i],r=R[i];
  if(extra){const double dry=clip((N-i-1)/240.);l*=dry;r*=dry;}
  if(echo){
   int j=i%dt;double el=dl[j],er=dr[j];
   dl[j]=float(r+er*.37);dr[j]=float(l+el*.37);
   l+=echo*el;r+=echo*er;
  }
  double a=l,b=r;
  if(p[SpaceMode])cinema.process(a,b);
  else if(room){
  double sum=0;
  for(int k=0;k<8;k++){
   auto& b=delays[k];double val=b[i%b.size()];
   bass[k]+=.018*(val-bass[k]);buf[k]+=(.31+.25*bite)*(val-.68*bass[k]-buf[k]);sum+=buf[k];
  }
  for(int k=0;k<8;k++){
   auto& b=delays[k];b[i%b.size()]=float((k%2?l:r)*(k&2?-.48:.48)+ret[k]*(buf[k]-.25*sum));
  }
  a=l+room*(buf[0]+buf[3]-buf[4]+buf[6]);b=r+room*(buf[1]-buf[2]+buf[5]+buf[7]);
  }
  double mid=(a+b)*.5,side=(a-b)*.5;
  if(hit&&sub>0&&i<N){
   sp+=tau*f*(1+(2.18+variation(4))*exp(-t/.034)+.22*exp(-t/.19))/SR;
   mid+=(extra?clip((N-i-1)/240.):1.)*sub*1.6*(sin(sp)+.16*sin(sp*2))*exp(-t/(.24+size*.68))*(1-exp(-t*380));
  }
  dc+=.00265*(mid-dc);sideLo+=.022*(side-sideLo);
  mid-=dc;side=(side-sideLo)*width*1.05;
  if(highQuality){L[i]=float(mid);R[i]=float(side);continue;}
  double fade=metal?clip(i/12.)*clip((N-i-1)/12.):clip(i/(hit?12.:300.))*clip((N-i-1)/(SR*(hit?std::min(.38,dur*.32):std::min(.008,dur*.03))));
  if(extra){
   // Fade the dry signal into the running feedback paths before the bar line.
   fade=clip(i/(hit||metal?12.:300.))*clip((total-i-1)/2400.);
  }
  // Core passes the original bus. Feral excites upper partials, Abyss damps
  // the top end and emphasises the body. No edits to the underlying patch.
  if(engine){
   const double alpha=engine==1?.24:.155;
   lowL+=alpha*(mid-lowL);lowR+=alpha*(side-lowR);
   if(engine==1){
    mid+=.66*tanh(2.4*(mid-lowL))+.31*mid;
    side+=.58*tanh(2.4*(side-lowR));
   }else{
    mid=lowL*1.52+mid*.28;
    side=lowR*1.38+side*.36;
   }
  }
  double drive=hit?.37+.16*bite:.59+.33*bite;
  L[i]=float(tanh((mid+side)*drive)*fade);R[i]=float(tanh((mid-side)*drive)*fade);
  peak=std::max({peak,abs(double(L[i])),abs(double(R[i]))});
 }
 if(highQuality){
  peak=hd::finish(out,engine,hit?.37+.16*bite:.59+.33*bite,[&](int i){
  double fade=metal?clip(i/12.)*clip((N-i-1)/12.):clip(i/(hit?12.:300.))*clip((N-i-1)/(SR*(hit?std::min(.38,dur*.32):std::min(.008,dur*.03))));
  if(extra){
   // Fade the dry signal into the running feedback paths before the bar line.
   fade=clip(i/(hit||metal?12.:300.))*clip((total-i-1)/2400.);
  }
   return fade;
  });
 }
 if(plate){
  peak=0;
  for(auto* channel:{&L,&R}){
   // Run in opposite directions on the rendered buffers for zero phase.
   MetalLowPass first(.70710678),second(.70710678);
   for(auto& x:*channel)x=float(first.tick(x));
   for(int i=total-1;i>=0;i--){
    auto& x=(*channel)[i];
    x=float(second.tick(x)*clip((total-i-1)/16.)*clip(i/16.));
    peak=std::max(peak,abs(double(x)));
   }
  }
 }
 double gain=std::min({12.,(hit?.60:.48)/std::max(1e-5,peak),crestGain(out,hit)});
 const int k=Curve+(hit?3:0);
 for(int i=0;i<total;i++){
   const double x=std::min(2.,2.*i/(N-1));
   int pos=std::min(1,int(x));
   double level=gain*.01*std::lerp(double(p[k+pos]),double(p[k+pos+1]),x-pos);
   L[i]*=float(level);R[i]*=float(level);
 }
 if(hit&&p[ReverseHit]){std::reverse(L.begin(),L.end());std::reverse(R.begin(),R.end());}
 if(!hit&&p[Cut]){
  int edge=std::max(0,N-gapSamples(config));
  for(int i=std::max(0,edge-240);i<total;i++){
   float fade=float(clip((edge-i-1)/240.));L[i]*=fade;R[i]*=fade;
  }
 }
 return out;
}
}
