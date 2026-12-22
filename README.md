# Play it, Cat! — v1.3

A **Schwung** MIDI FX module for Ableton Move by **AnomalyCat**: a transport-synced synthwave / retrowave / darkwave / vaporwave pattern player - 24 grooves, an Energy knob, 12 fills and drops.

**All kits, patterns, and fills tuned personally by AnomalyCat.**

Made to drive **Move it, Cat!** (drum sound generator - a separate repository); it can also play Move's own drum kits (Move Drum Kit mode).

## Install
1. Download **`play-it-cat-v1.3.tar.gz`** from this repository's **Releases** page (right side of the GitHub page).
2. Open Schwung Manager in a browser (`http://move.local:7700`) → **Modules → Install from File** and pick the file.
3. On a track, set **MIDI FX = Play it, Cat!** (and **Synth = Move it, Cat!**, or use Move Drum Kit mode).
4. Turn on **Move Setup → MIDI → Clock Out**: Play it, Cat! plays only while Move's transport runs and always follows Move's tempo.
5. Press Move's **Play**.

## Features
**Pages:** MAIN (Play, Style, Energy, Auto Fill, Variation, Swing, Fill Type, Fill Length) → Groove → Drops & Swell → Song → Parts & MIDI →
Move Drum Kit → the four graphics pages. Default groove: **Retro Heart**.

### 24 grooves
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
| Turbo Heart | 128 | fast pop synthwave: four-on-the-floor, clap stack, off-beat opens |
| Velvet Vice | 90 | darkwave / French-touch half-time (felt at 90): pounding kick, one huge snare + clap on 3, driving 16th hats |
| Speedboat Dusk | 112 | breezy retro synth-pop: bouncy kick 1, and-of-2, 3; snare + clap 2 & 4; sparkling 16ths; tambourine |
| Lo-Fi Odyssey | 85 | dreamy lo-fi synthwave (felt at 85): soft kick, mellow snare, rim ghosts, 8th hats with 16th ghosts |
| Autodrive | 122 | night chase: pumping four-on-the-floor with a push into 3, snare+clap stack |
| Sunset Kids | 98 | sunset synthwave: round kick 1, 3 and the and-of-3, big backbeat, 8th hats, tambourine 16ths |
| Endless Summer | 94 | laid-back sunset drive: side-stick on 2, snare on 4, congas, swung-feel hats |
| After Hours | 118 | 80s pop: bright kick on 1, and-of-2, 3 and 4-and, snare+clap, 16th hats, tambourine |
| The Mountain | 100 | epic mountain-top synthwave: steady round kick on 1, the and-of-2 and 3, big backbeat |

### Energy (0-100 %, default 50)
50 plays the groove exactly as written. Below 50 the groove is stripped back in layers; above 50 layers are added. Every few percent sounds
different, all the way from 1 to 100.

| Energy | What you hear |
|---|---|
| 0-5 / 6-10 | very soft quarter-note hats / the hats come up |
| 11-15 | + kick on the 1 |
| 16-25 | kick on 1 and 3; from 21 the hats move to 8ths |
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

### 12 fills
All fit any Fill Length (1 beat, 2 beats, full bar), end on the last step of the bar and land with a kick unison (above Energy 30), so the
crash after them hits hard. Fill toms take the **Fill Tom Pitch**.
Classic Drop, Hex Cascade, Snare Riser, Laser Drop, Stutter Gate, and seven more:
**Speedboat Wake** (tambourine 16ths under an 8th-note tom run into a snare + clap splash), **Drive Gate** (heavy
8th-note tom pairs), **Sunset Triplets** (triplet tom descents), **Neon Pulse Roll** (snare + clap 16ths into
a fast tom run), **Mountain Thunder** (floor-tom + kick 8ths into a cascade), **Vice Slam** (kick + snare
8ths under driving hats into a snare / floor-tom hammer), **Mall Echo** (vaporwave: a snare that echoes away, then a soft conga / low-tom pickup).
**Random** never plays the same fill twice in a row.

- **Auto Fill:** Off, every 1, 2, 4, 8, 16, **32** or **64** bars (the fill is the last bar of each block). **Fill Next Bar** (Groove page,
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

## Graphics
Settings use Schwung's own knob pages - one page per settings level, no duplicates. The space-cat art lives on the four graphics pages at the end.

The module ends with four full-screen space-cat / synthwave pages. They have no controls, do not follow the music (only slow ambient
motion), draw at most 15 frames a second and only while on screen.

| | Page |
|---|---|
| 1 | **Outrun Highway**: cruising toward the striped sun, the back of the cat's head in the rear window |
| 2 | **Neon Booth**: the cat at the decks, neon skyline, records turning |
| 3 | **Palm Beach**: sunset over the sea, palms swaying, the cat on the sand |
| 4 | **Vapor Plaza**: the cat as a statue on a plinth, checkerboard floor, columns, VHS tracking line |

## Saved sets
Sets saved with 1.0 and the earlier test builds load into 1.3 (kits, grooves and fills are stored by slot, so a set that used a
replaced slot now plays its replacement): kits, grooves, fills (including Random) and your edits are kept, and settings that
no longer exist (the old graphics controls) are ignored.


## Build from source
- `./build.sh` builds the install file into `dist/` (needs python3 + numpy + Pillow, and zig - `pip install ziglang` works - or an aarch64 cross gcc). The version comes from `VERSION`.
- `tools/run_tests.sh` builds a desktop copy of the engine and runs its tests (cc + node).
- Sound and screens are tested in desktop harnesses; behaviour on the Move itself is checked by hand on a device.

## Credits
Created by **AnomalyCat**. Developed with the help of an AI coding assistant (Microsoft Copilot).

MIT license - see `LICENSE`.
