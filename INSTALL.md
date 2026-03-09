# 🦀 Crabs Corp - Crabs Compressor 2026

Premium VST3 Compressor  
*Designed by Crabs Corp • Made for Audio Professionals*

---

## 📦 Installation Guide

### Prerequisites
- **macOS**: Xcode, CMake, JUCE 7
- **Windows**: Visual Studio 2019+, CMake, JUCE 7

---

## 🍎 macOS Installation

### Method 1: Using DMG Installer
1. Download `CrabsCompressor-1.0.0.dmg`
2. Open the disk image
3. Drag the plugin icon to `/Library/Audio/Plug-Ins/VST3/`
4. Empty the trash
5. Restart Cubase

### Method 2: Manual Installation
```bash
# Build the plugin first
cd crabs-compressor
mkdir build && cd build
cmake ..
cmake --build .

# Copy to VST3 folder
cp -r build/PluginBuilds/crabs_compressor_artefacts/RelWithDebInfo/crabs_compressor.vst3 \
      /Library/Audio/Plug-Ins/VST3/
```

### Verification
After installation, open Cubase and check:
- `Expert Tools → Plugin Preferences`
- Look for "Crabs Compressor" in the VST3 section

---

## 🪟 Windows Installation

### Method 1: Using MSI Installer
1. Run `CrabsCompressor-1.0.0.msi`
2. Click "Next" through the wizard
3. Select installation path (default: `C:\Program Files\VST3\`)
4. Click "Install"
5. Restart Cubase

### Method 2: Manual Installation
```powershell
# Build the plugin first
cd crabs-compressor
mkdir build
cd build
cmake ..
cmake --build .

# Copy to VST3 folder (may need Administrator privileges)
Copy-Item "build\PluginBuilds\crabs_compressor_artefacts\RelWithDebInfo\crabs_compressor.vst3" `
          "C:\Program Files\VST3\"
```

### Verification
After installation, open Cubase and check:
- `Devices → VST Plugin Settings`
- Look for "Crabs Compressor" in the list

---

## 🎚️ Quick Start

1. **Insert the plugin** on your audio track in Cubase
2. **Adjust Threshold** to set when compression starts
3. **Set Ratio** for compression intensity
4. **Tune Attack/Release** for your material
5. **Use Auto** for automatic makeup gain, or manually adjust Makeup

---

## 🔧 Troubleshooting

### Plugin not showing in Cubase
- Restart Cubase completely
- Check `Plugin Preferences → VST3` path
- Verify the .vst3 file is in the correct folder

### No audio passing through
- Check input/output routing
- Verify the plugin is enabled (not bypassed)
- Check if gain reduction meter shows activity

### Build errors
- Ensure JUCE 7 is properly installed
- Run `cmake --build . --verbose` for details
- Check that Xcode/Visual Studio is up to date

---

## 📄 License

MIT License - See [LICENSE](LICENSE) for details.

---

## 🤝 Support

Created by **Crabs Corp**  
GitHub: [@crabs-corp](https://github.com/crabs-corp)  
Email: support@crabscorp.audio

---

*Made with 🦀 for audio professionals worldwide*
