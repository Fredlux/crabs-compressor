#!/bin/bash
# build_installer_mac.sh - Build macOS DMG installer

set -e

PLUGIN_VERSION="1.0.0"
PLUGIN_NAME="VST Compressor"
VST3_PATH="build/PluginBuilds/vst_compressor_artefacts/RelWithDebInfo/vst_compressor.vst3"

echo "=== Building macOS DMG Installer ==="
echo "Version: $PLUGIN_VERSION"

# Check if JUCE build exists
if [ ! -d "$VST3_PATH" ]; then
    echo "✗ Build not found. Running cmake build first..."
    mkdir -p build
    cd build
    cmake ..
    cmake --build .
    cd ..
else
    echo "✓ Build found"
fi

# Create temp directory
TEMP_DIR="buildinstaller_temp"
rm -rf "$TEMP_DIR"
mkdir -p "$TEMP_DIR"

# Copy plugin
echo "✓ Copying plugin..."
mkdir -p "$TEMP_DIR/plugin"
cp -r "$VST3_PATH" "$TEMP_DIR/plugin/"

# Copy documentation
echo "✓ Copying documentation..."
cp README.md "$TEMP_DIR/"
cp CONTROL.md "$TEMP_DIR/"
cp CONTROLE.md "$TEMP_DIR/"
cp INSTALLER.md "$TEMP_DIR/"

# Create Resources folder for DMG icon
mkdir -p "$TEMP_DIR/resources"

# Create symlink to Applications
echo "✓ Creating DMG layout..."
cd "$TEMP_DIR"
ln -s /Applications Applications
cd ..

# Create DMG
echo "✓ Creating DMG..."

if command -v create-dmg &> /dev/null; then
    create-dmg \
        --volname "$PLUGIN_NAME" \
        --window-size 600 400 \
        --icon-size 80 \
        --icon "$PLUGIN_NAME.vst3" 150 200 \
        --icon "Applications" 450 200 \
        --app-drop-link 450 200 \
        --hide-extension "Applications" \
        "vst-compressor-installer-$PLUGIN_VERSION.dmg" \
        "$TEMP_DIR/plugin/"
else
    echo "✗ create-dmg not found. Installing..."
    brew install create-dmg
    # Retry
    create-dmg \
        --volname "$PLUGIN_NAME" \
        --window-size 600 400 \
        --icon-size 80 \
        --icon "$PLUGIN_NAME.vst3" 150 200 \
        --icon "Applications" 450 200 \
        --app-drop-link 450 200 \
        --hide-extension "Applications" \
        "vst-compressor-installer-$PLUGIN_VERSION.dmg" \
        "$TEMP_DIR/plugin/"
fi

# Cleanup
echo "✓ Cleanup..."
rm -rf "$TEMP_DIR"

echo ""
echo "=== Installer created ==="
echo "vst-compressor-installer-$PLUGIN_VERSION.dmg"
echo ""
echo "To install:"
echo "1. Open the DMG"
echo "2. Drag plugin to /Library/Audio/Plug-Ins/VST3/"
echo "3. Restart Cubase"
