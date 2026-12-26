#include "Export.h"
#include "Brand.h"
#include "Tools.h"
namespace undertow {
using Box=Rectangle<float>;
namespace {
const Colour ink(0xff211d1a),muted(0xff695544),cream(0xfffffaf3),edge(0xffb7a18d),gold(0xffa96915),teal(0xff356f69);
const Colour tones[]={Colour(0xffffb569),Colour(0xff95e3d3)};
constexpr int W=1180,H=764;
enum Action {Prev=200,Next,Program,Core,Feral,Abyss,Roll,PlayR,PlayH,PlayBoth,Stop,SampleOpen,Remove,DragR,DragH,DragBoth,Folder,SavePreset,LoadPreset,Actions,Reverse,Sketch,RiserPanel,ImpactPanel,Home,BubbleTab,AirTab,ToneTab,MixTab,SpaceTab,FlipRate,FlipAir,ResetSweep,PrevDrum,NextDrum,EnableDrum,Undo,Redo,SlotA,SlotB,CopyAB,RandomMenu,AddFavourite,FavFolder,LayerR,LayerH,LayerPair};
File exports(){return File::getSpecialLocation(File::userDocumentsDirectory).getChildFile("OCULUS").getChildFile("Undertow").getChildFile("Exports");}
File oldFavourites(){return exports().getParentDirectory().getChildFile("Favoriten");}
File favourites(){return exports().getParentDirectory().getChildFile("Favorites");}
struct Editor final:AudioProcessorEditor,Timer,FileDragAndDropTarget {
 Synth& s;History& history;std::optional<Snapshot> dragStart;Image coin;Path word;
 struct Area{Box b;int id;};
 std::vector<Area> areas;
 int active=-1,original=0,hover=-1,flash=0;
 bool dragged=false;int modOffset=0,page=Home;
 String banner;
 std::unique_ptr<FileChooser> chooser;
 std::array<std::array<float,520>,2> levels{};
 BankPtr visible;

 explicit Editor(Synth& synth):AudioProcessorEditor(synth),s(synth),history(*(synth.history?synth.history:(synth.history=std::make_shared<History>()))){
  history.sync(s);setWantsKeyboardFocus(true);
  coin=ImageCache::getFromMemory(UndertowArt::coin_png,UndertowArt::coin_pngSize);
  while(coin.getWidth()>170)coin=coin.rescaled(coin.getWidth()/2,coin.getHeight()/2,Graphics::highResamplingQuality);
  modOffset=s.value(BubbleMode)<2&&s.value(ImpactMode)>=2?bankWidth:0;word=maw::lettering();setResizable(true,true);setResizeLimits(850,550,1770,1146);
  getConstrainer()->setFixedAspectRatio(double(W)/H);setSize(W,H);startTimerHz(20);
 }
 ~Editor()override{stopTimer();s.preview=3;if(active>=0&&active<Count)s.params[active]->endChangeGesture();}
 void timerCallback()override{history.sync(s);if(flash>0)--flash;repaint();}
 Point<float> pos(const MouseEvent& e)const{return {e.position.x*W/getWidth(),e.position.y*H/getHeight()};}
 int at(Point<float> p)const{for(auto a=areas.rbegin();a!=areas.rend();++a)if(a->b.contains(p))return a->id;return -1;}
 void status(String msg){banner=msg;flash=80;}
 void mouseMove(const MouseEvent& e)override{hover=at(pos(e));setMouseCursor(hover<0?MouseCursor::NormalCursor:MouseCursor::PointingHandCursor);}
 void mouseExit(const MouseEvent&)override{hover=-1;}
 void makePlot(BankPtr now){
  if(visible==now)return;visible=now;
  for(int k=0;k<2;k++){
   auto& a=*visible->audio[k];float peak=.0001f;
   for(int i=0;i<520;i++){
    float y=0;
    for(int j=int(int64_t(i)*a.length()/520);j<int(int64_t(i+1)*a.length()/520);j++)y=std::max({y,abs(a.l[j]),abs(a.r[j])});
    levels[k][i]=y;peak=std::max(peak,y);
   }
   for(float& x:levels[k])x=pow(x/peak,.71f);
  }
 }
 void paint(Graphics& g)override{
  g.addTransform(AffineTransform::scale(float(getWidth())/W,float(getHeight())/H));
  areas.clear();auto b=s.bank.load();makePlot(b);auto state=s.settings();bool busy=state!=b->setup;
  auto area=[&](Box box,int id){areas.push_back({box,id});};
  auto txt=[&](Box box,String t,float sz=15,Colour col=ink,bool bold=false,int align=Justification::centred){
   g.setColour(col);
  #if JUCE_MAC
   g.setFont(Font(FontOptions(sz,bold?Font::bold:Font::plain)));
  #else
   g.setFont(Font(FontOptions(bold?"Segoe UI Semibold":"Segoe UI",sz,Font::plain)));
  #endif
   g.drawFittedText(t,box.toNearestInt(),Justification(align),1,.8f);
  };
  auto opts=s.options.load();auto locks=effectiveLocks(*opts);
  auto marker=[&](int id,float x,float y){
   if(id<0||id>=Count||!(parameterGroup(id)&locks).any())return;
   g.setColour(cream);g.fillEllipse(x-8,y-8,16,16);
   g.setColour(gold);g.drawRoundedRectangle(x-3,y-5,6,7,3,1.7f);g.fillRoundedRectangle(x-5,y-1,10,7,1);
  };
  auto btn=[&](Box box,int id,String t,bool on=false,Colour c=ink){
   area(box,id);g.setColour(on?c:hover==id?Colours::white:cream);g.fillRoundedRectangle(box,5);
   g.setColour(on?c:edge);g.drawRoundedRectangle(box,5,1);
   txt(box.reduced(3,0),t,15,on?cream:((id==Undo&&history.past.empty())||(id==Redo&&history.future.empty()))?edge:ink,true);
   marker(id,box.getRight()-5,box.getY()+3);
  };
  ColourGradient bg(Colour(0xffd5bdab),0,0,Colour(0xffcdb5a5),0,H,false);
  bg.addColour(.28,Colour(0xfff2e5d7));bg.addColour(.67,Colour(0xffe6d4c5));
  g.setGradientFill(bg);g.fillAll();
  Path badge;badge.startNewSubPath(0,0);badge.cubicTo(58,0,34,65,108,65);badge.lineTo(335,65);badge.cubicTo(395,65,380,0,437,0);badge.closeSubPath();
  g.setColour(cream);g.fillPath(badge);g.setColour(edge);g.strokePath(badge,PathStrokeType(1));
  g.drawImage(coin,Box(55,6,48,48));g.setColour(ink);g.fillPath(word,word.getTransformToScaleToFit(Box(111,15,120,28),true));
  txt({110,40,122,13},"LIVEACT  /  PSYCORE  /  HITECH",8);
  txt({240,7,118,43},"Undertow",25,ink,true);
  txt({246,40,105,14},JucePlugin_VersionString,11,muted);
  btn({441,17,34,34},Prev,"<");btn({481,17,212,34},Program,s.getProgramName(s.getCurrentProgram())+String::fromUTF8("   ▾"));btn({699,17,34,34},Next,">");
  for(int j=0;j<3;j++)btn({754+j*79.f,17,75,34},Core+j,StringArray{"Core","Feral","Abyss"}[j],s.value(Character)==j);
  marker(Character,985,18);
  txt({1000,13,153,23},String(state.bpm,2)+" BPM",19,ink,true);
  txt({1000,36,153,20},"HOST   /   "+String(s.numerator.load())+" : "+String(s.denominator.load()),12,muted,true);
  g.setColour(Colour(0xff201e1c));g.fillRoundedRectangle(Box(25,81,1130,196),9);
  for(int k=0;k<2;k++){
   float x=47+k*566.f;auto col=tones[k];int length=k?Tail:Rise;
   int side=familyId(k!=0);
   btn({x,89,105,25},side,String(k?"D   /   ":"C   /   ")+(k?hitTypes:riseTypes)[s.value(side)]+String::fromUTF8("  ▾"),true,Colour(0xff49433e));
   txt({x+105,88,64,25},String(state.duration(k),2)+" s",14,cream);
   btn({x+179,89,99,25},k?ReverseHit:Cut,k?"Reverse":"Cut  "+cutNames[s.value(Cut)]+String::fromUTF8("  ▾"),s.value(k?ReverseHit:Cut)!=0,k?teal:gold);
   btn({x+286,89,106,25},length,lengths[s.value(length)]+(s.value(length)<=2?" bar":" bars")+String::fromUTF8("   ▾"));
   btn({x+400,89,122,25},k?DragH:DragR,String::fromUTF8("Drag WAV  ↗"),true,k?teal:gold);
   auto py=[&](int i){return 184.f-56.f*levels[k][i];};
   int ticks=int(bars(s.value(length)));
   g.setColour(Colour(0x20ffffff));for(int j=1;j<ticks;j++)g.drawVerticalLine(int(x+520.f*j/ticks),124,251);
   for(int i=0;i<520;i++){g.setColour(col.withAlpha(.82f));g.drawVerticalLine(int(x)+i,py(i),std::max(185.f,368.f-py(i)));}
   area({x,120,520,132},k?PlayH:PlayR);
   Point<float> prev;
   for(int i=0;i<3;i++){
    int id=Curve+3*k+(k&&state.p[ReverseHit]?2-i:i);Point<float> pt{x+i*260,251.f-126.f*s.value(id)/100};
    if(i){g.setColour(cream.withAlpha(.65f));g.drawLine(Line<float>(prev,pt),1.25f);}
    Box dot(pt.x-5,pt.y-5,10,10);g.setColour(hover==id?col:cream);g.fillEllipse(dot);marker(id,pt.x,pt.y-8);area(dot.expanded(6),id);prev=pt;
   }
   if(s.playing==k){g.setColour(Colours::white);g.drawVerticalLine(int(x+520*s.progress.load()),119,257);}
  }
  g.setColour(Colour(0xff66594c));g.drawVerticalLine(590,82,276);
  auto drop=[&](Box box,int id,String prefix=""){
   String label=id==Shell?drumName(state.p):s.params[id]->getCurrentValueAsText();
   if(airId(id)==Noise&&s.value(id==Noise?RiseMetal:HitMetal))label=id==Noise?"Reverse Crash":"Crash";
   btn(box,id,prefix+label+String::fromUTF8("   ▾"));
  };
  auto rule=[&](float y){g.setColour(edge);g.drawHorizontalLine(int(y),25,1155);};
  auto title=[&](float x,float y,String t){txt({x,y,300,26},t,17,ink,true,Justification::centredLeft);};
  auto dial=[&](int id,float x,float y,String name,Colour col,float r=28){
   float a=2.44f*(s.value(id)/50.f-1.f);
   Box face(x-r,y-r,2*r,2*r);
   g.setGradientFill(ColourGradient(cream,x,y-r,Colour(0xffdac6b3),x,y+r,false));g.fillEllipse(face);
   g.setColour(edge);g.drawEllipse(face,1);
   auto arc=[&](float end,Colour c){Path p;p.addCentredArc(x,y,r+6,r+6,0,-2.44f,end,true);
    g.setColour(c);g.strokePath(p,PathStrokeType(4.5f,PathStrokeType::curved,PathStrokeType::rounded));};
   arc(2.44f,edge);arc(a,hover==id?col.brighter(.22f):col);g.setColour(ink);
   g.drawLine(x+r*.51f*sin(a),y-r*.51f*cos(a),x+(r-4)*sin(a),y-(r-4)*cos(a),3);
   txt({x-58,y-r-38,116,24},name,r>32?18:16,ink,true);
   txt({x-53,y+r+6,106,23},id==PreDelay?String(s.value(id))+" ms":id==SpaceDecay?String(.4+.096*s.value(id),1)+" s":String(s.value(id))+" %",16,ink,true);
   marker(id,x+r+7,y-r);area({x-51,y-r-38,102,2*r+68},id);
  };
  rule(338);
  for(int j=0;j<6;j++){
   int id=Home+j;float x=25+j*122.f;
   Box tab(x,286,122,52);area(tab,id);
   txt(tab,StringArray{String::fromUTF8("Overview"),"Bubbles","Air","Tone & FX","Mixer","Space"}[j],19,page==id||hover==id?ink:muted,page==id);
   if(page==id){g.setColour(ink);g.fillRect(x+10,335.f,102.f,3.f);}
  }
  drop({757,296,80,31},Root);drop({847,296,126,31},Gate);
  btn({983,296,172,31},Actions,String::fromUTF8("File & Presets   ▾"));
  const bool hit=modOffset!=0;
  const int airOffset=hit?airWidth:0;
  const auto accent=hit?teal:gold;
  String hint=String::fromUTF8("Drag vertically    /    Shift for fine adjustment    /    Double-click to reset");
  auto cymbalControls=[&](bool right,float x,float y,float bottom){
   int base=familyId(right);auto color=right?teal:gold;
   dial(base+3,x+125,y,"Tone",color,43);
   dial(base+4,x+395,y,"Decay",color,43);
   drop({x+29,bottom,192,35},metalModel(state.p,right));
   btn({x+299,bottom,192,35},base+5,String(right?"Layer Impact":"Layer Riser")+(s.value(base+5)?"   On":"   Off"),s.value(base+5),color);
  };
  if(page==Home){
   g.setColour(edge);g.drawVerticalLine(590,364,581);
   for(int k=0;k<2;k++){
    float x=47+k*566.f;auto col=k?teal:gold;
    if(s.value(familyId(k!=0))){cymbalControls(k!=0,x,443,536);continue;}
    dial(k?HitBubbles:Bubbles,x+125,443,"Bubble Mix",col,43);
    dial(k?HitAir:Air,x+395,443,s.value(k?HitMetal:RiseMetal)?"Cymbal":"Air",col,43);
    drop({x+29,536,192,35},k?ImpactMode:BubbleMode);
    drop({x+299,536,192,35},k?HitNoise:Noise);
   }
   btn({76,598,94,32},Undo,String::fromUTF8("Undo"));
   btn({176,598,85,32},Redo,"Redo");
   btn({290,598,45,32},SlotA,"A",!opts->b);btn({339,598,45,32},SlotB,"B",opts->b);
   btn({390,598,90,32},CopyAB,String::fromUTF8(opts->b?"B  →  A":"A  →  B"));
   btn({614,598,146,32},Seed,"Seed   "+String(s.value(Seed)));
   btn({767,598,139,32},Roll,"Randomize",true,ink);
   btn({913,598,191,32},RandomMenu,amounts[opts->strength]+String::fromUTF8("  /  Locks   ▾"),locks.any(),teal);
   hint=String::fromUTF8("C    Riser         /         D    Impact         /         E    Transition");
   if(s.getCurrentProgram()==37)hint=String::fromUTF8("C    Reverse Crash         /         D    Crash         /         E    Transition");
   if(s.getCurrentProgram()==38)hint=String::fromUTF8("C    Reverse Riser         /         D    Noise         /         E    Transition");
  }
  int base=familyId(hit);
  if(page==BubbleTab||page==AirTab){
   bool airTab=page==AirTab;
   btn({25,352,98,33},RiserPanel,"C   "+riseTypes[s.value(RiseFamily)],!hit,gold);
   btn({130,352,98,33},ImpactPanel,"D   "+hitTypes[s.value(HitFamily)],hit,teal);
   drop({254,352,187,33},airTab?(s.value(base)?base:Noise+airOffset):BubbleMode+modOffset);
   if(!airTab&&s.value(BubbleMode+modOffset)%2==1)drop({451,352,180,33},Motion);
   btn({1025,352,130,33},Solo+int(airTab),airTab?"Solo Air":"Solo Bubbles",s.value(Solo+int(airTab)),accent);
  }
  if(page==BubbleTab){
   btn({670,352,155,33},Reverse,"Swap Rates");
   btn({835,352,165,33},Sketch,"8-Bar Sweep");
   if(s.value(BubbleMode+modOffset)<2)hint=String::fromUTF8("Choose Pitch LFO or Hybrid to modulate pitch. The 8-bar sweep turns on the pitch LFO.");
   const auto side=sidePatch(state.p,hit);
   auto mod=BubbleMotion(side);
   dial(hit?HitBubbles:Bubbles,89,463,"Bubble Mix",accent);
   const char* header[]={"LFO 1    /    Pitch","LFO 2    /    Rate and pitch","Ping-Pong"};
   for(int panel=0;panel<3;panel++){
    float left=166+331.f*panel;
    g.setColour(Colour(0xff211e1d));g.fillRoundedRectangle(Box(left,398,322,118),7);
    txt({left+11,402,299,23},header[panel],15,cream,true,Justification::centredLeft);
    if(panel==1)txt({left+170,402,140,23},String(side[RateStart]*.1,1)+String::fromUTF8(" → ")+String(side[RateEnd]*.1,1)+" Hz",15,tones[1],true,Justification::centredRight);
    if(panel==2){
     txt({left+152,402,70,23},"Mix",15,tones[0],true,Justification::centredRight);
     txt({left+225,402,85,23},"Feedback",15,tones[1],true,Justification::centredRight);
    }
    g.setColour(Colour(0x20ffffff));for(int a=1;a<8;a++)g.drawVerticalLine(int(left+11+a*37.5f),430,505);
    for(int a=0;a<=(panel==2?1:0);a++){
     Path trace;
     for(int j=0;j<=600;j++){
      double u=j/600.,y=mod.ramp(u);
      if(panel==0)y=.5+.46*mod.wave(u);
      if(panel==2)y=.01*std::lerp(double(side[a?FeedbackStart:WetStart]),double(side[a?FeedbackEnd:WetEnd]),y);
      float xx=left+11+j*.5f,yy=504-72*float(y);
      if(j==0)trace.startNewSubPath(xx,yy);else trace.lineTo(xx,yy);
     }
     g.setColour(tones[panel==1||a]);g.strokePath(trace,PathStrokeType(2));
    }
   }
   auto field=[&](int id,float x,float y,float w,String title,String unit=""){
    int idx=id+modOffset;String value=s.params[idx]->getCurrentValueAsText();
    if(id==RateStart||id==RateEnd)value=String(s.value(idx)*.1,1)+" Hz";
    if(id==PitchShape||id==Period||id==PingTime)value+=String::fromUTF8("  ▾");
    area({x,y,w,50},idx);txt({x,y,w,19},title,13,muted,true);
    btn({x,y+20,w,30},idx,value+unit);
   };

   field(PitchOffset,25,583,127,"Transpose"," st");
   field(PitchShape,166,525,145,"Shape");field(PitchDepth,319,525,169,"Pitch Depth +/-"," st");
   field(RateStart,166,583,104,"Start");field(RateEnd,278,583,104,"End");field(Smoothing,390,583,98,"Smooth"," %");
   field(Period,497,525,150,"LFO 2 Length");field(RateCurve,655,525,164,"Curve");
   field(PitchLift,497,583,150,"Pitch Sweep"," st");field(PingTime,655,583,164,"Delay Time");
   field(WetStart,828,525,156,"Mix Start"," %");field(WetEnd,992,525,158,"Mix End"," %");
   field(FeedbackStart,828,583,156,"Feedback Start"," %");field(FeedbackEnd,992,583,158,"Feedback End"," %");
  }
  if(page==AirTab&&s.value(base)){
   cymbalControls(hit,47,471,564);
   g.setColour(edge);g.drawVerticalLine(590,397,610);
   title(643,406,(hit?String():"Reverse ")+voiceLabel(state.p,hit));
   auto line=[&](float y,String msg){txt({643,y,480,26},msg,16,muted,false,Justification::centredLeft);};
   line(454,hit?"D plays the selected cymbal.":"C builds up to the cymbal strike.");
   line(483,"Tone shapes the metal and the high end.");
   line(512,"Decay sets the ring time within the clip.");
   line(541,"Use the Air fader in Mixer to change the level.");
   line(570,s.value(base+5)?"The other layers on this side are active.":"Turn on Layer to blend in the other sounds.");
  }else if(page==AirTab&&s.value(hit?HitMetal:RiseMetal)){
   dial(hit?HitAir:Air,107,486,"Cymbal",accent,40);
   g.setColour(ink);g.fillRoundedRectangle(Box(207,404,439,214),7);
   txt({226,416,390,24},hit?"Crash":"Reverse Crash",18,cream,true,Justification::centredLeft);
   for(int a=0;a<400;a++){
    double u=(hit?a:399-a)/399.;
    float h=65.f*float(exp(-u/(.19+.0023*s.value(Size)))*clip(8*(1.-u)));
    g.setColour(tones[hit].withAlpha(.68f));g.drawVerticalLine(226+a,530-h,530+h);
   }
   dial(Bite,748,492,"Bite",accent,32);
   dial(Size,904,492,String::fromUTF8("Size"),accent,32);
   dial(Width,1060,492,"Width",accent,32);
   txt({668,580,481,26},String::fromUTF8("Bite, Size and Width affect both sides."),16,muted);
   hint=String::fromUTF8("The cymbal shares the Air level, solo and mute controls in the mixer.");
  }else if(page==AirTab){
   int off=airOffset;
   AirSweep sweep(state.p,hit);
   dial(hit?HitAir:Air,107,486,"Air",accent,40);
   btn({668,352,157,33},FlipAir,"Swap Filters");
   btn({835,352,165,33},FlipRate,"Swap Rates");
   g.setColour(ink);g.fillRoundedRectangle(Box(207,404,439,214),7);
   txt({225,414,398,28},"Filter   /   "+String(s.value(FreqA+off))+" Hz"+String::fromUTF8("   →   ")+String(s.value(FreqB+off))+" Hz",17,cream,true,Justification::centredLeft);
   g.setColour(Colour(0x24ffffff));
   for(int a=1;a<8;a++)g.drawVerticalLine(225+50*a,450,602);
   Path trace,band;
   auto height=[](double f){return 600.f-148.f*float(log(std::clamp(f,55.,18000.)/55.)/log(18000./55.));};
   for(int j=0;j<=400;j++){
    const double freq=sweep.frequency(sweep.ramp(j/400.));
    float xx=225.f+j;
    float yy=height(freq),extent=float(1.2*sweep.amount);
    band.startNewSubPath(xx,height(freq*exp2(extent)));band.lineTo(xx,height(freq*exp2(-extent)));
    if(j==0)trace.startNewSubPath(xx,yy);else trace.lineTo(xx,yy);
   }
   g.setColour(tones[hit].withAlpha(.22f));g.strokePath(band,PathStrokeType(1.1f));
   g.setColour(tones[hit]);g.strokePath(trace,PathStrokeType(2.5f));
   auto field=[&](int id,int col,int row,String name){
    int idx=id+off;float x=673+col*164.f,y=400+row*78.f;
    String value=s.params[idx]->getCurrentValueAsText();
    if(id==FreqA||id==FreqB)value+=" Hz";
    if(id==Resonance||id==Flutter)value+=" %";
    area({x,y,151,61},idx);txt({x,y,151,24},name,15,ink,true);btn({x,y+26,151,35},idx,value);
   };
   field(FreqA,0,0,"Filter Start");field(FreqB,1,0,"Filter End");field(Resonance,2,0,"Resonance");
   field(AirRateA,0,1,"Rate Start");field(AirRateB,1,1,"Rate End");field(Flutter,2,1,"Flutter");
   field(AirCurve,0,2,"Curve");
   btn({837,582,315,35},ResetSweep,String::fromUTF8("Reset Filter and Flutter"));
   if(sweep.mode<2)hint=String::fromUTF8("Choose a noise color such as Pink or Steam to use the filter sweep and flutter.");
  }
  if(page==ToneTab){
   title(37,355,"FM and Wavetable");drop({37,393,199,35},Source);
   drop({37,441,199,32},Playback,"Playback   ");
   title(37,487,"Impact");
   btn({37,521,30,34},PrevDrum,"<");drop({72,521,129,34},Shell);btn({206,521,30,34},NextDrum,">");
   if(s.value(Level+3)==0||s.value(Mute+3))btn({37,567,199,32},EnableDrum,"Enable Drums");
   else btn({37,567,199,32},Solo+3,"Solo Drums",s.value(Solo+3),teal);
   dial(DrumDamp,657,562,String::fromUTF8("Damping"),teal);
   if(hover==Shell||hover==PrevDrum||hover==NextDrum)hint=String::fromUTF8("Choose a model and press D to audition the impact. The riser stays the same.");
   if(hover==DrumDamp)hint=String::fromUTF8("Damping shortens the drums. Sub, air and reverb keep ringing.");
   g.setColour(edge);g.drawVerticalLine(746,364,620);
   dial(FM,318,415,"FM",gold);dial(Density,431,415,"Density",gold);dial(Pitch,544,415,"Pitch",gold);dial(Bite,657,415,"Bite",gold);
   dial(Strike,318,562,"Strike",teal);dial(Sub,431,562,"Sub",teal);dial(Size,544,562,String::fromUTF8("Size"),teal);
   title(786,355,"Space and Stereo");
   btn({952,350,179,32},RenderQuality,s.value(RenderQuality)?"Synthesis   HD 4x":"Synthesis   Classic",s.value(RenderQuality),teal);
   dial(Room,828,463,"Reverb",teal);dial(Echo,956,463,"Echo",teal);dial(Width,1084,463,"Width",teal);
   drop({786,590,345,32},ReleaseFX,"WAV Tail     ");
   txt({785,554,351,26},String::fromUTF8("Echo    /    1/4    ·    ")+String(int(round(60000./state.bpm)))+" ms",16,muted);
  }
  if(page==SpaceTab){
   const bool activeRoom=s.value(SpaceMode)!=0;
   title(38,358,"Room Model");drop({38,398,236,36},SpaceMode);
   drop({38,465,236,34},ReleaseFX,"WAV Tail    ");
   btn({38,542,236,36},RenderQuality,s.value(RenderQuality)?"Synthesis   HD 4x":"Synthesis   Classic",s.value(RenderQuality),teal);
   g.setColour(edge);g.drawVerticalLine(299,364,617);
   dial(Room,381,420,"Reverb",teal);
   dial(Width,381,563,"Width",teal);
   if(activeRoom){
    dial(PreDelay,535,420,"Pre-Delay",gold);dial(SpaceDecay,698,420,"Decay",gold);
    dial(SpaceDamp,535,563,"Damping",gold);dial(SpaceDepth,698,563,"Depth",gold);
    dial(SpaceDuck,867,563,"Duck",teal);dial(Slam,1040,563,"Impact Slam",teal);
    g.setColour(ink);g.fillRoundedRectangle(810,363,310,112,7);
    g.setColour(tones[0]);g.fillRect(829,379,2,75);
    float start=836.f+s.value(PreDelay)*.58f;
    g.setColour(tones[1]);
    for(int j=0;j<184;j++){
     float u=j/184.f;
     float y=(.2f+.8f*s.value(SpaceDepth)/100.f)*std::exp(-u*4.f/(.28f+s.value(SpaceDecay)*.022f));
     y*=1.f-.009f*s.value(SpaceDuck)*std::exp(-12.f*u);
     y+=j<22&&j%5==0?.72f-.006f*s.value(SpaceDepth):0;
     float amp=std::min(69.f,y*s.value(Room)*(.35f+.42f*std::abs(std::sin(j*3.57f))));
     g.drawVerticalLine(int(start+(1101-start)*u),454-amp,455);
    }
    hint="Shared room    /    Impact Slam adds centre punch to D. The dedicated sub stays dry.";
   }else{
    title(520,411,"Classic Reverb");
    txt({520,450,604,32},"Choose Scoring Stage, Hangar or Cathedral to shape the space.",18,muted,false,Justification::centredLeft);
    txt({520,486,604,32},"Each room includes a separate punch control for impacts.",18,muted,false,Justification::centredLeft);
   }
  }
  if(page==MixTab){
   title(25,356,"Shared Layers");title(610,356,"Impact Only");
   for(int j=0;j<6;j++){
    int k=j>=3;float xx=25+k*581.f,y=401+(j%3)*57.f;
    txt({xx,y,92,32},StringArray{"Bubbles","Air","FM","Drums","Sub","Sample"}[j],16,ink,true,Justification::centredLeft);
    int id=Level+j;Box slider(xx+87,y+13,210,6);
    area({xx,y,369,32},id);g.setColour(edge);g.fillRoundedRectangle(slider,3);
    g.setColour(k?teal:gold);g.fillRoundedRectangle(slider.withWidth(210*s.value(id)/150.f),3);
    g.fillEllipse(slider.getX()+210*s.value(id)/150.f-6,y+10,12,12);
    marker(id,xx+305,y+5);txt({xx+306,y,58,32},String(s.value(id))+" %",15,ink);
    btn({xx+373,y,34,32},Mute+j,"M",s.value(Mute+j),gold);
    btn({xx+414,y,34,32},Solo+j,"S",s.value(Solo+j),teal);
    btn({xx+455,y,88,32},Dice+j,String::fromUTF8("Randomize"));
   }
   btn({606,583,494,35},SampleOpen,state.sample?state.sample->name:String::fromUTF8("Load an impact sample or drop a WAV here"));
   btn({1108,583,40,35},Remove,String::fromUTF8("×"));
   txt({25,583,552,35},"M    Mute          S    Solo          Drag levels horizontally",16,muted,false,Justification::centredLeft);
   hint=String::fromUTF8("Layer levels scale the mix set on the Overview tab.");
  }
  rule(648);
  btn({25,664,143,41},PlayR,String::fromUTF8("▶   ")+riseTypes[s.value(RiseFamily)],true,gold);
  btn({177,664,143,41},PlayH,String::fromUTF8("▶   ")+hitTypes[s.value(HitFamily)],true,teal);
  btn({329,664,185,41},PlayBoth,String::fromUTF8("▶   Transition"),true,ink);
  btn({523,664,95,41},Stop,"Stop");
  btn({656,664,274,41},DragBoth,String::fromUTF8("Drag Transition WAV   ↗"));
  btn({965,664,190,41},Gain,"Gain   "+(s.value(Gain)<=-60?String::fromUTF8("−∞"):String(s.value(Gain)))+" dB");
  if(s.value(RiseFamily)||s.value(HitFamily)){
   if(page==Home)hint="C    "+String(s.value(RiseFamily)?"Reverse ":"")+voiceLabel(state.p,false)+"        /        D    "+voiceLabel(state.p,true)+"        /        E    Transition";
   if(page==BubbleTab&&s.value(base)&&!s.value(base+5))hint="Enable Layer on Overview to hear bubbles with this cymbal.";
   if(page==ToneTab&&s.value(HitFamily)&&!s.value(HitBlend))hint="Enable Layer Impact on Overview to hear drums and sub with this cymbal.";
  }
  if(page!=MixTab){
   StringArray solo,mute;
   for(int j=0;j<6;j++){
    String label=StringArray{"Bubbles","Air","FM","Drums","Sub","Sample"}[j];
    if(s.value(Solo+j))solo.add(label);if(s.value(Mute+j))mute.add(label);
   }
   if(solo.size()||mute.size()){
    hint=(solo.size()?"Solo   "+solo.joinIntoString(", ")+"     ":"")+(mute.size()?"Muted   "+mute.joinIntoString(", ")+"     ":"")+" /    Mixer";
    area({25,710,1130,33},MixTab);
   }
  }
  if((s.value(RiseFamily)||s.value(HitFamily))&&(!s.value(Level+1)||s.value(Mute+1)))hint="Cymbals use the Air channel. Unmute or raise Air in Mixer.";
  if(hover>=Core&&hover<=Abyss)hint=String::fromUTF8(hover==Core?"Core    /    Original tone":hover==Feral?"Feral    /    Presence and saturation":"Abyss    /    Darker tone with more weight");
  if(s.value(Cut)&&gapSamples(state)>=int(round(state.duration(0)*SR)))hint="Cut silences the entire riser. Choose a shorter note value.";
  if(hover>=0){
   auto tip=help(hover);if(tip.isNotEmpty())hint=tip;
   int target=lockTarget(hover);
   if(target>=0)hint+=(locks&parameterGroup(target)).any()?"   /   Locked - right-click to unlock":"   /   Right-click to lock";
  }
  if(s.exporting)hint=String::fromUTF8("Exporting layers in the background …");
  txt({25,710,1130,33},flash?banner:busy?String::fromUTF8("Rendering sound …"):hint,15,muted);
 }
 String help(int id){
  switch(id){
   case Undo:return "Undo the last edit  (Ctrl+Z)";
   case Redo:return "Redo the last edit  (Ctrl+Y)";
   case SlotA:case SlotB:return "Compare two sounds. Switching for the first time copies the current sound.";
   case CopyAB:return "Copy the current sound to the other slot. Use Undo to restore it.";
   case RandomMenu:return "Choose variation strength or lock individual controls and groups.";
   case Roll:return "Make a variation. Key and lengths stay fixed by default. Undo restores the previous sound.";
   case Actions:return "Manage presets and favorites, load a WAV or export separate layers.";
   case RiseFamily:return "Choose a riser, reverse crash or reverse splash. The original riser settings are preserved.";
   case HitFamily:return "Choose Impact, Crash or Splash. Switch back to Impact to restore your original layers.";
   case RiseTone:case HitTone:return "Move from darker bronze to brighter metallic overtones.";
   case RiseDecay:case HitDecay:return "Adjust the ring time. The bar length sets the maximum duration.";
   case RiseBlend:case HitBlend:return "Blend in the other layers. The cymbal replaces Air and uses its mixer controls.";
   case RenderQuality:return "HD 4x oversamples classic bubbles, FM and output saturation. Also affects 48 kHz WAVs. Longer render time.";
   case Playback:return "At other sample rates, Auto uses Studio for new cymbals. Studio applies the high-quality filter to both sides.";
   case Cut:return "Insert silence before the drop without moving the impact. Cut also trims the riser reverb.";
   case ReverseHit:return "Play the entire impact backwards, including effects.";
   case ReleaseFX:return "Extend reverb and echo in WAV exports. Reverse puts the extra time at the beginning.";
   case PlayR:case PlayH:case PlayBoth:return "Click to preview. MIDI    C = left, D = right, E = transition.";
   case Stop:return "Stop the preview. MIDI playback continues.";
   case DragR:case DragH:case DragBoth:return "Click to save or drag a WAV into your arrangement. Stereo, 48 kHz, 24-bit.";
   case Root:return "Root note. Randomize keeps this key by default.";
   case Rise:case Tail:return "Length in project bars.";
   case SpaceTab:return "Control early reflections, the late stereo field and impact punch.";
   case SpaceMode:return "Choose a room for both sides. Classic recalls the original Undertow reverb.";
   case PreDelay:return "Time between the dry signal and its first reflection.";
   case SpaceDecay:return "Nominal time for the late field to fall by 60 dB. Use WAV Tail for longer exports.";
   case SpaceDamp:return "Darken the reflections and absorb more treble on each pass.";
   case SpaceDepth:return "Shift from close reflections to a wider, diffuse tail.";
   case SpaceDuck:return "Reduce the room during loud hits and let it bloom as they fade.";
   case Slam:return "Parallel low-mid punch on the impact only. The dedicated sub stays dry.";
   case Room:return "Reverb for both sides. Use WAV Tail below for longer exports.";
   case Echo:return "Quarter-note echo at project tempo. Use WAV Tail for longer exports.";
   case Bubbles:case HitBubbles:return "Bubble level for this side. Open Bubbles to shape pitch and speed.";
   case Air:case HitAir:return "Noise or cymbal level for this side.";
   case Seed:return "Sets the random sequence. Drag to edit or use Randomize Seed Only in the Locks menu.";
   case BubbleMode:case ImpactMode:return "Classic adds individual bubbles. Pitch LFO sweeps the pitch. Hybrid combines both.";
   case Noise:case HitNoise:return "Choose a noise color or cymbal. Open Air to adjust the filter sweep and flutter.";
   case Gate:return "One Shot plays to the end. Gate stops when you release the MIDI key.";
   case Gain:return "Drag horizontally to set the output level for MIDI, preview and WAV exports.";
   case Shell:return "Choose an impact model.";
   case DrumDamp:return "Shorten the drum while the sub, air and reverb ring out.";
   case Program:return "Choose a starting sound or browse the archive. Open File & Presets for your own sounds.";
   case Prev:case Next:return "Cycle through Init, Classic Crash and Reverse Riser.";
   case Home:return "Mix, compare and randomize sounds.";
   case AirTab:return "Noise, cymbals, filter sweep and flutter.";
   case BubbleTab:return "Set pitch modulation, acceleration and ping-pong delay for each side.";
   case ToneTab:return "FM, impact model, reverb and WAV tail.";
   case MixTab:return "Mix, solo or randomize layers and load an impact sample.";
   case Reverse:case FlipRate:return "Swap the start and end rates.";
   case FlipAir:return "Swap the start and end filter frequencies.";
   case Sketch:return "Set up an eight-bar pitch sweep on this side only.";
   case SampleOpen:return "Add up to 30 seconds of a WAV file to the impact.";
   case Remove:return "Remove the sample from this sound.";
  }
  if(id<0||id>=Count)return {};
  if(id>=Curve&&id<Gain)return "Drag the point vertically to change the level here.";
  if(id>=Mute&&id<Solo)return "Mute this layer. Muted layers are skipped when exporting individual files.";
  if(id>=Solo&&id<Dice)return "Listen to selected layers. Individual layer exports ignore solo.";
  if(localId(id)==RateStart||localId(id)==RateEnd)return "Pitch LFO speed in Hz. A higher end rate speeds up the bubbles.";
  if(localId(id)==RateCurve)return "Bend the rate curve between the start and end values.";
  String tip=s.params[id]->getName(64)+"   /   "+s.params[id]->getCurrentValueAsText();
  if(id>=Dice&&id<Curve)tip+="   /   Randomize layer";
  else if(continuous(id))tip+=id>=Level&&id<Mute?"   /   Drag horizontally":"   /   Drag to adjust, Shift for fine control, double-click to reset";
  return tip;
 }
 int drumIndex()const{
  int voice=s.value(DrumVoice);
  return voice?int(shellNames.size())+voice-1:s.value(Shell);
 }
 void enableDrum(){
  if(!s.value(Level+3))s.set(Level+3,100);
  if(!s.value(Strike))s.set(Strike,60);
 }
 void chooseDrum(int index){
  flash=0;
  const int count=shellNames.size();
  if(index<count)s.set(Shell,index);
  s.set(DrumVoice,index<count?0:index-count+1);
  if(s.getCurrentProgram()>=firstBasic&&!s.value(Level+3)&&!s.value(Strike)){
   enableDrum();status("Drums enabled    /    Level 100%    /    Strike 60%");
  }
 }
 void pick(int id){
  PopupMenu menu;int current=0;
  if(id==Program){
   current=s.getCurrentProgram();
   for(int i=firstBasic;i<programCount;i++)menu.addItem(i+1,s.getProgramName(i),true,current==i);
   PopupMenu library;
   for(int i=0;i<firstBasic;i+=3){
    PopupMenu family;
    for(int k=0;k<3;k++)family.addItem(i+k+1,s.getProgramName(i+k),true,current==i+k);
    library.addSubMenu(s.getProgramName(i).upToLastOccurrenceOf(" ",false,false),family);
   }
   menu.addSeparator();menu.addSubMenu("Archive 1.2",library);
  }else{
   auto items=s.params[id]->getAllValueStrings();current=s.value(id);
   if(id==Shell){current=drumIndex();for(int k=1;k<drumVoices.size();k++)items.add(drumVoices[k]);}
   if(airId(id)==Noise){
    if(s.value(id==Noise?RiseMetal:HitMetal))current=items.size();
    items.add(id==Noise?"Reverse Crash":"Crash");
   }
   for(int i=0;i<items.size();i++){
    if(id==Shell&&i==shellNames.size())menu.addSeparator();
    menu.addItem(i+1,items[i],true,current==i);
   }
  }
  menu.showMenuAsync(PopupMenu::Options().withTargetComponent(this).withTargetScreenArea({Desktop::getMousePosition().x,Desktop::getMousePosition().y,1,1}),
    [safe=Component::SafePointer<Editor>(this),id](int n){if(n&&safe){Edit edit(safe->s,safe->history);if(id==Program)safe->s.setCurrentProgram(n-1);else if(id==Shell)safe->chooseDrum(n-1);else {
     if(id==SpaceMode&&n>1&&!safe->s.value(Room)&&!effectiveLocks(*safe->s.options.load())[Room])safe->s.set(Room,56);
     if(airId(id)==Noise)safe->s.set(id==Noise?RiseMetal:HitMetal,n==noises.size()+1);
     if(airId(id)!=Noise||n<=noises.size())safe->s.set(id,n-1);
     if(localId(id)==BubbleMode)safe->modOffset=id-BubbleMode;
     if(airId(id)==Noise)safe->modOffset=id==HitNoise?bankWidth:0;
    }}});
 }
 void load(File f){Edit edit(s,history);status(s.importWave(f)?String::fromUTF8("WAV loaded · Up to 30 seconds are available as an impact layer."):"Could not read the WAV file.");}
 bool isInterestedInFileDrag(const StringArray& files)override{return files.size()==1&&files[0].endsWithIgnoreCase(".wav");}
 void filesDropped(const StringArray& files,int,int)override{if(isInterestedInFileDrag(files))load(File(files[0]));}
 void recall(File file){
  Edit edit(s,history);
  if(!s.loadPreset(file)){status("Invalid preset");return;}
  modOffset=s.value(BubbleMode)<2&&s.value(ImpactMode)>=2?bankWidth:0;
  status("Loaded    /    "+file.getFileNameWithoutExtension());
 }
 void choose(int id){
  bool save=id==SavePreset||id==AddFavourite;
  File start=File::getSpecialLocation(File::userDocumentsDirectory);
  if(id==AddFavourite){
   if(favourites().createDirectory().failed()){status("Favorites folder unavailable");return;}
   start=favourites().getNonexistentChildFile(s.getProgramName(s.getCurrentProgram()),".undertow");
  }
  chooser=std::make_unique<FileChooser>(id==SampleOpen?"Impact WAV":id==AddFavourite?"Save as Favorite":"Undertow Preset",start,id==SampleOpen?"*.wav":"*.undertow");
  chooser->launchAsync(FileBrowserComponent::canSelectFiles|(save?FileBrowserComponent::saveMode|FileBrowserComponent::warnAboutOverwriting:FileBrowserComponent::openMode),[this,id,save](const FileChooser& ch){
   auto file=ch.getResult();if(file==File())return;
   if(id==SampleOpen)load(file);
   else if(save){
    auto dest=file.withFileExtension("undertow");
    if(dest!=file&&dest.exists()){status("That name is already in use.");return;}
    status(s.savePreset(dest)?(dest.getParentDirectory()==favourites()?"Favorite saved":"Preset saved"):"Could not save the file.");
   }else recall(file);
  });
 }
 void layerExport(int which){
  if(s.exporting.exchange(true))return;
  auto folder=exports().getNonexistentChildFile("Layers - "+StringArray{"Riser","Impact","Transition"}[which],"");
  if(folder.createDirectory().failed()){s.exporting=false;status("Folder unavailable");return;}
  s.exportPool.addJob(std::function<void()>([proc=&s,safe=Component::SafePointer<Editor>(this),folder,setup=s.settings(),gain=s.value(Gain),which]{
   int count=-1;try{count=saveLayers(folder,setup,gain,which);}catch(...){}
   proc->exporting=false;
   MessageManager::callAsync([safe,count,folder]{if(safe)safe->status(count<0?"Layer export failed":count==0?"No active layers":String(count)+" WAVs    /    "+folder.getFullPathName());});
  }));
 }
 void fileMenu(){
  PopupMenu menu,fav,stems;
  auto files=favourites().findChildFiles(File::findFiles,false,"*.undertow");
  files.addArray(oldFavourites().findChildFiles(File::findFiles,false,"*.undertow"));files.sort();
  fav.addItem(AddFavourite,"Save as Favorite …");fav.addItem(FavFolder,"Open Folder");fav.addSeparator();
  for(int i=0;i<files.size();i++)fav.addItem(1000+i,files[i].getFileNameWithoutExtension()+(files[i].getParentDirectory()==oldFavourites()?" (legacy)":""));
  menu.addSubMenu("Favorites",fav);
  menu.addItem(LoadPreset,"Load Preset …");menu.addItem(SavePreset,"Save Preset …");
  menu.addSeparator();menu.addItem(SampleOpen,"Load Impact Sample …");
  stems.addItem(LayerR,"C   /   "+riseTypes[s.value(RiseFamily)]);stems.addItem(LayerH,"D   /   "+hitTypes[s.value(HitFamily)]);stems.addItem(LayerPair,"Transition");
  menu.addSubMenu("Export Layers as WAV",stems,!s.exporting);
  menu.addItem(Folder,"Open Export Folder");
  menu.addSeparator();menu.addItem(Undo,"Undo",!history.past.empty());menu.addItem(Redo,"Redo",!history.future.empty());
  menu.showMenuAsync(PopupMenu::Options().withTargetComponent(this).withMousePosition(),[safe=Component::SafePointer<Editor>(this),files](int n){
   if(!n||!safe)return;
   if(n>=1000)safe->recall(files[n-1000]);
   else if(n==Undo||n==Redo)safe->history.move(safe->s,n==Redo);
   else if(n==Folder||n==FavFolder){auto path=n==Folder?exports():favourites();path.createDirectory();path.startAsProcess();}
   else if(n>=LayerR&&n<=LayerPair)safe->layerExport(n-LayerR);
   else safe->choose(n);
  });
 }
 static int lockTarget(int id){
  if(id>=0&&id<Count)return id;
  if(id>=Core&&id<=Abyss)return Character;
  if(id==NextDrum||id==PrevDrum)return Shell;
  if(id==EnableDrum)return Level+3;
  return -1;
 }
 void lockParameter(int id,bool combined=true){
  Edit edit(s,history);auto o=*s.options.load();Locks bits;
  if(combined)bits=parameterGroup(id);else bits.set(id);
  bool nowLocked=toggleLocks(o,bits);
  s.editOptions(o);status(s.params[id]->getName(64)+(nowLocked?"    /    Locked":"    /    Unlocked"));
 }
 void randomMenu(){
  PopupMenu menu,groups;auto o=*s.options.load();
  for(int i=0;i<3;i++)menu.addItem(i+1,amounts[i],true,o.strength==i);
  menu.addSeparator();menu.addItem(4,"Randomize Key and Lengths",true,o.includeTiming);
  for(int i=0;i<9;i++)groups.addItem(10+i,lockNames[i],true,o.groups[i]);
  menu.addSubMenu("Lock Groups",groups);
  PopupMenu parameters;
  auto mask=effectiveLocks(o);
  for(int j=0;j<lockSections.size();j++){
   PopupMenu section;int protectedCount=0;
   for(int id=0;id<Count;id++)if(lockSection(id)==j){
    section.addItem(500+id,s.params[id]->getName(64),true,mask[id]);
    if(mask[id])++protectedCount;
   }
   parameters.addSubMenu(lockSections[j]+(protectedCount?"  ("+String(protectedCount)+")":String()),section);
  }
  menu.addSubMenu("Individual Parameters",parameters);
  menu.addItem(7,"Lock All",!mask.all());
  menu.addItem(5,"Unlock All",effectiveLocks(o).any());
  menu.addSeparator();menu.addItem(6,"Randomize Seed Only",!effectiveLocks(o)[Seed]);
  menu.showMenuAsync(PopupMenu::Options().withTargetComponent(this).withMousePosition(),[safe=Component::SafePointer<Editor>(this)](int n){
   if(!n||!safe)return;
   if(n>=500&&n<500+Count){safe->lockParameter(n-500,false);return;}
   auto& proc=safe->s;Edit edit(proc,safe->history);auto opt=*proc.options.load();
   if(n<=3)opt.strength=n-1;
   else if(n==4)opt.includeTiming=!opt.includeTiming;
   else if(n==5){opt.groups.reset();opt.locked.reset();}
   else if(n==6){if(!effectiveLocks(opt)[Seed])proc.set(Seed,1+Random::getSystemRandom().nextInt(999999));return;}
   else if(n==7){opt.locked.set();opt.groups.reset();}
   else opt.groups.flip(n-10);
   proc.editOptions(opt);
  });
 }
 bool keyPressed(const KeyPress& key)override{
  if(!key.getModifiers().isCommandDown())return false;
  if(key.isKeyCode('Z')||key.isKeyCode('Y')){history.move(s,key.isKeyCode('Y')||key.getModifiers().isShiftDown());return true;}
  return false;
 }
 void exportAudio(int id,bool drag){
  auto b=s.bank.load();if(b->setup!=s.settings()){status(String::fromUTF8("Rendering · Please wait"));return;}
  auto folder=exports();if(folder.createDirectory().failed()){status(String::fromUTF8("Export folder unavailable"));return;}
  auto& state=b->setup;int k=id-DragR;
  auto mode=modes[state.p[k==1?ImpactMode:BubbleMode]];
  if(k==2&&state.p[ImpactMode]!=state.p[BubbleMode])mode+=" + "+modes[state.p[ImpactMode]];
  if(k!=0&&state.p[Level+3]&&!state.p[Mute+3])mode+=" - "+drumName(state.p);
  if(state.p[RiseFamily]||state.p[HitFamily]){
   mode=k==2?voiceLabel(state.p,false)+" + "+voiceLabel(state.p,true):voiceLabel(state.p,k!=0);
   if(k!=1&&state.p[RiseFamily])mode="Reverse "+mode;
   if(k!=0&&state.p[ReverseHit])mode+=" (reversed hit)";
  }
  auto label=String("Undertow - ")+s.getProgramName(s.getCurrentProgram())+" - "+characters[state.p[Character]]+" - "+mode+" - "+StringArray{"Riser","Impact","Transition"}[k]+" - "+keys[state.p[Root]]+" - "+String(state.bpm,2)+"bpm - "+String(state.p[Seed]);
  auto file=folder.getNonexistentChildFile(label,".wav");
  if(!saveWave(file,*b,k,s.value(Gain))){status("Could not write the WAV file.");return;}
  status(file.getFileName()+" saved");
  if(drag&&!DragAndDropContainer::performExternalDragDropOfFiles({file.getFullPathName()},false,this))status(String::fromUTF8("WAV saved to the export folder. Drag did not start."));
 }
 bool continuous(int id){
  if(id>SpaceMode&&id<Count)return true;
  if(id>=RiseFamily)return id==RiseTone||id==HitTone||id==RiseDecay||id==HitDecay;
  if(id==DrumDamp)return true;
  if(id>=HitBubbles)return id<Character&&airId(id)!=Noise;
  id=localId(id);return (id>=Seed&&id<Mute)||(id>=Curve&&id<=Gain)||(id>=RateStart&&id<ImpactMode&&id!=Period&&id!=PingTime);
 }
 void mouseDown(const MouseEvent& e)override{
  int id=at(pos(e));active=-1;dragged=false;
  if(id<0)return;
  if(e.mods.isPopupMenu()){int target=lockTarget(id);if(target>=0)lockParameter(target);return;}
  if(id==Undo||id==Redo){history.move(s,id==Redo);return;}
  if(id==Actions){fileMenu();return;}
  if(id==RandomMenu){randomMenu();return;}
  if(id>=DragR&&id<=DragBoth){active=id;return;}
  if(continuous(id)){dragStart=s.capture();active=id;original=s.value(id);s.params[id]->beginChangeGesture();return;}
  Edit edit(s,history);
  if(id==RenderQuality||id==RiseBlend||id==HitBlend){s.set(id,!s.value(id));return;}
  if(id>=RiseFamily&&id<Count){pick(id);return;}
  if(id==ReverseHit){s.set(id,!s.value(id));return;}
  if(id==Cut||id==ReleaseFX){pick(id);return;}
  if(id==SlotA||id==SlotB||id==CopyAB){selectSide(s,id==SlotB,id==CopyAB);return;}
  if(id==EnableDrum){enableDrum();s.set(Mute+3,0);return;}
  if(id==PrevDrum||id==NextDrum){
   const int count=shellNames.size()+drumVoices.size()-1;
   chooseDrum((drumIndex()+count+(id==PrevDrum?-1:1))%count);return;
  }
  if(id==RiserPanel||id==ImpactPanel){repaint();
   modOffset=id==RiserPanel?0:bankWidth;
   return;
  }
  if(id>=Home&&id<=SpaceTab){page=id;flash=0;repaint();return;}
  if(id==FlipAir||id==FlipRate){
   const int a=(id==FlipAir?FreqA:AirRateA)+(modOffset?airWidth:0),old=s.value(a);
   s.set(a,s.value(a+1));s.set(a+1,old);return;
  }
  if(id==ResetSweep){auto def=program(0);int start=modOffset?HitNoise:Noise;
   for(int i=start+1;i<start+airWidth;i++)s.set(i,def[i]);return;}
  if(id==Reverse){int a=s.value(RateStart+modOffset);s.set(RateStart+modOffset,s.value(RateEnd+modOffset));s.set(RateEnd+modOffset,a);return;}
  if(id==Sketch){
   auto def=program(0);for(int i=BubbleMode;i<ImpactMode;i++)s.set(i+modOffset,def[i+modOffset]);
   const int mix=modOffset?HitBubbles:Bubbles;if(s.value(mix)==0)s.set(mix,75);
   s.set(BubbleMode+modOffset,2);s.set(modOffset?Tail:Rise,5);s.set(Period+modOffset,5);return;
  }
  if(id==Program||airId(id)==Noise||id<Seed||id==Gate||localId(id)==BubbleMode||localId(id)==PitchShape||localId(id)==Period||localId(id)==PingTime){pick(id);return;}
  if(id>=Mute&&id<Dice){s.set(id,!s.value(id));return;}
  if(id>=Dice&&id<Curve){randomise(s,Random::getSystemRandom(),id-Dice);return;}
  if(id==Prev||id==Next){
   int i=s.getCurrentProgram();s.setCurrentProgram(i<firstBasic?firstBasic:firstBasic+(i-firstBasic+(id==Prev?2:1))%3);
  }
  if(id>=Core&&id<=Abyss)s.set(Character,id-Core);
  if(id==Roll){if(effectiveLocks(*s.options.load()).all())status("All parameters are locked");else randomise(s,Random::getSystemRandom());}
  if(id>=PlayR&&id<=Stop)s.preview=id-PlayR;
  
  if(id==Remove)s.clearSample();
  if(id==SampleOpen)choose(id);
 }
 void mouseDrag(const MouseEvent& e)override{
  if(active<0)return;
  if(active>=DragR){if(!dragged&&e.getDistanceFromDragStart()>5){dragged=true;exportAudio(active,true);}return;}
  float delta=float(-e.getDistanceFromDragStartY())*H/getHeight();
  if((active>=Level&&active<Mute)||active==Gain)delta=e.getDistanceFromDragStartX()*(float(W)/getWidth())*(active==Gain?.35f:.7142857f);
  if(active==Seed)delta*=13;
  if(airId(active)==AirRateA||airId(active)==AirRateB||localId(active)==RateStart||localId(active)==RateEnd)delta*=3;
  if(localId(active)==PitchOffset||localId(active)==PitchDepth||localId(active)==PitchLift)delta*=.5f;
  if(active>=Curve&&active<Gain)delta*=100.f/126;
  if(airId(active)==FreqA||airId(active)==FreqB){
   s.set(active,int(round(original*exp2(delta*(e.mods.isShiftDown()?.003f:.024f)))),false);return;
  }
  s.set(active,original+int(round(delta*(e.mods.isShiftDown()?.15f:1.f))),false);
 }
 void mouseUp(const MouseEvent&)override{
  int id=active;active=-1;
  if(id>=0&&id<Count){s.params[id]->endChangeGesture();if(dragStart)history.changed(s,*dragStart);dragStart.reset();}
  else if(id>=DragR&&id<=DragBoth&&!dragged)exportAudio(id,false);
 }
 void mouseDoubleClick(const MouseEvent& e)override{
  int id=at(pos(e));if(id>=0&&continuous(id)&&!e.mods.isPopupMenu()){Edit edit(s,history);s.set(id,program(s.getCurrentProgram())[id]);}
 }
};
}
AudioProcessorEditor* Synth::createEditor(){return new Editor(*this);}
}
