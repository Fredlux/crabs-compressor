# 📚 Documentation du VST Compressor

## Fichiers inclus

| Fichier | Description |
|---------|-------------|
| `QUICKSTART.md` | Guide de contrôle rapide (français) |
| `QUICKSTART_EN.md` | Quick control guide (English) |
| `CONTROLE.md` | Documentation complète en français |
| `CONTROL.md` | Full documentation in English |
| `FEATURES.md` | Liste des fonctionnalités |
| `BUILD_INSTALLER.md` | Guide de build pour installeurs |
| `INSTALLER.md` | Instructions pour macOS & Windows |
| `INSTALL_SIMPLE.md` | Installation sans outils complexes |
| `README.md` | Guide JUCE et build basique |
| `SETUP.md` | Guide d'installation JUCE |

## Commencer rapidement

1. **Lire** `QUICKSTART.md` ou `QUICKSTART_EN.md` pour les contrôles
2. **Voir** `FEATURES.md` pour la liste des fonctionnalités
3. **Consulter** `SETUP.md` si tu as besoin d'aide pour compiler

## Instructions d'installation

### macOS
```bash
./build_installer_mac.sh
# Puis ouvrir le DMG et copier dans /Library/Audio/Plug-Ins/VST3/
```

### Windows
```powershell
.\build_installer_win.ps1
# Ou copier manuellement dans C:\Program Files\VST3\
```

## Support

Si tu as des questions ou des problèmes :
- Vérifier les fichiers de documentation
- Tester avec les presets fournis
- Consulter le guide de dépannage

---

**Version**: 1.0.0  
**Auteur**: CrabsAI  
**Format**: VST3  
**Plateformes**: macOS, Windows
