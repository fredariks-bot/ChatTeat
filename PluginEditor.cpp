#include "PluginEditor.h"

TransparentCompressorAudioProcessorEditor::TransparentCompressorAudioProcessorEditor
    (TransparentCompressorAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (620, 360);
    setupSlider (threshold, "Threshold");
    setupSlider (ratio, "Ratio");
    setupSlider (attack, "Attack");
    setupSlider (release, "Release");
    setupSlider (output, "Output");
    autoRelease.setButtonText ("Auto Release");
    softClip.setButtonText ("Soft Clip");
    character.addItem ("Clean", 1); character.addItem ("Color", 2);
    oversampling.addItem ("Off", 1); oversampling.addItem ("2x", 2); oversampling.addItem ("4x", 3);
    addAndMakeVisible (autoRelease); addAndMakeVisible (softClip);
    addAndMakeVisible (character); addAndMakeVisible (oversampling);

    auto& state = audioProcessor.parameters;
    thresholdAttachment = std::make_unique<SliderAttachment>(state, "threshold", threshold);
    ratioAttachment = std::make_unique<SliderAttachment>(state, "ratio", ratio);
    attackAttachment = std::make_unique<SliderAttachment>(state, "attack", attack);
    releaseAttachment = std::make_unique<SliderAttachment>(state, "release", release);
    outputAttachment = std::make_unique<SliderAttachment>(state, "makeup", output);
    autoReleaseAttachment = std::make_unique<ButtonAttachment>(state, "autoRelease", autoRelease);
    softClipAttachment = std::make_unique<ButtonAttachment>(state, "softClip", softClip);
    characterAttachment = std::make_unique<ComboAttachment>(state, "character", character);
    oversamplingAttachment = std::make_unique<ComboAttachment>(state, "oversampling", oversampling);
}

void TransparentCompressorAudioProcessorEditor::setupSlider (juce::Slider& s, const juce::String& name)
{
    s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 80, 22);
    s.setName (name);
    addAndMakeVisible (s);
}

void TransparentCompressorAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff171b22));
    g.setColour (juce::Colour (0xffe8edf2));
    g.setFont (juce::FontOptions (24.0f, juce::Font::bold));
    g.drawText ("TRANSPARENT COMPRESSOR", 22, 14, 570, 32, juce::Justification::centredLeft);
    g.setColour (juce::Colour (0xff54d6d0));
    g.fillRoundedRectangle (22.0f, 52.0f, 576.0f, 2.0f, 1.0f);
    g.setColour (juce::Colour (0xff9ca8b8));
    g.setFont (juce::FontOptions (12.0f));
    g.drawText ("JUCE VST3 starter • Clean / Color • Auto Release • Soft Clip", 22, 326, 576, 20,
                juce::Justification::centredLeft);
    const juce::StringArray labels {"THRESHOLD", "RATIO", "ATTACK", "RELEASE", "OUTPUT"};
    for (int i = 0; i < labels.size(); ++i)
        g.drawText (labels[i], 20 + i * 118, 72, 110, 18, juce::Justification::centred);
}

void TransparentCompressorAudioProcessorEditor::resized()
{
    const int y = 94, w = 110, h = 145;
    juce::Slider* sliders[] = { &threshold, &ratio, &attack, &release, &output };
    for (int i = 0; i < 5; ++i)
        sliders[i]->setBounds (20 + i * 118, y, w, h);
    autoRelease.setBounds (28, 260, 140, 28);
    softClip.setBounds (176, 260, 110, 28);
    character.setBounds (310, 260, 120, 28);
    oversampling.setBounds (440, 260, 130, 28);
}
