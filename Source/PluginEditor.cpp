#include "PluginEditor.h"

namespace
{
    const juce::Colour background (0xff101416);
    const juce::Colour panel (0xff1a2022);
    const juce::Colour gold (0xffe6b866);
    const juce::Colour cyan (0xff48e3e5);
    const juce::Colour muted (0xff93a2a3);
    const juce::Colour grid (0xff293638);
}

FeedbackAudioProcessorEditor::FeedbackAudioProcessorEditor (FeedbackAudioProcessor& p)
    : AudioProcessorEditor (&p), proc (p)
{
    lookAndFeel.setColour (juce::Slider::rotarySliderFillColourId, cyan);
    lookAndFeel.setColour (juce::Slider::rotarySliderOutlineColourId, grid);
    lookAndFeel.setColour (juce::Slider::thumbColourId, gold);
    lookAndFeel.setColour (juce::Slider::textBoxTextColourId, gold);
    lookAndFeel.setColour (juce::Slider::textBoxBackgroundColourId, background);
    lookAndFeel.setColour (juce::Slider::textBoxOutlineColourId, grid);
    setLookAndFeel (&lookAndFeel);

    styleSlider (threshold, " dB");
    styleSlider (ratio, ":1");
    styleSlider (attack, " ms");
    styleSlider (release, " ms");
    styleSlider (makeup, " dB");
    styleSlider (mix, " %");

    styleLabel (thresholdLabel, "THRESHOLD");
    styleLabel (ratioLabel, "RATIO");
    styleLabel (attackLabel, "ATTACK");
    styleLabel (releaseLabel, "RELEASE");
    styleLabel (makeupLabel, "MAKEUP");
    styleLabel (mixLabel, "MIX");

    title.setText ("F E E D B A C K", juce::dontSendNotification);
    title.setFont (juce::Font (juce::FontOptions (30.0f, juce::Font::bold)));
    title.setColour (juce::Label::textColourId, gold);
    addAndMakeVisible (title);

    subtitle.setText ("PRECISION STEREO COMPRESSOR   /   KFR AUDIO", juce::dontSendNotification);
    subtitle.setFont (juce::Font (juce::FontOptions (10.5f)));
    subtitle.setColour (juce::Label::textColourId, muted);
    addAndMakeVisible (subtitle);

    auto setupToggle = [this] (juce::ToggleButton& button, const juce::String& text)
    {
        button.setButtonText (text);
        button.setColour (juce::ToggleButton::textColourId, gold);
        button.setColour (juce::ToggleButton::tickColourId, cyan);
        button.setColour (juce::ToggleButton::tickDisabledColourId, muted);
        addAndMakeVisible (button);
    };
    setupToggle (feedback, "FEEDBACK");
    setupToggle (autoRelease, "AUTO RELEASE");
    setupToggle (color, "COLOR");
    setupToggle (softClip, "SOFT CLIP");

    oversampling.addItem ("OS  OFF", 1);
    oversampling.addItem ("OS  2x", 2);
    oversampling.addItem ("OS  4x", 3);
    oversampling.setColour (juce::ComboBox::backgroundColourId, panel);
    oversampling.setColour (juce::ComboBox::textColourId, gold);
    oversampling.setColour (juce::ComboBox::outlineColourId, grid);
    addAndMakeVisible (oversampling);

    auto& state = proc.parameters;
    feedbackAttachment = std::make_unique<ButtonAttachment> (state, "feedback", feedback);
    autoReleaseAttachment = std::make_unique<ButtonAttachment> (state, "autoRelease", autoRelease);
    colorAttachment = std::make_unique<ButtonAttachment> (state, "color", color);
    softClipAttachment = std::make_unique<ButtonAttachment> (state, "softClip", softClip);
    oversamplingAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>
        (state, "oversampling", oversampling);

    thresholdAttachment = std::make_unique<SliderAttachment> (state, "threshold", threshold);
    ratioAttachment = std::make_unique<SliderAttachment> (state, "ratio", ratio);
    attackAttachment = std::make_unique<SliderAttachment> (state, "attack", attack);
    releaseAttachment = std::make_unique<SliderAttachment> (state, "release", release);
    makeupAttachment = std::make_unique<SliderAttachment> (state, "makeup", makeup);
    mixAttachment = std::make_unique<SliderAttachment> (state, "mix", mix);

    setSize (980, 600);
    startTimerHz (15);
}

FeedbackAudioProcessorEditor::~FeedbackAudioProcessorEditor()
{
    setLookAndFeel (nullptr);
}

void FeedbackAudioProcessorEditor::styleSlider (juce::Slider& slider, const juce::String& suffix)
{
    slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 76, 20);
    slider.setTextValueSuffix (suffix);
    slider.setColour (juce::Slider::rotarySliderOutlineColourId, grid);
    addAndMakeVisible (slider);
}

void FeedbackAudioProcessorEditor::styleLabel (juce::Label& label, const juce::String& text)
{
    label.setText (text, juce::dontSendNotification);
    label.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));
    label.setColour (juce::Label::textColourId, muted);
    label.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (label);
}

void FeedbackAudioProcessorEditor::paint (juce::Graphics& g)
{
    const auto bounds = getLocalBounds().toFloat();
    g.fillAll (background);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff252b2c), 0.0f, 0.0f,
                                             background, 0.0f, float (getHeight()), false));
    g.fillRoundedRectangle (bounds.reduced (3.0f), 12.0f);
    g.setColour (gold.withAlpha (0.75f));
    g.drawRoundedRectangle (bounds.reduced (3.0f), 12.0f, 1.0f);
    g.setColour (gold.withAlpha (0.65f));
    g.drawLine (22.0f, 82.0f, float (getWidth() - 22), 82.0f, 1.0f);

    // Large response display
    const juce::Rectangle<float> display (20.0f, 98.0f, float (getWidth() - 40), 220.0f);
    g.setColour (panel);
    g.fillRoundedRectangle (display, 10.0f);
    g.setColour (grid);
    g.drawRoundedRectangle (display, 10.0f, 1.0f);

    const juce::Rectangle<float> graph (36.0f, 166.0f, float (getWidth() - 72), 133.0f);
    g.setColour (grid);
    for (int i = 1; i < 9; ++i)
        g.drawVerticalLine (int (graph.getX() + graph.getWidth() * i / 9.0f), graph.getY(), graph.getBottom());
    for (int i = 1; i < 4; ++i)
        g.drawHorizontalLine (int (graph.getY() + graph.getHeight() * i / 4.0f), graph.getX(), graph.getRight());

    g.setColour (muted);
    g.setFont (11.0f);
    g.drawText ("COMPRESSION CURVE", 36, 110, 220, 22, juce::Justification::centredLeft);
    g.drawText ("LIVE LEVELS", getWidth() - 245, 110, 100, 22, juce::Justification::centredRight);

    const float thresholdDb = proc.parameters.getRawParameterValue ("threshold")->load();
    const float ratioValue = juce::jmax (1.0f, proc.parameters.getRawParameterValue ("ratio")->load());
    const float thresholdX = juce::jmap (juce::jlimit (-48.0f, 0.0f, thresholdDb), -48.0f, 0.0f,
                                         graph.getX(), graph.getRight());
    g.setColour (gold.withAlpha (0.55f));
    g.drawVerticalLine (int (thresholdX), graph.getY(), graph.getBottom());

    juce::Path curve;
    bool first = true;
    for (int i = 0; i <= 120; ++i)
    {
        const float inputDb = juce::jmap (float (i) / 120.0f, -48.0f, 0.0f);
        const float outputDb = inputDb <= thresholdDb
                                 ? inputDb
                                 : thresholdDb + (inputDb - thresholdDb) / ratioValue;
        const float x = juce::jmap (inputDb, -48.0f, 0.0f, graph.getX(), graph.getRight());
        const float y = juce::jmap (outputDb, -48.0f, 0.0f, graph.getBottom(), graph.getY());
        if (first) { curve.startNewSubPath (x, y); first = false; }
        else curve.lineTo (x, y);
    }
    g.setColour (cyan.withAlpha (0.12f));
    juce::Path area = curve;
    area.lineTo (graph.getRight(), graph.getBottom());
    area.lineTo (graph.getX(), graph.getBottom());
    area.closeSubPath();
    g.fillPath (area);
    g.setColour (cyan);
    g.strokePath (curve, juce::PathStrokeType (2.2f));

    auto drawMeter = [&g] (float x, float peak, juce::Colour colour, const juce::String& label)
    {
        const juce::Rectangle<float> meterBounds (x, 137.0f, 13.0f, 29.0f);
        g.setColour (juce::Colour (0xff080b0c));
        g.fillRoundedRectangle (meterBounds, 3.0f);
        g.setColour (colour);
        const float level = juce::jlimit (0.0f, 1.0f, peak);
        g.fillRoundedRectangle (meterBounds.withTop (meterBounds.getBottom() - meterBounds.getHeight() * level),
                                3.0f);
        g.setColour (muted);
        g.setFont (9.0f);
        g.drawText (label, int (x - 6.0f), 168, 25, 13, juce::Justification::centred);
    };
    drawMeter (float (getWidth() - 126), proc.inputPeak.load(), cyan, "IN");
    drawMeter (float (getWidth() - 98), proc.outputPeak.load(), gold, "OUT");

    g.setColour (gold.withAlpha (0.65f));
    g.drawLine (20.0f, 520.0f, float (getWidth() - 20), 520.0f, 1.0f);
    g.setColour (muted);
    g.setFont (11.0f);
    g.drawText ("GAIN REDUCTION   " + juce::String (proc.gainReductionDb.load(), 1) + " dB",
                getWidth() - 230, 555, 200, 18, juce::Justification::centredRight);
}

void FeedbackAudioProcessorEditor::resized()
{
    title.setBounds (30, 15, 420, 42);
    subtitle.setBounds (32, 54, 440, 18);

    const int margin = 30;
    const int gap = 12;
    const int knobWidth = (getWidth() - 2 * margin - 5 * gap) / 6;
    juce::Label* labels[] = { &thresholdLabel, &ratioLabel, &attackLabel,
                              &releaseLabel, &makeupLabel, &mixLabel };
    juce::Slider* sliders[] = { &threshold, &ratio, &attack, &release, &makeup, &mix };
    for (int i = 0; i < 6; ++i)
    {
        const int x = margin + i * (knobWidth + gap);
        labels[i]->setBounds (x, 326, knobWidth, 20);
        sliders[i]->setBounds (x, 345, knobWidth, 166);
    }

    feedback.setBounds (28, 535, 135, 34);
    autoRelease.setBounds (175, 535, 155, 34);
    color.setBounds (365, 535, 90, 34);
    softClip.setBounds (475, 535, 115, 34);
    oversampling.setBounds (690, 538, 100, 28);
}

void FeedbackAudioProcessorEditor::timerCallback()
{
    repaint();
}
