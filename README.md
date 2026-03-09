# 🦀 Crabs Corp - Crabs Compressor 2026

Premium VST3 Compressor  
*Designed by Crabs Corp • Made for Audio Professionals*

---

## 🎨 Premium Interface (2026 Design)

```
╔════════════════════════════════════════════════════════════════════════════╗
║                                                                            ║
║                    🦀 CRABS COMPRESSOR 2026                                ║
║                                                                            ║
║  ┌───────┐  ┌───────┐  ┌───────┐  ┌───────┐  ┌───────┐  ┌───────┐        ║
║  │ THRESH│  │ RATIO │  │ ATTACK│  │RELEASE│  │MAKEUP │  │  AUTO │        ║
║  │   -20 │  │  4:1  │  │  10ms │  │ 100ms │  │   0dB │  │ [●]ON │        ║
║  └───────┘  └───────┘  └───────┘  └───────┘  └───────┘  └───────┘        ║
║                                                                            ║
║  ┌───────┐  ┌──────────────────────────────────────────────────────────┐  ║
║  │  SC   │  │                                                          │  ║
║  │ [●]ON │  │  GAIN REDUCTION METER (20 segments, premium LED style) │  ║
║  └───────┘  │  ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░ │  ║
║             │  -20   -15   -10   -5    0  (dB)                         │  ║
║             └──────────────────────────────────────────────────────────┘  ║
║                                                                            ║
║                    🦀 Crabs Corp • VST3 Plugin v1.0.0                     ║
╚════════════════════════════════════════════════════════════════════════════╝
```

---

## ✨ Features

### Core Compression
- **Stereo RMS-based compression** with lookahead (~10 samples)
- **Adjustable threshold**: -60dB to 0dB
- **Variable ratio**: 1:1 to 20:1
- **Precise attack**: 0.1ms to 500ms
- **Smooth release**: 10ms to 2000ms
- **Makeup gain**: 0dB to 30dB

### Advanced Options
- **Auto Make-up Gain** - Automatic gain compensation based on ratio
- **Sidechain Filter** - High-pass filter (100Hz default) for kick-triggered compression
- **Real-time Meter** - Premium LED-style gain reduction display
- **Parameter Automation** - Full DAW automation support
- **State Persistence** - Preserves settings across sessions

### Audio Quality
- **Low latency** design
- **Zero-sample-accurate** parameters
- **Dual-precision** processing (float & double)
- **Sample-rate independent** behavior

---

## 📦 Installation

### macOS

#### Option 1: DMG Installer
1. Download `CrabsCompressor-1.0.0.dmg`
2. Open the disk image
3. Drag the plugin to `/Library/Audio/Plug-Ins/VST3/`
4. Restart Cubase

#### Option 2: Manual Installation
```bash
# Build from source
cd CrabsCompressor
mkdir build && cd build
cmake ..
cmake --build .

# Copy to VST3 folder
cp -r build/PluginBuilds/crabs_compressor_artefacts/RelWithDebInfo/crabs_compressor.vst3 \
      /Library/Audio/Plug-Ins/VST3/
```

### Windows

#### Option 1: MSI Installer
1. Run `CrabsCompressor-1.0.0.msi`
2. Follow the installer wizard
3. Restart Cubase

#### Option 2: Manual Installation
```powershell
# Build from source
cd CrabsCompressor
mkdir build
cd build
cmake ..
cmake --build .

# Copy to VST3 folder
Copy-Item "build\PluginBuilds\crabs_compressor_artefacts\RelWithDebInfo\crabs_compressor.vst3" `
          "C:\Program Files\VST3\"
```

---

## 🎚️ Controls Guide

| Control | Range | Function |
|---------|-------|----------|
| **THRESH** | -60→0 dB | Threshold where compression starts |
| **RATIO** | 1:1→20:1 | Compression ratio |
| **ATTACK** | 0.1→500 ms | Speed of compression onset |
| **RELEASE** | 10→2000 ms | Speed of compression release |
| **MAKEUP** | 0→30 dB | Output gain boost |
| **AUTO** | Toggle | Auto makeup gain calculation |
| **SC** | Toggle | Sidechain high-pass filter |

---

## 📸 Screenshots

### Interface Preview
*(Premium 2026 interface with crab-themed branding)*

### Meter Display
*(LED-style gain reduction meter)*

### DAW Integration
*(Cubase project view showing plugin)*

---

## 🏗️ Build from Source

### Prerequisites
- **macOS**: Xcode, CMake, JUCE 7
- **Windows**: Visual Studio 2019+, CMake, JUCE 7

### Build Commands
```bash
git clone https://github.com/yourusername/crabs-compressor.git
cd crabs-compressor
mkdir build && cd build
cmake ..
cmake --build .
```

### Output Location
- **macOS**: `build/PluginBuilds/crabs_compressor_artefacts/RelWithDebInfo/crabs_compressor.vst3`
- **Windows**: `build\PluginBuilds\crabs_compressor_artefacts\RelWithDebInfo\crabs_compressor.vst3`

---

## 📄 License

MIT License - See [LICENSE](LICENSE) for details.

---

## 🤝 Support

Created by **Crabs Corp**  
GitHub: [@crabs-corp](https://github.com/crabs-corp)  
Email: support@crabscorp.audio

---

## 🎯 Credits

- **Development**: Crabs Corp AI Team
- **Design**: Premium 2026 Interface
- **Audio Processing**: RMS-based compression with lookahead

---

*Made with 🦀 for audio professionals worldwide*
