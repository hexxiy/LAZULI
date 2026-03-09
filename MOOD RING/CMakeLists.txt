cmake_minimum_required(VERSION 3.15)
project(MOODRING VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# JUCE paths - adjust these to your JUCE installation
set(JUCE_PATH "/opt/JUCE" CACHE PATH "Path to JUCE installation")
set(JUCEModules_DIR "${JUCE_PATH}/modules" CACHE PATH "Path to JUCE modules")

# Find JUCE
find_package(JUCE CONFIG REQUIRED)

# Plugin targets
juce_add_plugin(MOODRING
    PRODUCT_NAME "MOOD RING"
    COMPANY_NAME "Mobius Instruments"
    COMPANY_WEBSITE "https://mobiusinstruments.com"
    COMPANY_EMAIL "info@mobiusinstruments.com"
    PLUGIN_NAME "MOOD RING"
    PLUGIN_DESCRIPTION "Emotional synthesizer - play mood, not notes"
    PLUGIN_VENDOR "Mobius Instruments"
    PLUGIN_VERSION "1.0.0"
    
    # Target formats
    VST3 ON
    AU ON
    AAX OFF
    STANDALONE ON
    
    # Dependencies
    NEEDS_MIDI_INPUT ON
    NEEDS_MIDI_OUTPUT OFF
    
    # UI
    RESIZABLE ON
    PLUGIN_WIDTH 600
    PLUGIN_HEIGHT 400
)

# Source files
set(SOURCE_FILES
    Source/Plugin/PluginProcessor.cpp
    Source/Plugin/PluginEditor.cpp
    Source/DSP/DSPChain.cpp
    Source/DSP/OscillatorBank.cpp
    Source/DSP/FilterModule.cpp
    Source/DSP/ReverbModule.cpp
    Source/DSP/DistortionModule.cpp
    Source/UI/Knob.cpp
    Source/UI/Slider.cpp
    Source/UI/Button.cpp
    Source/UI/Dropdown.cpp
    Source/UI/MoodRingComponent.cpp
    Source/Synth/MoodSynthVoice.cpp
    Source/Sequencer/MoodSequencer.cpp
    Source/Core/MoodMapper.cpp
    Source/Core/ScaleManager.cpp
)

# Include directories
target_include_directories(MOODRING PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/Source
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/Plugin
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/DSP
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/UI
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/Synth
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/Sequencer
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/Core
)

# Link JUCE
target_link_libraries(MOODRING PRIVATE
    JUCE::juce_audio_basics
    JUCE::juce_audio_devices
    JUCE::juce_audio_formats
    JUCE::juce_audio_processors
    JUCE::juce_audio_utils
    JUCE::juce_core
    JUCE::juce_data_structures
    JUCE::juce_events
    JUCE::juce_graphics
    JUCE::juce_gui_basics
    JUCE::juce_gui_extra
    JUCE::juce_dsp
)

# Enable debug symbols in debug builds
target_compile_options(MOODRING PRIVATE
    $<$<CONFIG:Debug>:-O0 -g>
    $<$<CONFIG:Release>:-O3>
)
