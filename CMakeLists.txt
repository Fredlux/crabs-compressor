cmake_minimum_required(VERSION 3.16)
project(vst_compressor VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find JUCE
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/JUCE/modules")
find_package(JUCE 7.0 REQUIRED)

# Create the plugin
juce_add_plugin(vst_compressor
    PLUGIN_NAME "VST Compressor"
    PLUGIN_MANUFACTURER "CrabsAI"
    PLUGIN_CODE "VSTC"
    PLUGIN_FORMATS vst3
    PRODUCT_NAME "vst_compressor"
)

# Add source files
target_sources(vst_compressor PRIVATE
    src/PluginProcessor.cpp
    src/PluginProcessor.h
    src/PluginEditor.cpp
    src/PluginEditor.h
)

# Add private dependencies (JUCE modules)
target_link_libraries(vst_compressor PRIVATE
    juce::juce_audio_utils
    juce::juce_audio_processors
    juce::juce_dsp
    juce::juce_audio_basics
)

# Public dependencies
juce_generate_juce_header(vst_compressor)

# Resources
juce_add_resources(vst_compressor_resources
    data
    PREFIX data
)

target_compile_definitions(vst_compressor PUBLIC
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(vst_compressor PRIVATE vst_compressor_resources)
