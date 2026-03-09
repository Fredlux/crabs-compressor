# 🎚️ VST Compressor - Quick Control Guide

## Visual Interface

```
┌────────────────────────────────────────────────────────────┐
│              VST Compressor                                │
├─────────┬─────────┬─────────┬─────────┬─────────┬─────────┤
│  ┌──┐   │  ┌──┐   │  ┌──┐   │  ┌──┐   │  ┌──┐   │  [A]  │
│  │T │   │  │R │   │  │A │   │  │R │   │  │M │   │Auto   │
│  └──┘   │  └──┘   │  └──┘   │  └──┘   │  └──┘   ├─────────┤
│ -20dB   │ 4:1     │ 10ms    │ 100ms   │  0dB    │ SC [O] │
├─────────┴─────────┴─────────┴─────────┴─────────┴─────────┤
│                                                           │
│  ┌───────────────────────────────────────────┐          │
│  │ ║║║║║║║║║║║║║║║║║║║║║║║║║║║║║║║║║║║║║║║║ │          │
│  │ -20  -15  -10   -5    0  (gain reduction) │          │
│  └───────────────────────────────────────────┘          │
└───────────────────────────────────────────────────────────┘
```

## 📋 Controls

### Rotary Knobs

| Symbol | Function | Range | Default | Effect |
|--------|----------|-------|---------|--------|
| **T** (Threshold) | Threshold | -60→0 dB | -20 dB | Lower = more compression |
| **R** (Ratio) | Ratio | 1:1→20:1 | 4:1 | Higher = more compression |
| **A** (Attack) | Attack | 0.1→500 ms | 10 ms | Lower = faster response |
| **R** (Release) | Release | 10→2000 ms | 100 ms | Higher = slower release |
| **M** (Makeup) | Makeup Gain | 0→30 dB | 0 dB | Output boost |

### Buttons

| Button | Default | Function |
|--------|---------|----------|
| **Auto** | ON | Automatic makeup gain calculation |
| **SC** (Sidechain) | OFF | Enable high-pass filter (100Hz) |

### Gain Reduction Meter

- **Empty** (green) : no compression
- **Middle** : light compression
- **Full** (orange) : ~20dB reduction

## 🎯 Presets

### 🎤 Vocals
```
Threshold: -12 dB
Ratio:     4:1
Attack:    20 ms
Release:   100 ms
Makeup:    6 dB (or Auto ON)
SC:        OFF
```

### 🎸 Bass
```
Threshold: -15 dB
Ratio:     3:1
Attack:    5 ms
Release:   200 ms
Makeup:    3 dB (or Auto ON)
SC:        ON
```

### 🥁 Drum Bus
```
Threshold: -10 dB
Ratio:     2:1
Attack:    10 ms
Release:   80 ms
Makeup:    4 dB (or Auto ON)
SC:        OFF
```

### 🎹 Master Bus
```
Threshold: -8 dB
Ratio:     1.5:1
Attack:    30 ms
Release:   150 ms
Makeup:    2 dB (or Auto ON)
SC:        OFF
```

## 💡 Quick Tips

- **Fast attack** (5-20ms) : preserve transients (drums, bass)
- **Slow attack** (50-200ms) : soft compression (vocals, master)
- **Short release** : avoid "pumping"
- **Long release** : smoother, but risk of "breathing"

## 🔧 Troubleshooting

| Problem | Solution |
|---------|----------|
| Too much compression | Increase threshold, decrease ratio |
| Not enough compression | Decrease threshold, increase ratio |
| Muffled sound | Increase attack, check release |
| Pumping effect | Increase release |

---

For full documentation, see `CONTROLE.md` or `CONTROL.md`.
