#include "PluginProcessor.h"
#include "PluginEditor.h"
FeedbackAudioProcessor::FeedbackAudioProcessor():AudioProcessor(BusesProperties().withInput("Input",juce::AudioChannelSet::stereo(),true).withOutput("Output",juce::AudioChannelSet::stereo(),true)),parameters(*this,nullptr,"STATE",createParameterLayout()){}
juce::AudioProcessorValueTreeState::ParameterLayout FeedbackAudioProcessor::createParameterLayout(){
 using namespace juce; std::vector<std::unique_ptr<RangedAudioParameter>> p;
 auto f=[&](const char* id,const char* name,float lo,float hi,float d,float step,const String& unit){p.push_back(std::make_unique<AudioParameterFloat>(ParameterID{id,1},name,NormalisableRange<float>(lo,hi,step),d,unit));};
 f("threshold","Threshold",-48,0,-18,.1f," dB"); f("ratio","Ratio",1,20,4,.1f,":1"); f("attack","Attack",.1f,100,10,.1f," ms"); f("release","Release",10,1000,250,1," ms"); f("makeup","Makeup", -12,24,3,.1f," dB"); f("mix","Mix",0,100,100,.1f," %");
 p.push_back(std::make_unique<AudioParameterBool>(ParameterID{"feedback",1},"Feedback",true));
 p.push_back(std::make_unique<AudioParameterBool>(ParameterID{"autoRelease",1},"Auto Release",true));
 p.push_back(std::make_unique<AudioParameterBool>(ParameterID{"color",1},"Color",false));
 p.push_back(std::make_unique<AudioParameterBool>(ParameterID{"softClip",1},"Soft Clip",false));
 p.push_back(std::make_unique<AudioParameterChoice>(ParameterID{"oversampling",1},"Oversampling",StringArray{"Off","2x","4x"},0));
 return {p.begin(),p.end()};
}
void FeedbackAudioProcessor::prepareToPlay(double s,int){sr=s;envelope=0;gain=1;inputPeak=0;outputPeak=0;gainReductionDb=0;}
bool FeedbackAudioProcessor::isBusesLayoutSupported(const BusesLayout& l)const{auto i=l.getMainInputChannelSet(),o=l.getMainOutputChannelSet();return i==o&&(o==juce::AudioChannelSet::mono()||o==juce::AudioChannelSet::stereo());}
void FeedbackAudioProcessor::processBlock(juce::AudioBuffer<float>& b,juce::MidiBuffer&){
 juce::ScopedNoDenormals noDenormals; const int n=b.getNumSamples(),chs=b.getNumChannels();
 auto v=[this](const char* id){return parameters.getRawParameterValue(id)->load();};
 const bool fb=v("feedback")>.5f, ar=v("autoRelease")>.5f, col=v("color")>.5f, clip=v("softClip")>.5f;
 const float th=v("threshold"),ratio=juce::jmax(1.0f,v("ratio")),make=juce::Decibels::decibelsToGain(v("makeup")),mix=v("mix")*.01f;
 const float a=std::exp(-1.0f/(float(sr)*v("attack")*.001f));
 const float rel=v("release")*(ar?juce::jlimit(.55f,1.8f,1.15f-(ratio-1)*.025f):1);
 const float r=std::exp(-1.0f/(float(sr)*rel*.001f)); float ip=0,op=0,gr=0;
 for(int i=0;i<n;++i){float det=0;for(int c=0;c<chs;++c)det=juce::jmax(det,std::abs(b.getReadPointer(c)[i]));ip=juce::jmax(ip,det);
 const float sense=fb?det*gain:det,coef=sense>envelope?a:r;envelope=coef*envelope+(1-coef)*sense;
 const float db=juce::Decibels::gainToDecibels(juce::jmax(envelope,1e-8f));float target=1;
 if(db>th)target=juce::Decibels::decibelsToGain(-(db-th)*(1-1/ratio));
 gain+=(target-gain)*.35f;gr+=juce::jmax(0.0f,-juce::Decibels::gainToDecibels(juce::jmax(gain,1e-6f)));
 for(int c=0;c<chs;++c){float dry=b.getReadPointer(c)[i],wet=dry*gain*make;if(col)wet=std::tanh(wet*1.25f)/std::tanh(1.25f);if(clip)wet=std::tanh(wet*1.15f)/std::tanh(1.15f);b.getWritePointer(c)[i]=dry*(1-mix)+wet*mix;op=juce::jmax(op,std::abs(b.getReadPointer(c)[i]));}}
 inputPeak=ip;outputPeak=op;gainReductionDb=n?gr/float(n):0;
}
juce::AudioProcessorEditor* FeedbackAudioProcessor::createEditor(){return new FeedbackAudioProcessorEditor(*this);}
void FeedbackAudioProcessor::getStateInformation(juce::MemoryBlock& d){auto s=parameters.copyState();std::unique_ptr<juce::XmlElement>x(s.createXml());copyXmlToBinary(*x,d);}
void FeedbackAudioProcessor::setStateInformation(const void*d,int n){std::unique_ptr<juce::XmlElement>x(getXmlFromBinary(d,n));if(x&&x->hasTagName(parameters.state.getType()))parameters.replaceState(juce::ValueTree::fromXml(*x));}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new FeedbackAudioProcessor();}