#pragma once
#include "Plugin.h"
namespace undertow {
using Locks=std::bitset<Count>;
inline Locks parameterGroup(int id){
 Locks bits;
 if(id<0||id>=Count)return bits;
 bits.set(id);
 if(id==Shell||id==DrumVoice){bits.set(Shell);bits.set(DrumVoice);}
 if(airId(id)==Noise)bits.set(id==Noise?RiseMetal:HitMetal);
 return bits;
}
inline Locks groupMask(int group){
 Locks bits;
 auto add=[&](std::initializer_list<int> ids){for(auto i:ids)bits.set(i);};
 switch(group){
  case 0:add({Root});break;
  case 1:add({Rise,Tail,Cut,ReverseHit});break;
  case 2:add({Shell,DrumVoice,Strike,Size,DrumDamp,Bite,Root,Seed,Dice+3,Level+3});break;
  case 3:add({Bubbles,HitBubbles,Motion,Density,Pitch,Bite,Root,Seed,Dice,Level});
    for(int i=BubbleMode;i<HitBubbles;i++)bits.set(i);break;
  case 4:add({Air,HitAir,RiseMetal,HitMetal,Seed,Dice+1,Level+1,Size,Bite});
    for(int i=Noise;i<Character;i++)bits.set(i);for(int i=RiseFamily;i<Playback;i++)bits.set(i);break;
  case 5:add({FM,Source,Density,Pitch,Bite,Seed,Dice+2,Level+2,Root});break;
  case 6:add({Sub,Root,Size,Dice+4,Level+4});break;
  case 7:add({Room,Echo,Width,Character,ReleaseFX,SpaceMode,PreDelay,SpaceDecay,SpaceDamp,SpaceDepth,SpaceDuck,Slam});break;
  case 8:add({Level+5,Dice+5});break;
 }
 return bits;
}
inline const StringArray lockNames{"Key","Lengths and Direction","Drums","Bubbles","Air","FM","Sub","Space and Engine","Sample"};
inline const StringArray amounts{"Gentle","Normal","Wild"};
inline Locks effectiveLocks(const Options& o){
 Locks bits=o.locked;for(int j=0;j<9;j++)if(o.groups[j])bits|=groupMask(j);
 return bits;
}
inline const StringArray lockSections{"Global","Tone and FX","Mixer Levels","Mute and Solo","Layer Variations","Volume Curves","Riser Bubbles","Impact Bubbles","Riser Air","Impact Air","Drums","Reverse Cymbals","Hit Cymbals"};
inline int lockSection(int id){
 if(id>=SpaceMode&&id<Count)return 1;
 if(id>=RiseFamily&&id<Playback)return id>=HitFamily?12:11;
 if(id==DrumVoice||id==Shell||id==DrumDamp||id==Strike)return 10;
 if(id==HitAir||id==HitMetal||(id>=HitNoise&&id<Character))return 9;
 if(id==Air||id==RiseMetal||(id>=Noise&&id<HitNoise))return 8;
 if(id>=ImpactMode&&id<=HitBubbles)return 7;
 if(id==Motion||id==Bubbles||(id>=BubbleMode&&id<ImpactMode))return 6;
 if(id>=Curve&&id<Gain)return 5;
 if(id>=Dice&&id<Curve)return 4;
 if(id>=Mute&&id<Dice)return 3;
 if(id>=Level&&id<Mute)return 2;
 if(id==Source||(id>=FM&&id<Level)||id==ReleaseFX||id==RenderQuality)return 1;
 return 0;
}
// Unpack only the groups affected by a manual exception. Preserve all other locks.
inline bool toggleLocks(Options& o,Locks bits){
 auto old=effectiveLocks(o);
 if((old&bits).none()){o.locked|=bits;return true;}
 for(int j=0;j<9;j++)if(o.groups[j]&&(groupMask(j)&bits).any()){
  o.locked|=groupMask(j);o.groups.reset(j);
 }
 o.locked&=~bits;return false;
}
inline void randomise(Synth& synth,Random& rng,int layer=-1){
 auto snap=synth.capture();auto& p=snap.sound.p;const auto& opt=snap.options;
 int strength=opt.strength;auto locked=effectiveLocks(opt);
 auto pick=[&](int a,int b){return a+rng.nextInt(b-a+1);};
 auto change=[&](int id,int v){if(!locked[id])p[id]=v;};
 auto spread=[&](int id,int min=0,int max=100){
  int radius=strength==0?9:strength==1?24:60;
  change(id,std::clamp(p[id]+pick(-radius,radius),min,max));
 };
 if(layer<0||(layer==1&&!locked[Dice+1])){
  for(int side:{RiseFamily,HitFamily})if(p[side]){
   spread(side+3);spread(side+4);
   if(strength)change(side+p[side],pick(0,p[side]==1?5:3));
  }
 }
 if(layer>=0){
  if(!locked[Dice+layer]){
   change(Dice+layer,pick(1,999));
   if(layer==0){spread(Density);spread(Pitch);for(int d:{0,bankWidth})if(p[BubbleMode+d]>=2){spread(RateCurve+d,-90,90);spread(PitchDepth+d,1,42);}}
   if(layer==1)for(int d:{0,airWidth}){spread(Flutter+d);spread(Resonance+d,0,85);}
   if(layer==2)spread(FM);
   if(layer==3){spread(Strike);spread(DrumDamp,0,85);}
  }
 }else{
  // Tonal and rhythmic constraints are opt-in. Never roll master gain,
  // trigger, mutes, solos, user files or master automation.
  if(opt.includeTiming){
   change(Root,pick(0,11));change(Rise,pick(2,5));change(Tail,pick(1,4));
  }
  change(Seed,pick(1,999999));
  for(int j=0;j<5;j++)change(Dice+j,pick(1,999));
  for(int id:{Bubbles,Air,HitBubbles,HitAir,FM,Sub,Strike})
   if(p[id]>0||strength==2)spread(id,p[id]>0?12:0,100);
  for(int id:{Density,Pitch,Bite,Size,Width})spread(id);
  spread(Room,0,82);spread(Echo,0,48);spread(DrumDamp,0,82);
  if(strength>0){
   if(p[FM])change(Source,pick(0,sourceNames.size()-1));
   if(p[Bubbles]||p[HitBubbles])change(Motion,pick(0,5));
   if(p[Level+3]||strength==2){
    int drum=pick(0,9);
    change(DrumVoice,std::max(0,drum-3));if(drum<4)change(Shell,drum);
    if(strength==2&&!p[Level+3])change(Level+3,80);
   }
   for(int d:{0,bankWidth}){
    if(strength==2)change(BubbleMode+d,pick(1,3));
    if(p[BubbleMode+d]>=2){
     spread(RateCurve+d,-80,80);spread(PitchDepth+d,4,36);
     change(RateStart+d,d?pick(75,330):pick(4,43));change(RateEnd+d,d?pick(4,43):pick(75,330));
     spread(PitchLift+d,-24,36);spread(WetEnd+d,0,68);
    }
   }
  }
  for(int d:{0,airWidth}){
   if(p[Noise+d]==0)continue;
   if(strength>0&&!p[d?HitMetal:RiseMetal])change(Noise+d,pick(1,6));
   spread(AirCurve+d,-85,85);spread(Flutter+d);spread(Resonance+d,0,82);
   for(int id:{FreqA+d,FreqB+d}){
    double span=strength==0?.18:strength==1?.7:1.55;
    change(id,std::clamp(int(round(p[id]*exp2((rng.nextDouble()*2-1)*span))),80,16000));
   }
  }
 }
 for(int i=0;i<Count;i++)if(!locked[i]&&p[i]!=synth.value(i))synth.set(i,p[i]);
}
struct History {
 std::vector<Snapshot> past,future;unsigned epoch=0;
 void sync(Synth& s){if(epoch!=s.revision.load()){epoch=s.revision.load();past.clear();future.clear();}}
 void changed(Synth& s,const Snapshot& old){
  sync(s);if(old==s.capture())return;
  if(past.size()>=24)past.erase(past.begin());
  past.push_back(old);future.clear();
 }
 void move(Synth& s,bool redo){
  sync(s);auto& from=redo?future:past;auto& to=redo?past:future;
  if(from.empty())return;
  to.push_back(s.capture());s.restore(from.back());from.pop_back();
 }
};
struct Edit {
 Synth& s;History& history;Snapshot before;
 Edit(Synth& proc,History& h):s(proc),history(h),before(s.capture()){}
 ~Edit(){history.changed(s,before);}
};
inline void selectSide(Synth& s,bool b,bool copyOnly=false){
 auto snap=s.capture();auto& opt=snap.options;
 if(copyOnly){opt.other=std::make_shared<Sound>(snap.sound);s.editOptions(opt);return;}
 if(opt.b==b)return;
 auto previous=std::make_shared<Sound>(snap.sound);
 if(opt.other)snap.sound=*opt.other;
 opt.other=previous;opt.b=b;s.restore(snap);
}
}
