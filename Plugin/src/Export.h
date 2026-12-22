#pragma once
#include "Plugin.h"
namespace undertow {
inline bool saveWave(File file,const Bank& b,int which,int gainDb){
 TemporaryFile temp(file);
 {
  FileOutputStream out(temp.getFile(),131072);
  if(!out.openedOk())return false;
  const auto& a=b.output(0);const auto& hit=b.output(1);
  const int offset=int(round(b.setup.duration(0)*SR));
  const int frames=which==2?std::max(a.length(),offset+hit.length()):b.output(which).length();
  if(!frames)return false;
  auto bytes=6*frames;
  out.write("RIFF",4);out.writeInt(36+bytes);out.write("WAVEfmt ",8);out.writeInt(16);
  out.writeShort(1);out.writeShort(2);out.writeInt(48000);out.writeInt(288000);
  out.writeShort(6);out.writeShort(24);out.write("data",4);out.writeInt(bytes);
  auto gain=Decibels::decibelsToGain(double(gainDb),-60.);
  uint8_t block[6144];
  for(int i=0;i<frames;i+=1024){
   int n=std::min(1024,frames-i);auto* p=block;
   for(int j=i;j<i+n;j++){
    float l=0,r=0;
    if(which!=1&&j<a.length()){l=a.l[j];r=a.r[j];}
    int t=which==2?j-offset:j;
    if(which!=0&&t>=0&&t<hit.length()){l+=hit.l[t];r+=hit.r[t];}
    for(float x:{l,r}){
     int v=int(round(std::clamp(x*gain,-1.,1.)*8388607));*p++=uint8_t(v);*p++=uint8_t(v>>8);*p++=uint8_t(v>>16);
    }
   }
   if(!out.write(block,n*6))return false;
  }
  out.flush();if(out.getStatus().failed())return false;
 }
 return temp.overwriteTargetFileWithTemporary();
}
// Render one isolated layer at a time. Never modify the live Solo buttons.
inline int saveLayers(File folder,Setup setup,int gain,int which){
 if(folder.createDirectory().failed())return -1;
 int written=0;
 const StringArray names{"Bubbles","Air","FM","Drums","Sub","Sample"};
 for(int j=0;j<6;j++){
  if(setup.p[Mute+j]||!setup.p[Level+j]||(j==5&&!setup.sample)||(which==0&&j>=3))continue;
  for(int t=0;t<6;t++)setup.p[Solo+t]=t==j;
  Bank b;b.setup=setup;
  bool audible=false;
  for(int k=0;k<2;k++){
   if(which!=2&&which!=k)continue;
   if(!k&&j>=3)continue;
   b.audio[k]=std::make_shared<Audio>(generate(setup,k!=0,true));const auto& a=*b.audio[k];
   for(int i=0;i<a.length()&&!audible;i++)audible=abs(a.l[i])+abs(a.r[i])>1.e-7f;
  }
  if(!audible)continue;
  auto label=names[j];
  if(j==1){
   if(which==2&&(setup.p[RiseFamily]||setup.p[HitFamily]))label="Air and Cymbals";
   else if(which!=2&&setup.p[familyId(which==1)])label=voiceLabel(setup.p,which==1);
  }
  if(!saveWave(folder.getNonexistentChildFile("0"+String(j+1)+" - "+label,".wav"),b,which,gain))return -1;
  ++written;
 }
 return written;
}
}
