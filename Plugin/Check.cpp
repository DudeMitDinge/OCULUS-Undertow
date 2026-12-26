#include <juce_audio_processors/juce_audio_processors.h>
#include <iostream>
#include <stdexcept>
using namespace juce;
void check(bool ok,String why){if(!ok)throw std::runtime_error(why.toStdString());}
struct Clock:AudioPlayHead{
 double bpm=207;int numerator=4;
 Optional<PositionInfo> getPosition()const override{
  PositionInfo p;p.setBpm(bpm);p.setTimeSignature(TimeSignature{numerator,4});p.setIsPlaying(true);return p;
 }
};
int main(int argc,char** argv){
 try{
  ScopedJuceInitialiser_GUI gui;
  Clock clock;
  AudioPluginFormatManager formats;
 #if JUCE_MAC
  const bool initTest=argc==3&&String(argv[2])=="--init";
  check(argc==2||initTest,"Pass VST3 path or AU identifier and optional --init");
  if(String(argv[1]).startsWith("AudioUnit:"))
   formats.addFormat(std::make_unique<AudioUnitPluginFormat>());
  else
 #else
  check(argc==2,"Pass bundle");
 #endif
   formats.addFormat(std::make_unique<VST3PluginFormat>());
  OwnedArray<PluginDescription> types;formats.getFormat(0)->findAllTypesForFile(types,String(argv[1]));
  check(types.size()==1,"class count");auto& d=*types[0];
  check(d.isInstrument&&d.version=="1.8.1"&&d.name=="OCULUS Undertow","metadata "+d.name+" "+d.version);
  String err;auto fx=formats.createPluginInstance(d,48000,256,err);
  check(fx&&fx->hasEditor()&&fx->acceptsMidi()&&fx->getTotalNumOutputChannels()==2&&fx->getTotalNumInputChannels()==0,"instrument IO "+err);
  fx->setPlayHead(&clock);fx->setNonRealtime(true);fx->prepareToPlay(48000,256);
  auto param=[&](String n)->AudioProcessorParameter*{for(auto* p:fx->getParameters())if(p->getName(64)==n)return p;throw std::runtime_error("parameter "+n.toStdString());};
  auto set=[&](String n,float v){auto* p=param(n);p->beginChangeGesture();p->setValueNotifyingHost(v);p->endChangeGesture();};
  auto block=[&](int size,MidiBuffer& midi){
   AudioBuffer<float> out(2,size);out.clear();fx->processBlock(out,midi);
   for(int ch=0;ch<2;ch++)for(int j=0;j<size;j++)if(!std::isfinite(out.getSample(ch,j))||abs(out.getSample(ch,j))>1.f)throw std::runtime_error("audio range");
   return out;
  };
  auto checkEditor=[&]{
   for(int i=0;i<2;i++){
    std::unique_ptr<AudioProcessorEditor> ui(fx->createEditorAndMakeActive());
    check(ui!=nullptr,"create editor");
    std::cout<<"GUI "<<ui->getWidth()<<"x"<<ui->getHeight()<<std::endl;
    check(ui->getWidth()==1180&&ui->getHeight()==764,"editor size");
    fx->editorBeingDeleted(ui.get());
   }
  };
  MidiBuffer empty;
 #if JUCE_MAC
  // Use fresh instances and the default tempo for a cross-format render.
  if(initTest){
   clock.bpm=120;
   std::cout<<d.pluginFormatName<<" programs="<<fx->getNumPrograms()<<" current="<<fx->getCurrentProgram()
            <<" parameters="<<fx->getParameters().size()<<std::endl;
   check(fx->getNumPrograms()==39&&fx->getCurrentProgram()==36,"Init program");
   check(fx->getParameters().size()>=128,"parameter count");
   block(256,empty);
   std::vector<float> audio;
   double energy=0,stereo=0;
   for(int i=0;i<192;++i){
    MidiBuffer notes;
    if(i==0)notes.addEvent(MidiMessage::noteOn(1,38,(uint8)127),11);
    if(i==2)notes.addEvent(MidiMessage::noteOff(1,38),0);
    auto out=block(256,notes);
    for(int j=0;j<256;++j){
     auto l=out.getSample(0,j),r=out.getSample(1,j);
     if(i==0&&j<11)check(l==0&&r==0,"early onset");
     energy+=l*l+r*r;stereo+=std::abs(l-r);
     audio.push_back(l);audio.push_back(r);
    }
   }
   check(energy>1e-4&&stereo>.05,"stereo impact");
   auto file=File::getCurrentWorkingDirectory().getChildFile(d.pluginFormatName+".f32");
   check(file.replaceWithData(audio.data(),audio.size()*sizeof(float)),"init render");
   std::cout<<d.pluginFormatName<<" Init 48000 Hz 256 frames, D MIDI 38, E="<<energy<<" diff="<<stereo<<std::endl;
   if(d.pluginFormatName=="AudioUnit")checkEditor();
   fx->setCurrentProgram(37);
   check(fx->getCurrentProgram()==37,"select Classic Crash");
   fx->setCurrentProgram(36);
   check(fx->getCurrentProgram()==36,"return to Init");
   fx->releaseResources();
   return 0;
  }
 #endif
  block(256,empty);
  checkEditor();
  check(fx->getNumPrograms()==39,"programs");
  std::cout<<"initial program "<<fx->getCurrentProgram()<<std::endl;
  check(fx->getCurrentProgram()==36&&param("Bubbles")->getValue()==0.f&&param("Sub")->getValue()==0.f,"Init");
  for(int i=36;i<39;i++){fx->setCurrentProgram(i);check(fx->getCurrentProgram()==i,"classic selection");}
  for(int i=1;i<=36;i++){
   fx->setCurrentProgram(i%36);
   check(fx->getCurrentProgram()==i%36,"program "+String(i));
  }
  block(256,empty);
  int pc=0;
  for(auto* p:fx->getParameters())if(pc<128&&p->isAutomatable()){
   auto x=p->getValue(),v=x>.5?0.f:1.f;
   p->setValueNotifyingHost(v);
   check(abs(p->getValue()-v)<.001f,"automation "+p->getName(64));p->setValueNotifyingHost(x);pc++;
  }
  check(pc==128,"parameter count "+String(pc));
  set("Bubbles",.32f);set("Sub Solo",1);set("Gain",.75f);block(256,empty);
  MemoryBlock bytes;fx->getStateInformation(bytes);check(bytes.getSize()>160,"state");
  set("Bubbles",.7f);set("Sub Solo",0);block(256,empty);
  fx->setStateInformation(bytes.getData(),int(bytes.getSize()));block(256,empty);
  check(abs(param("Bubbles")->getValue()-.32f)<.001f&&param("Sub Solo")->getValue()>.99f,"state recall");
  std::cout<<"version=1.8.1 parameters="<<pc<<" programs=39 state=OK"<<std::endl;
  auto take=[&](String label,int key,double bpm,int num,int rate,int bs,int n,int off,bool gate,bool realtime=false,bool silent=false){
   fx->releaseResources();clock.bpm=bpm;clock.numerator=num;
   fx->setNonRealtime(!realtime);fx->prepareToPlay(rate,bs);
   set("Trigger",gate?1.f:0.f);block(bs,empty);
   if(realtime){Thread::sleep(1200);block(bs,empty);}
   std::vector<float> buf;
   double energy=0,stereo=0,tail=0;int last=0;
   for(int i=0;i<n;i+=bs){
    int len=std::min(n-i,bs);MidiBuffer events;
    if(i==0)events.addEvent(MidiMessage::noteOn(1,key,(uint8)127),11);
    if(off>=i&&off<i+len)events.addEvent(MidiMessage::noteOff(1,key),off-i);
    auto x=block(len,events);
    for(int j=0;j<len;j++){
     float a=x.getSample(0,j),b=x.getSample(1,j);buf.push_back(a);buf.push_back(b);
     double y=a*a+b*b;if(i+j<11&&y>0)throw std::runtime_error("early onset");
     if(y>1e-10)last=i+j;
     energy+=y;stereo+=abs(a-b);if(i+j>off+180)tail+=y;
    }
   }
   std::cout<<label<<" E="<<energy<<" end="<<last<<" diff="<<stereo<<std::endl;
   if(label=="gain")check(energy>0&&last<=31&&tail==0,"6 ms gain ramp");else check(silent?energy==0:energy>1e-4,label+" energy");
   if(!silent&&label!="sub")check(stereo>.05,label+" stereo");
   if(!silent)check(gate?tail<1e-7:tail>.001,label+" note off");
   auto file=File::getCurrentWorkingDirectory().getChildFile(label+".f32");
   check(file.replaceWithData(buf.data(),buf.size()*4),"save "+label);return last;
  };
  auto program=[&](int i){fx->setCurrentProgram((i+1)%36);fx->setCurrentProgram(i);};
  program(0);set("Gain",60.f/72);
  for(int i:{0,6,9,33}){
   program(i);int n=int(round(48000*4*240./207));
   int end=take("pair"+String(i),40,207,4,48000,256,2*n+512,301,false);
   check(end>2*n-500&&end<2*n+12,"pair length");
  }
  program(0);set("Riser Bars",2.f/7);set("Impact Bars",2.f/7);
  for(auto bpm:{120,180}){
   int n=int(round(48000*240./bpm));
   auto last=take("tempo"+String(bpm),36,bpm,4,48000,127,n+456,235,false);
   check(last>=n-8&&last<=n+11,"tempo "+String(bpm));
  }
  int last=take("triple",38,120,3,44100,64,67200,115,false);check(last<66162&&last>65100,"3/4");
  take("gate",38,168,4,96000,512,30000,5301,true);
  take("live",38,207,4,48000,128,40000,290,false,true);
  set("Sub Solo",1);take("sub",38,207,4,48000,256,33000,115,false);
  set("Sub Mute",1);take("silence",38,207,4,48000,256,33000,115,false,false,true);
  set("Sub Solo",0);set("Sub Mute",0);set("Gain",0);
  take("gain",38,207,4,48000,256,33000,115,false,false,true);
  set("Gain",60.f/72);set("Riser Bars",1.f);set("Impact Bars",0);
  int end32=take("long",36,300,4,48000,1024,1229000,301,false);
  check(end32>=1228790&&end32<=1228811,"32 bars");
  program(0);
  set("Riser Bars",5.f/7);set("Bubbles Solo",1);set("Room",0);set("Echo",0);
  const int span=int(round(48000*8*240./207))+32;
  set("Riser Bubbles",2.f/3);
  set("LFO 2 Length",5.f/7);
  take("accel",36,207,4,48000,256,span,252,false);
  MemoryBlock lfoState;fx->getStateInformation(lfoState);
  set("LFO 1 Start Hz",239.f/639);set("LFO 1 End Hz",9.f/639);
  take("decel",36,207,4,48000,127,span,252,false);
  fx->setStateInformation(lfoState.getData(),int(lfoState.getSize()));block(256,empty);
  take("restored",36,207,4,48000,512,span,252,false);
  set("Riser Bubbles",1);
  take("hybrid",36,207,4,48000,256,span,252,false);
  set("Riser Bubbles",0);
  take("off",36,207,4,48000,256,span,252,false,false,true);
  program(0);set("Riser Bubbles",2.f/3);
  take("impact",38,207,4,48000,256,222609+32,252,false);
  set("Impact Bubbles",2.f/3);
  take("impactLfo",38,207,4,48000,256,222609+32,252,false);
  set("Impact Bubbles",0);set("Bubbles Solo",1);
  take("impactOff",38,207,4,48000,256,222609+32,252,false,false,true);
  set("Bubbles Solo",0);set("Air Solo",1);
  take("airA",36,207,4,48000,256,222609+32,252,false);
  set("Riser Bubbles",0);
  take("airB",36,207,4,48000,256,222609+32,252,false);
  auto test=[&](String label,int key,bool silent=false){
   take(label,key,207,4,48000,256,222609+32,252,false,false,silent);
  };
  set("Room",0);set("Echo",0);
  set("Hit Noise",4.f/6);set("Hit Air Mix",0);
  StringArray colours{"white","pink","brown","steam","crackle"};
  for(int j=0;j<5;j++){set("Rise Noise",(2.f+j)/6);test(colours[j],36);}
  test("zeroHitAir",38,true);
  set("Hit Air Mix",.73f);test("brownHit",38);
  set("Air",0);test("zeroRiseAir",36,true);test("brownHitAgain",38);
  set("Air",.69f);set("Rise Noise",0);test("noiseOff",36,true);
  set("Rise Noise",3.f/6);set("Rise Flutter Depth",.72f);set("Rise Resonance",.56f);
  set("Rise Flutter End Hz",379.f/639);test("pinkFlutter",36);
  set("Air Solo",0);set("Bubbles Solo",1);set("Impact Bubbles",2.f/3);set("Riser Bubbles",1);
  set("Bubbles",0);test("zeroRiseBub",36,true);test("hitBub",38);
  set("Bubbles",.8f);set("Hit Bubble Mix",0);test("zeroHitBub",38,true);test("riseBub",36);
  set("Hit Bubble Mix",.24f);set("Bubbles Solo",0);set("Air",.38f);set("Hit Air Mix",.62f);
  set("Room",.41f);set("Echo",.12f);
  auto pair=[&](String name){take(name,40,207,4,48000,256,445218+64,252,false);};
  pair("split");MemoryBlock split;fx->getStateInformation(split);
  set("Hit Air Mix",0);set("Hit Bubble Mix",1);set("Rise Noise",0);set("Rise Flutter Depth",0);block(256,empty);
  fx->setStateInformation(split.getData(),int(split.getSize()));block(256,empty);
  pair("splitRecall");
  fx->setCurrentProgram(36);
  const int bar=int(round(48000*240./207)),two=int(round(48000*480./207)),four=int(round(48000*960./207));
  take("basic",40,207,4,48000,256,four+bar+40,252,false);
  fx->setCurrentProgram(37);
  take("crash",38,207,4,48000,256,two+40,252,false);
  take("backwards",36,207,4,48000,256,two+40,252,false);
  set("Engine",.5f);take("feralCrash",38,207,4,48000,256,two+40,252,false);
  set("Engine",1.f);take("abyssCrash",38,207,4,48000,256,two+40,252,false);
  MemoryBlock saved;fx->getStateInformation(saved);
  fx->setCurrentProgram(36);block(256,empty);fx->setStateInformation(saved.getData(),int(saved.getSize()));block(256,empty);
  take("recallCrash",38,207,4,48000,256,two+40,252,false);
  set("Engine",0);take("coreAgain",38,207,4,48000,256,two+40,252,false);
  set("Hit Air Mix",0);take("quietCrash",38,207,4,48000,256,two+40,252,false,false,true);
  fx->setCurrentProgram(38);
  take("reverse",36,207,4,48000,256,four+40,252,false);
  take("slowReverse",36,120,4,48000,256,384040,252,false);
  fx->setCurrentProgram(36);
  set("Drums Level",100.f/150);set("Hit Air Mix",0);set("Strike",.6f);
  auto drum=[&](String label,bool silent=false){
   take(label,38,120,4,48000,256,96040,252,false,false,silent);
  };
  StringArray voices{"drySnare","fatSnare","thud","woodKnock","lowTom","clap"};
  for(int i=1;i<=6;i++){set("Impact Model",i/6.f);drum(voices[i-1]);}
  set("Impact Model",2.f/6);set("Impact Damping",.75f);drum("dampedSnare");
  MemoryBlock savedDrum;fx->getStateInformation(savedDrum);
  fx->setCurrentProgram(37);block(256,empty);fx->setStateInformation(savedDrum.getData(),int(savedDrum.getSize()));block(256,empty);
  drum("drumRecall");
  set("Drums Variation",.32f);drum("snareAlt");
  set("Drums Mute",1);drum("drumMuted",true);
  set("Drums Mute",0);set("Drums Variation",0);set("Impact Model",0);set("Impact Damping",0);
  drum("titanDry");set("Impact Damping",1);drum("titanShort");
  set("Impact Model",1.f/6);
  take("riseNoBleed",36,207,4,48000,256,four+40,252,false);
  set("Drums Mute",1);set("Sub",.65f);set("Hit Air Mix",.40f);drum("subAirA");
  set("Impact Damping",0);set("Impact Model",0);drum("subAirB");
  fx->setCurrentProgram(37);program(0);set("Riser Bars",2.f/7);set("Impact Bars",2.f/7);
  drum("straight");set("Reverse Impact",1);drum("flipped");
  set("Riser Cut",4.f/7);set("Export Tail",.5f);
  take("riseCut",36,120,4,48000,256,96040,252,false);
  take("pairCut",40,120,4,48000,256,192040,252,false);
  MemoryBlock savedPair;fx->getStateInformation(savedPair);
  fx->setCurrentProgram(36);block(256,empty);fx->setStateInformation(savedPair.getData(),int(savedPair.getSize()));block(256,empty);
  check(param("Export Tail")->getValue()==.5f,"export tail recall");
  take("pairRecall",40,120,4,48000,256,192040,252,false);
  fx->setCurrentProgram(36);set("Gain",60.f/72);
  auto metal=[&](String label,int key=38,int rate=48000,bool silent=false){
   take(label,key,120,4,rate,256,2*rate+40,252,false,false,silent);
  };
  set("Riser Bars",2.f/7);set("Hit Type",.5f);
  for(int i=0;i<6;i++){set("Hit Crash Model",i/5.f);metal("bronze"+String(i));}
  set("Hit Type",1);for(int i=0;i<4;i++){set("Hit Splash Model",i/3.f);metal("splash"+String(i));}
  set("Hit Type",.5f);set("Hit Crash Model",0);
  set("Hit Cymbal Tone",.08f);metal("mellow");
  set("Hit Cymbal Tone",.95f);metal("bright");
  set("Hit Cymbal Tone",.5f);set("Hit Cymbal Decay",.05f);metal("shortMetal");
  set("Hit Cymbal Decay",.5f);set("Rise Type",.5f);metal("riseMetal",36);
  set("Rise Type",1);metal("riseSplash",36);
  set("Sub",.75f);set("FM",.56f);metal("pureMetal");
  set("Hit Cymbal Layer",1);metal("layeredMetal");
  MemoryBlock savedMetal;fx->getStateInformation(savedMetal);
  fx->setCurrentProgram(36);block(256,empty);fx->setStateInformation(savedMetal.getData(),int(savedMetal.getSize()));block(256,empty);
  metal("metalRecall");set("Hit Cymbal Layer",0);
  set("Air Mute",1);metal("muteMetal",38,48000,true);set("Air Mute",0);
  metal("studio44",38,44100);metal("studio96",38,96000);
  set("Playback Quality",1);metal("classic44",38,44100);metal("classic96",38,96000);
  set("Playback Quality",.5f);set("Hit Type",0);metal("impactStudio",38,96000);
  set("Playback Quality",1);metal("impactLinear",38,96000);
  fx->setCurrentProgram(36);program(0);
  set("Riser Bars",2.f/7);set("Impact Bars",2.f/7);set("Gain",60.f/72);
  auto ab=[&](String label,int key){
   set("Synthesis Quality",0);metal(label+"Classic",key);
   set("Synthesis Quality",1);metal(label+"HD",key);
  };
  set("Engine",.5f);set("Source",3.f/17);set("Pitch",1);set("Bite",1);
  set("FM",1);set("Air",.06f);set("Bubbles",.15f);set("Room",.08f);set("Echo",0);
  ab("acid",36);
  set("Air",0);set("FM",0);set("Bubbles",1);set("Density",1);set("Motion",4.f/5);
  set("Bubbles Level",1);set("Room",.02f);ab("boil",36);
  set("FM",.65f);set("Room",.38f);set("Hit Air Mix",.73f);set("Hit Bubble Mix",.72f);
  set("Sub",.8f);set("Strike",.96f);set("Impact Model",2.f/6);ab("punch",38);
  set("Hit Type",.5f);set("Hit Crash Model",.6f);set("Hit Cymbal Layer",1);
  ab("china",38);
  MemoryBlock savedHD;fx->getStateInformation(savedHD);
  fx->setCurrentProgram(36);set("Synthesis Quality",0);block(256,empty);
  fx->setStateInformation(savedHD.getData(),int(savedHD.getSize()));block(256,empty);
  check(param("Synthesis Quality")->getValue()==1,"HD recall");
  metal("chinaHDRecall");
  set("Riser Cut",4.f/7);
  take("hdPair",40,120,4,48000,512,192040,252,false);
  fx->setCurrentProgram(36);program(0);
  set("Riser Bars",2.f/7);set("Impact Bars",2.f/7);set("Gain",60.f/72);
  set("Synthesis Quality",1);set("Hit Bubble Mix",.12f);set("Hit Air Mix",.32f);
  set("Strike",1);set("Sub",.86f);set("Size",.88f);set("Width",.96f);
  set("FM",.17f);set("Echo",0);set("Room",.79f);set("Space Decay",.68f);set("Impact Slam",.74f);
  metal("originalRoom");set("Space Model",1.f/3);metal("stage");
  set("Space Model",2.f/3);metal("hangar");metal("spaceRise",36);
  set("Space Model",1);metal("cathedral");
  MemoryBlock savedRoom;fx->getStateInformation(savedRoom);
  fx->setCurrentProgram(36);block(256,empty);
  fx->setStateInformation(savedRoom.getData(),int(savedRoom.getSize()));block(256,empty);
  metal("roomRecall");
  set("Impact Slam",0);metal("noSlam");metal("sameRise",36);
  set("Space Model",2.f/3);metal("riseAgain",36);
  set("Space Duck",0);set("Space Depth",1);set("Space Damping",.15f);
  set("Synthesis Quality",0);set("Hit Bubble Mix",0);set("Hit Air Mix",0);set("Sub",0);
  set("FM",0);set("Impact Model",1.f/6);set("Impact Damping",1);
  set("Space Decay",0);metal("tight");set("Space Decay",1);metal("longRoom");
  set("Drums Mute",1);metal("mutedRoom",38,48000,true);
  fx->releaseResources();std::cout<<"PASS"<<std::endl;return 0;
 }catch(std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
}
