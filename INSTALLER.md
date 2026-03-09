# Installeur automatique - macOS & Windows

## Vue d'ensemble

Ce script génère des installeurs autonomes pour macOS (DMG) et Windows (MSI).

## Dépendances

### macOS
```bash
brew install create-dmg
```

### Windows
- WiX Toolset: https://wixtoolset.org/releases/
- .NET Framework 4.5+

## Utilisation

### Générer l'installeur macOS
```bash
./build_installer_mac.sh
```

### Générer l'installeur Windows
```bash
./build_installer_win.sh
```

## Fichiers générés

- `vst-compressor-installer.dmg` (macOS)
- `vst-compressor-installer.msi` (Windows)

## Contenu de l'installeur

- Plugin VST3: `vst_compressor.vst3`
- Documentation: `README.txt`, `CONTROLE.md`
- Lisez-moi: `README.txt`

## Installation

### macOS
1. Ouvrir le DMG
2. Glisser l'icône dans le dossier Applications
3. Copier le plugin dans `/Library/Audio/Plug-Ins/VST3/`

### Windows
1. Double-cliquer sur le MSI
2. Suivre les étapes d'installation
3. Le plugin est installé dans `C:\Program Files\VST3\`

## Personnalisation

Modifier les variables dans `build_installer_mac.sh` ou `build_installer_win.sh` :
- `PLUGIN_VERSION`
- `PLUGIN_NAME`
- `COMPANY_NAME`
