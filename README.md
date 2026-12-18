# PNEM CE

Unofficial firmware for the **Polyend Tracker+**, built on
[Polyend's Tracker Community Edition (CE)](https://github.com/polyend/tracker-ce). It adds a
few workflow features to CE and leaves everything else as CE has it.

**Download: [PNEMv4 for the Tracker+](https://github.com/P-N-E-M/pnem-tracker-ce/releases/latest)**
(`TrackerPlus_PNEMv4_1.1.1.ptf`), built on CE 1.1.1, and an experimental build for the Tracker
Mini (`TrackerMini_PNEMv4_1.1.1.ptf`). See [Install](#install), and read the
[Disclaimer](#disclaimer) first.

PNEM CE is one musician's Tracker: features I find handy, built for my own use and released
as-is. Take whatever inspires you.

## Design principles

- **Improve the workflow, don't replace it.** I chose the Tracker for its workflow: the
  tracker, Performance mode and the song, working together. PNEM CE builds on that workflow
  and stays as close as it can to the Tracker's philosophy.
- **Non-destructive.** With PNEM CE installed, the Tracker should work exactly like CE until
  you reach for one of its features. Anything that changes how an existing control behaves is
  off by default and has a switch in Config > General. Everything else only comes into play
  when you use it.
- **Fit the interface.** I'm a UX designer by profession, and that drives how these features
  are designed. Each one should fit the Tracker's workflow, the way a performing electronic
  musician works, and familiar "don't make me think" patterns: consistent with the rest of
  the interface, with clear feedback, and nothing that looks like an error. The Tracker's
  screen and controls are limited; if a feature can't be done well within them, I leave it
  out.
- **Respect the hardware.** The features shouldn't push the CPU or memory to their limits. If
  a feature costs too much, I look for a lighter solution or don't build it.
- **Tracker+ first.** I develop and test on a Tracker+. I can't test on the Original Tracker
  or the Tracker Mini; the Mini gets an experimental build.
- **Built for my own use.** These are features I miss in my own music. That doesn't mean
  everyone will find them useful. Suggestions are welcome, but I only build the ones I'd use
  myself.
- **A showcase for CE.** Many of these features are requested on
  [Polyend Backstage](https://backstage.polyend.com/). Instead of only describing a wish, I
  want to show a working solution that fits the Tracker's philosophy and interface. If the CE
  maintainers want one of them, I'm happy to contribute it to `polyend/tracker-ce` as a pull
  request.

## Disclaimer

- **Unofficial.** PNEM CE is not affiliated with Polyend, and Polyend doesn't support these
  builds. Please don't report problems with them to Polyend; open an issue here instead.
- **As-is, at your own risk.** No warranty of any kind. CE's own
  [notice](#notice-official-support-warranty--hardware-disclaimer) below applies as well.
- **Back up first.** Copy your SD card's `Projects` folder before you flash.
- **Going back** is flashing the official CE (or any other `.ptf`) the usual way. If a build
  ever fails to start, the
  [emergency recovery](#4-flashing-on-hardware--emergency-recovery) below works too.
- **Your projects in the official CE.** A project made with PNEM CE opens in the official CE,
  which ignores what PNEM CE adds:
  - Loop crossfades play as CE's plain loop. The setting stays in the instrument and is back
    when you open the project in PNEM CE again.
  - X FX steps look empty and the pattern plays at its normal tempo.
  - A Performance scene column becomes a regular Performance effect. Saving the project in
    the official CE loses its scenes.
  - CE ignores PNEM CE's settings in Config > General.

## Status

- **Song Loop & Queue**: done, tested on a Tracker+.
- **Loop Crossfade**: done, tested on a Tracker+.
- **X FX (tempo multiplier)**: done, tested on a Tracker+.
- **Performance Scenes**: done, tested on a Tracker+.
- **Synth Mute**: done, tested on a Tracker+.
- **MIDI Mixer**: done, tested on a Tracker+.
- **Pads 16**: done, tested on a Tracker+.
- **8 track view**: done, tested on a Tracker+.
- **Track wrap**: done, tested on a Tracker+.
- **Align mute keys**: done, tested on a Tracker+.
- **Navigate within track**: done, tested on a Tracker+.
- **Delete note: full row**: done, tested on a Tracker+.
- **MIDI CC in Performance**: done, tested on a Tracker+.
- **Transpose in scale**: done, tested on a Tracker+.
- **WT Cycle**: done, tested on a Tracker+.
- **Save instrument**: done, tested on a Tracker+.
- **Build kit**: done, tested on a Tracker+.
- More of the same kind will follow.

Only the Tracker+ is tested. Releases also have an **experimental build for the Tracker
Mini**: the Mini runs the same code on the same kind of hardware, and the automated tests pass
on its build too, but it hasn't been tried on a real Mini. Its controls differ (no jog wheel,
Fn keys), so some features work a little differently there; see the release notes, and please
report what you find. The Original Tracker is not supported.

## Features

### Song Loop & Queue

Cue up any part of your song while it plays. The song moves on to it (or jumps back to it at
the end of the pattern), loops it while you play over it, and continues when you're ready. In
the Song screen's pattern list (the Pattern column):

- **Select a block:** Shift + Down selects downwards from the cursor; Shift + Up takes the
  bottom back. A frame goes round the block. Down or Up without Shift drops it.
- **Play Selection** (the left button, with two or more positions selected): from stop, the
  song plays from the block's first position and repeats the block. While the song plays,
  it goes on to the block (title bar `|:`) or jumps back to it at the pattern end, and then
  repeats it. While it loops, the title bar and the list show `|: :|`.
- **During the loop:** Up/Down and the jog wheel move the whole block, Shift + Up/Down
  resize it. The next pattern follows the block.
- **Continue Song** (the left button during the loop): the block plays out, then the song
  goes on.
- **Play Song** with a block selected plays the song from the block's first position and
  drops the block.
- While a block is selected or loops, Add Slot, Delete Slot and << Pattern >> are greyed
  out, so the song can't change under it. Undo still works, and so do Delete, Copy and Paste
  in the song grid; the grid's own selection (with Rec) leaves the block alone, and the
  block's frame turns grey while the cursor is there.
- Performance mode stays on for the whole block, as it does for one pattern with Loop
  Performance.
- Stop ends the loop. Nothing is saved in the project.

### Pads 16

With Config > General > Pads preview set to **Pattern**, the pads show the notes of all 16 tracks,
the MIDI tracks too (CE: tracks 1-8).

### 8 track view

Off by default: switch it on in Config > General > **8 track view**. The Pattern screen then
opens with 8 tracks (the Note and Instr columns) after the Tracker starts, and a tap on
**Pattern** switches between that and the 4-track view. Pattern + Note, Instr, FX1 or FX2
(choosing the columns) works as in CE.

### Track wrap

Off by default: switch it on in Config > General > **Track wrap**. In the Pattern screen, Left on
the first track then goes to the last one (the view moves to the last tracks) and Right on the
last track goes to the first. Shift + arrows (selections) work as in CE.

### Align mute keys

Off by default: switch it on in Config > General > **Align mute keys**. In the Pattern screen,
Shift + a button below the screen then mutes (Shift + Rec + button: arms for live recording) the
tracks on screen: the last track on screen is always the last button, so with tracks 6-9 on
screen the buttons are tracks 2-9. In the 8-track view they are exactly the tracks on screen. The
labels name the tracks. Without it (CE) the buttons are tracks 1-8, or 9-16 with the cursor on a
MIDI track.

### Navigate within track

Off by default: switch it on in Config > General > **Navigate within track**. In the Pattern
screen, the arrows that move between tracks then go through the track's columns first, as in
classic trackers: Note, Instr, FX1 and FX2 (or m and V in that view), and on to the next track's
Note (to the left: the previous track's last column). In the 8-track view they go through the
columns on screen. Shift + arrows (selections) work as in CE, and the Note, Instr, FX1 and FX2
buttons still choose a column directly.

### Transpose in scale

Off by default: set Config > Project Settings > **Transpose** to **In scale** (it's saved with the
project). Turning the jog wheel on notes in the Pattern screen then moves them by steps of the
project's **Notes scale** from its **Root note** (the same settings the pads use), instead of by
semitones:

- One note goes to the next note of the scale: in C major, C D E F G A B C.
- A selection of notes moves as a chord to the next chord of the scale: in C major, C-E-G becomes
  D-F-A (D minor, still in C major), then E-G-B.
- A note outside the scale goes to the nearest note of the scale in that direction first.
- Octaves (Shift + jog, Up/Down) stay octaves. Every scale in the list works, from Major and the
  modes to the pentatonic and the more exotic ones.
- With Notes scale on Chromatic, or Transpose on Chromatic, it's CE's semitone.

### Delete note: full row

Off by default: switch it on in Config > General > **Delete note: full row**. Delete on the Note
column then clears the whole row (note, instrument, FX1, FX2, volume and micro-move) on synth and
MIDI tracks too, as CE already does on sample tracks; CE keeps everything but the note there.
Delete on the FX1, FX2, m or V column still clears only that column. (On the Instr column CE
already clears the whole row.)

### MIDI Mixer

The Master screen gets a fourth page, **MIDI Track Mixer 3/4**, between the Sample Track Mixer and
the Global Mixer. Master now cycles **Master 1/4**, **Sample Track Mixer 2/4**, **MIDI Track
Mixer 3/4**, **Global Mixer 4/4**; **Shift + Master** goes back. Holding Master shows the master
volume, as before.

The page looks like the Sample Track Mixer, with one column per MIDI track (Midi 9 .. Midi 16,
or the names you gave them):

- **Mute / Unmute:** the button under the column. It's the same mute as Shift + softkey in the
  Pattern screen, so it's saved with the project. A muted track's label, bar and meter turn grey.
- **Solo / Unsolo:** with **Shift**, the button solos the track: the other 15 tracks (MIDI and
  sample) are muted; again unsolos all 16. The Sample Track Mixer's Solo now covers all 16 tracks
  the same way.
- **Level 0-127:** hold the column's button and turn the encoder or press Up/Down; **Delete**
  sets it back to 127. Releasing the button after a level change doesn't toggle the mute. The
  level scales the velocity of each note the track plays (velocity x level / 127, at least 1),
  for MIDI and for the internal synths; 127 plays the notes as written. Levels aren't saved and
  start at 127.
- **Meter:** jumps when the track plays a note, as high as its velocity (after the level), falls
  slowly while the note sounds and fast after its note-off.

### Synth Mute

On the Master screen's **Global Mixer 4/4** page, Synth 1-3 get mute buttons, the way Delay,
Reverb, Dry Mix and Line In have them on that page:

- The button under a synth's meter mutes or unmutes it (**Mute** / **Unmute**). **Shift** + the
  button solos it: the other two synths are muted (**Solo** / **Unsolo** while Shift is held);
  again unsolos, so all three play.
- Holding the button to change the synth's volume doesn't change the mute on release.
- A muted synth's label, volume bar and level meter turn grey; so does a synth slot without
  voices.
- The header above each synth shows its model (VAP, ACD, FAT, WTFM, PERC, or "Off" for an empty
  slot) instead of "Synth 1" .. "Synth 3"; a model on two slots gets the slot number ("ACD 2").
- The synth keeps running while muted (voices, envelopes, LFOs); its output and its delay and
  reverb sends are silent, with a short fade so a mute doesn't click.
- The mutes aren't saved; all three synths play when the Tracker starts.

### Performance Scenes

A new Performance FX type, **Performance scene**. A column of that type turns its lower three
pads into three **scenes**. A scene stores a position for every other column: its top pad
(the effect off) or one of its three values. One pad press then switches all of them at once.

- **Choosing the type:** as for any column: Rec, Left/Right to the column, Up/Down through the
  types; "Performance scene" comes last. Its pads read **Off**, **Sc 1**, **Sc 2**, **Sc 3**.
- **Setting up scenes:** press Rec, then a scene pad. The title shows **Edit scene n** and the
  other columns jump to what that scene holds. Every pad you press now stores all the other
  columns' positions in that scene. Another scene pad switches to that scene; Rec off (or the
  scene column's Off pad) ends the set-up. If a scene is playing when you press Rec, that scene
  is edited at once; with Off playing, press a scene pad first.
- **Playing:** without Rec, a scene pad sets every other column to its stored position: effects
  on with their Rec values, the others off. Off turns every other column off.
- **Encoder while holding a scene pad:** every effect the scene turned on moves together, as a
  held pad moves its own effect in CE; releasing puts them back. Holding Off moves every column
  from its default, and releasing turns them off again. In Rec the encoder does nothing while a
  scene pad is held.
- **Saved** like the Performance columns: with Config's Performance presets on **Global** one
  set of scenes for all projects, on **Per Project** each project's own. Scenes stay with the
  column numbers when a column is moved or pasted. Several scene columns can each hold three
  scenes; as with any type, one plays at a time. Scene columns don't follow MIDI CC.
- The scenes are stored in the scene column's own values, so the project and config formats
  stay as CE has them. CE shows a scene column as "none".

### MIDI CC in Performance

Six Performance column types, **MIDI CC A** to **MIDI CC F** (after Performance scene), control an
external MIDI instrument from Performance mode, for example a synth's cutoff or resonance.

- **The pads:** the three pads below the top one hold a value from 0 to 127, set in Rec with the
  encoder, as for any column.
- **The top pad is the rest value:** the value the parameter goes back to when the column goes
  off, so when you press the top pad, leave Performance mode or take a track out of it. Set it in
  Rec like the others, to the value the synth's knob is at (the Tracker can't read the synth).
  It starts as **---**, which sends nothing: the synth then keeps the last value it got.
- **Where it goes:** to the MIDI instrument each affected track played last, as the CC that
  instrument's channel has for CC A-F in the Instrument parameters (the same setting the Send CC
  step FX uses). Set to Program Change or channel aftertouch, that goes out instead; poly
  aftertouch needs a note, so a column sends nothing for it.
- A track that hasn't played a MIDI note yet gets the value just before its next one. Tracks on
  the same channel send it once.
- Holding a pad and turning the encoder sends the values as you turn, and the pad's own value
  again when you let go, as with the other columns.
- The Tracker's own synths aren't affected: their macros have Performance columns of their own.
- Performance Scenes and the columns' MIDI CC control work with these columns as with any other.

### X FX: tempo multiplier

A new FX, **X - Tempo multiplier**, with the values **1/8, 1/4, 1/2, 1, 2, 4, 8**. An X on a
step plays the pattern from that step on at that multiple of the project tempo.

- **It holds** like the Tempo FX: until the next X, the next pattern (song mode, a queued
  pattern) or stop. A looping pattern keeps it; put an X 1 on the first step to start every
  pass at the tempo. A new pattern starts with the X on its first step (any track), also for
  tracks that play it backwards or at random in Performance.
- **Everything the sequencer counts in micro-steps** scales with it: rolls, arps, gate,
  micro-moves. Notes on any track can carry the X.
- **MIDI clock out stays at the project tempo**, so other gear keeps its pace. With an
  external clock, X works the same way on the received pulses.
- **In the FX list** it sits after T - Tempo (FX + the 8th pad); the FX from Swing on move
  one place down. The grid shows `X` and the value.
- Uses: fast rolls and ratchet-like runs at X 2..8, a half-speed section at X 1/2 to fit a
  longer phrase into a pattern, a pattern that slows down at its end.
- A project with X plays on CE as if the X weren't there.

### Loop Crossfade

Each instrument gets a **Crossfade** for the play modes Forward Loop and Backward Loop: the
end of the loop fades into its start, so a loop runs without a click at the seam. **0.000s**
is a hard jump, as in CE.

In Forward Loop and Backward Loop, the Sample Playback screen's six buttons have two pages:

- page 1: **Preview | Start | – | End | Zoom | More**
- page 2: **Loop Start | Loop End | Crossfade | – | – | More**

**More** switches pages; the dots on it show the page, as in Slice. Every button does what
its label says, and Start, End, Loop Start and Loop End work as in CE, including holding two
of them to move both. Left and Right step through the page's buttons, then to the Play Mode
list. The other play modes keep CE's buttons.

- **Setting it:** press Crossfade, then turn the encoder or press Up/Down: 1 ms steps below
  0.1 s, 10 ms below 1 s, 100 ms above, up to **10.000s**. Delete sets it back to 0.000s.
  A value of 2.000s means the last 2 seconds before the loop end fade out while the 2 seconds
  before the loop start fade in.
- **Equal power:** the two sides are mixed with sine and cosine gains, so the loudness stays
  even on average.
- **Where the fade reads:** the sample as it continues across the seam: the frames before the
  loop start (also before Start, down to the sample's first frame). Backward Loop and reversed
  playback loop backwards, so there it's the frames after the loop end. Backward Loop's first
  pass to the loop end plays as in CE.
- **Shorter when it must:** the fade never lasts longer than the loop, and never reaches past
  the sample. With the loop start on the sample's first frame there is nothing to fade with,
  and the loop jumps as in CE.
- **Time:** the value is in the sample's own time, like the loop points: an octave up, the
  fade takes half as long.
- **Streamed samples** (`[S]` in the Sample Loader) don't crossfade: the frames across the
  seam aren't in memory. Crossfade is then greyed out and shows `[S]`; the value is kept and
  works again once the sample is back in RAM. Pingpong Loop has no jump and is left as it is.
- **Saved in the instrument:** the value travels with the project, a copied instrument and a
  `.pti` file. It sits in bytes the instrument file already had as padding, so CE loads
  these files as before and ignores it.

### WT Cycle

A new effect in the Sample Editor, right after CE's **WT Smoother** (which stays as it is). It turns
a sample with a pitch into a wavetable for the Wavetable play mode: select the part you want, set
**Window Num** (positions, 1-1024), **Window Len** (32-2048 samples, the play mode's Window) and
**Smooth**, and apply.

- **One cycle per position:** it finds the sample's pitch, measures the spectrum of single periods
  of the tone, and builds each position as exactly one cycle of Window Len samples. A position's
  end runs into its start, so the loop doesn't snarl.
- **The whole selection:** the positions are spread from the start to the end of the selection,
  however long it is. CE's WT Smoother only uses the first Window Num windows.
- **Barely audible steps:** every harmonic has the same phase in every position, so neighbouring
  positions differ only as much as the sound itself changes, not in the shape of the wave (a
  sample's waveform shifts from period to period with vibrato, detune or chorus, even when it
  sounds the same). Each position is averaged over the stretch of sample it stands for.
- **Smooth** (0-16, default 2) averages each position over that many more positions on either
  side: higher is smoother, lower keeps fast changes. Detuned or chorused sounds, whose beating
  changes the spectrum quickly, gain the most from it.
- **Up to 1024 positions**, as long as they fit in the Sample Editor's buffer: at Window Len 2048
  that's 960, and a longer Window Len lowers Window Num to what fits. More positions don't cost
  anything when playing; making the table takes a few seconds longer.
- Set the same Window in Sample Playback's Wavetable mode as the Window Len you made it with.
- **Best results:** one note with a steady pitch whose sound changes (a filter sweep, a vowel,
  PWM), without the attack, the release or silence. Chords and big glides have no single period.
  Window Len 1024 or 2048 keeps all the harmonics; 64 has room for only 31.

### Save instrument

The Sample Loader can save an instrument on its own, as a `.pti` file with its sample and all its
settings (start and end points, loop, slices, filter, envelopes, LFOs, play mode, and so on), in a
folder of your choice. Load it into any project with the Sample Loader, as before.

- The button that said **Delete unused** now says **More**, with two dots as in Sample Playback's
  Slice. It toggles a second row of buttons: **Delete unused** (as before) and **Save
  instrument**. The lists work as usual on both rows, so you can pick another instrument.
- Select the instrument in the list, then **Save instrument**. CE's file browser opens, the same
  one as CE's own Save `.pti`: pick or make a folder, then save under the instrument's name or
  one of your own.
- The file carries the name you give it: loaded back, the instrument has that name. The
  instrument in your project keeps its own.
- A file with that name already there is replaced only after you confirm.
- The next save starts in the folder of the last one.

### Build kit

Next to **Save instrument** on the Sample Loader's second row: **Build kit** turns a run of
instruments into one **Beat Slice** instrument, with a slice for each: a drum kit on the pads in
one go.

- Select the instruments in the list with **Shift + Up/Down** (a run of slots; copy and paste
  instruments first to bring the ones you want together), then **Build kit**. It's active with
  two or more instruments with a sample in the selection; empty slots in it are left out.
- The same screen as Save instrument picks the folder and the name (**Kit** to start with); the
  kit is saved as a `.pti` file, which you load like any other instrument.
- Each instrument goes in from its start point to its end point, in the order of the list, with a
  few milliseconds of silence between them, where the slice points sit: a slice never starts in
  the tail of the one before. Stereo if any of them is.
- The kit has the default instrument settings in Beat Slice mode: the instruments' own volume,
  tune or filter don't come along. Up to 48 slices.

## Install

1. **Back up your SD card's `Projects` folder.** CE saves patterns in a newer format that
   older firmware can't read. A project saved with PNEMv4 (CE 1.1) no longer opens in PNEMv3.
2. **Copy CE's `System` folder to the card.** Download
   [`PolyendTracker_CE_SD_Card.zip`](https://github.com/polyend/tracker-ce/releases/download/v1.1.1/PolyendTracker_CE_SD_Card.zip) from CE 1.1.1, unzip it
   and copy its `System` folder to the root of the SD card (merge it with the one that's
   there). Without it the Tracker shows "SD /System/ content outdated" at start-up, and the
   card's fonts, effects and synths are missing.
3. **Download** `TrackerPlus_PNEMv4_1.1.1.ptf` (Tracker+) or the experimental
   `TrackerMini_PNEMv4_1.1.1.ptf` (Tracker Mini) from the
   [latest release](https://github.com/P-N-E-M/pnem-tracker-ce/releases/latest) and copy it to the
   `/Firmware/` folder on the SD card.
4. **Flash it** as in
   [Flashing on Hardware & Emergency Recovery](#4-flashing-on-hardware--emergency-recovery)
   below. Config then shows the version as `1.1.1 PNEMv4`.

Releases are named `PNEMv1`, `PNEMv2` and so on: Config shows `1.1.1 PNEMv4`, where `1.1.1`
is the CE version it is built on. Each release has a git tag of the same name, and is built
from it with `make plus EDITION_NAME=PNEMv4` (and `make mini EDITION_NAME=PNEMv4` for the
Mini). A build of your own (`make plus`, as in
[Building Firmware](#building-firmware) below) shows `1.1.1 PNEM`.

## Development

- `main` holds CE plus the finished features.
- Each feature is built on its own branch, `feature/<name>`, and merged into `main` once it
  has been tested on a Tracker+.
- CE updates come in by merging `polyend/tracker-ce` `main` into `main`.
- Fixes that belong in CE itself go to `polyend/tracker-ce` as separate pull requests.

## PNEM CE license

CE's [`LICENSE`](LICENSE) and [`NOTICE.md`](NOTICE.md) apply here, as in [License](#license)
below. They don't allow selling `.ptf` builds. The closed synth libraries in `synth/lib/`
have a license of their own.

---

*The rest of this page is CE's own README, unchanged.*

# Polyend Tracker Community Edition (CE)

Welcome to the **Polyend Tracker Community Edition** repository!

Built directly from the original Polyend firmware source code, Tracker CE opens up the Polyend Tracker platform to musicians, sound designers, and developers around the world. Whether you are here to flash the latest Community Edition firmware, want to build your own idea on the Tracker, design custom themes and fonts, write Sample Editor plugins, or build new synthesizer engines, we are excited to have you here.

### Download Firmware:

##### Stable Releases: 
* See [Releases](https://github.com/polyend/tracker-ce/releases) for the latest official downloads for all devices.
* See [`CHANGELOG.md`](CHANGELOG.md) for the full list of changes in the official tagged releases.

##### Latest Beta Builds: 
Automatically built from the latest changes in `main` (for all 3 devices):

* Download the latest [Beta Firmware builds (`.zip`)](https://nightly.link/polyend/tracker-ce/workflows/build.yml/main/polyend-tracker-ce-firmware.zip)
* Download the latest [SD Card Content (`.zip`)](https://nightly.link/polyend/tracker-ce/workflows/build.yml/main/polyend-tracker-ce-sd-card.zip) (`/System/`)
* See [`UPCOMING.md`](UPCOMING.md) to find out what's new in these Beta Builds.

---

## Notice: Official Support, Warranty & Hardware Disclaimer

> **A Quick Note Before Flashing or Modifying Firmware**
>
> Thanks to the Tracker's isolated bootloader and hardware emergency recovery button (see [Flashing on Hardware & Emergency Recovery](#4-flashing-on-hardware--emergency-recovery)), experimenting with Community Edition builds is very safe. Even if a custom build fails to boot, you can easily re-flash a stable `.ptf` image from your microSD card. That said, we still need to include the standard legal disclaimer just in case:
>
> * **Provided "AS IS" Without Support Obligation**: While the foundation of this repository was originally developed and released by **Polyend**, the **Polyend Tracker Community Edition (CE)** firmware, source code, and any community-developed modifications or plugins are provided **"AS IS"**, without warranty of any kind, express or implied. **Polyend has no obligation to provide official technical support, maintenance, bug fixes, or customer service** for Community Edition firmware or custom builds.
> * **Use at Your Own Risk**: Flashing, modifying, or running custom firmware is done at your own discretion and risk. Polyend is not liable for any data loss, project corruption, malfunction, or hardware damage (including "bricking" a device or issues caused by code modifications) arising from the use of this software.
> * **Out-of-Warranty Repairs Available**: In the unlikely event that something ever goes wrong with your hardware while using custom firmware, it is **not covered under standard warranty**. However, **Polyend is always happy to help get your instrument back up and running through its official out-of-warranty repair service** (standard service, parts, and shipping fees apply. See [How to Contact Polyend Customer Support](https://backstage.polyend.com/t/how-to-contact-the-polyend-customer-support/15510)).

---

## Repository Structure

This unified codebase powers all three hardware instruments in the Tracker family:
* **Original Polyend Tracker** (`NXP Kinetis MK66FX1M0`, Cortex-M4F @ 180 MHz)
* **Polyend Tracker+ & Tracker Mini** (`NXP i.MX RT1051/RT1064`, Cortex-M7 @ 600 MHz)


```text
.
├── Makefile                # Unified top-level build & version management
├── version.mk              # Centralized version & build number configuration
├── CHANGELOG.md            # Stable release history & feature highlights
├── UPCOMING.md             # Unreleased changes currently in the beta builds
├── CONTRIBUTING.md         # Contribution rules & hardware testing workflow
├── LICENSE                 # MIT License (+ No Wholesale Commercial Clones & Precompiled Synth Terms)
├── NOTICE.md               # Third-party open-source attributions
├── core/                   # Shared Tracker application, audio engine, UI (GlobalFileBrowser, editors) & synth host glue
├── platforms/
│   ├── mk66/               # Original Tracker (Kinetis MK66) HAL, drivers & linker scripts
│   └── imx/                # Tracker+ & Tracker Mini (i.MX RT1051) HAL, drivers & linker scripts
├── synth/
│   ├── include/PolySynth/  # PolySynth public headers & Open Synth SDK (synth/include/PolySynth/sdk/)
│   ├── source/             # Open-source PolySynth host, PsynLoader, PolyDSP (Amplifier/Mixer) & Master FX
│   └── prebuilt/           # Precompiled factory .psyn synth plugins + LICENSE-PROPRIETARY.txt
├── synth-plugin-sdk/       # .psyn loadable Synth Engine SDK, builder & engines/ sources
├── util/                   # Shared C++ utility headers & third-party header libraries (ETL, magic_enum)
├── editor-fx-sdk/          # .ptfx Sample Editor plugin SDK, builder & effects/ sources
└── docs/                   # User guides, SDK tutorials & architecture documentation
```

---

## Guiding Principles of the Community Edition Firmware

This repository prioritizes workflow continuity: our aim is to respect existing muscle memory, introduce features, optimizations and improvements that fit the original vision of the device, while fixing bugs along the way.

If you have ideas for major workflow adjustments or structural changes, please open a [GitHub Discussion](https://github.com/polyend/tracker-ce/discussions) or a topic on the [Polyend Backstage Forum](https://backstage.polyend.com/) first, so we can align on direction together with the community.

For radical experiments or reimagined interfaces, we actively encourage community forks!

---

## Contributing

We welcome community contributions! ❤️

From bug fixes and workflow improvements to new open-source synth engines and `.ptfx` Sample Editor plugins. Please read [`CONTRIBUTING.md`](CONTRIBUTING.md) for our project philosophy, pull request rules, hardware testing workflow, and technical checklist before opening a Pull Request.

---

## Building Firmware

### 1. Prerequisites
* **[GNU Arm Embedded Toolchain `10.3-2021.10`](https://developer.arm.com/downloads/-/gnu-rm)**:
  * Direct official downloads from Arm:
    * **Linux (`x86_64`)**: [`gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2`](https://developer.arm.com/-/media/Files/downloads/gnu-rm/10.3-2021.10/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2)
    * **Linux (`aarch64` / ARM64)**: [`gcc-arm-none-eabi-10.3-2021.10-aarch64-linux.tar.bz2`](https://developer.arm.com/-/media/Files/downloads/gnu-rm/10.3-2021.10/gcc-arm-none-eabi-10.3-2021.10-aarch64-linux.tar.bz2)
    * **macOS (`x86_64` / Apple Silicon via Rosetta)**: [`gcc-arm-none-eabi-10.3-2021.10-mac.tar.bz2`](https://developer.arm.com/-/media/Files/downloads/gnu-rm/10.3-2021.10/gcc-arm-none-eabi-10.3-2021.10-mac.tar.bz2)
    * **Windows (ZIP)**: [`gcc-arm-none-eabi-10.3-2021.10-win32.zip`](https://developer.arm.com/-/media/Files/downloads/gnu-rm/10.3-2021.10/gcc-arm-none-eabi-10.3-2021.10-win32.zip)
  * Ensure `arm-none-eabi-gcc` is on your `PATH`, extract the toolchain into `./agt/10.3/`, or pass `TOOLCHAIN=/path/to/arm-none-eabi-` to `make`.
* `make` (for building firmware) and `python3` (used by `make ptfx` to package `.ptfx` Sample Editor plugins and by the `make bump-*` version helpers; standard library only).

### 2. Build Commands
From the repository root:

```bash
# Build all three devices (Original Tracker, Tracker+, Tracker Mini)
make all

# Or build a single target:
make original   # -> build/PolyendTracker_CE_1.0.0.ptf
make plus       # -> build/TrackerPlus_CE_1.0.0.ptf
make mini       # -> build/TrackerMini_CE_1.0.0.ptf

# Build reference .ptfx Sample Editor effects into editor-fx-sdk/build/System/Effects/:
make ptfx

# Build open-source .psyn synth (CHIP.psyn) and stage all factory + open-source .psyn plugins into build/System/Synths/:
make psyn

# Or compile only the synth-plugin-sdk reference plugin (CHIP.psyn -> synth-plugin-sdk/build/):
make -C synth-plugin-sdk

# Clean all build directories:
make clean
```

### 3. Version Management (`version.mk`)
All firmware version numbers and per-device beta flags (`ORIGINAL_VER_BETA`, `PLUS_VER_BETA`, `MINI_VER_BETA`) are defined in [`version.mk`](version.mk). Setting a target's `*_VER_BETA := true` marks it as a beta build (displayed as e.g. `1.1.0b CE` on the device and appended with `b` in local `.ptf` filenames); flip it back to `false` before tagging a stable release. The **Build** identifier displayed on the hardware under **Config > Firmware > Build** is automatically populated from the short Git commit hash (`git rev-parse --short=7 HEAD`):

```bash
# Show current version, Git build hash & output filenames
make version

# Increment patch version (e.g. 1.0.0 -> 1.0.1)
make bump-patch TARGET=all        # or TARGET=original | TARGET=plus | TARGET=mini

# Increment minor version (e.g. 1.0.x -> 1.1.0)
make bump-minor TARGET=all        # or TARGET=original | TARGET=plus | TARGET=mini
```

### 4. Flashing on Hardware & Emergency Recovery

1. Copy the generated `.ptf` file from `build/` (`PolyendTracker_*.ptf`, `TrackerPlus_*.ptf`, or `TrackerMini_*.ptf`) to the `/Firmware/` folder on your Tracker's microSD card.
   * *Note*: Keep `.ptf` filenames at **31 characters or fewer** so the Original Tracker's 32-byte `/Firmware/_fwinfo` bootloader buffer remains null-terminated.
2. On the device, open **Config > Firmware > Firmware update**, select the `.ptf` file, and confirm.

If you prefer a video, have a look here: https://youtu.be/1F6wx2ftFVA

> **Bootloader Resilience & Emergency Firmware Recovery**:
> * The Polyend Tracker bootloader is isolated from the application firmware:
>   * On the **Original Tracker (`MK66`)**, the bootloader runs on a separate dedicated microcontroller (`kBootloaderTrig`).
>   * On **Tracker+ and Tracker Mini (`IMX`)**, the bootloader resides in a protected region at the bottom of QSPI Flash (`0x60000000`–`0x6002FFFF`), while `.ptf` application builds are linked starting at `0x60030000` (do not modify the flash `ORIGIN` address in the linker scripts).
> * **Emergency Recovery**: If a custom firmware build ever hangs or fails to boot into the UI, you can always recover your device:
>   1. Place a known-good, stable `.ptf` firmware file for your device inside the `/Firmware/` folder on your microSD card (ideally as the only `.ptf` file in `/Firmware/`).
>   2. Insert the microSD card into your Tracker and power it on.
>   3. Use a paperclip or SIM-eject pin to press the **recessed hardware Reset / Emergency Bootloader pinhole button** (located on the bottom of the Original Tracker / Tracker+, or next to the USB-C port on Tracker Mini). The hardware bootloader will automatically pick up the `.ptf` file from `/Firmware/` and flash it.

---

## Documentation & Developer Guides

Full user and developer documentation is available in [`docs/`](docs/Home.md) and on the repository **Wiki**:

* **User Guides**:
  * [Custom Themes & Fonts](docs/custom_themes_and_fonts.md) + [Live Web Editor](https://polyend.github.io/tracker-theme-editor/) ([`polyend/tracker-theme-editor`](https://github.com/polyend/tracker-theme-editor))
  * [Wavetable Envelopes, LFOs & Step FX](docs/wavetable_envelopes.md)
  * [File Manager & Built-In File Viewer](docs/info_viewer.md)
* **Developer & Architecture Guides**:
  * [Firmware Memory Map, Budgets & Subsystem Limits](docs/memory_map.md)
  * [Firmware Architecture, Hardware Limits & Developer Gotchas](docs/developer_guide.md)
  * [Global File Browser Developer Guide](docs/global_file_browser.md)
  * [Custom Synth Engine & `.psyn` Plugin SDK](docs/custom_synth_sdk.md)
  * [Modular Sample Editor Effects & `.ptfx` Developer SDK](docs/modular_effects_system.md)

---

## Polyend Tracker Open-Source Ecosystem

This repository is part of a growing open-source ecosystem around the Polyend Tracker family:

* **[`polyend/tracker-theme-editor`](https://github.com/polyend/tracker-theme-editor)** ([Live Web App](https://polyend.github.io/tracker-theme-editor/)): Browser-based visual **Theme & Font Editor** with a hardware screen simulator.
* **[`polyend/tracker-lib`](https://github.com/polyend/tracker-lib)**: Open-source library and tools for reading, writing, and inspecting Polyend Tracker project (`.mt`), pattern (`.mtp`), and instrument (`.pti`) files.
* **[Polyend Backstage Forum](https://backstage.polyend.com/)**: Community forum for sharing custom themes, fonts, `.ptfx` plugins, synth engines, and discussing workflows.
* **[The Tracker Overflow (Discord)](https://discord.com/invite/uEPTnwckJV)**: Unofficial Polyend Tracker Discord where users and developers can join, chat, and find like-minded people.

---

## License

* **Source Code, SDKs, Open Synth Engines (`synth-plugin-sdk/`), `.ptfx` Sample Editor SDK (`editor-fx-sdk/`), PolySynth Host & DSP (`synth/source/`), Drivers & Utilities**: Licensed under the **MIT License with a Wholesale Commercial Clone Restriction** (see [`LICENSE`](LICENSE)).
  * **Musicians & Creators**: Using the firmware for commercial music production, albums, paid live performances/gigs, sample packs, and monetized streaming/YouTube content is **expressly permitted**.
  * **Developers & Plugin Authors**: Reusing individual source files, drivers, DSP algorithms, UI widgets, or open-source C++ synth engines (`CHIP`, etc.) in your own open-source or commercial projects—and selling custom `.ptfx` Sample Editor or custom `.psyn` synth plugins—is **expressly permitted** under the MIT License.
  * **No Wholesale Commercial Clones**: You may **not** sell compiled `.ptf` firmware builds, manufacture/sell commercial clone hardware running the Tracker firmware, or sell a direct port/wholesale clone of the complete Tracker application as a paid software product.
* **Precompiled Factory Synth Plugins (`synth/prebuilt/*.psyn`)**: Provided under the [Polyend Precompiled Factory Synthesizer Plugins License](synth/prebuilt/LICENSE-PROPRIETARY.txt), permitting free use on authentic Polyend hardware as well as personal/DIY non-commercial projects (commercial embedding or paid distribution of these proprietary factory `.psyn` binaries is prohibited).
* **Third-Party Components**: See [`NOTICE.md`](NOTICE.md).
