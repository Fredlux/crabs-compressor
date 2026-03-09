#!/bin/bash
# build_vst.sh - Build the VST plugin

echo "=== Building VST Compressor ==="

if [ ! -d "build" ]; then
    mkdir build
    cd build
    cmake ..
else
    cd build
    cmake ..
fi

cmake --build .
echo "=== Build complete ==="
echo "Plugin location: build/PluginBuilds/vst_compressor_artefacts/RelWithDebInfo/vst_compressor.vst3"
