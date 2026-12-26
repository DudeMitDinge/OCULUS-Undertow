#!/bin/bash
# Installs only on the fresh GitHub-hosted CI machine.
set -euo pipefail
[[ "${GITHUB_ACTIONS:-}" == true && "${RUNNER_ENVIRONMENT:-}" == github-hosted ]] || exit 1
build="$PWD/out/mac"
host="$build/UndertowCheck_artefacts/Release/UndertowCheck"
plugins=/Library/Audio/Plug-Ins
vst="VST3/OCULUS Undertow.vst3"
au="Components/OCULUS Undertow.component"
for relative in "$vst" "$au"; do
    test ! -e "$plugins/$relative"
    test ! -e "$HOME$plugins/$relative"
done
sudo installer -pkg "$build"/package/*.pkg -target /
for relative in "$vst" "$au"; do
    diff -r "$build/stage/$relative" "$plugins/$relative"
    codesign --verify --strict --all-architectures --verbose=2 "$plugins/$relative"
done

# Allow the system registrar to discover the newly installed AU.
for attempt in {1..15}; do
    auval -a > "$build/components.txt"
    if grep -E 'aumu +OcUt +Ocul' "$build/components.txt"; then break; fi
    sleep 2
done
auval -v aumu OcUt Ocul | tee "$build/auval.txt"
grep -q 'AU VALIDATION SUCCEEDED' "$build/auval.txt"

lipo "$host" -verify_arch arm64 x86_64
for cpu in arm64 x86_64; do
    if [[ "$cpu" == x86_64 ]] && ! arch -x86_64 /usr/bin/true; then
        echo "::warning::Rosetta unavailable. Intel binaries checked statically only."
        continue
    fi
    echo "Testing installed plug-ins as $cpu"
    mkdir "$build/$cpu"
    cd "$build/$cpu"
    arch "-$cpu" "$host" "$plugins/$vst" | tee check.txt
    grep -qx PASS check.txt
    cmp accel.f32 restored.f32
    cmp split.f32 splitRecall.f32
    cmp chinaHD.f32 chinaHDRecall.f32
    cmp cathedral.f32 roomRecall.f32
    arch "-$cpu" "$host" "$plugins/$vst" --init
    arch "-$cpu" "$host" "AudioUnit:Synths/aumu,OcUt,Ocul" --init
    shasum -a 256 VST3.f32 AudioUnit.f32
    cmp VST3.f32 AudioUnit.f32
    echo "$cpu passed, $(find . -name '*.f32' | wc -l) renders including the AU/VST3 pair"
done
