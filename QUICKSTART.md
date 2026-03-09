# 🎚️ VST Compressor - Guide de contrôle rapide

## Interface visuelle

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

## 📋 Contrôles détaillés

### Manettes rotatives

| Symbole | Fonction | Plage | Défaut | Effet |
|---------|----------|-------|--------|-------|
| **T** (Threshold) | Seuil | -60→0 dB | -20 dB | Plus bas = plus de compression |
| **R** (Ratio) | Ratio | 1:1→20:1 | 4:1 | Plus haut = plus de compression |
| **A** (Attack) | Attack | 0.1→500 ms | 10 ms | Plus bas = réponse plus rapide |
| **R** (Release) | Release | 10→2000 ms | 100 ms | Plus haut = relâchement plus lent |
| **M** (Makeup) | Makeup Gain | 0→30 dB | 0 dB | Boost de sortie |

### Boutons

| Bouton | État par défaut | Fonction |
|--------|-----------------|----------|
| **Auto** | ON | Calcul automatique du makeup gain |
| **SC** (Sidechain) | OFF | Active le filtre passe-haut (100Hz) |

### Mètre de gain reduction

- **Zéro** (vert) : pas de compression
- **Début de colonne** : compression légère
- **Dernière case** (orange) : ~20dB de réduction

## 🎯 Presets prédéfinis

### 🎤 Voix (Parlé/Chant)
```
Threshold: -12 dB
Ratio:     4:1
Attack:    20 ms
Release:   100 ms
Makeup:    6 dB (ou Auto ON)
SC:        OFF
```

### 🎸 Bass
```
Threshold: -15 dB
Ratio:     3:1
Attack:    5 ms
Release:   200 ms
Makeup:    3 dB (ou Auto ON)
SC:        ON (pour éviter que les basses ne déclenchent)
```

### 🥁 Bus Drums
```
Threshold: -10 dB
Ratio:     2:1
Attack:    10 ms
Release:   80 ms
Makeup:    4 dB (ou Auto ON)
SC:        OFF
```

### 🎹 Master Bus
```
Threshold: -8 dB
Ratio:     1.5:1
Attack:    30 ms
Release:   150 ms
Makeup:    2 dB (ou Auto ON)
SC:        OFF
```

## 💡 Conseils rapides

- **Attack rapide** (5-20ms) : pour préserver les transitoires (drums, bass)
- **Attack lent** (50-200ms) : pour de la compression "souple" (voix, master)
- **Release court** : évite l'effet "pumping"
- **Release long** : plus fluide, mais risque de "breathing"

## 🔧 Dépannage

| Problème | Solution |
|----------|----------|
| Trop de compression | Augmenter le threshold, baisser le ratio |
| Pas assez de compression | Baisser le threshold, augmenter le ratio |
| Son étouffé | Augmenter l'attack, vérifier le release |
| Son "pompe" | Augmenter le release |
| Trop de bruit après | Augmenter le makeup gain |

---

**Besoin d'aide ?** Consulte `CONTROLE.md` pour la version complète.
