# Undertow user guide

New here? Install it, then build [your first drop](#your-first-drop). It takes five steps. Everything after that is for looking things up, and the really deep stuff is folded up at the end.

- [Install](#install)
- [Your first drop](#your-first-drop)
- [Find your way around](#find-your-way-around)
- [Bubbles](#bubbles)
- [Air, crashes and splashes](#air-crashes-and-splashes)
- [The hit](#the-hit)
- [Space](#space)
- [Play it and time it](#play-it-and-time-it)
- [Randomize without losing the good parts](#randomize-without-losing-the-good-parts)
- [Presets and your own samples](#presets-and-your-own-samples)
- [Get it into your track](#get-it-into-your-track)
- [If something doesn't work](#if-something-doesnt-work)
- [Deep end](#deep-end)

## Install

1. Close your DAW and run the [installer](https://github.com/DudeMitDinge/OCULUS-Undertow/releases/download/v1.8.1-preview.1/OCULUS-Undertow-1.8.1-Windows-x64.msi). It needs administrator access.
2. Open your DAW, rescan your plugins if needed and load OCULUS Undertow on a MIDI track. In Ableton Live, the VST3 system folder has to be switched on.
3. Turn your monitors down. Play C, D or E.

## Your first drop

### 1. Start with Init

Pick **Init** with the arrows at the top. You get four bars of rising noise and one bar of impact. Play **E** to hear both in a row.

### 2. Add the bubbles

Open **Bubbles**, choose **Riser** at the top left and click **8-Bar Sweep**. It turns the bubbles on and makes the riser eight bars long. Use **Bubble Mix** for the level and **Start** and **End** for the speed. A higher End makes them faster towards the drop.

![Bubbles: pitch, speed and delay](docs/bubbles.jpg)

### 3. Pick the hit

Open **Tone & FX** and pick **Fat Snare** from the menu under **Impact**. This turns the drums on. More **Damping** makes the snare shorter. Add some **Reverb** if you like.

### 4. Leave a gap

Set **Cut** above the riser to **1/8**. Play **E** again. Now there's a short silence right before the hit.

### 5. Drag it in

Grab **Drag Transition WAV** at the bottom and drop it on an audio track. If your DAW tries to stretch the file, switch that off.

![Drag either side straight into your track](docs/drag.jpg)

That's a drop. Now go and make it weird.

## Find your way around

![The Undertow window with numbers](docs/tour.jpg)

1. **The riser.** Type, silence before the hit, length and its own WAV button.
2. **The impact.** Type, **Reverse**, length and WAV button for the other side.
3. **The pages.** Overview, Bubbles, Air, Tone & FX, Mixer and Space.
4. **Starting sounds.** Init, Classic Crash and Reverse Riser, plus 36 older sounds under Archive 1.2.
5. **Core, Feral and Abyss** change the character of everything. Core is the original, Feral is brighter and dirtier, Abyss is darker and heavier.
6. **Key, One Shot or Gate, File & Presets.**
7. **Listen.** Riser, impact or the whole transition.
8. **Drag Transition WAV** takes both sides into your track.

Drag the three white dots on each wave up or down to shape the volume over time.

| You want to | Do this |
|---|---|
| Turn a knob or change a value | Drag up or down |
| Move a mixer level or Gain | Drag sideways |
| Make small changes | Hold Shift while dragging |
| Reset a knob or number | Double-click it |
| Keep a value safe | Right-click it. A gold lock appears |
| Find out what something does | Hover over it and read the line at the bottom |
| Undo | **Undo** on the Overview page, or Ctrl+Z if your DAW lets it through |

## Bubbles

Choose **Riser** or **Impact** at the top left, then pick a mode:

- **Classic** plays single bubbles. The menu next to it changes their pattern, for both sides at once.
- **Pitch LFO** is one gliding tone.
- **Hybrid** plays both.
- **Off** mutes the bubbles.

The three black panels only work in **Pitch LFO** and **Hybrid**:

- **LFO 1** bends the pitch. Set the shape, how far it goes and how fast it moves at the start and at the end.
- **LFO 2** decides how the speed changes on the way, and it can move the pitch up or down as well. It runs over the **Full Length** or repeats after a number of bars.
- **Ping-Pong** is a delay that jumps left and right in project tempo. Mix and feedback can change from start to end.

**Swap Rates** swaps the start and end speed.

## Air, crashes and splashes

**Air** is the noise layer. Pick White, Pink, Brown, Steam or Crackle and set where the filter starts and ends. **Classic** has its own fixed movement, so the filter settings don't change it.

For cymbals, open the **C** menu above the left wave or the **D** menu above the right one. On C they play backwards and build up. On D they play forwards, unless **Reverse** is on. The menu on the Overview page picks the model.

![A reverse crash on the left, a splash on the right](docs/cymbals.jpg)

| Crash | Sounds like |
|---|---|
| Dark Bronze | Low metal with a broad wash |
| Thin Silk | Bright and light with a soft attack |
| Arena | Wide, slow and the longest of them all |
| China | Sharp attack, rough underneath |
| Sizzle | Little rivets rattling on for a long time |
| Choked | A short crash that someone grabs |

| Splash | Sounds like |
|---|---|
| Glass | High, focused ring |
| Paper | Short, soft and light |
| Trash | Lower, rougher, more ring |
| Micro | A tiny bright accent |

A cymbal plays on its own at first. Turn on **Layer Impact** or **Layer Riser** to hear the rest of that side with it.

## The hit

You'll find the drums, the sub and the FM under **Tone & FX**.

- **Dry Snare** is short, **Fat Snare** has more body, **Thud** is muted, **Wood Knock** is woody, **Low Tom** rings longer and **Clap** spreads across the stereo field.
- **Titan, Stone, Abyss** and **Alloy** in the same menu are the original drum models.
- **Damping** shortens the drum. Sub, air and reverb keep ringing.
- **Sub** adds the low end. It skips reverb and echo.
- **FM** plays the wavetable you picked. It belongs to both sides, so the riser changes too.

Then balance it all in the **Mixer**. **M** mutes a layer, **S** plays it alone.

![Bubble and air mix, and the shared layers in the mixer](docs/layers.jpg)

## Space

Pick a room, then turn up **Reverb**.

- **Scoring Stage** has close walls.
- **Hangar** throws broad reflections.
- **Cathedral** builds up slowly.
- **Classic** is the original reverb.

The first three also have **Duck**, which turns the reverb down during loud hits, and **Impact Slam**, which adds punch to the centre of the impact, even with Reverb at zero.

![The hangar with Duck and Impact Slam](docs/space.jpg)

> **Try this:** open **Black Spring Core** in Archive 1.2 and choose **Hangar**. Set Reverb to 79%, Width to 96%, Impact Slam to 74% and Decay to 6.9 seconds. Play D.

## Play it and time it

| Note | Plays |
|---|---|
| C | The riser |
| D | The impact |
| E | The whole transition |
| Any other note | The riser |

This works in every octave. **Key** sets the pitch, and velocity sets the volume.

- **One Shot** plays to the end. **Gate** stops when you let go.
- Each side can be a quarter of a bar up to 32 bars long, in the tempo of your project.
- **Cut** silences the end of the riser, from a 1/64 note to a full bar.
- **Reverse** plays the impact backwards, so the strike lands at the end.

After a change, wait until the render message is gone, then play a new note.

## Randomize without losing the good parts

1. Right-click everything you like. The gold lock keeps it safe.
2. Open **Locks** and choose **Gentle**, **Normal** or **Wild**. Wild can bring in layers you had turned down.
3. Hit **Randomize** until something makes you smile.

Key and lengths stay as they are unless you allow them to change. With **A** and **B** you can keep two versions and compare them.

## Presets and your own samples

- **File & Presets** saves your sound as an `.undertow` file.
- **Favorites > Save as Favorite** puts it into the menu. The files are in `Documents\OCULUS\Undertow\Favorites`.
- Drop a WAV into the window to use it in the hit. Undertow takes the first 30 seconds and stores them inside your preset and your project.
- Save your sound before you load a preset. Loading one replaces your sample.

## Get it into your track

- Drag any **WAV** button onto an audio track. A click saves the file straight to your export folder. You get stereo, 48 kHz and 24-bit.
- **WAV Tail** adds 1, 2, 4 or 8 seconds to the file, so reverb and echo can ring out. Leave it off if the file has to be exactly as long as the bars.
- **Export Layers as WAV** under **File & Presets** gives you every layer as its own file. They all start at the same point.
- Your exports are in `Documents\OCULUS\Undertow\Exports`. **File & Presets > Open Export Folder** takes you there. In Live, use **Collect All and Save** before you move your project.

## If something doesn't work

**Windows warns you about the installer.** It isn't signed yet. Compare the file with the [checksum](https://github.com/DudeMitDinge/OCULUS-Undertow/releases/download/v1.8.1-preview.1/SHA256SUMS.txt) if you want to be sure.

**Undertow doesn't show up.** Rescan your VST3 plugins. The file should be at `C:\Program Files\Common Files\VST3\OCULUS Undertow.vst3`.

**You hear nothing.** Preview needs a running audio engine. Also check if a layer is still on solo in the Mixer.

**Your DAW doesn't take the dragged file.** Click the button to save it, then drag it in from the Explorer.

**The change isn't there yet.** The sound is still being rendered. Wait a moment and play a new note.

**You want to remove it.** Close your DAW and uninstall OCULUS Undertow in the Windows settings. Your presets and exported files stay.

Still stuck? [Write me on GitHub](https://github.com/DudeMitDinge/OCULUS-Undertow/issues).

## Deep end

<details>
<summary><b>Classic or HD 4x</b></summary>
<br>

**Synthesis** in Tone & FX switches between the two. Classic is the original sound. HD 4x calculates the Classic bubbles, the FM layer and the final saturation at four times the rate, which reduces harsh digital artefacts. It takes longer to render and can change the tone and the level a bit.

To compare, keep A on Classic, switch to B and turn on HD 4x. Then play a new note.

The pitch LFO, noise, reverb, echo and drums always run at 48 kHz. The setting is saved with your project and your presets.

</details>

<details>
<summary><b>Playback in projects that don't run at 48 kHz</b></summary>
<br>

Undertow works at 48 kHz inside. **Playback** in Tone & FX sets how it's converted when your project runs at another rate:

- **Auto** uses the better filter for the cymbals and the original one for everything else.
- **Studio** uses the better filter for everything.
- **Classic** uses the simple original method.

At 48 kHz all three are the same. Exported WAVs are always 48 kHz.

</details>

<details>
<summary><b>More about the rooms</b></summary>
<br>

- **Pre-Delay** is the gap before the reverb, from 0 to 100 ms.
- **Decay** runs from 0.4 to 10 seconds.
- **Damping** takes away the highs with every reflection.
- **Depth** moves from the first reflections to the long tail.
- **Width** changes the stereo width of the whole sound, not just the reverb.
- Pre-Delay, Decay, Damping, Depth, Duck and Impact Slam only work in the three rooms, not in Classic.
- **Size** in Tone & FX also changes the spacing of the reflections.

Riser and impact share the same room. If you pick one of the three rooms while Reverb is at zero, Undertow sets it to 56%, unless it's locked.

</details>

<details>
<summary><b>What WAV Tail does with Reverse and Cut</b></summary>
<br>

- With **Reverse**, the tail comes before the impact, so the strike lands later by that amount.
- With **Cut**, the riser gets no tail.
- When you export layers, silent and muted layers are skipped and solo is ignored. Every layer has its own effects, so the sum isn't exactly the normal mix. Use the normal WAV button for that.

</details>

<details>
<summary><b>More about locks</b></summary>
<br>

- **Lock Groups** protects related settings together, for example everything about the drums.
- **Individual Parameters** lists all 128 parameters, including hidden ones.
- **Randomize Seed Only** gives you a new random pattern and leaves all other values alone.
- Locks protect against randomizing and preset changes. Your own edits, A/B, undo and automation can still change a locked value.

</details>

<details>
<summary><b>Limits</b></summary>
<br>

- One side can be 400 seconds long at most.
- Notes that are already playing keep their sound when you change something.
- A note right after a tempo change may still use the old render.
- Undo goes back 24 steps and starts fresh when you reopen a project.
- Old presets from versions 1.0 and 1.1 still open.

</details>
