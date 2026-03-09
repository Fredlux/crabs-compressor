cmake_minimum_required(VERSION 3.16)
project(crabs_compressor VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find JUCE
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/JUCE/modules")
find_package(JUCE 7.0 REQUIRED)

# Create the plugin
juce_add_plugin(crabs_compressor
    PLUGIN_NAME "Crabs Compressor"
    PLUGIN_MANUFACTURER "Crabs Corp"
    PLUGIN_CODE "CRBS"
    PLUGIN_FORMATS vst3
    PRODUCT_NAME "crabs_compressor"
)

# Add source files
target_sources(crabs_compressor PRIVATE
    src/PluginProcessor.cpp
    src/PluginProcessor.h
    src/PluginEditor.cpp
    src/PluginEditor.h
)

# Add private dependencies (JUCE modules)
target_link_libraries(crabs_compressor PRIVATE
    juce::juce_audio_utils
    juce::juce_audio_processors
    juce::juce_dsp
    juce::juce_audio_basics
)

# Public dependencies
juce_generate_juce_header(crabs_compressor)

# Resources
juce_add_resources(crabs_compressor_resources
    data
    PREFIX data
)

target_compile_definitions(crabs_compressor PUBLIC
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(crabs_compressor PRIVATE crabs_compressor_resources)
