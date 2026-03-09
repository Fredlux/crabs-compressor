# JUCE 7 Setup Guide

## Installation

Download JUCE from https://juce.com/get-juce

Or clone from GitHub:
```bash
git clone https://github.com/juce-framework/JUCE.git
```

## Build Prerequisites

### macOS
- Xcode (from App Store or `xcode-select --install`)
- CMake: `brew install cmake`

### Windows
- Visual Studio 2019 or later
- CMake: https://cmake.org/download/

## Build Instructions

```bash
cd vst-compressor
mkdir build && cd build
cmake ..
cmake --build .
```

## Locate the Plugin

After building, the VST3 plugin will be at:
```
build/PluginBuilds/vst_compressor_artefacts/RelWithDebInfo/vst_compressor.vst3
```

## Install for Cubase

Copy the `.vst3` file to:
- **macOS**: `/Library/Audio/Plug-Ins/VST3/`
- **Windows**: `C:\Program Files\VST3\`

Or use the "Add New Plugin" feature in Cubase to scan for new plugins.

## Usage in Cubase

1. Create a new audio track
2. Insert the "VST Compressor" plugin
3. Adjust the controls:
   - **Threshold**: Level where compression starts (dB)
   - **Ratio**: Compression ratio (e.g., 4:1)
   - **Attack**: How fast compression kicks in (ms)
   - **Release**: How fast compression releases (ms)
   - **Makeup**: Gain boost after compression (dB)

## Troubleshooting

- **Plugin not showing**: Restart Cubase after copying the .vst3 file
- **Build errors**: Make sure JUCE is properly installed and CMake can find it
- **No audio**: Check input/output routing in Cubase
