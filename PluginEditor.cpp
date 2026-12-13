#include "PluginEditor.h"

namespace
{
const juce::Colour background (0xff10151d);
const juce::Colour panel (0xff171f2a);
const juce::Colour panelEdge (0xff2b3948);
const juce::Colour cyan (0xff29d7f2);
const juce::Colour textMain (0xffeef5fb);
const juce::Colour textMuted (0xff91a5b8);
}

CompressorLookAndFeel::CompressorLookAndFeel()
{
    setColour (juce::Slider::textBoxTextColourId, textMain);
    setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff0c1118));
    setColour (juce::Slider::textBoxOutlineColourId, panelEdge);
    setColour (juce::ComboBox::textColourId, textMain);
    setColour (juce::ComboBox::backgroundColourId, juce::Colour (0xff0c121a));
    setColour (juce::ComboBox::outlineColourId, panelEdge);
    setColour (juce::PopupMenu::backgroundColourId, panel);
    setColour (juce::PopupMenu::textColourId, textMain);
    setColour (juce::ToggleButton::textColourId, textMain);
}

void CompressorLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h,
                                               float position, float startAngle, float endAngle,
                                               juce::Slider&)
{
    const auto diameter = (float) juce::jmin (w - 18, h - 38);
    const auto cx = (float) x + (float) w * 0.5f;
    const auto cy = (float) y + (float) h * 0.43f;
    const auto radius = diameter * 0.5f;
    const auto bounds = juce::Rectangle<float> (cx - radius, cy - radius, diameter, diameter);
    const auto angle = startAngle + position * (endAngle - startAngle);

    g.setColour (juce::Colour (0xff080c12));
    g.fillEllipse (bounds.expanded (4.0f));
    g.setColour (panelEdge);
    g.drawEllipse (bounds.expanded (2.0f), 1.5f);
    g.setColour (juce::Colour (0xff273443));
    g.fillEllipse (bounds);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff63788b), bounds.getX(), bounds.getY(),
                                             juce::Colour (0xff19232f), bounds.getRight(), bounds.getBottom(), false));
    g.fillEllipse (bounds.reduced (5.0f));
    g.setColour (juce::Colour (0xff0b121a));
    g.drawEllipse (bounds.reduced (8.0f), 1.0f);

    juce::Path arc;
    arc.addCentredArc (cx, cy, radius + 7.0f, radius + 7.0f, 0.0f,
                       startAngle, angle, true);
    g.setColour (cyan.withAlpha (0.18f));
    g.strokePath (arc, juce::PathStrokeType (5.0f, juce::PathStrokeType::curved,
                                             juce::PathStrokeType::rounded));
    g.setColour (cyan);
    g.strokePath (arc, juce::PathStrokeType (2.8f, juce::PathStrokeType::curved,
                                             juce::PathStrokeType::rounded));

    juce::Path pointer;
    pointer.addRoundedRectangle (-1.8f, -radius + 12.0f, 3.6f, radius * 0.45f, 1.8f);
    g.setColour (textMain);
    g.fillPath (pointer, juce::AffineTransform::rotation (angle).translated (cx, cy));
    g.setColour (juce::Colour (0xffb7c8d6));
    g.fillEllipse (cx - 3.0f, cy - 3.0f, 6.0f, 6.0f);
}

void CompressorLookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& button,
                                                    const juce::Colour&, bool highlighted, bool down)
{
    auto bounds = button.getLocalBounds().toFloat().reduced (1.0f);
    const bool active = button.getToggleState();
    g.setColour (active ? juce::Colour (0xff123c4b) : juce::Colour (0xff111923));
    g.fillRoundedRectangle (bounds, 8.0f);
    g.setColour (active ? cyan : panelEdge);
    g.drawRoundedRectangle (bounds, 8.0f, active ? 1.5f : 1.0f);
    if (highlighted || down)
    {
        g.setColour (cyan.withAlpha (0.10f));
        g.fillRoundedRectangle (bounds, 8.0f);
    }
}

void CompressorLookAndFeel::drawComboBox (juce::Graphics& g, int w, int h, bool,
                                           int, int, int, int, juce::ComboBox& box)
{
    auto bounds = juce::Rectangle<float> (0.5f, 0.5f, (float) w - 1.0f, (float) h - 1.0f);
    g.setColour (juce::Colour (0xff111923));
    g.fillRoundedRectangle (bounds, 7.0f);
    g.setColour (box.hasKeyboardFocus (true) ? cyan : panelEdge);
    g.drawRoundedRectangle (bounds, 7.0f, 1.0f);
    juce::Path arrow;
    arrow.addTriangle ((float) w - 21.0f, (float) h * 0.42f,
                       (float) w - 12.0f, (float) h * 0.42f,
                       (float) w - 16.5f, (float) h * 0.62f);
    g.setColour (cyan);
    g.fillPath (arrow);
}

TransparentCompressorAudioProcessorEditor::TransparentCompressorAudioProcessorEditor
    (TransparentCompressorAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&lookAndFeel);
    setSize (900, 560);

    setupSlider (threshold, "Threshold");
    setupSlider (ratio, "Ratio");
    setupSlider (attack, "Attack");
    setupSlider (release, "Release");
    setupSlider (output, "Output Gain");

    autoRelease.setButtonText ("AUTO RELEASE");
    softClip.setButtonText ("SOFT CLIP");
    autoRelease.setClickingTogglesState (true);
    softClip.setClickingTogglesState (true);
    character.addItem ("Clean", 1);
    character.addItem ("Color", 2);
    oversampling.addItem ("Off", 1);
    oversampling.addItem ("2x", 2);
    oversampling.addItem ("4x", 3);
    addAndMakeVisible (autoRelease);
    addAndMakeVisible (softClip);
    addAndMakeVisible (character);
    addAndMakeVisible (oversampling);

    auto& state = audioProcessor.parameters;
    thresholdAttachment = std::make_unique<SliderAttachment> (state, "threshold", threshold);
    ratioAttachment = std::make_unique<SliderAttachment> (state, "ratio", ratio);
    attackAttachment = std::make_unique<SliderAttachment> (state, "attack", attack);
    releaseAttachment = std::make_unique<SliderAttachment> (state, "release", release);
    outputAttachment = std::make_unique<SliderAttachment> (state, "makeup", output);
    autoReleaseAttachment = std::make_unique<ButtonAttachment> (state, "autoRelease", autoRelease);
    softClipAttachment = std::make_unique<ButtonAttachment> (state, "softClip", softClip);
    characterAttachment = std::make_unique<ComboAttachment> (state, "character", character);
    oversamplingAttachment = std::make_unique<ComboAttachment> (state, "oversampling", oversampling);
}

TransparentCompressorAudioProcessorEditor::~TransparentCompressorAudioProcessorEditor()
{
    setLookAndFeel (nullptr);
}

void TransparentCompressorAudioProcessorEditor::setupSlider (juce::Slider& s, const juce::String& name)
{
    s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 88, 24);
    s.setName (name);
    s.setColour (juce::Slider::textBoxTextColourId, textMain);
    s.setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff0c1118));
    s.setColour (juce::Slider::textBoxOutlineColourId, panelEdge);
    addAndMakeVisible (s);
}

void TransparentCompressorAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (background);
    auto area = getLocalBounds().toFloat();

    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff1a2532), 0.0f, 0.0f,
                                             background, 0.0f, area.getHeight(), false));
    g.fillRoundedRectangle (area.reduced (5.0f), 14.0f);

    g.setColour (juce::Colour (0xff0b1119));
    g.fillRoundedRectangle (10.0f, 10.0f, 880.0f, 66.0f, 10.0f);
    g.setColour (panelEdge);
    g.drawRoundedRectangle (10.0f, 10.0f, 880.0f, 66.0f, 10.0f, 1.0f);

    juce::Path logo;
    logo.startNewSubPath (28.0f, 47.0f);
    logo.cubicTo (39.0f, 47.0f, 40.0f, 24.0f, 48.0f, 27.0f);
    logo.cubicTo (55.0f, 31.0f, 54.0f, 48.0f, 66.0f, 37.0f);
    g.setColour (cyan);
    g.strokePath (logo, juce::PathStrokeType (3.0f, juce::PathStrokeType::curved,
                                               juce::PathStrokeType::rounded));
    g.setColour (textMain);
    g.setFont (juce::FontOptions (25.0f, juce::Font::bold));
    g.drawText ("ChatTeat", 80, 19, 170, 30, juce::Justification::centredLeft);
    g.setColour (cyan);
    g.setFont (juce::FontOptions (12.0f, juce::Font::bold));
    g.drawText ("COMPRESSOR  /  VST3", 82, 47, 190, 16, juce::Justification::centredLeft);
    g.setColour (textMuted);
    g.setFont (juce::FontOptions (12.0f));
    g.drawText ("DYNAMICS PROCESSOR", 675, 35, 190, 20, juce::Justification::centredRight);

    // Main control panel
    g.setColour (panel);
    g.fillRoundedRectangle (18.0f, 88.0f, 864.0f, 260.0f, 12.0f);
    g.setColour (panelEdge);
    g.drawRoundedRectangle (18.0f, 88.0f, 864.0f, 260.0f, 12.0f, 1.0f);
    g.setColour (textMuted);
    g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    g.drawText ("LEVEL & RATIO", 35, 101, 240, 16, juce::Justification::centredLeft);
    g.drawText ("TIMING", 584, 101, 280, 16, juce::Justification::centredLeft);

    // Transfer curve card with grid and a gentle compressor curve
    g.setColour (juce::Colour (0xff0b121a));
    g.fillRoundedRectangle (300.0f, 125.0f, 266.0f, 192.0f, 8.0f);
    g.setColour (panelEdge);
    g.drawRoundedRectangle (300.0f, 125.0f, 266.0f, 192.0f, 8.0f, 8.0f, 1.0f);
    g.setColour (juce::Colour (0xff263746));
    for (int i = 1; i < 5; ++i)
    {
        const float gx = 300.0f + (266.0f / 5.0f) * (float) i;
        const float gy = 125.0f + (192.0f / 5.0f) * (float) i;
        g.drawLine (gx, 135.0f, gx, 307.0f, 0.7f);
        g.drawLine (310.0f, gy, 556.0f, gy, 0.7f);
    }
    juce::Path curve;
    curve.startNewSubPath (314.0f, 299.0f);
    curve.lineTo (384.0f, 229.0f);
    curve.lineTo (427.0f, 196.0f);
    curve.cubicTo (454.0f, 177.0f, 500.0f, 164.0f, 553.0f, 153.0f);
    g.setColour (cyan.withAlpha (0.12f));
    juce::Path fill = curve;
    fill.lineTo (553.0f, 299.0f);
    fill.lineTo (314.0f, 299.0f);
    fill.closeSubPath();
    g.fillPath (fill);
    g.setColour (cyan);
    g.strokePath (curve, juce::PathStrokeType (2.4f, juce::PathStrokeType::curved,
                                                juce::PathStrokeType::rounded));
    g.setColour (textMuted);
    g.setFont (juce::FontOptions (10.0f));
    g.drawText ("INPUT", 311, 300, 70, 12, juce::Justification::centredLeft);
    g.drawText ("OUTPUT", 490, 300, 65, 12, juce::Justification::centredRight);

    // Lower utility panel
    g.setColour (panel);
    g.fillRoundedRectangle (18.0f, 363.0f, 864.0f, 177.0f, 12.0f);
    g.setColour (panelEdge);
    g.drawRoundedRectangle (18.0f, 363.0f, 864.0f, 177.0f, 12.0f, 1.0f);
    g.setColour (textMuted);
    g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    g.drawText ("CHARACTER", 38, 379, 180, 16, juce::Justification::centredLeft);
    g.drawText ("PROCESSING", 255, 379, 200, 16, juce::Justification::centredLeft);
    g.drawText ("OUTPUT", 590, 379, 200, 16, juce::Justification::centredLeft);
    g.setColour (panelEdge);
    g.drawLine (230.0f, 390.0f, 230.0f, 518.0f, 1.0f);
    g.drawLine (560.0f, 390.0f, 560.0f, 518.0f, 1.0f);

    g.setColour (cyan.withAlpha (0.8f));
    g.fillRoundedRectangle (38.0f, 500.0f, 120.0f, 3.0f, 1.5f);
    g.setColour (textMuted);
    g.setFont (juce::FontOptions (11.0f));
    g.drawText ("Precision dynamics • Designed for mixing", 590, 507, 260, 16,
                juce::Justification::centredRight);
}

void TransparentCompressorAudioProcessorEditor::resized()
{
    threshold.setBounds (34, 128, 120, 174);
    ratio.setBounds (164, 128, 120, 174);
    attack.setBounds (580, 128, 130, 174);
    release.setBounds (724, 128, 130, 174);

    character.setBounds (38, 410, 166, 36);
    autoRelease.setBounds (255, 410, 132, 38);
    softClip.setBounds (398, 410, 132, 38);
    oversampling.setBounds (255, 463, 275, 34);
    output.setBounds (590, 393, 150, 128);
}
