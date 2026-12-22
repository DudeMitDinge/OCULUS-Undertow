param([int]$Jobs=4, [switch]$FromPackage)
$ErrorActionPreference = 'Stop'
$root = $PSScriptRoot
$env:CL = '/utf-8 /bigobj'
& cmake.exe --build "$root/out" --target UndertowCheck --parallel $Jobs
if ($LASTEXITCODE) {throw 'Test host build failed'}
$location = if ($FromPackage) {'Package/unpacked'} else {'out/OculusUndertow_artefacts/Release/VST3'}
$bundle = (Resolve-Path "$root/$location/OCULUS Undertow.vst3").Path
$work = New-Item -ItemType Directory -Force "$root/out/test-$FromPackage"
Push-Location $work.FullName
try {
    & "$root/out/UndertowCheck_artefacts/Release/UndertowCheck.exe" $bundle
    if ($LASTEXITCODE) {throw 'Instrument check failed'}
} finally { Pop-Location }
