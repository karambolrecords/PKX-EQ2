
cmake_minimum_required(VERSION 3.22)

project(PKX_EQ2 VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 9.0.7
)

FetchContent_MakeAvailable(JUCE)

juce_add_plugin(PKX_EQ2
    COMPANY_NAME "PKX Audio"
    BUNDLE_ID com.pkxaudio.pkxeq2
    PLUGIN_MANUFACTURER_CODE PKXA
    PLUGIN_CODE PEQ2
    FORMATS VST3 AU
    PRODUCT_NAME "PKX-EQ2"
    DESCRIPTION "PKX Audio Parametric Equalizer"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

target_sources(PKX_EQ2
    PRIVATE
        PluginProcessor.cpp
        PluginProcessor.h
        PluginEditor.cpp
        PluginEditor.h
)

target_compile_definitions(PKX_EQ2
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(PKX_EQ2
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
