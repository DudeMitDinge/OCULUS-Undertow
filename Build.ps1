param([int]$Jobs=4)
$ErrorActionPreference='Stop'
$root=$PSScriptRoot
$target=(Get-Content "$root/Release.json" -Raw | ConvertFrom-Json).product
$env:CL='/utf-8 /bigobj'
$env:_CL_='/Z7'
$env:CMAKE_BUILD_PARALLEL_LEVEL="$Jobs"
& cmake.exe -S "$root/Plugin" -B "$root/out" -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_TRY_COMPILE_CONFIGURATION=Release "-DJUCE_DIR=$root/JUCE-9.0.7" -DCMAKE_SKIP_INSTALL_RULES=ON
if ($LASTEXITCODE) {throw 'CMake configuration failed'}
& cmake.exe --build "$root/out" --target "Oculus${target}_vst3_helper"
if ($LASTEXITCODE) {throw 'VST3 helper build failed'}
$env:_CL_=''
& cmake.exe --build "$root/out" --target "Oculus${target}_VST3" --parallel $Jobs
if ($LASTEXITCODE) {throw 'VST3 build failed'}
