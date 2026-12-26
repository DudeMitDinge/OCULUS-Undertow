#pragma once
#include "Engine.h"
#include <bitset>
namespace undertow {
struct Sound {
 int number=firstBasic;Patch p{};Sample sample;
 bool operator==(const Sound&) const=default;
};
struct Options {
 std::bitset<Count> locked;
 std::bitset<9> groups;
 int strength=1;
 bool includeTiming=false,b=false;
 std::shared_ptr<const Sound> other;
 bool operator==(const Options&) const=default;
};
struct Snapshot {
 Sound sound;Options options;
 bool operator==(const Snapshot&)const=default;
};
// Some versions of Apple libc++ provide only the shared_ptr atomic free functions.
#if defined(__cpp_lib_atomic_shared_ptr)
template <typename Ptr> using AtomicPtr = std::atomic<Ptr>;
#else
template <typename Ptr> class AtomicPtr {
 Ptr value;
public:
 explicit AtomicPtr(Ptr initial = {}) : value(std::move(initial)) {}
 AtomicPtr(const AtomicPtr&) = delete;
 AtomicPtr& operator=(const AtomicPtr&) = delete;
 Ptr load() const noexcept { return std::atomic_load(&value); }
 void store(Ptr next) noexcept { std::atomic_store(&value, std::move(next)); }
 Ptr exchange(Ptr next) noexcept { return std::atomic_exchange(&value, std::move(next)); }
};
#endif
struct History;
class Synth final : public AudioProcessor,private Thread {
public:
 Synth();~Synth()override;
 const String getName()const override{return "OCULUS Undertow";}
 bool acceptsMidi()const override{return true;}
 bool producesMidi()const override{return false;}
 double getTailLengthSeconds()const override{return 0;}
 bool isBusesLayoutSupported(const BusesLayout& l)const override{return l.getMainInputChannelSet().isDisabled()&&l.getMainOutputChannelSet()==AudioChannelSet::stereo();}
 void prepareToPlay(double,int)override;
 void releaseResources()override;
 void processBlock(AudioBuffer<float>&,MidiBuffer&)override;
 bool hasEditor()const override{return true;}
 AudioProcessorEditor* createEditor()override;
 int getNumPrograms()override{return programCount;}
 int getCurrentProgram()override{return current.load();}
 const String getProgramName(int i)override{if(i>=firstBasic&&i<programCount)return basics[i-firstBasic];return presets[std::clamp(i,0,35)].name;}
 void changeProgramName(int,const String&)override{}
 void setCurrentProgram(int)override;
 void getStateInformation(MemoryBlock&)override;
 void setStateInformation(const void*,int)override;
 Snapshot capture()const;
 void restore(const Snapshot&,bool gesture=true);
 bool readState(const void*,int,Snapshot&)const;
 bool loadPreset(const File&);
 bool savePreset(const File&);
 void editOptions(Options);
 AtomicPtr<std::shared_ptr<const Options>> options{std::make_shared<Options>()};
 std::atomic<unsigned> revision{0};
 std::shared_ptr<History> history;
 std::atomic<bool> exporting{false};
 ThreadPool exportPool{1};
 RangedAudioParameter* params[Count]{};
 int value(int i)const{return int(std::round(params[i]->convertFrom0to1(params[i]->getValue())));}
 Setup settings()const;
 void set(int i,int v,bool gesture=true);
 bool importWave(File);
 void clearSample(){sample.store(nullptr);updateHostDisplay(ChangeDetails().withNonParameterStateChanged(true));}
 AtomicPtr<Sample> sample{};
 AtomicPtr<BankPtr> bank{};
 std::atomic<int> preview{-1},playing{-1};
 std::atomic<float> progress{0};
 std::atomic<double> tempo{120},beats{4};
 std::atomic<int> numerator{4},denominator{4};
private:
 void run()override;
 void rebuild(const Setup&);
 struct Voice{BankPtr data;double cursor=0,step=1;int part=0,key=0,ch=0,release=0;bool pair=false;float velocity=1;};
 std::array<Voice,6> voices{};
 std::atomic<int> current{firstBasic};
 #if JUCE_MAC
 std::atomic<int> lastAUProgram{-1};
 #endif
 void syncAUProgram();
 std::atomic<bool> offline{false};
 double sr=48000;
 static constexpr int taps=64,phases=256;
 std::array<std::array<float,taps>,phases+1> sincBank{};
 SmoothedValue<double> master{1.};
 std::mutex buildLock;
 std::vector<BankPtr> retired;
};
}
