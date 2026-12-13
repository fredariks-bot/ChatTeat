#pragma once
#include <JuceHeader.h>
class FeedbackAudioProcessor final : public juce::AudioProcessor {
public:
 FeedbackAudioProcessor();
 void prepareToPlay(double,int) override; void releaseResources() override {}
 bool isBusesLayoutSupported(const BusesLayout&) const override;
 void processBlock(juce::AudioBuffer<float>&,juce::MidiBuffer&) override;
 juce::AudioProcessorEditor* createEditor() override; bool hasEditor() const override{return true;}
 const juce::String getName() const override{return JucePlugin_Name;}
 bool acceptsMidi() const override{return false;} bool producesMidi() const override{return false;}
 bool isMidiEffect() const override{return false;} double getTailLengthSeconds() const override{return 0;}
 int getNumPrograms() override{return 1;} int getCurrentProgram() override{return 0;}
 void setCurrentProgram(int) override{} const juce::String getProgramName(int) override{return {};}
 void changeProgramName(int,const juce::String&) override{}
 void getStateInformation(juce::MemoryBlock&) override; void setStateInformation(const void*,int) override;
 juce::AudioProcessorValueTreeState parameters;
 std::atomic<float> inputPeak{0},outputPeak{0},gainReductionDb{0};
private:
 static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
 float envelope=0, gain=1; double sr=44100;
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FeedbackAudioProcessor)
};