#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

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
    envelope = 0.0f;
    lastGainReductionDb = 0.0f;
    gainReductionStateDb = 0.0f;
    outputGainLinear.reset (sampleRate, 0.025);
    outputGainLinear.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (
        parameters.getRawParameterValue("makeup")->load()));

    const auto channelCount = (size_t) getTotalNumOutputChannels();
    oversampling2x = std::make_unique<juce::dsp::Oversampling<float>>(
        channelCount, 1, juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true, true);
    oversampling4x = std::make_unique<juce::dsp::Oversampling<float>>(
        channelCount, 2, juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true, true);
    oversampling2x->initProcessing ((size_t) samplesPerBlock);
    oversampling4x->initProcessing ((size_t) samplesPerBlock);
    oversampling2x->reset();
    oversampling4x->reset();
}

void TransparentCompressorAudioProcessor::releaseResources()
{
    oversampling2x.reset();
    oversampling4x.reset();
}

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
    const int inputChannels = getTotalNumInputChannels();
    const int outputChannels = getTotalNumOutputChannels();
    const int numSamples = buffer.getNumSamples();
    for (int ch = inputChannels; ch < outputChannels; ++ch)
        buffer.clear (ch, 0, numSamples);

    const float thresholdDb = parameters.getRawParameterValue("threshold")->load();
    const float ratio = juce::jmax (1.0f, parameters.getRawParameterValue("ratio")->load());
    const float attackMs = parameters.getRawParameterValue("attack")->load();
    const float releaseMs = parameters.getRawParameterValue("release")->load();
    const bool autoRelease = parameters.getRawParameterValue("autoRelease")->load() > 0.5f;
    const int character = (int) parameters.getRawParameterValue("character")->load();
    const bool softClip = parameters.getRawParameterValue("softClip")->load() > 0.5f;
    const int oversamplingMode = (int) parameters.getRawParameterValue("oversampling")->load();
    const float makeupDb = parameters.getRawParameterValue("makeup")->load();

    outputGainLinear.setTargetValue (juce::Decibels::decibelsToGain (makeupDb));
    const float attackCoeff = std::exp (-1.0f / (float) (0.001 * attackMs * currentSampleRate));
    const float baseReleaseCoeff = std::exp (-1.0f / (float) (0.001 * releaseMs * currentSampleRate));
    const float threshold = juce::Decibels::decibelsToGain (thresholdDb);

    // Linked stereo peak detector avoids image shifts between left and right.
    for (int i = 0; i < numSamples; ++i)
    {
        float detector = 0.0f;
        for (int ch = 0; ch < inputChannels; ++ch)
            detector = juce::jmax (detector, std::abs (buffer.getReadPointer(ch)[i]));

        const float detectorCoeff = detector > envelope ? attackCoeff : baseReleaseCoeff;
        envelope = detectorCoeff * envelope + (1.0f - detectorCoeff) * detector;
        const float levelDb = juce::Decibels::gainToDecibels (juce::jmax (envelope, 1.0e-9f));
        const float overDb = levelDb - thresholdDb;
        const float targetReductionDb = overDb > 0.0f ? overDb * (1.0f - 1.0f / ratio) : 0.0f;

        // Smooth gain reduction with an adaptive release derived from the signal's current reduction.
        float reductionCoeff = attackCoeff;
        if (targetReductionDb < gainReductionStateDb)
        {
            float adaptiveMs = releaseMs;
            if (autoRelease)
                adaptiveMs *= juce::jlimit (0.55f, 2.0f, 0.55f + gainReductionStateDb / 8.0f);
            adaptiveMs = juce::jlimit (10.0f, 2000.0f, adaptiveMs);
            reductionCoeff = std::exp (-1.0f / (float) (0.001 * adaptiveMs * currentSampleRate));
        }
        gainReductionStateDb = reductionCoeff * gainReductionStateDb
                             + (1.0f - reductionCoeff) * targetReductionDb;
        lastGainReductionDb = gainReductionStateDb;
        const float compressionGain = juce::Decibels::decibelsToGain (-gainReductionStateDb);
        const float makeup = outputGainLinear.getNextValue();
        for (int ch = 0; ch < inputChannels; ++ch)
            buffer.getWritePointer(ch)[i] *= compressionGain * makeup;
    }

    const bool nonlinear = (character == 1) || softClip;
    if (nonlinear && oversamplingMode > 0 && oversampling2x != nullptr && oversampling4x != nullptr)
    {
        auto audioBlock = juce::dsp::AudioBlock<float> (buffer);
        auto* os = oversamplingMode == 1 ? oversampling2x.get() : oversampling4x.get();
        auto oversampledBlock = os->processSamplesUp (audioBlock);
        const float drive = (character == 1 ? 1.15f : 1.0f) * (softClip ? 1.5f : 1.0f);
        const float normaliser = std::tanh (drive);
        for (size_t ch = 0; ch < oversampledBlock.getNumChannels(); ++ch)
        {
            auto* data = oversampledBlock.getChannelPointer (ch);
            for (size_t i = 0; i < oversampledBlock.getNumSamples(); ++i)
                data[i] = std::tanh (data[i] * drive) / normaliser;
        }
        os->processSamplesDown (audioBlock);
    }
    else if (nonlinear)
    {
        const float drive = (character == 1 ? 1.15f : 1.0f) * (softClip ? 1.5f : 1.0f);
        const float normaliser = std::tanh (drive);
        for (int ch = 0; ch < inputChannels; ++ch)
        {
            auto* data = buffer.getWritePointer(ch);
            for (int i = 0; i < numSamples; ++i)
                data[i] = std::tanh (data[i] * drive) / normaliser;
        }
    }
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
