# Build_installer_win.ps1 - Build Windows MSI installer

$PLUGIN_VERSION = "1.0.0"
$PLUGIN_NAME = "VST Compressor"
$VST3_PATH = "build\PluginBuilds\vst_compressor_artefacts\RelWithDebInfo\vst_compressor.vst3"

Write-Host "=== Building Windows MSI Installer ===" -ForegroundColor Cyan
Write-Host "Version: $PLUGIN_VERSION"

# Check if JUCE build exists
if (-not (Test-Path $VST3_PATH)) {
    Write-Host "✗ Build not found. Running cmake build first..."
    if (-not (Test-Path "build")) {
        New-Item -ItemType Directory -Path "build"
    }
    cd build
    cmake ..
    cmake --build .
    cd ..
} else {
    Write-Host "✓ Build found"
}

# Create temp directory
$TEMP_DIR = "buildinstaller_temp"
if (Test-Path $TEMP_DIR) {
    Remove-Item -Recurse -Force $TEMP_DIR
}
New-Item -ItemType Directory -Path $TEMP_DIR

# Copy plugin
Write-Host "✓ Copying plugin..."
New-Item -ItemType Directory -Path "$TEMP_DIR\plugin"
Copy-Item -Path $VST3_PATH -Destination "$TEMP_DIR\plugin\" -Recurse

# Copy documentation
Write-Host "✓ Copying documentation..."
Copy-Item -Path "README.md" -Destination "$TEMP_DIR\"
Copy-Item -Path "CONTROL.md" -Destination "$TEMP_DIR\"
Copy-Item -Path "CONTROLE.md" -Destination "$TEMP_DIR\"
Copy-Item -Path "INSTALLER.md" -Destination "$TEMP_DIR\"

# Create README.txt
@"
$PLUGIN_NAME v$PLUGIN_VERSION
==========================

Installation:
1. Double-click the MSI installer
2. Follow the setup wizard
3. Restart Cubase

Contents:
- VST3 Plugin: vst_compressor.vst3
- Documentation included

Created by CrabsAI
"@ | Set-Content -Path "$TEMP_DIR\README.txt"

Write-Host "✓ Creating WiX setup..."

# Create simple WiX setup file
$WIX_SETUP = @"
<?xml version='1.0' encoding='utf-8'?>
<Wix xmlns='http://wixtoolset.org/schemas/v4/wxs'
     xmlns:ui='http://wixtoolset.org/schemas/v4/wxs/ui'>

  <Package Name='$PLUGIN_NAME' 
           Version='$PLUGIN_VERSION' 
           Manufacturer='CrabsAI' 
           Language='1036'
           Codepage='utf-8'
           InstallerVersion='200'
           Compressed='yes' />

  <MajorUpgrade DowngradeErrorMessage='Une version plus récente est déjà installée.' />

  <Feature Id='MainFeature' Title='$PLUGIN_NAME' Level='1'>
    <Component Id='VST3Plugin' Guid='*'>
      <File Id='VST3File' Source='plugin\vst_compressor.vst3' KeyPath='yes' />
    </Component>
  </Feature>

  <UIRef Id='WixUI_Minimal' />

</Wix>
"@

$WIX_SETUP | Set-Content -Path "$TEMP_DIR\wix_setup.wxs"

# Check if WiX is installed
$WIX_TOOLSET = "C:\Program Files\WiX Toolset v3"

if (Test-Path $WIX_TOOLSET) {
    Write-Host "✓ WiX Toolset found"
    $CANDLE = "$WIX_TOOLSET\bin\candle.exe"
    $LIGHT = "$WIX_TOOLSET\bin\light.exe"

    cd $TEMP_DIR
    & $CANDLE -ext WixExtension wix_setup.wxs
    & $LIGHT wix_setup.wixobj
    cd ..

    Write-Host ""
    Write-Host "=== Installer created ===" -ForegroundColor Green
    Write-Host "vst-compressor-installer-$PLUGIN_VERSION.msi"
} else {
    Write-Host ""
    Write-Host "✗ WiX Toolset not found" -ForegroundColor Red
    Write-Host ""
    Write-Host "Please install WiX Toolset from https://wixtoolset.org/releases/"
    Write-Host "Then run the build manually:"
    Write-Host "  cd $TEMP_DIR"
    Write-Host "  candle -ext WixExtension wix_setup.wxs"
    Write-Host "  light wix_setup.wixobj"
}

# Cleanup
Write-Host "✓ Cleanup..."
Remove-Item -Recurse -Force $TEMP_DIR

Write-Host ""
Write-Host "Done!"
