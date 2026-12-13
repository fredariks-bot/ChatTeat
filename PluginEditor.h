#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class CompressorLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    CompressorLookAndFeel();
    void drawRotarySlider (juce::Graphics&, int, int, int, int, float, float, float,
                           juce::Slider&) override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&,
                               bool, bool) override;
    void drawComboBox (juce::Graphics&, int, int, bool, int, int, int, int,
                       juce::ComboBox&) override;
};

class TransparentCompressorAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit TransparentCompressorAudioProcessorEditor (TransparentCompressorAudioProcessor&);
    ~TransparentCompressorAudioProcessorEditor() override;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    TransparentCompressorAudioProcessor& audioProcessor;
    CompressorLookAndFeel lookAndFeel;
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
