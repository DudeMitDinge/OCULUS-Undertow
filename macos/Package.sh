#!/bin/bash
# Run from the repository root in a fresh macOS build. No installation here.
set -euo pipefail

build="$PWD/out/mac"
release="$build/OculusUndertow_artefacts/Release"
stage="$build/stage"
out="$build/package"
version=$(plutil -extract version raw Release.json)
name="OCULUS-Undertow-$version-macOS-Universal.pkg"
sdk=JUCE-9.0.7/modules
mkdir "$stage" "$out"
mkdir "$stage/VST3" "$stage/Components"
vst="VST3/OCULUS Undertow.vst3"
au="Components/OCULUS Undertow.component"
ditto "$release/$vst" "$stage/$vst"
ditto "$release/AU/OCULUS Undertow.component" "$stage/$au"
test -s "$stage/$vst/Contents/Resources/moduleinfo.json"

for relative in "$vst" "$au"; do
    bundle="$stage/$relative"
    plist="$bundle/Contents/Info.plist"
    test "$(plutil -extract CFBundleShortVersionString raw "$plist")" = "$version"
    binary="$bundle/Contents/MacOS/$(plutil -extract CFBundleExecutable raw "$plist")"
    lipo -info "$binary"
    lipo "$binary" -verify_arch arm64 x86_64
    docs="$bundle/Contents/Resources"
    mkdir -p "$docs"
    cp Plugin/LICENSE "$docs/AGPL-3.0.txt"
    cp JUCE-9.0.7/LICENSE.md "$docs/JUCE-LICENSE.md"
    cp "$sdk/juce_audio_processors_headless/format_types/VST3_SDK/LICENSE.txt" "$docs/VST3-SDK-LICENSE.txt"
    cp "$sdk/juce_audio_plugin_client/AU/AudioUnitSDK/LICENSE.txt" "$docs/AudioUnitSDK-LICENSE.txt"
    cat > "$docs/TEST-BUILD.txt" <<EOF
OCULUS Undertow $version for macOS. Local testing only.
Ad-hoc plug-in signature. Unsigned installer. No Apple notarization.
Distributed under GNU AGPL v3 without warranty.
VST is a trademark of Steinberg Media Technologies GmbH.
Source, dependencies and build instructions
https://github.com/DudeMitDinge/OCULUS-Undertow/tree/$(git rev-parse HEAD)
EOF
    codesign --force --sign - --timestamp=none "$bundle"
    codesign --verify --strict --all-architectures --verbose=2 "$bundle"
done

# Both formats use the same product ID. Install at fixed paths and never
# relocate either bundle to a matching copy outside the plug-in folders.
components="$build/components.plist"
pkgbuild --analyze --root "$stage" "$components"
for i in 0 1; do
    plutil -replace "$i.BundleIsRelocatable" -bool NO "$components"
done
pkgbuild --identifier local.oculus.undertow.test.pkg --version "$version" \
    --root "$stage" --component-plist "$components" --ownership recommended \
    --install-location /Library/Audio/Plug-Ins "$out/$name"
pkgutil --expand-full "$out/$name" "$build/expanded"
diff -r "$stage" "$build/expanded/Payload"
pkgutil --payload-files "$out/$name"
cd "$out"
shasum -a 256 "$name" | tee SHA256SUMS.txt
shasum -a 256 -c SHA256SUMS.txt
