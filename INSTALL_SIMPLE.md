# Installeur Windows simplifié

## Pour Windows (sans WiX)

Créez ce script PowerShell et lancez-le :

```powershell
# Create portable bundle
$version = "1.0.0"
$folder = "VST-Compressor-$version"

New-Item -ItemType Directory -Path $folder

# Copy plugin (replace path with your actual build path)
Copy-Item -Path "build\PluginBuilds\vst_compressor_artefacts\RelWithDebInfo\vst_compressor.vst3" -Destination $folder -Recurse

# Copy documentation
Copy-Item -Path "README.md" -Destination $folder
Copy-Item -Path "CONTROL.md" -Destination $folder
Copy-Item -Path "CONTROLE.md" -Destination $folder

# Create README
@"
$folder
Installation simple:
1. Copiez le dossier dans C:\Program Files\VST3\
   ou dans C:\Program Files (x86)\VST3\
2. Redémarrez Cubase
"@ | Set-Content -Path "$folder\README.txt"

# Create ZIP archive
Compress-Archive -Path $folder -DestinationPath "$folder.zip"

Write-Host "✓ Created: $folder.zip"
```

## Pour macOS (sans create-dmg)

```bash
# Create disk image manually
hdiutil create -volname "VST Compressor" \
  -srcfolder build/PluginBuilds/vst_compressor_artefacts/RelWithDebInfo/ \
  -ov -format UDZO \
  vst-compressor-installer.dmg
```

## Installation manuelle

### macOS
1. Copier `vst_compressor.vst3` dans `/Library/Audio/Plug-Ins/VST3/`
2. Redémarrer Cubase

### Windows
1. Copier `vst_compressor.vst3` dans `C:\Program Files\VST3\`
2. Redémarrer Cubase
