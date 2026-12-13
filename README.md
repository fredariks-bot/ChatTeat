# Transparent Compressor — Windows 11 VST3

JUCE/CMake VST3 compressor project for Windows 11.

## Controls
- Threshold, ratio, attack, release and output gain
- Clean / Color saturation
- Optional soft clipping
- Off / 2x / 4x oversampling for nonlinear processing
- Stereo-linked peak detection and automatic program-dependent release behavior
- Parameter state save/restore

## Build locally (Windows 11)
1. Install Visual Studio 2022 with **Desktop development with C++** and CMake tools.
2. Install Git and CMake 3.22 or newer.
3. In this repository folder, run:
   `git clone --depth 1 https://github.com/juce-framework/JUCE.git JUCE`
4. Configure and build:
   `cmake -S . -B build -A x64`
   `cmake --build build --config Release --target TransparentCompressor_VST3`
5. The VST3 bundle is normally at:
   `build/TransparentCompressor_artefacts/Release/VST3/`

## Build through GitHub Actions
Push the branch or start **Build Windows VST3** under the Actions tab. Download the `Transparent-Compressor-Windows-VST3` artifact from a successful run.

## Important
This is an implementation pass, not a claim of mastering-grade validation. Test in a VST3 host and run audio/CPU/stability tests before relying on it in critical sessions. JUCE is dual-licensed; review its current terms before distributing the plugin.
