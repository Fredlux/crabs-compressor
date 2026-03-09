# Build Instructions for Standalone Installer

## macOS - DMG Installer

### Prerequisites
```bash
brew install create-dmg
```

### Build Steps
```bash
cd vst-compressor
mkdir build && cd build
cmake ..
cmake --build .

# Copy plugin to Resources for DMG
mkdir -p Resources
cp -r PluginBuilds/vst_compressor_artefacts/RelWithDebInfo/vst_compressor.vst3 Resources/

# Create DMG
create-dmg \
  --volname "VST Compressor" \
  --window-size 600 400 \
  --icon-size 100 \
  --icon "vst_compressor.vst3" 200 200 \
  --app-drop-link 400 200 \
  "VST Compressor Installer.dmg" \
  Resources/
```

## Windows - MSI Installer

### Prerequisites
- Install WiX Toolset: https://wixtoolset.org/releases/

### Build Steps
```bash
cd vst-compressor
mkdir build && cd build
cmake ..
cmake --build .

# Create WiX source file (wix.xml)
# (see wix.xml template below)

# Build MSI
candle -ext WixUtilExtension wix.xml
light -ext WixUtilExtension -cultures:en-US wix.wixobj
```

## Alternative:Portable Bundle

### macOS
```bash
mkdir -p "VST Compressor.app/Contents/Resources"
cp -r vst_compressor.vst3 "VST Compressor.app/Contents/Resources/"
```

### Windows
```powershell
mkdir "VST Compressor"
Copy-Item "vst_compressor.vst3" "VST Compressor\"
```

## Notes

- The plugin is compiled as VST3 format
- For AU (Audio Unit) support, change `PLUGIN_FORMATS` in CMakeLists.txt to include `au`
- For VST2 support (deprecated), add `vst2` to PLUGIN_FORMATS
