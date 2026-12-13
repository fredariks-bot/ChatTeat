# Transparent Compressor — Windows 11 VST3 starter

A JUCE/CMake starting project for a stereo/mono compressor plugin.

## Included
- Threshold, ratio, attack, release and output gain
- Clean / Color character switch
- Auto Release toggle (starter approximation)
- Soft Clip toggle
- Oversampling selector shown in the UI

## Important limitations
This is a **starter project, not a finished production plugin**. The oversampling selector is currently UI-only and does not activate oversampling. Auto Release is a simple mapping based on ratio, not a true program-dependent release detector. Color and Soft Clip use a basic tanh curve. Before relying on it in mastering, add proper oversampling/anti-alias filtering, a program-dependent envelope, gain-reduction metering, parameter smoothing, and automated audio tests.

## Build on Windows 11
1. Install Visual Studio 2022 with **Desktop development with C++** and CMake tools.
2. Install Git and CMake.
3. Add JUCE as a submodule in this folder:
   `git submodule add https://github.com/juce-framework/JUCE.git JUCE`
4. Configure and build:
   `cmake -S . -B build -A x64`
   `cmake --build build --config Release --target TransparentCompressor_VST3`
5. The VST3 bundle is normally placed under:
   `build/TransparentCompressor_artefacts/Release/VST3/`

## GitHub Actions
Push the project (including the JUCE submodule) to GitHub. The workflow in `.github/workflows/build-windows.yml` builds the VST3 and uploads it as an artifact. Download the artifact from the Actions run.

## License
This project links against JUCE. Review JUCE's current licensing terms before distributing a compiled plugin.
