# OCULUS Undertow

A free Windows x64 VST3 instrument for creating tempo-synced risers, impacts and cymbals. Export a stereo WAV or individual layers directly to your DAW.

[Windows preview 1.8.0 and SHA-256 checksums](https://github.com/DudeMitDinge/OCULUS-Undertow/releases/tag/v1.8.0-preview.1) · [User guide](README.txt) · [Report an issue](https://github.com/DudeMitDinge/OCULUS-Undertow/issues)

The preview installer is unsigned.

## Build and test

Use the x64 Developer PowerShell for Visual Studio 2022 with Desktop development
for C++, Windows SDK, CMake 3.22+ and Ninja on PATH.

~~~powershell
./Build.ps1
./Test.ps1
~~~

The offline host loads the actual VST3 bundle, opens the editor and checks MIDI,
audio, program selection, automation and state recall. Test renders go into out/.
Follow [BUILD.txt](BUILD.txt) for the optional WiX installer. After packaging,
run `./Test.ps1 -FromPackage` to check the extracted instrument.

## License

Copyright 2026 OCULUS. Distributed under the [GNU AGPL version 3](LICENSE)
without warranty. See the [JUCE license](JUCE-9.0.7/LICENSE.md),
[VST3 SDK license](JUCE-9.0.7/modules/juce_audio_processors_headless/format_types/VST3_SDK/LICENSE.txt)
and notices in the dependency tree. VST is a trademark of Steinberg Media Technologies GmbH.
