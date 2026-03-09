#!/bin/bash
# setup_juce.sh - Setup JUCE for VST plugin development

echo "=== Setting up JUCE for VST development ==="

# Check if JUCE is installed
if [ -d "/Applications/JUCE" ] || [ -d "$HOME/JUCE" ]; then
    echo "✓ JUCE found"
else
    echo "✗ JUCE not found. Downloading..."
    # Download JUCE from https://github.com/juce-framework/JUCE/releases
    echo "Please download JUCE from https://juce.com/get-juce"
fi

# Check if CMake is installed
if command -v cmake &> /dev/null; then
    echo "✓ CMake found: $(cmake --version | head -1)"
else
    echo "✗ CMake not found. Install with: brew install cmake"
fi

# Check if Xcode is installed (for macOS)
if command -v xcodebuild &> /dev/null; then
    echo "✓ Xcode found: $(xcodebuild -version | head -1)"
else
    echo "✗ Xcode not found. Install from App Store or run: xcode-select --install"
fi

echo ""
echo "=== To build the plugin ==="
echo "cd vst-compressor"
echo "mkdir build && cd build"
echo "cmake .."
echo "cmake --build ."
echo ""
echo "The VST3 plugin will be at: build/PluginBuilds/vst_compressor_artefacts/RelWithDebInfo/vst_compressor.vst3"
