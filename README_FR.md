# 🦀 Crabs Corp - Crabs Compressor 2026

Premium VST3 Compressor  
*Conçu par Crabs Corp • Pour les professionnels de l'audio*

---

## 🎨 Interface Premium 2026

```
╔════════════════════════════════════════════════════════════════════════════╗
║                                                                            ║
║           🦀 CRABS COMPRESSOR 2026  [CRABS CORP]                          ║
║                                                                            ║
║  ┌───────┐  ┌───────┐  ┌───────┐  ┌───────┐  ┌───────┐  ┌───────┐        ║
║  │ SEUIL │  │ RATIO │  │ ATTAQUE│  │RELACHE│  │MAKEUP │  │  AUTO │        ║
║  │   -20 │  │  4:1  │  │  10ms │  │ 100ms │  │   0dB │  │ [●]ON │        ║
║  └───────┘  └───────┘  └───────┘  └───────┘  └───────┘  └───────┘        ║
║                                                                            ║
║  ┌───────┐  ┌──────────────────────────────────────────────────────────┐  ║
║  │  SC   │  │  ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░ │  ║
║  │ [●]ON │  │  -20   -15   -10   -5    0  (dB) [mètre LED]            │  ║
║  └───────┘  └──────────────────────────────────────────────────────────┘  ║
║                                                                            ║
║              🦀 Fait avec Crabs Corp • v1.0.0 • 2026                      ║
╚════════════════════════════════════════════════════════════════════════════╝
```

---

## ✨ Fonctionnalités

### Compression Core
- **Compression RMS stéréo** avec lookahead (~10 samples)
- **Seuil ajustable** : -60dB à 0dB
- **Ratio variable** : 1:1 à 20:1
- **Attaque précise** : 0.1ms à 500ms
- **Relâchement fluide** : 10ms à 2000ms
- **Gain makeup** : 0dB à 30dB

### Options Avancées
- **Auto Make-up Gain** - Compensation automatique du gain selon le ratio
- **Filtre Sidechain** - Filtre passe-haut (100Hz) pour kick-triggered compression
- **Mètre LED** - Affichage premium en temps réel
- **Automation** - Support complet des paramètres DAW
- **Persistance** - Conserve les paramètres entre les sessions

### Qualité Audio
- **Faible latence**
- **Paramètres sample-accurate**
- **Double précision** (float & double)

---

## 📦 Installation

### macOS

#### Option 1: Installeur DMG
1. Télécharger `CrabsCompressor-1.0.0.dmg`
2. Ouvrir l'image disque
3. Glisser le plugin dans `/Library/Audio/Plug-Ins/VST3/`
4. Redémarrer Cubase

#### Option 2: Installation Manuelle
```bash
cd crabs-compressor
mkdir build && cd build
cmake ..
cmake --build .
cp -r build/PluginBuilds/crabs_compressor_artefacts/RelWithDebInfo/crabs_compressor.vst3 \
      /Library/Audio/Plug-Ins/VST3/
```

### Windows

#### Option 1: Installeur MSI
1. Lancer `CrabsCompressor-1.0.0.msi`
2. Suivre l'assistant
3. Redémarrer Cubase

#### Option 2: Installation Manuelle
```powershell
cd crabs-compressor
mkdir build && cd build
cmake ..
cmake --build .
Copy-Item "build\PluginBuilds\crabs_compressor_artefacts\RelWithDebInfo\crabs_compressor.vst3" `
          "C:\Program Files\VST3\"
```

---

## 🎚️ Guide des Contrôles

| Contrôle | Plage | Fonction |
|----------|-------|----------|
| **THRESH** | -60→0 dB | Seuil de déclenchement |
| **RATIO** | 1:1→20:1 | Ratio de compression |
| **ATTACK** | 0.1→500 ms | Vitesse de déclenchement |
| **RELEASE** | 10→2000 ms | Vitesse de relâchement |
| **MAKEUP** | 0→30 dB | Gain de sortie |
| **AUTO** | Toggle | Auto makeup gain |
| **SC** | Toggle | Filtre sidechain |

---

## 📸 Captures d'écran

*(Voir le dépôt GitHub pour les captures d'écran réelles)*

---

## 🏗️ Compiler à partir du code source

### Prérequis
- **macOS**: Xcode, CMake, JUCE 7
- **Windows**: Visual Studio 2019+, CMake, JUCE 7

### Commandes de build
```bash
git clone https://github.com/crabs-corp/crabs-compressor.git
cd crabs-compressor
mkdir build && cd build
cmake ..
cmake --build .
```

### Emplacement de sortie
- **macOS**: `build/PluginBuilds/crabs_compressor_artefacts/RelWithDebInfo/crabs_compressor.vst3`
- **Windows**: `build\PluginBuilds\crabs_compressor_artefacts\RelWithDebInfo\crabs_compressor.vst3`

---

## 📄 Licence

MIT License

---

## 🤝 Support

Créé par **Crabs Corp**  
GitHub: [@crabs-corp](https://github.com/crabs-corp)  
Email: support@crabscorp.audio

---

*Fait avec 🦀 pour les professionnels de l'audio dans le monde entier*
