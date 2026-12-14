#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class FeedbackAudioProcessorEditor final : public juce::AudioProcessorEditor,
                                           private juce::Timer
{
public:
    explicit FeedbackAudioProcessorEditor (FeedbackAudioProcessor&);
    ~FeedbackAudioProcessorEditor() override;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;

    FeedbackAudioProcessor& proc;
    juce::LookAndFeel_V4 lookAndFeel;
    juce::Slider threshold, ratio, attack, release, makeup, mix;
    juce::Label title, subtitle;
    juce::Label thresholdLabel, ratioLabel, attackLabel, releaseLabel, makeupLabel, mixLabel;
    juce::ToggleButton feedback, autoRelease, color, softClip;
    juce::ComboBox oversampling;

    std::unique_ptr<SliderAttachment> thresholdAttachment, ratioAttachment, attackAttachment,
                                      releaseAttachment, makeupAttachment, mixAttachment;
    std::unique_ptr<ButtonAttachment> feedbackAttachment, autoReleaseAttachment,
                                     colorAttachment, softClipAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> oversamplingAttachment;

    void styleSlider (juce::Slider&, const juce::String& suffix);
    void styleLabel (juce::Label&, const juce::String& text);
    void timerCallback() override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FeedbackAudioProcessorEditor)
};
