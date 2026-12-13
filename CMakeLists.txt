cmake_minimum_required(VERSION 3.22)
project(TransparentCompressor VERSION 1.0.0)

# JUCE is cloned into ./JUCE by the local setup instructions and CI workflow.
if (NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/JUCE/CMakeLists.txt")
    message(FATAL_ERROR "JUCE not found. Clone https://github.com/juce-framework/JUCE.git into ./JUCE.")
endif()
add_subdirectory(JUCE)

juce_add_plugin(TransparentCompressor
    COMPANY_NAME "KFR Audio"
    BUNDLE_ID "com.kfraudio.transparentcompressor"
    PLUGIN_MANUFACTURER_CODE Kfra
    PLUGIN_CODE Tcmp
    FORMATS VST3
    PRODUCT_NAME "Transparent Compressor"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

# Generate JuceHeader.h used by the processor/editor headers.
juce_generate_juce_header(TransparentCompressor)

target_sources(TransparentCompressor PRIVATE
    PluginProcessor.cpp
    PluginProcessor.h
    PluginEditor.cpp
    PluginEditor.h
)

target_compile_features(TransparentCompressor PRIVATE cxx_std_17)
target_compile_definitions(TransparentCompressor PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(TransparentCompressor PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
