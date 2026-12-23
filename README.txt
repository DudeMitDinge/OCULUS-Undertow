OCULUS Undertow 1.8.1
Riser and impact generator for Windows x64 | VST3 instrument
Copyright 2026 OCULUS

GET STARTED

Close your DAW before installing or updating. The installer requires
administrator access. It places the instrument and documentation here.

    %CommonProgramFiles%\VST3\OCULUS Undertow.vst3
    %ProgramFiles%\OCULUS\Undertow

Enable the VST3 system folder in Ableton Live and load OCULUS Undertow on
a MIDI track. Rescan VST3 instruments if needed. Start at a low monitoring
level. No other synth, sample pack, bridge or browser is required.

Play C for the left side, D for the right side or E for the transition.
Try MIDI notes 36, 38 and 40. The mapping repeats in every octave. Other
notes play the riser. Key sets the pitch. Velocity controls playback level.
One Shot plays to the end. Gate releases the sound on note-off.
Click a waveform or a preview button to listen. Preview requires an active
audio engine. Stop ends the preview and leaves MIDI playback running.

CRASHES AND SPLASHES

Open the D menu above the right waveform to choose Impact, Crash or Splash.
C above the left waveform selects Riser, Crash or Splash. C plays cymbals
backwards, building up to a strike. D plays forwards unless Reverse is on.
Each side remembers its own crash and splash selection. Return to Riser or
Impact to hear the original layers again. E plays both sides in sequence.

In Overview, choose a model under Tone. Adjust Tone for darker or brighter
metal and Decay for a shorter or longer ring. Each model has its own natural
decay in seconds. A longer clip can leave space after the sound or before
a reverse cymbal. The clip length limits the ring time. For a longer FX
tail, use WAV Tail in Tone & FX. The regular Cut still applies on C.

Crash
  Dark Bronze   Low metallic body and a broad wash.
  Thin Silk     Bright, light wash with a soft attack.
  Arena         Wide, slow swell with the longest ring.
  China         Sharp attack and rough lower resonances.
  Sizzle        Scattered rivet-like bursts over a long decay.
  Choked        A short crash stopped by a fast damping envelope.

Splash
  Glass         Focused, high metallic ring.
  Paper         Short, diffuse and light.
  Trash         Rougher, lower and more resonant.
  Micro         A bright accent with the shortest decay.

The cymbal replaces the Air source and uses the Air mixer fader, mute,
solo and variation. It plays on its own by default. Turn on Layer Impact
or Layer Riser to add the other sounds from that side. Set the bubble
amount in Bubbles. Use Tone & FX for drums, FM, sub and ambience. Other
solo buttons can silence the cymbal. The separate layer export puts the
cymbal on the Air channel. The original Classic Crash source and all
previous programs remain available.

SPACE
Classic is the original reverb and the default for older projects.
Select Scoring Stage for close walls, Hangar for broad reflections or
Cathedral for a slow build. Selecting a new room in the editor raises
a zero Reverb send to 56% unless locked. All three rooms work with
Classic and HD 4x synthesis. Space settings affect both sides.

Reverb adds the room to the dry signal. Pre-Delay sets a 0 to 100 ms
gap. Decay is nominal midband decay time, from 0.4 to 10 seconds.
Damping absorbs treble on repeated reflections. Depth shifts the mix
from the early reflections to the diffuse tail. Duck recedes on loud
attacks. Width adjusts the full stereo output. The diagram illustrates
the envelope. Size on Tone & FX also changes reflection spacing.
Impact Slam adds centred low-mid punch to the impact in these rooms,
even at zero Reverb. Set Slam to zero for the original dry attack.
The dedicated Sub bypasses the room and punch stage.

MIDI and preview end at the selected bar length. Give the sound time
to ring or select WAV Tail for extra time in exported audio. Riser Cut
takes priority. To try a large hit, open Archive 1.2, Black Spring Core,
choose Hangar and set Reverb to 79%, Width to 96%, Slam to 74% and
Decay to 6.9 seconds. Trigger D. Undo returns to the previous setting.

SYNTHESIS QUALITY AT 48 KHZ

Open Tone & FX and click Synthesis in the top right to switch between
Classic and HD 4x. Classic is the default and preserves the 1.6 sound.
HD 4x works at any project rate, including 48 kHz. It applies to MIDI,
preview, full WAV exports and individual layers. The switch is stored in
the project, A/B slots and presets. Factory program changes leave the
selection alone. Older preset files and saved states load as Classic.

HD 4x renders the classic FM bubbles and the wavetable oscillator, filter
and drive at four times the base rate. It also oversamples Feral excitation
and the final saturation stage shared by all sources. Reconstruction and
decimation filters suppress folded high frequencies. Fixed filter delay is
compensated in the generated sound. The bar length, MIDI timing and file
format stay the same. Noise sources, the pitch LFO, reverb, echo and drum
generators still use 48 kHz. The new processing can change timbre and level.

For an A/B test, start with a fresh project. Choose a sound, leave A in
Classic and switch to B. Enable HD 4x. Allow extra time for rendering,
especially for 16- or 32-bar sounds. Trigger a new note once rendering
finishes. Playing notes keep their original render.

PLAYBACK QUALITY

In Tone & FX, Playback controls conversion from the internal 48 kHz audio
to the host rate for MIDI and preview. Auto uses the Studio filter for
the new cymbal modes and the original playback for Riser and Impact.
Studio uses a 64-tap windowed sinc filter for all sounds at other rates.
Classic uses linear interpolation. At 48 kHz all three playback settings use the
same path. Synthesis quality is controlled separately. Dragged WAVs remain 48 kHz regardless of this control.

A QUICK TRANSITION

1. Start with Init. Set the riser to four bars and the impact to one bar.
2. On Bubbles, select Riser and try 8-Bar Sweep. This also sets the riser
   to eight bars. Raise the bubble mix and set a faster end rate.
3. In Tone & FX choose Fat Snare. Adjust Damping until the body leaves
   enough space for the next beat. Add reverb if desired.
4. Choose Cut 1/8 above the riser. Play E to hear the gap before the hit.
5. Drag the transition WAV to an audio track. At matching tempo, disable
   automatic time stretching if the DAW tries to warp the file.

TIMING AND EDITING

Each side runs from a quarter of a bar to 32 bars. Undertow reads tempo
and time signature from the host, defaulting to 120 BPM and 4/4. It limits
each side to 400 seconds at extreme settings. After edits, wait for the
render message to clear and trigger a new note. A note started immediately
after a tempo change may play the previous render at an adjusted rate.
Notes already playing keep their sound. WAV exports use a fixed tempo.

Drag knobs and value fields vertically. Drag mixer levels and Gain
horizontally. Hold Shift for finer changes. Double-click to reset a value
to the current program's default. Drag the three points above each wave
to shape the level over time. Hover over controls for help at the bottom.

Cut silences the last part of the riser from 1/64 to a half note or one
full bar. The impact section starts on the same grid line. A cut at least
as long as the riser silences the whole riser. Reverse plays the completed
impact backwards including its sample, effects and volume curve. The strike
then lands at the end of the impact section.

STARTING SOUNDS AND ENGINES

The top arrows cycle through Init, Classic Crash and Reverse Riser.
Init starts with a four-bar noise sweep and a one-bar noise hit. Choose a
drum model in Tone & FX to turn on drums. Classic Crash plays a stereo
cymbal backwards on C and forwards on D. Reverse Riser builds over four
bars with a short noise hit on D. The three starting sounds keep an
imported sample loaded but normally turn its mixer level down to zero.
The program menu also includes 36 older sounds under Archive 1.2.

Core preserves the original tone. Feral adds presence and saturation.
Abyss darkens the top and adds weight. These buttons affect both sides.
Engine names in the old program titles are part of the preset names.

COMPARE AND RANDOMIZE

Switch between A and B on Overview. The first switch copies your current
sound. The arrow overwrites the other slot with the active sound. Undo and
Redo track up to 24 editor changes. Ctrl+Z and Ctrl+Y work if your DAW
passes them through. Restoring a project clears the undo history.

Randomize changes the sound while preserving key and lengths by default.
Open Locks to choose Gentle, Normal or Wild. Wild can introduce layers that
were turned down. Enable Randomize Key and Lengths for more variation.
Gain, trigger mode, mute, solo and imported audio stay put when randomizing.
Randomize Seed Only changes the random sequence without moving other values.

Right-click a control to protect it during randomization and preset changes.
Gold locks mark protected values. Right-click again to release. Use Locks >
Individual Parameters to reach all 128 parameters, including hidden settings.
Right-clicking the drum selector protects both Shell and Impact Model.
The original Air selector also protects its classic cymbal switch. Use the individual
list to control these separately. Lock Groups protects related settings.
For example, Drums includes the model, strike, damping, key and seed.
Unlocking one member converts affected groups into individual locks so the
other values stay protected. Lock All and Unlock All affect every parameter.

Locks protect parameter values. Other layers and effects can still change
the result. Direct edits, A/B switching, undo, project recall, host automation
and explicit edits such as Swap Rates can change locked values. The audio
file in a sample slot is separate from the sample layer parameters. Loading
a preset can replace that file. Save your sound before switching presets.

BUBBLES AND AIR

In Riser and Impact, Overview shows separate bubble and air mixes. In Bubbles and
Air, choose Riser or Impact at the top left. For bubbles, Off mutes the
source, Classic produces discrete bubbles, Pitch LFO modulates a sine wave
and Hybrid combines both. Both sides share the classic motion pattern.

LFO 1 sweeps pitch around a center note. Choose its shape, pitch depth,
transpose, smoothing and start and end rates in Hz. LFO 2 controls the rate
curve, pitch sweep, delay mix and feedback. Choose Full Length to cover
the entire section or set a length in bars. Swap Rates reverses the speed
change. The ping-pong delay follows project tempo. For dry bubbles, turn
down both delay mix values, Echo and Reverb.

Air offers Classic, White, Pink, Brown, Steam and Crackle plus a cymbal.
Choose a noise color to edit filter frequency, resonance, sweep shape
and flutter. Swap Filters or Swap Rates reverses the respective motion.
Cymbals use noise and 18 inharmonic resonances. Reverse Crash reverses
the riser source before processing. The cymbal uses the Air mixer channel.
Bite, Size and Width are shared by both sides.

TONE & FX AND MIXER

Tone & FX controls the FM source, wavetable texture, drum model, sub,
reverb, quarter-note echo and stereo width. The small arrows beside the
drum selector change only the model. In a starting sound, picking a model
with Drums and Strike both at zero normally sets them to 100% and 60%.
Damping shortens just the drum before effects. Dry Snare is short, Fat
Snare has more body, Thud is muted, Wood Knock is woody, Low Tom rings
longer and Clap spreads several strikes across the stereo field.
Titan, Stone, Abyss and Alloy remain available through Shell.

Mixer levels scale the Overview mix. M mutes a layer and S solos it.
Multiple solo buttons can be active. Drums, Sub and Sample are impact-only.
Turn off their solos before auditioning a riser. Randomize varies that layer
and some related controls may also affect other layers.

PRESETS AND SAMPLES

File & Presets saves the active sound as an .undertow file. A DAW project
also stores the second slot, active side, lock states and variation options.
Files from versions 1.0 and 1.1 start with matching bubble and air levels
on both sides. Their original Bubbles and Air automation controls the riser.
Copy those curves to Hit Bubble Mix and Hit Air Mix to automate both.

Save as Favorite uses Documents\OCULUS\Undertow\Favorites. Save in that
folder to see the file in the menu. Use Open Folder to rename or remove it.
Favorites saved in the older German folder are listed as legacy entries.
Drop a mono or stereo WAV into the editor or load it from the mixer. Up to
30 seconds are converted to 48 kHz and embedded in presets and project
states. Check your rights to any loaded recordings before sharing presets.

EXPORT

Click any WAV button to save, or drag it to an audio track. Exports are
stereo 48 kHz, 24-bit PCM. Gain affects playback and export. Files remain
in Documents\OCULUS\Undertow\Exports. If the host refuses the drop, use
Explorer. Keep files used in projects or collect them in the DAW project
before moving it. In Live, use Collect All and Save.

Tone & FX > WAV Tail extends exported reverb or echo by 1, 2, 4 or 8 seconds
when either effect is active. The riser tail can overlap the impact. Cut
disables the riser tail. Reverse places the reversed tail before the impact,
delaying the strike by the extra time. Leave WAV Tail off for exact bar
lengths. Preview and MIDI use the regular lengths.

File & Presets > Export Layers as WAV writes a riser, impact or full
transition to a new subfolder. All files share the same starting point.
Silent and muted layers are skipped. Solo is ignored. Each file has its own
effects and level adjustment. Use the normal WAV export for the exact mix.

UNINSTALL AND LICENSES

Open Installed apps in Windows Settings and remove OCULUS Undertow. The
installer does not manage personal projects, exported WAVs or presets.

OCULUS Undertow is distributed under the GNU Affero General Public License,
version 3, without warranty. See AGPL-3.0.txt for the license terms.
The separate source ZIP for this version includes the code, assets, build
instructions and the JUCE 9.0.7 components used for this build. See
JUCE-LICENSE.md, VST3-SDK-LICENSE.txt and the notices in the archive.
https://github.com/DudeMitDinge/OCULUS-Undertow/releases/download/v1.8.1-preview.1/OCULUS-Undertow-1.8.1-Windows-x64-Source.zip

VST is a trademark of Steinberg Media Technologies GmbH.
