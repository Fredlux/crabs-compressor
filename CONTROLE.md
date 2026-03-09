# VST Compressor - Guide d'utilisation

## Interface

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

## Contrôles

### Manettes (Rotary)

| Contrôle | Plage | Défaut | Fonction |
|----------|-------|--------|----------|
| Threshold | -60 à 0 dB | -20 dB | Seuil de déclenchement |
| Ratio | 1:1 à 20:1 | 4:1 | Ratio de compression |
| Attack | 0.1 à 500 ms | 10 ms | Vitesse de déclenchement |
| Release | 10 à 2000 ms | 100 ms | Vitesse de relâchement |
| Makeup | 0 à 30 dB | 0 dB | Gain de sortie |

### Boutons

| Bouton | Défaut | Fonction |
|--------|--------|----------|
| Auto | ON | Gain de sortie automatique |
| SC (Sidechain) | OFF | Filtre passe-haut (100Hz) |

### Mètre

- **Vert** : Pas de compression
- **Orange** : Réduction de gain active

## Presets

### Voix
- Threshold: -12 dB
- Ratio: 4:1
- Attack: 20 ms
- Release: 100 ms
- Auto: ON

### Bass
- Threshold: -15 dB
- Ratio: 3:1
- Attack: 5 ms
- Release: 200 ms
- SC: ON

### Bus Drums
- Threshold: -10 dB
- Ratio: 2:1
- Attack: 10 ms
- Release: 80 ms
- Auto: ON
