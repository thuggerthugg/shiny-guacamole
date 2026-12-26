cmake_minimum_required(VERSION 3.22)
project(StickkyDose VERSION 0.1.0)
set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(
  juce
  GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
  GIT_TAG 8.0.4
)
FetchContent_MakeAvailable(juce)

juce_add_plugin(StickkyDose
  COMPANY_NAME "StickkyAudio"
  IS_SYNTH FALSE
  NEEDS_MIDI_INPUT FALSE
  IS_MIDI_EFFECT FALSE
  EDITOR_WANTS_KEYBOARD_FOCUS TRUE
  COPY_PLUGIN_AFTER_BUILD FALSE
  FORMATS VST3
  PRODUCT_NAME "StickkyDose"
)

juce_add_binary_data(StickkyDoseUI
  SOURCES
    ui/index.html
)

target_sources(StickkyDose PRIVATE
  Source/PluginProcessor.h
  Source/PluginProcessor.cpp
  Source/PluginEditor.h
  Source/PluginEditor.cpp
  Source/PresetBank.h
)

target_compile_definitions(StickkyDose PUBLIC
  JUCE_WEB_BROWSER=1
  JUCE_USE_CURL=0
  JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(StickkyDose PRIVATE
  StickkyDoseUI
  juce::juce_audio_utils
  juce::juce_dsp
  juce::juce_gui_extra
  juce::juce_recommended_config_flags
  juce::juce_recommended_lto_flags
  juce::juce_recommended_warning_flags
)
