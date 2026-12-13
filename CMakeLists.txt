cmake_minimum_required(VERSION 3.22)
project(FEEDBACK VERSION 1.0.0)

# JUCE is fetched by the GitHub Actions workflow or installed as ./JUCE.
add_subdirectory(JUCE)

juce_add_plugin(FEEDBACK
    COMPANY_NAME "KFR Audio"
    BUNDLE_ID "com.kfraudio.feedback"
    PLUGIN_MANUFACTURER_CODE Kfra
    PLUGIN_CODE Fdbk
    FORMATS VST3
    PRODUCT_NAME "FEEDBACK"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

# Generate JuceHeader.h for source files that include it.
juce_generate_juce_header(FEEDBACK)

target_sources(FEEDBACK PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)

target_compile_features(FEEDBACK PRIVATE cxx_std_17)
target_compile_definitions(FEEDBACK PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(FEEDBACK PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
