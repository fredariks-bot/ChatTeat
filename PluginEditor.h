#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class TransparentCompressorAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit TransparentCompressorAudioProcessorEditor (TransparentCompressorAudioProcessor&);
    ~TransparentCompressorAudioProcessorEditor() override = default;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    TransparentCompressorAudioProcessor& audioProcessor;
    juce::Slider threshold, ratio, attack, release, output;
    juce::ToggleButton autoRelease, softClip;
    juce::ComboBox character, oversampling;
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;
    using ComboAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    std::unique_ptr<SliderAttachment> thresholdAttachment, ratioAttachment, attackAttachment,
                                      releaseAttachment, outputAttachment;
    std::unique_ptr<ButtonAttachment> autoReleaseAttachment, softClipAttachment;
    std::unique_ptr<ComboAttachment> characterAttachment, oversamplingAttachment;
    void setupSlider (juce::Slider&, const juce::String&);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TransparentCompressorAudioProcessorEditor)
};
