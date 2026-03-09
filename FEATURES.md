# 🦀 Crabs Corp - Crabs Compressor 2026

Premium VST3 Compressor  
*Designed by Crabs Corp • Made for Audio Professionals*

---

## 🎯 Features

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
- **Real-time LED-style Meter** - Premium gain reduction display
- **Parameter Automation** - Full DAW automation support
- **State Persistence** - Preserves settings across sessions

### Audio Quality
- **Low latency** design
- **Zero-sample-accurate** parameters
- **Dual-precision** processing (float & double)
- **Sample-rate independent** behavior

---

## 🎚️ Controls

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

## 📦 Installation

### macOS
1. Copy `crabs_compressor.vst3` to `/Library/Audio/Plug-Ins/VST3/`
2. Restart Cubase

### Windows
1. Copy `crabs_compressor.vst3` to `C:\Program Files\VST3\`
2. Restart Cubase

---

## 🏗️ Build from Source

### Prerequisites
- **macOS**: Xcode, CMake, JUCE 7
- **Windows**: Visual Studio 2019+, CMake, JUCE 7

### Build Commands
```bash
git clone https://github.com/crabs-corp/crabs-compressor.git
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

*Made with 🦀 for audio professionals worldwide*
