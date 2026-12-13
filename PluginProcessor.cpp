#include "PluginProcessor.h"
#include "PluginEditor.h"

TransparentCompressorAudioProcessor::APVTS::ParameterLayout
TransparentCompressorAudioProcessor::createParameterLayout()
{
    APVTS::ParameterLayout layout;
    layout.add (std::make_unique<juce::AudioParameterFloat>(
        "threshold", "Threshold", juce::NormalisableRange<float>(-60.0f, 0.0f, 0.1f), -18.0f, " dB"));
    layout.add (std::make_unique<juce::AudioParameterFloat>(
        "ratio", "Ratio", juce::NormalisableRange<float>(1.0f, 20.0f, 0.1f), 3.0f, ":1"));
    layout.add (std::make_unique<juce::AudioParameterFloat>(
        "attack", "Attack", juce::NormalisableRange<float>(0.1f, 100.0f, 0.1f), 10.0f, " ms"));
    layout.add (std::make_unique<juce::AudioParameterFloat>(
        "release", "Release", juce::NormalisableRange<float>(10.0f, 1000.0f, 1.0f), 120.0f, " ms"));
    layout.add (std::make_unique<juce::AudioParameterBool>("autoRelease", "Auto Release", true));
    layout.add (std::make_unique<juce::AudioParameterChoice>(
        "character", "Character", juce::StringArray{"Clean", "Color"}, 0));
    layout.add (std::make_unique<juce::AudioParameterBool>("softClip", "Soft Clip", false));
    layout.add (std::make_unique<juce::AudioParameterChoice>(
        "oversampling", "Oversampling", juce::StringArray{"Off", "2x", "4x"}, 0));
    layout.add (std::make_unique<juce::AudioParameterFloat>(
        "makeup", "Output", juce::NormalisableRange<float>(-18.0f, 18.0f, 0.1f), 0.0f, " dB"));
    return layout;
}

TransparentCompressorAudioProcessor::TransparentCompressorAudioProcessor()
    : AudioProcessor (BusesProperties()
        .withInput ("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

void TransparentCompressorAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32) samplesPerBlock,
                                  (juce::uint32) getTotalNumOutputChannels() };
    compressor.prepare (spec);
    outputGain.prepare (spec);
    compressor.reset();
    outputGain.reset();
}

void TransparentCompressorAudioProcessor::releaseResources() {}

bool TransparentCompressorAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& input = layouts.getMainInputChannelSet();
    const auto& output = layouts.getMainOutputChannelSet();
    return input == output && (output == juce::AudioChannelSet::mono()
                               || output == juce::AudioChannelSet::stereo());
}

void TransparentCompressorAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                                         juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int channels = getTotalNumInputChannels();
    for (int ch = channels; ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear (ch, 0, buffer.getNumSamples());

    const float threshold = parameters.getRawParameterValue("threshold")->load();
    const float ratio = parameters.getRawParameterValue("ratio")->load();
    const float attack = parameters.getRawParameterValue("attack")->load();
    const float release = parameters.getRawParameterValue("release")->load();
    const bool autoRelease = parameters.getRawParameterValue("autoRelease")->load() > 0.5f;
    const int character = (int) parameters.getRawParameterValue("character")->load();
    const bool softClip = parameters.getRawParameterValue("softClip")->load() > 0.5f;
    const float makeup = parameters.getRawParameterValue("makeup")->load();

    compressor.setThreshold (threshold);
    compressor.setRatio (ratio);
    compressor.setAttack (attack);
    // Auto release is a useful starting approximation; a dedicated program-dependent
    // envelope/release stage should replace this mapping for a production design.
    compressor.setRelease (autoRelease ? juce::jmap (ratio, 1.0f, 20.0f, release * 0.65f, release * 1.5f) : release);
    outputGain.setGainDecibels (makeup);

    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> context (block);
    compressor.process (context);

    if (character == 1)
    {
        // Subtle saturation mode. This is intentionally simple; oversampling is not
        // implemented in this starter version, despite the UI parameter being present.
        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
        {
            auto* data = buffer.getWritePointer(ch);
            for (int i = 0; i < buffer.getNumSamples(); ++i)
                data[i] = std::tanh (data[i] * 1.15f) / std::tanh (1.15f);
        }
    }

    if (softClip)
    {
        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
        {
            auto* data = buffer.getWritePointer(ch);
            for (int i = 0; i < buffer.getNumSamples(); ++i)
                data[i] = std::tanh (data[i] * 1.5f) / std::tanh (1.5f);
        }
    }
    outputGain.process (context);
}

void TransparentCompressorAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void TransparentCompressorAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName (parameters.state.getType()))
        parameters.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessorEditor* TransparentCompressorAudioProcessor::createEditor()
{
    return new TransparentCompressorAudioProcessorEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TransparentCompressorAudioProcessor();
}
