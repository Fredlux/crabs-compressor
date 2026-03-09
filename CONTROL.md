# VST Compressor - Control UI

## Interface Layout

```
+------------------------------------------------------------+
|              VST Compressor                                |
+-------------------+------------------------+---------------+
|                   |                        |               |
|  Threshold knob   |   Ratio knob           | Attack knob   |
|       -20dB       |       4:1              |     10ms      |
|                   |                        |               |
+-------------------+------------------------+---------------+
|                   |                        |               |
|  Release knob     |   Makeup knob          | Auto button   |
|     100ms         |       0dB              |    [ON/OFF]   |
|                   |                        |               |
+-------------------+------------------------+--------+------+
|                                                        |
|                  Sidechain button                      |
|                  [ON/OFF]                              |
|                                                        |
+--------------------------------------------------------+
|                                                        |
| Gain Reduction Meter                                  |
|  |------------|||||||                                  |
|  -20   -15   -10   -5    0 dB                         |
|                                                        |
+--------------------------------------------------------+
```

## Controls

### Knobs (Rotary)

| Control | Range | Default | Function |
|---------|-------|---------|----------|
| Threshold | -60 to 0 dB | -20 dB | Level where compression starts |
| Ratio | 1:1 to 20:1 | 4:1 | Compression ratio |
| Attack | 0.1 to 500 ms | 10 ms | Speed of compression onset |
| Release | 10 to 2000 ms | 100 ms | Speed of compression release |
| Makeup | 0 to 30 dB | 0 dB | Output gain boost |

### Buttons (Toggle)

| Button | Default | Function |
|--------|---------|----------|
| Auto | ON | Auto-calculates makeup gain based on ratio |
| SC (Sidechain) | OFF | Enables sidechain high-pass filter (100Hz) |

### Meter

- **Green**: No compression (signal below threshold)
- **Orange**: Gain reduction active
- Full deflection = ~20dB reduction

## Quick Start

1. **Set threshold** to the level where you want compression to kick in
2. **Adjust ratio** for more/less compression
3. **Tune attack** for transients (faster = punchier, slower = smoother)
4. **Set release** to match your music tempo
5. **Use Auto** for quick settings, or manually adjust Makeup

## Preset Starting Points

### Vocal Compression
- Threshold: -12 dB
- Ratio: 4:1
- Attack: 20 ms
- Release: 100 ms
- Auto: ON

### Bass Compression
- Threshold: -15 dB
- Ratio: 3:1
- Attack: 5 ms
- Release: 200 ms
- SC: ON (to avoid bass triggering compression)

### Drum Bus
- Threshold: -10 dB
- Ratio: 2:1
- Attack: 10 ms
- Release: 80 ms
- Auto: ON
