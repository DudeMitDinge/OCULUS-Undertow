#include "Tools.h"
#include <juce_audio_formats/juce_audio_formats.h>
namespace undertow {
Synth::Synth():AudioProcessor(BusesProperties().withOutput("Stereo",AudioChannelSet::stereo(),true)),Thread("Undertow Render"){
 const StringArray names{"Source","Motion","Shell","Key","Riser Bars","Impact Bars","Seed","Bubbles","Air","FM","Density","Pitch","Bite","Strike","Sub","Size","Room","Echo","Width"};
 const StringArray groups{"Level","Mute","Solo","Variation","Curve"};
 Patch def=program(firstBasic);
 for(int i=0;i<Count;i++){
  String name;StringArray list;int mod=localId(i);
  if(i<Level)name=names[i];
  else if(i<Curve)name=layers[(i-Level)%6]+" "+groups[(i-Level)/6];
  else if(i<Gain)name=String(i<Curve+3?"Rise":"Hit")+" Point "+String(1+(i-Curve)%3);
  else if(i==SpaceMode){name="Space Model";list=StringArray{"Classic","Scoring Stage","Hangar","Cathedral"};}
  else if(i>SpaceMode)name=StringArray{"Pre-Delay ms","Space Decay","Space Damping","Space Depth","Space Duck","Impact Slam"}[i-PreDelay];
  else if(i==RenderQuality){name="Synthesis Quality";list=StringArray{"Classic","HD 4x"};}
  else if(i==Playback){name="Playback Quality";list=qualityNames;}
  else if(i>=RiseFamily){
   int sub=i-familyId(i>=HitFamily);
   name=String(i>=HitFamily?"Hit ":"Rise ")+StringArray{"Type","Crash Model","Splash Model","Cymbal Tone","Cymbal Decay","Cymbal Layer"}[sub];
   if(sub==0)list=i>=HitFamily?hitTypes:riseTypes;
   if(sub==1)list=crashTypes;
   if(sub==2)list=splashTypes;
   if(sub==5)list=StringArray{"Off","On"};
  }
  else if(i==ReverseHit){name="Reverse Impact";list=StringArray{"Off","On"};}
  else if(i==Cut){name="Riser Cut";list=cutNames;}
  else if(i==ReleaseFX){name="Export Tail";list=tails;}
  else if(i==DrumVoice){name="Impact Model";list=drumVoices;}
  else if(i==DrumDamp)name="Impact Damping";
  else if(i==Character){name="Engine";list=characters;}
  else if(i==RiseMetal||i==HitMetal){name=i==RiseMetal?"Riser Cymbal":"Impact Cymbal";list=StringArray{"Noise","Crash"};}
  else if(i>=Noise){
   const char* labels[]={"Noise","Filter Start Hz","Filter End Hz","Resonance","Sweep","Flutter Start Hz","Flutter End Hz","Flutter Depth"};
   name=String(i>=HitNoise?"Hit ":"Rise ")+labels[airId(i)-Noise];
   if(airId(i)==Noise)list=noises;
  }
  else if(i>=HitBubbles)name=i==HitBubbles?"Hit Bubble Mix":"Hit Air Mix";
  else if(i>=BubbleMode){
   static const char* modLabels[]={"Riser Bubbles","LFO 1 Shape","LFO 1 Start Hz","LFO 1 End Hz","LFO 1 Depth st","LFO 2 Curve","LFO 2 Length","LFO 2 Pitch st","Bubble Wet Start","Bubble Wet End","Bubble Feedback Start","Bubble Feedback End","Bubble Delay","Bubble Transpose","LFO 1 Smooth"};
   name=modLabels[mod-BubbleMode];
   if(i>=ImpactMode)name=i==ImpactMode?String("Impact Bubbles"):"Hit "+name;
   if(mod==BubbleMode)list=modes;
   if(mod==PitchShape)list=shapes;
   if(mod==Period)list=spans;
   if(mod==PingTime)list=pingTimes;
  }
  else name=i==Gain?"Gain":"Trigger";
  ParameterID id{"ut"+String(i),1};
  if(i==Source)list=sourceNames;
  if(i==Motion)list=motionNames;
  if(i==Shell)list=shellNames;
  if(i==Root)list=keys;
  if(i==Rise||i==Tail)list=lengths;
  if(i>=Mute&&i<Dice)list=StringArray{"Off","On"};
  if(i==Gate)list=StringArray{"One Shot","Gate"};
  if(list.size())params[i]=new AudioParameterChoice(id,name,list,def[i]);
  else if(mod==RateStart||mod==RateEnd)params[i]=new AudioParameterInt(id,name,1,640,def[i],
     AudioParameterIntAttributes().withStringFromValueFunction([](int v,int){return String(.1*v,1)+" Hz";})
      .withValueFromStringFunction([](const String& v){return int(round(10*v.replaceCharacter(',', '.').getDoubleValue()));}));
  else if(airId(i)==AirRateA||airId(i)==AirRateB)params[i]=new AudioParameterInt(id,name,1,640,def[i],
     AudioParameterIntAttributes().withStringFromValueFunction([](int v,int){return String(.1*v,1)+" Hz";})
      .withValueFromStringFunction([](const String& v){return int(round(10*v.replaceCharacter(',', '.').getDoubleValue()));}));
  else if(i==DrumDamp||i>=RiseFamily)params[i]=new AudioParameterInt(id,name,0,100,def[i]);
  else if(i>=Noise)params[i]=new AudioParameterInt(id,name,noiseMin[airId(i)-Noise],noiseMax[airId(i)-Noise],def[i]);
  else if(i>=HitBubbles)params[i]=new AudioParameterInt(id,name,0,100,def[i]);
  else if(i>=BubbleMode)params[i]=new AudioParameterInt(id,name,lowMod[mod-BubbleMode],highMod[mod-BubbleMode],def[i]);
  else params[i]=new AudioParameterInt(id,name,i==Seed?1:i==Gain?-60:0,
   i==Seed?999999:i==Gain?12:i>=Dice&&i<Curve?999:i>=Level&&i<Mute?150:100,def[i]);
  addParameter(params[i]);
 }
 rebuild(settings());startThread();
}
Synth::~Synth(){exportPool.removeAllJobs(true,-1);stopThread(-1);}
Setup Synth::settings()const{
 Setup s;s.bpm=tempo.load();s.beats=beats.load();s.sample=sample.load();
 for(int i=0;i<Count;i++)if(i!=Gain&&i!=Gate)s.p[i]=value(i);
 return s;
}
void Synth::set(int i,int v,bool gesture){
 auto* a=params[i];if(gesture)a->beginChangeGesture();
 a->setValueNotifyingHost(a->convertTo0to1(float(v)));
 if(gesture)a->endChangeGesture();
}
void Synth::syncAUProgram(){
 #if JUCE_MAC
 // AUBase starts with an unnamed preset (-1). JUCE publishes the active
 // factory program to the host when it receives a program change.
 if(wrapperType==wrapperType_AudioUnit){
  const int programIndex=getCurrentProgram();
  if(lastAUProgram.exchange(programIndex)!=programIndex)
   updateHostDisplay(ChangeDetails().withProgramChanged(true));
 }
 #endif
}
void Synth::setCurrentProgram(int n){
 if(n<0||n>=programCount)return;
 bool reset=n>=firstBasic||current.load()>=firstBasic;
 current=n;auto p=program(n);auto mask=effectiveLocks(*options.load());
 auto apply=[&](int i){if(!mask[i])set(i,p[i],false);};
 if(!reset){apply(DrumVoice);apply(DrumDamp);}
 if(reset){
  for(int i=BubbleMode;i<Count;i++)if(i!=RenderQuality)apply(i);
  if(n>=firstBasic&&sample.load())p[Level+5]=0;
 }
 for(int i=0;i<Gain;i++)if(i!=Root)apply(i);
 apply(HitBubbles);apply(HitAir);
 syncAUProgram();
}
bool Synth::importWave(File file){
 WavAudioFormat format;
 auto stream=file.createInputStream();if(!stream)return false;
 std::unique_ptr<AudioFormatReader> reader(format.createReaderFor(stream.release(),true));
 if(!reader||reader->sampleRate<8000||reader->sampleRate>384000||reader->lengthInSamples<2||reader->numChannels<1||reader->numChannels>2)return false;
 auto a=std::make_shared<Imported>();a->name=file.getFileName();
 int n=int(std::min<int64_t>(reader->lengthInSamples,int64_t(reader->sampleRate*30)));
 AudioBuffer<float> data(2,n);
 if(!reader->read(&data,0,n,0,true,true))return false;
 auto& x=a->sound;
 for(int i=0;i<round(n*SR/reader->sampleRate);i++){
  double pos=i*reader->sampleRate/SR;int j=int(pos);
  for(int k=0;k<2;k++){
   auto* src=data.getReadPointer(reader->numChannels==1?0:k);
   float y=std::lerp(src[j],src[std::min(n-1,j+1)],float(pos-j));
   if(!std::isfinite(y))return false;
   (k?x.r:x.l).push_back(std::clamp(y,-2.f,2.f));
  }
 }
 sample.store(a);updateHostDisplay(ChangeDetails().withNonParameterStateChanged(true));return true;
}
Snapshot Synth::capture()const{
 Snapshot snap;snap.options=*options.load();auto& x=snap.sound;x.number=current.load();
 for(int i=0;i<Count;i++)x.p[i]=value(i);x.sample=sample.load();return snap;
}
void Synth::editOptions(Options o){
 options.store(std::make_shared<const Options>(std::move(o)));
 updateHostDisplay(ChangeDetails().withNonParameterStateChanged(true));
}
void Synth::restore(const Snapshot& snap,bool gesture){
 const auto& x=snap.sound;current=x.number;
 for(int i=0;i<Count;i++)if(value(i)!=x.p[i])set(i,x.p[i],gesture);
 sample.store(x.sample);options.store(std::make_shared<const Options>(snap.options));
 syncAUProgram();
 if(gesture)updateHostDisplay(ChangeDetails().withNonParameterStateChanged(true));
}
static void writeSound(MemoryOutputStream& out,const Sound& x){
 out.writeInt(x.number);
 for(int v:x.p)out.writeInt(v);
 auto a=x.sample;
 out.writeInt(a?a->sound.length():0);
 if(!a)return;
 out.writeString(a->name);
 for(auto* ch:{&a->sound.l,&a->sound.r})out.write(ch->data(),ch->size()*sizeof(float));
}
void Synth::getStateInformation(MemoryBlock& b){
 auto snap=capture();auto& opt=snap.options;
 MemoryOutputStream out(b,false);out.writeInt(0x55540180);writeSound(out,snap.sound);
 for(int i=0;i<Count;i++)out.writeBool(opt.locked[i]);
 out.writeInt(int(opt.groups.to_ulong()));out.writeInt(opt.strength);out.writeBool(opt.includeTiming);out.writeBool(opt.b);
 out.writeBool(bool(opt.other));if(opt.other)writeSound(out,*opt.other);
}
bool Synth::readState(const void* data,int bytes,Snapshot& snap)const{
 if(!data||bytes<8+BubbleMode*4||bytes>32000000)return false;
 MemoryInputStream in(data,size_t(bytes),false);int stored=0;
 switch(in.readInt()){
  case 0x55540100:stored=BubbleMode;break;
  case 0x55540110:stored=HitBubbles;break;
  case 0x55540120:stored=Character;break;
  case 0x55540130:stored=DrumVoice;break;
  case 0x55540140:stored=ReverseHit;break;
  case 0x55540150:stored=RiseFamily;break;
  case 0x55540160:stored=RenderQuality;break;
  case 0x55540170:stored=SpaceMode;break;
  case 0x55540180:stored=Count;break;
  default:return false;
 }
 snap={};
 auto readSound=[&](Sound& x){
  if(in.getNumBytesRemaining()<4+4*stored)return false;
  x.number=in.readInt();
  if(x.number<0||x.number>=(stored>=DrumVoice?programCount:firstBasic))return false;
  x.p=program(x.number);
  for(int i=0;i<stored;i++){
   int v=in.readInt();auto& limits=params[i]->getNormalisableRange();
   if(v<limits.start||v>limits.end)return false;
   x.p[i]=v;
  }
  if(stored<=HitBubbles){x.p[HitBubbles]=x.p[Bubbles];x.p[HitAir]=x.p[Air];}
  if(stored<RiseFamily&&!in.getNumBytesRemaining())return true;
  if(in.getNumBytesRemaining()<4)return false;
  auto a=std::make_shared<Imported>();
  if(stored<RiseFamily)a->name=in.readString();
  int n=in.readInt();if(n==0&&stored>=RiseFamily)return true;
  if(n<1||n>30*48000)return false;
  if(stored>=RiseFamily)a->name=in.readString();
  if(in.getNumBytesRemaining()<n*8)return false;
  for(auto* ch:{&a->sound.l,&a->sound.r}){
   ch->resize(n);
   if(in.read(ch->data(),n*4)!=n*4)return false;
   for(float v:*ch)if(!std::isfinite(v))return false;
  }
  x.sample=a;return true;
 };
 if(!readSound(snap.sound))return false;
 if(stored>=RiseFamily){
  if(in.getNumBytesRemaining()<stored+11)return false;
  auto& o=snap.options;
  for(int i=0;i<stored;i++)o.locked[i]=in.readBool();
  o.groups=unsigned(in.readInt());o.strength=in.readInt();if(o.strength<0||o.strength>2)return false;
  o.includeTiming=in.readBool();o.b=in.readBool();
  if(in.readBool()){
   auto other=std::make_shared<Sound>();if(!readSound(*other))return false;o.other=other;
  }
 }
 return !in.getNumBytesRemaining();
}
void Synth::setStateInformation(const void* data,int bytes){
 Snapshot snap;if(!readState(data,bytes,snap))return;
 restore(snap,false);++revision;
}
bool Synth::loadPreset(const File& file){
 MemoryBlock data;Snapshot target;
 if(file.getSize()>32000000||!file.loadFileAsData(data)||!readState(data.getData(),int(data.getSize()),target))return false;
 target.options=*options.load();auto mask=effectiveLocks(target.options);
 for(int i=0;i<Count;i++)if(mask[i])target.sound.p[i]=value(i);
 restore(target);return true;
}
bool Synth::savePreset(const File& file){
 MemoryBlock data;auto snap=capture();snap.options={};
 MemoryOutputStream out(data,false);out.writeInt(0x55540180);writeSound(out,snap.sound);
 for(int i=0;i<Count;i++)out.writeBool(false);
 out.writeInt(0);out.writeInt(1);out.writeBool(false);out.writeBool(false);out.writeBool(false);out.flush();
 return file.replaceWithData(data.getData(),data.getSize());
}
void Synth::rebuild(const Setup& s){
 std::scoped_lock lock(buildLock);
 auto previous=bank.load();
 if(previous&&previous->setup==s)return;
 auto fresh=std::make_shared<Bank>();fresh->setup=s;
 for(int k=0;k<2;k++){
  const bool hit=k!=0;
  bool reuse=previous&&renderKey(previous->setup,hit)==renderKey(s,hit);
  fresh->audio[k]=reuse?previous->audio[k]:std::make_shared<Audio>(generate(s,hit));
  int frames=extraFrames(s,hit);
  if(frames)fresh->extended[k]=reuse&&extraFrames(previous->setup,hit)==frames?
    previous->extended[k]:std::make_shared<Audio>(generate(s,hit,true));
 }
 previous.reset();
 if(auto old=bank.exchange(fresh))retired.push_back(old);
 std::erase_if(retired,[](auto& a){return a.use_count()==1;});
}
void Synth::run(){
 while(!threadShouldExit()){
  if(!offline){
   auto state=settings();
   if(bank.load()->setup!=state){wait(35);if(!offline&&!threadShouldExit()&&settings()==state)rebuild(state);}
  }
  wait(12);
 }
}
void Synth::prepareToPlay(double rate,int){
 // Precompute a windowed-sinc table once per host rate. No lookahead
 // delay is needed because the source is already rendered in memory.
 const double cutoff=.938*std::min(1.,rate/SR);
 for(int j=0;j<=phases;++j){
  auto& kernel=sincBank[j];double sum=0;
  for(int k=0;k<taps;++k){
   double t=k-(taps/2-1)-double(j)/phases,u=t*pi/(taps/2);
   double window=.42+.5*cos(u)+.08*cos(2*u);
   double v=window*(t==0?cutoff:sin(pi*t*cutoff)/(pi*t));
   kernel[k]=float(v);sum+=v;
  }
  for(float& w:kernel)w=float(w/sum);
 }
 sr=rate;voices={};playing=-1;preview=-1;
 master.reset(sr,.006);master.setCurrentAndTargetValue(Decibels::decibelsToGain(double(value(Gain)),-60.));
 offline=isNonRealtime();
 syncAUProgram();
}
void Synth::releaseResources(){voices={};preview=-1;playing=-1;offline=false;}
void Synth::processBlock(AudioBuffer<float>& out,MidiBuffer& midi){
 ScopedNoDenormals noDenormals;out.clear();if(out.getNumChannels()<2)return;
 if(auto* clock=getPlayHead())if(auto pos=clock->getPosition()){
  if(auto bpm=pos->getBpm();bpm&&*bpm>=10&&*bpm<=1000)tempo=round(*bpm*10000)/10000.;
  if(auto sig=pos->getTimeSignature();sig&&sig->numerator>0&&sig->denominator>0){
   numerator=sig->numerator;denominator=sig->denominator;beats=4.*sig->numerator/sig->denominator;
  }
 }
 offline=isNonRealtime();
 if(offline){auto s=settings();if(bank.load()->setup!=s)rebuild(s);}
 master.setTargetValue(Decibels::decibelsToGain(double(value(Gain)),-60.));
 auto start=[&](int kind,int key,int ch,float amp){
  Voice* v=nullptr;
  for(auto& old:voices){
   if(!old.data)v=&old;
   else if(old.ch==ch&&old.key==key&&!old.release)old.release=96;
  }
  if(!v)v=&*std::max_element(voices.begin(),voices.end(),[](auto& a,auto& b){return a.cursor<b.cursor;});
  *v={};v->data=bank.load();v->part=kind==1;v->pair=kind==2;v->key=key;v->ch=ch;v->velocity=amp;
  const auto& s=v->data->setup;
  v->step=SR/sr*(tempo.load()/s.bpm)*(s.beats/beats.load());
 };
 int cmd=preview.exchange(-1);
 if(cmd>=0){
  for(auto& v:voices)if(v.data&&v.ch==0)v.release=96;
  if(cmd<3)start(cmd,-1,0,1);
 }
 auto* l=out.getWritePointer(0);auto* r=out.getWritePointer(1);int at=0;
 auto fill=[&](int end){
  for(;at<end;at++){
   double a=0,b=0;
   for(auto& v:voices)if(v.data){
    auto& x=*v.data->audio[v.part];int i=int(v.cursor),j=std::min(i+1,x.length()-1);
    double frac=v.cursor-i,amp=v.velocity*(v.release?v.release/96.:1.);
    const auto& patch=v.data->setup.p;
    const bool studio=patch[Playback]==1||(patch[Playback]==0&&patch[familyId(v.part==1)]);
    if(studio&&sr!=SR){
     auto& weights=sincBank[int(frac*phases+.5)];
     int start=i-(taps/2-1);
     double left=0,right=0;
     for(int k=std::max(0,-start);k<std::min(taps,x.length()-start);k++){
      left+=x.l[start+k]*weights[k];right+=x.r[start+k]*weights[k];
     }
     a+=amp*left;b+=amp*right;
    }else if(frac==0){
     a+=amp*x.l[i];b+=amp*x.r[i];
    }else{
     a+=amp*std::lerp(x.l[i],x.l[j],frac);b+=amp*std::lerp(x.r[i],x.r[j],frac);
    }
    v.cursor+=v.step;
    if(v.release&&!--v.release){v.data.reset();continue;}
    if(v.cursor>=x.length()){
     if(!v.part&&v.pair){v.cursor-=x.length();v.part=1;}else v.data.reset();
    }
   }
   double g=master.getNextValue();
   l[at]=float(std::clamp(a*g,-1.,1.));r[at]=float(std::clamp(b*g,-1.,1.));
  }
 };
 for(auto event:midi){
  fill(std::clamp(event.samplePosition,0,out.getNumSamples()));
  if(event.numBytes>3)continue;
  auto m=event.getMessage();int key=m.getNoteNumber(),ch=m.getChannel();
  if(m.isNoteOn())start(key%12==2?1:key%12==4?2:0,key,ch,m.getFloatVelocity());
  else for(auto& v:voices)if(v.data&&v.ch==ch){
   if(m.isAllSoundOff())v.data.reset();
   else if(m.isAllNotesOff()||(m.isNoteOff()&&key==v.key&&value(Gate)))v.release=96;
  }
 }
 fill(out.getNumSamples());midi.clear();
 int part=-1;for(auto& v:voices)if(v.data){part=v.part;progress=float(v.cursor/v.data->audio[part]->length());}
 playing=part;
}
}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new undertow::Synth;}
