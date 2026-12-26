# Play it, Cat! — v1.4.3

A **Schwung** MIDI FX module for Ableton Move by **AnomalyCat**: a transport-synced synthwave / retrowave / darkwave / vaporwave pattern player - 32 grooves, an Energy knob, 20 fills and drops.

**All kits, patterns, and fills tuned personally by AnomalyCat.**

Made to drive **Move it, Cat!** (drum sound generator - a separate repository); it can also play Move's own drum kits (Move Drum Kit mode).

## Install
1. Download **`play-it-cat-v1.4.3.tar.gz`** from this repository's **Releases** page (right side of the GitHub page).
2. Open Schwung Manager in a browser (`http://move.local:7700`) → **Modules → Install from File** and pick the file.
3. On a track, set **MIDI FX = Play it, Cat!** (and **Synth = Move it, Cat!**, or use Move Drum Kit mode).
4. Turn on **Move Setup → MIDI → Clock Out**: Play it, Cat! plays only while Move's transport runs and always follows Move's tempo.
5. Press Move's **Play**.

## Features
**Pages:** MAIN (Play, Style, Energy, Auto Fill, Variation, Swing, Fill Type, Fill Length) → Groove → Drops & Swell → Song → Parts & MIDI →
Move Drum Kit → the four graphics pages. Default groove: **MN Pickup Pulse**.

### 32 grooves
Suggested tempos only - the groove always follows Move's tempo. Every groove is synthwave, retrowave, darkwave or vaporwave (no rock or funk).

| Groove | BPM | Feel |
|---|---|---|
| Midnight Call | 90 | sparse night-drive backbeat: kick 1&3, huge gated snare 2&4 |
| Neon Lights | 171 | fast 80s synth-pop: kick 1&3, extra kick on the and-of-3 every other bar, 8th hats |
| Sunset Ballad | 76 | power-ballad half-time: slam on 3, 8th hats, tom pickup |
| Retro Heart | 104 | warm modern synthwave: syncopated round kick, snare+clap stack, 16th hats, open on the and-of-4 |
| Neon Noir | 108 | dark cyber synthwave: kick 1, and-of-2, 3; gated snare, 8th hats, electronic tom pickups |
| Chrome Rush | 118 | darksynth four-on-the-floor: pounding kick, 16th hats, off-beat opens |
| Grave Rave | 125 | horror darksynth: driving 8th kicks, slamming backbeat, off-beat hats |
| Hyperdrive | 150 | fast chase: broken kick, tight snare, 16th hats, laser stabs |
| Mallsoft | 75 | vaporwave: lazy boom-bap in an empty mall |
| Plaza Dream | 72 | vaporwave half-time with snaps and congas |
| VHS Memories | 85 | worn-tape synthwave groove with rim and cowbell |
| Vapor Glide | 100 | vaporwave: slowed, gliding four-on-the-floor, finger snaps over a soft snare, off-beat opens, congas |
| Pulse Drive | 112 | French-touch drive: steady four-on-the-floor, clap+snare, 16th hats with accents |
| Skyline | 100 | modern synthwave: round kick 1, and-of-2, 3; 16th shaker, big backbeat |
| Black Car | 91 | heavy night drive: half-time slam on 3, rim ghosts |
| Velvet Vice | 90 | darkwave / French-touch half-time (felt at 90): pounding kick, one huge snare + clap on 3, driving 16th hats |
| Speedboat Dusk | 112 | breezy retro synth-pop: bouncy kick 1, and-of-2, 3; snare + clap 2 & 4; sparkling 16ths; tambourine |
| Lo-Fi Odyssey | 85 | dreamy lo-fi synthwave (felt at 85): soft kick, mellow snare, rim ghosts, 8th hats with 16th ghosts |
| Autodrive | 122 | night chase: pumping four-on-the-floor with a push into 3, snare+clap stack |
| Sunset Kids | 98 | sunset synthwave: round kick 1, 3 and the and-of-3, big backbeat, 8th hats, tambourine 16ths |
| Endless Summer | 94 | laid-back sunset drive: side-stick on 2, snare on 4, congas, swung-feel hats |
| After Hours | 118 | 80s pop: bright kick on 1, and-of-2, 3 and 4-and, snare+clap, 16th hats, tambourine |
| The Mountain | 100 | epic mountain-top synthwave: steady round kick on 1, the and-of-2 and 3, big backbeat |
| MN Dark Pulse | 105 | modern darkwave: kick 1 & 3 (B bar adds soft 2 & 4), gated snare 2 & 4, off-beat 8th hats |
| MN Midnight Run | 100 | modern outrun: four-on-the-floor, snare 2 & 4 (B: pickup on the last 16th), 3-hat runs into beats 2 & 4 |
| MN Turbo Ghost | 120 | modern fast outrun: four-on-the-floor, snare 2 & 4 (B: ghost on the and-of-3), accented off-beat 8th hats |
| MN Laser Highway | 108 | modern synthwave: four-on-the-floor, snare 2 & 4, galloping hats that rest after each backbeat |
| MN Neon Syncopate | 90 | modern syncopated synthwave: kick 1, a-of-1, and-of-2 (B: + beat 4), snare 2 & 4, off-beat hat runs |
| MN Sunset Drive | 95 | modern half-time: kick 1 & 3 (B: double kick, a-of-3), snare 2 & 4, 8th hats |
| MN Pickup Pulse | 108 | modern four-on-the-floor with a 16th snare pickup into the next bar (B plain), soft 8th-note hat pulse underneath (the default groove) |
| MN Mall Shuffle | 90 | modern vaporwave: four-on-the-floor (B: kick skips), snare 2 & 4, 3-on-1-off hats |
| MN Plaza Glide | 85 | modern vaporwave: four-on-the-floor, snare 2 & 4, skipping 16th shaker pairs |

**MN = modern.** The nine MN grooves, ten MN fills and five MN kits were made from AnomalyCat's modern drum examples (see `tools/mnlab`):
every 16th step of each example was classified as kick / snare / hat, the most common bar became the groove (A) and its closest variation B.
The grooves are original patterns written from those measurements - no audio is stored or played. Two grooves that matched another one
almost note for note (Turbo Heart ~ Autodrive, the first MN Chrome Cruise ~ MN Pickup Pulse) were merged away; no two grooves overlap by
more than 82 % now.


### Energy (0-100 %, default 50)
**Default 50** is a clean, lighter version of the groove (it plays like the old 36 - kick on the beats, snare + clap backbeat, 8th-note hats); **70 plays the groove exactly as written** (it equals the old 50). Below that the groove is stripped back in layers; above it layers are added. Every few percent sounds
different, all the way from 1 to 100.

| Energy | What you hear |
|---|---|
| 0-6 / 7-10 | silent outside fills (no hats, 1.4.1) / quarter-note hats |
| 11-15 | + kick on the 1; the hats move to 8ths from 14 (1.4.1) |
| 16-25 | kick on 1 and 3 |
| 26-30 | kick on every pattern quarter |
| 31-35 / 36-40 | + one backbeat snare voice / + the full snare-clap stack |
| 41-45 | + the groove's own hats, ride and crash |
| 46-50 | the full groove: syncopated kicks, ghosts, shaker, toms, perc |
| 51 | open-hat lift every other bar (every bar from 75) |
| 53 | crash at the top of every 8-bar phrase (every 4 bars from 96) |
| 57-78 | 16th hats fill in one at a time (or accent the hats already there) |
| 58-88 | soft snare ghosts added one at a time |
| 62 | clap stacked on the backbeat snare |
| 70 / 85 | kick pickup into the next bar, every other bar / every bar |
| 80 | shaker 16ths |
| 88 / 94 | kick push into beat 3 / double kick on the and-of-4 |
| 90 | low-tom pickup into each 4-bar phrase |
| 92 / 98 | open hat on the and-of-2 / drag ghost before beat 4 |

**30 % and below:** no kick or snare in fills or drops - fills play **only hi-hats, toms and crashes**. Snare-family hits in a fill become
closed hats (a snare roll turns into a hat roll), zaps / congas / cowbell / shaker become toms or hats, and the kick under a fill, the kick
a fill or drop lands on, and the kick in a drop bar are all left out. The groove itself also loses its snare / clap / rim / snap at 30 and
below, and its kick at 10 and below. Velocity follows the knob too (about -8 dB at 1, as written at 50, about +2.6 dB at 100).

> **1.4 Energy curve:** the knob defaults to **50** (a little lighter than the groove as written: it plays like the old 36); **70** sounds exactly like
> the old 50, the groove as written. Knob 0-70 covers the old 0-50 and knob
> 70-100 covers the old 51-100, and the on-screen knob moves 20% slower per detent (1.4.2: another 20% slower, see below). The thresholds in this section are on the old
> scale: knob = old x 1.4 up to 50, and 70 + (old - 50) x 0.6 above it (old 30 -> 42, old 10 -> 14, old 80 -> 88, old 96 -> 98).
> Saved sets from 1.3 are converted on load so they sound the same.

### Rate & Offbeat Hats (1.4)
**Rate** sets how long one pattern step is: 1/4, 1/8, 1/8T, 1/16 (default, as before), 1/16T, 1/32 or 1/32T. Patterns are 16 steps,
so at 1/8 one pattern spans two bars and at 1/32 half a bar; fills, drops and Auto Fill count in pattern lengths. Half Time doubles the
chosen rate. **Offbeat Hats** adds the classic open hat on the "and" of every beat when the groove doesn't already have one there.

### 20 fills
All fit any Fill Length (1 beat, 2 beats, full bar), end on the last step of the bar and land with a kick unison (above Energy 30), so the
crash after them hits hard. Fill toms take the **Fill Tom Pitch**.
The 10 vintage-style fills: Classic Drop, Hex Cascade, **Snare Riser** (a 16th-note snare build that rises in volume, a 32nd-note roll and a crash-ready landing, all on the grid), Laser Drop, and six more:
**Speedboat Wake** (tambourine 16ths under an 8th-note tom run into a snare + clap splash), **Sunset Triplets** (triplet tom descents), **Neon Pulse Roll** (snare + clap 16ths into
a fast tom run), **Mountain Thunder** (floor-tom + kick 8ths into a cascade), **Vice Slam** (kick + snare
8ths under driving hats into a snare / floor-tom hammer), **Mall Echo** (vaporwave: a snare that echoes away, then a soft conga / low-tom pickup).
**Random** never plays the same fill twice in a row.

**Ten MN (modern) fills**, taken from the turnaround bars of the modern examples (kick and snare as they were played, closing on a strong
hit on the last step): MN Dark Syncopate, MN Kick Climb, MN Backbeat Drag, MN Snare Run, MN Kick Rush, MN Neon Scatter, MN Thunder Roll,
MN Flam Pickup, MN Mall Skip, MN Tape Flutter. A shorter Fill Length plays the last 4 or 8 steps of the bar. No two fills overlap by more
than half on the 16th grid, so none were merged.

- **Auto Fill:** Off, every 1, 2, 4, 8, **16 (the default)**, 32 or 64 bars (the fill is the last bar of each block). **Fill Type defaults to Random**, which picks a different fill each time and never the same one twice in a row; every session starts from a different random seed, so the first fill is not the same every time you load the module. **Fill Next Bar** (Groove page,
  or Shift + jog click) fires one by hand.
- **Drops & Swell:** phrase-end breakdowns every 4-32 bars (Riser Lift, Snare Build, Tom Avalanche, Short Stop, Random), Drop Next Bar,
  and a reverse swell into fills and drops.
- **Song:** Start With Fill (an intro fill before the first groove bar), Start Crash, Fill Tom Pitch.
- **Groove:** Density, Humanize (timing + velocity), Half Time, Velocity, Crash After Fill, MIDI Thru.
- **Parts & MIDI:** turn kick / snare / hats / perc+toms on or off; output channel.

### Move Drum Kit mode (play Move's own kits)
**Move Drum Kit Mode → Target = Move Drum Kit** remaps every drum to a Move Drum Rack pad (pads 1-16 = notes 36-51). The pad map defaults
follow the General MIDI drum map (Kick 1, Rim 2, Snare 3, Clap 4, Floor Tom 6, Closed Hat 7, Low Tom 10, Open Hat 11, Mid Tom 12, Crash 14,
High Tom 15, Ride 16; Perc Off). Move kits don't all use that layout, so set each drum's pad to match your kit, or Off. Set **Parts & MIDI →
Out Channel** to the Move track's MIDI In channel and the slot's MIDI FX output to Schwung's **Schw+Move** mode. The reverse swell and Fill
Tom Pitch need Move it, Cat!. If you hear doubled notes, set **MIDI Thru Off**.

### Move's eight encoders in clip launch mode
Not possible from a module. Move's own encoders are kept by Schwung for its screens and are never sent to a MIDI FX module, so Play it, Cat!
cannot take them over (the old Ext Knob setting, which only worked with an external controller sending CC 71-78, was removed in 1.4).

## Graphics
Every settings page is a **Spotlight** page: the parameter you touch or turn is one big **cat knob** with its name and a large value
(10-px capitals) across the whole width; the page's eight parameters are a strip of small cat knobs underneath, each with a **3-letter tag**
(the selected tag is inverted; tags are unique on a page, at least 2 px apart, and use Schwung's own 4x5 font). **The whole knob turns** -
scalloped body, cat face and all - and a short **forehead line** (half as long as in the b7 test builds) on the cat's forehead points at the value (7:30 = minimum, straight up = the
middle, 4:30 = maximum; 48 positions over the sweep). On/off settings are a **cat-head slider**: hollow track + light cat head on the left = off,
lit track + dark cat head on the right = on. Long names and values wrap onto two lines.

To make room for the tags the space cat no longer takes a column on the settings pages: a small cat head sits in the title bar. The full space cat
is on the four full-screen pages and in the web UI. Screens, knobs and sliders are drawn by the module itself (`ui_chain.js`), so Schwung adds no
second stock knob page: one page per settings level. Both modules share this code (`common/`, kept identical by `tools/check_common.py`).

The module ends with four full-screen space-cat / synthwave pages. They have no settings of their own and draw at most 15 frames a second, only while on
screen. **1.4.3: knob 3 is Energy on all four of them**, so you can build or strip the groove without leaving the picture: the name, the value and a thin bar
show in a strip across the top for a moment after you touch or turn the knob (same 0.64-per-detent feel as on the Main page); the other seven knobs do nothing there. On **Neon Booth** the 16 lights along the bottom are the pattern's step: while Move plays they run in time with it (the DSP reports the
step and its length in milliseconds, so they follow Move's tempo, Rate and Half Time); when Move is stopped they idle with a slow chase.

| | Page |
|---|---|
| 1 | **Outrun Highway**: cruising toward the striped sun, the back of the cat's head in the rear window |
| 2 | **Neon Booth**: the cat at the decks, neon skyline, records turning, a step light that follows Move's sequencer |
| 3 | **Palm Beach**: sunset over the sea, palms swaying, the cat on the sand |
| 4 | **Vapor Plaza**: the cat as a statue on a plinth, checkerboard floor, columns, VHS tracking line |

### Remote UI (in the browser)
Open Schwung Manager (`http://move.local:7700`) -> **Remote UI**: with Play it, Cat! loaded on a track, its own page replaces the auto-generated
controls (the same eight pages as the device). It uses the same parameters, names, ranges and value text as the device.
- **Look:** themed after the **Galaxy Meow** scene of the Space Cat Visualizer - a **still picture** of its spiral galaxy in cosmic neon (cyan / violet /
  pink) as the background, glass-dome panels with a white-cyan rim - and the **white helmet cat** from the visualizer (glass dome, collar with the
  violet stripe, bolts, status lamps, nameplate, glowing antenna). The collar's lamps show the connection (green) and the transport (pink while
  Move plays, red-pink during a fill or drop). The background is darkened so every control stays readable: `tools/webui_test/contrast.py` measures the contrast of all text against the pixels behind it on every tab at desktop and phone width (lowest ratio now above 4.7:1; 4.5:1 is the WCAG limit for small text). The picture is embedded in the page (about 90 KB), nothing animates in it, and the only motion is the cat blinking, hovering and his lamps (CSS, off when the tab is hidden or reduced motion is on): the page uses about 2.5 % of one core while idle (it used 24 % before).
- **Dropdowns:** the **groove** (with its suggested BPM) and the **fill** are dropdowns (grouped: vintage-style / MN modern) with previous / next arrows and keyboard support, instead of a wall of buttons.
- **Cat knobs** that turn as a whole (forehead line = the position, no eyes - like the device), cat-head on/off sliders, drag up/down (Shift = fine, mouse wheel, arrow keys,
  Home / End; works with touch).
- It **follows the Move**: change something on the device and the page changes within about a fifth of a second, and the other way round.
- A status pill shows whether Move is playing, its BPM and the bar number (it updates about twice a second - it is not a step display).
- Needs a Schwung with Remote UI custom pages (`web_ui.html`, in 1.12). The page loads nothing from the internet. The module hands the page a
  full snapshot of its settings (`rsnap`) because the saved state of Play it, Cat! is deliberately compact.
- If the page ever looks wrong, the manager's **Interface: Default** switch shows the plain auto-generated controls for every parameter.

### 1.4.3: Energy on the art pages
**Knob 3 controls Energy on all four animation pages** (Outrun Highway, Neon Booth, Palm Beach, Vapor Plaza). It is the same Energy as on the Main page, with the same default (50) and the same 0.64-per-detent steps; a strip across the top shows the name, the value and a bar while you turn it. tools/energytest.mjs drives the module's own screen code on every art page and checks the steps, the stops at 0 and 100, that the other seven knobs do nothing there, and that the Main page is unchanged.

### 1.4.2: the Energy knob is 20% less sensitive again
One knob detent moves Energy **0.64** (1.4: 0.8, 1.3: 1), so 25 detents move it 16 instead of 20 and 100 detents move it 64. A single detent collects until it adds up to a whole step, so slow turns never get lost. **The default stays 50.** Only the knob changed: the Energy curve itself, every threshold in the table above and every groove are as in 1.4.1 (tools/energytest.mjs drives the module's own screen code and checks the detents, the 0 and 100 stops and the default). The Remote UI knob is not changed.

### 1.4.1: the bottom of the Energy knob
The numbers here are what the knob shows (0-100). The table above is on the old internal scale (knob = old x 1.4 up to 50).
- **0-9: no hats outside fills.** The groove is silent between fills (the kick only comes in at 15 and the snare at 43). Fills and drop breakdowns play **half of their toms**: the last tom, the landing, always stays and every other tom before it goes, so a fill still falls onto its final tom on the same step. The zaps and congas that turn into toms down there are counted as toms. MN fills keep their soft hat tick inside the fill.
- **10-19: quarter-note hats** (one closed hat on every beat), as before.
- **20 and up: the normal hats**, the 8th-note hat pulse. (Before 1.4.1 it started at 29; from 57 the groove's own hats join, as before.)
- Everything from 29 up, and everything from 10 to 19, plays note for note as in 1.4.0 (checked over 2,300 runs: every groove, fills and drops on).

### 1.4 final: the last round
- **New defaults:** groove **MN Pickup Pulse** (before: Retro Heart), Energy 50, Auto Fill every 16 bars, Fill Type Random.
- **Drive Gate removed.** The fill list is now 20 fills + Random. A saved set that used Drive Gate plays **Mountain Thunder** (its closest relative: floor-tom + kick 8ths into a cascade); every later fill keeps its place in the set (saved-state version 19).

### 1.4 final: screen polish
- **Forehead line half as long** on every cat knob, on the device (all three knob sizes) and in the web UI.
- **Knob tags:** the selected tag's inverted box has rounded corners, and the tags are spaced 3 px apart wherever the row has room (2 px minimum), so the box no longer touches its neighbours.
- **Web page:** dark native scrollbars and form controls, a pink text-selection colour, no flash when tapping on a phone, a thin neon scrollbar in the dropdown list and a subtle brighten when you hover a card.

### 1.4 final: defaults and fixes found in the last full test pass
- **New defaults:** Energy 50, **Auto Fill = Every 16 Bars**, **Fill Type = Random** (the module comes up with a Random fill at bar 16 and again at 32).
- **Random really is random (fixed).** The random generator started from the same constant every session, so the first "Random" fill - bar 16 with the new
  default - would have been the same one every time. Each session now starts from its own seed (the hidden `seed` setting pins it for tests; saved sets are unaffected).
- **Silent gaps in MN fills at low Energy (fixed).** The MN fills are kick + snare only; at Energy 30 and below both are muted or turned into hats, so a fill
  bar could go silent for 1.5-1.8 s. The groove's soft hat pulse now keeps ticking through them (`tools/test_transport.c` now checks every fill in every mode, deterministically).
- **MN grooves have a steady hat bed.** Eight of the nine MN grooves had hats the analysis could not separate from the kick / snare; those steps were filled in
  as soft 8ths so Energy only ever adds to the hats (one groove had no hats at all). `tools/test_energy.c` now reads the groove names from the module: before, the
  nine newest grooves were never really tested (a stale name table).
- **Memory / undefined-behaviour check:** every C test also runs under AddressSanitizer + UndefinedBehaviorSanitizer (`sh tools/sanitize.sh`): clean.
- **Vintage grooves and fills are untouched:** the 23 vintage grooves (at three Energy settings) and the vintage fills play note for note as in b5 (seed pinned); re-checked for the final build against b7: all 32 grooves x 3 Energies and all 20 fills x 2 Energies, 136 of 136 identical.

## Saved sets
Sets saved with 1.0 and the earlier test builds load into 1.4 (kits, grooves and fills are stored by slot, so a set that used a
replaced slot now plays its replacement): kits, grooves, fills (including Random) and your edits are kept, and settings that
no longer exist (the old graphics controls) are ignored. A set that used the removed Stutter Gate fill now plays Snare Riser, one that used the removed Drive Gate fill plays Mountain Thunder; a set that used one of the two merged grooves plays the groove it matched.


## Build from source
- `./build.sh` builds the install file into `dist/` (needs python3 + numpy + Pillow, and zig - `pip install ziglang` works - or an aarch64 cross gcc). The version comes from `VERSION`.
- `tools/run_tests.sh` builds a desktop copy of the engine and runs its tests (cc + node).
- Sound and screens are tested in desktop harnesses; behaviour on the Move itself is checked by hand on a device.

## Credits
Created by **AnomalyCat**. Developed with the help of an AI coding assistant (Microsoft Copilot).

MIT license - see `LICENSE`.
