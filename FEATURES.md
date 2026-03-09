# VST Compressor - Features

## Current Features

### Audio Processing
- **Stereo RMS-based compression** with lookahead (~10 samples)
- **Adjustable parameters**:
  - Threshold: -60dB to 0dB
  - Ratio: 1:1 to 20:1
  - Attack: 0.1ms to 500ms
  - Release: 10ms to 2000ms
  - Makeup Gain: 0dB to 30dB

### Advanced Features
- **Auto Make-up Gain**: Automatically calculates optimal output gain based on ratio
- **Sidechain**: Optional high-pass filter (100Hz default) for de-essing or kick-triggered compression
- **Gain Reduction Meter**: Real-time visual feedback

### UI
- Clean, minimal design with rotary knobs
- 5 main control knobs
- 2 toggle buttons (Auto Make-up, Sidechain)
- Visual gain reduction meter
- 800x400 window size

## Build Status
- ✅ Plugin processor with stereo compression
- ✅ Lookahead implementation
- ✅ Sidechain filtering
- ✅ Auto makeup gain
- ✅ UI with knobs and meters
- ⏳ Build system (requires JUCE)

## To Build

```bash
cd vst-compressor
mkdir build && cd build
cmake ..
cmake --build .
```

Then copy `build/PluginBuilds/vst_compressor_artefacts/RelWithDebInfo/vst_compressor.vst3` to your VST3 folder.

## Usage in Cubase
1. Create audio track
2. Insert "VST Compressor"
3. Adjust knobs or use mouse to drag values
4. Monitor gain reduction meter
