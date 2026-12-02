cmake_minimum_required(VERSION 3.22)

# ==============================================================================
# CHANGE VERSION NUMBER HERE ONLY (Updates UI, VST3 Binary & GitHub Build Zip!)
# ==============================================================================
set(VORTEX_VERSION "1.0.1")

project(VORTEXSTAGE VERSION ${VORTEX_VERSION} LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(VORTEXSTAGE
    COMPANY_NAME "Noise Mu6ix Studio"
    PLUGIN_MANUFACTURER_CODE Nm6x
    PLUGIN_CODE VxSt
    PLUGIN_NAME "VORTEXSTAGE"
    PRODUCT_NAME "VORTEXSTAGE"
    VERSION "${VORTEX_VERSION}"
    FORMATS VST3
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_CATEGORIES "Fx" "Reverb" "Spatial"
)

juce_generate_juce_header(VORTEXSTAGE)

# Flat root directory - ZERO code subfolders required!
target_sources(VORTEXSTAGE PRIVATE
    VortexDSP.h
    VortexThemes.h
    PluginProcessor.h
    PluginProcessor.cpp
    PluginEditor.h
    PluginEditor.cpp
)

target_compile_definitions(VORTEXSTAGE PUBLIC
    VORTEX_VER_RAW=${VORTEX_VERSION}
    JUCE_DIRECT2D=0
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(VORTEXSTAGE
    PRIVATE
        juce::juce_audio_utils
        juce::juce_audio_processors
        juce::juce_gui_extra
        juce::juce_gui_basics
        juce::juce_graphics
        juce::juce_events
        juce::juce_data_structures
        juce::juce_audio_basics
        juce::juce_core
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
