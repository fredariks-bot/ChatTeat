# FEEDBACK — Stereo Compressor

A Windows 11 JUCE/CMake VST3 compressor with a premium dark-metal GUI, gold typography and cyan metering.

## Features
- Threshold, ratio, attack, release, makeup gain and dry/wet mix
- Switchable feedback / feed-forward detector mode
- Auto Release, Color saturation and Soft Clip
- Stereo-linked peak detection and live input/output readings
- Parameters saved with the DAW project
- Windows GitHub Actions build artifact

## Build on Windows 11
Install Visual Studio 2022 with **Desktop development with C++** and CMake tools. From PowerShell:

    git clone https://github.com/fredariks-bot/ChatTeat.git
    cd ChatTeat
    git clone --depth 1 https://github.com/juce-framework/JUCE.git JUCE
    cmake -S . -B build -A x64
    cmake --build build --config Release --target FEEDBACK_VST3

The VST3 bundle is normally written to build/FEEDBACK_artefacts/Release/VST3/. GitHub Actions builds the plugin and publishes the folder as an artifact.

## Engineering notes
This is an initial implementation and must be compiled and tested before production use. The oversampling selector is currently UI-only; real 2x/4x oversampling and anti-alias filtering are not implemented yet. Auto Release is a useful starting approximation, not a fully program-dependent release detector. The feedback detector, gain-reduction metering and DSP tests should be further validated before mastering use. Review JUCE's current licensing terms before distributing the plugin.
