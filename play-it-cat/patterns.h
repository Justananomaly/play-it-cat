/* Play it, Cat! - groove library. 16 steps per bar.
 * X accent(127)  x normal(100)  o soft(72)  g ghost(48, follows Density)  . rest
 * Notes: 36 Kick 37 Snare 38 Clap 39 Rim 40 C.Hat 41 O.Hat 42 LoTom 43 MidTom 44 HiTom
 *        45 FloorTom 46 Cowbell 47 Shaker 48 Conga 49 Crash 50 Zap 51 Snap  (52 = reverse swell, 53 = Ride) */
#pragma once
#define K 36
#define SN 37
#define CL 38
#define RM 39
#define CH 40
#define OH 41
#define LT 42
#define MT 43
#define HT 44
#define FT 45
#define CB 46
#define SH 47
#define CG 48
#define CR 49
#define ZP 50
#define SP 51
#define SWELL 52
#define RD 53
typedef struct { int note; const char *a, *b; } Lane;
typedef struct { const char *name; int bpm; Lane lanes[8]; } Style;
#define NSTYLES 32
#define E "................"
/* modern synthwave / retrowave / darkwave / vaporwave grooves. Suggested BPMs only - tempo always follows Move. */
static const Style STYLES[NSTYLES] = {
 { "Midnight Call", 90, {   /* sparse night-drive backbeat: kick 1&3, huge gated snare 2&4 */
   {K,"x.......x.......","x.......x.....o."},
   {SN,"....X.......X...","....X.......X..."},
   {CL,"....o.......o...","....o.......o..."},
   {CH,"g.g.g.g.g.g.g.g.","g.g.g.g.g.g.g.g."},
   {OH,E,"..............o."},
   {HT,E,"..............g."} } },
 { "Neon Lights", 171, {   /* fast 80s synth-pop: kick 1&3, extra kick on the and-of-3 every other bar, 8th hats */
   {K,"x.......x.......","x.......x.x....."},
   {SN,"....X.......X...","....X.......X..."},
   {CL,"....x.......x...","....x.......x..."},
   {CH,"X.x.X.x.X.x.X.x.","X.x.X.x.X.x.X.x."},
   {OH,E,"..............o."},
   {SH,"g.g.g.g.g.g.g.g.","g.g.g.g.g.g.g.g."} } },
 { "Sunset Ballad", 76, {   /* power-ballad half-time: slam on 3, 8th hats, tom pickup */
   {K,"x.......x.x.....","x.....x.x.x....."},
   {SN,"........X.......","........X.....g."},
   {CL,"........o.......","........o......."},
   {CH,"x.o.x.o.x.o.x.o.","x.o.x.o.x.o.x..."},
   {OH,E,"..............o."},
   {LT,E,"...............o"},
   {SH,".g.g.g.g.g.g.g.g",".g.g.g.g.g.g.g.g"} } },
 { "Retro Heart", 104, {   /* warm modern synthwave: syncopated round kick, snare+clap stack, 16th hats, open on the and-of-4 */
   {K,"x.....x.x.......","x.....x.x.....x."},
   {SN,"....X.......X...","....X.......X..g"},
   {CL,"....x.......x...","....x.......x..."},
   {CH,"xoxoxoxoxoxoxo.o","xoxoxoxoxoxoxo.o"},
   {OH,"..............x.","..............x."},
   {SH,"g.g.g.g.g.g.g.g.","g.g.g.g.g.g.g.g."} } },
 { "Neon Noir", 108, {   /* dark cyber synthwave: kick 1, and-of-2, 3; gated snare, 8th hats, electronic tom pickups */
   {K,"x.....x...x.....","x.....x...x...x."},
   {SN,"....X.......X...","....X.......X..."},
   {CL,"....o.......o...","....o.......o..."},
   {CH,"x.x.x.x.x.x.x.x.","x.x.x.x.x.x.x..."},
   {HT,E,".............o.."},
   {MT,E,"..............o."},
   {LT,E,"...............o"} } },
 { "Chrome Rush", 118, {   /* darksynth four-on-the-floor: pounding kick, 16th hats, off-beat opens */
   {K,"x...x...x...x...","x...x...x...x.xx"},
   {SN,"....X.......X...","....X.......X..."},
   {CL,"....x.......x...","....x.......x..."},
   {CH,"xoxoxoxoxoxoxoxo","xoxoxoxoxoxoxoxo"},
   {OH,"..x...x...x...x.","..x...x...x...x."},
   {ZP,E,"...............o"} } },
 { "Grave Rave", 125, {   /* horror darksynth: driving 8th kicks, slamming backbeat, off-beat hats */
   {K,"x.x.x.x.x.x.x.x.","x.x.x.x.x.x.xxx."},
   {SN,"....X.......X...","....X.......X.X."},
   {CL,"....X.......X...","....X.......X..."},
   {CH,"..x...x...x...x.","..x...x...x...x."},
   {OH,E,"..............x."},
   {SH,"gggggggggggggggg","gggggggggggggggg"} } },
 { "Hyperdrive", 150, {   /* fast chase: broken kick, tight snare, 16th hats, laser stabs */
   {K,"x..x..x...x..x..","x..x..x...x.x..x"},
   {SN,"....X.......X...","....X.......X.gg"},
   {CH,"XoxoXoxoXoxoXoxo","XoxoXoxoXoxoXoxo"},
   {OH,E,"..............o."},
   {ZP,"...............o",".......o.......o"} } },
 { "Mallsoft", 75, {   /* vaporwave: lazy boom-bap in an empty mall */
   {K,"x......xx.......","x......xx.x....."},
   {SN,"....X.......X...","....X.......X..."},
   {RM,"..g.......g....g","..g.......g....g"},
   {CH,"o.o.o.o.o.o.o.o.","o.o.o.o.o.o.o..."},
   {OH,E,"..............o."},
   {SH,".g.g.g.g.g.g.g.g",".g.g.g.g.g.g.g.g"},
   {CG,"......o.......o.",".......o...o...."} } },
 { "Plaza Dream", 72, {   /* vaporwave half-time with snaps and congas */
   {K,"x.........x.....","x.........x..x.."},
   {SN,"........X.......","........X......."},
   {SP,"....o.......o...","....o.......o..."},
   {CH,"x.o.x.o.x.o.x.o.","x.o.x.o.x.o.x..."},
   {OH,E,"..............o."},
   {CG,"......o.......o.","......o....o..o."},
   {CB,E,"..........o....."} } },
 { "VHS Memories", 85, {   /* worn-tape synthwave groove with rim and cowbell */
   {K,"x.....x.x.......","x.....x.x...x..."},
   {SN,"....X.......X...","....X.......X..."},
   {RM,"..o.......o.....","..o.......o....."},
   {CH,"xoxoxoxoxoxoxoxo","xoxoxoxoxoxoxo.."},
   {OH,E,"..............x."},
   {CB,E,"......o...o....."},
   {SH,"g.g.g.g.g.g.g.g.","g.g.g.g.g.g.g.g."} } },
 { "Vapor Glide", 100, {   /* vaporwave: slowed, gliding four-on-the-floor, finger snaps over a soft snare, off-beat opens, congas */
   {K,"x...x...x...x...","x...x...x...x.o."},
   {SP,"....x.......x...","....x.......x..."},
   {SN,"....o.......o...","....o.......o..."},
   {CH,"g.g.g.g.g.g.g.g.","g.g.g.g.g.g.g.g."},
   {OH,"..o...o...o...o.","..o...o...o...o."},
   {CG,"...o..o.......o.","...o..o....o..o."},
   {SH,".g.g.g.g.g.g.g.g",".g.g.g.g.g.g.g.g"} } },
 { "Pulse Drive", 112, {   /* French-touch drive: steady four-on-the-floor, clap+snare, 16th hats with accents */
   {K,"x...x...x...x...","x...x...x...x..x"},
   {SN,"....X.......X...","....X.......X..."},
   {CL,"....X.......X...","....X.......X..."},
   {CH,"XoxoXoxoXoxoXoxo","XoxoXoxoXoxoXo.o"},
   {OH,E,"..............x."},
   {RM,"...g.......g....","...g.......g..g."} } },
 { "Skyline", 100, {   /* modern synthwave: round kick 1, and-of-2, 3; 16th shaker, big backbeat */
   {K,"x.....x.x.......","x.....x.x...x..."},
   {SN,"....X.......X...","....X.......X..g"},
   {CL,"....o.......o...","....o.......o..."},
   {CH,"x.x.x.x.x.x.x.x.","x.x.x.x.x.x.x.x."},
   {OH,"......x.......x.","......x.......x."},
   {SH,"gggggggggggggggg","gggggggggggggggg"} } },
 { "Black Car", 91, {   /* heavy night drive: half-time slam on 3, rim ghosts */
   {K,"x......x..x.....","x......x..x...x."},
   {SN,"........X.......","........X.....o."},
   {CL,"........X.......","........X......."},
   {CH,"x.x.x.x.x.x.x.x.","x.x.x.x.x.x.x..."},
   {OH,E,"..............o."},
   {RM,"...g.......g....","...g.......g...."} } },
 { "Velvet Vice", 90, {   /* darkwave / French-touch half-time (original
                               pattern, felt at 90): pounding kick 1 and the and-of-3, one huge
                               snare + clap slam on 3, driving 16th hats for the double-time pulse, floor-tom pickup on B */
   {K,"x.........x.....","x.........x..x.."},
   {SN,"........X.......","........X.....g."},
   {CL,"........X.......","........X......."},
   {CH,"xoxoxoxoxoxoxoxo","xoxoxoxoxoxoxo.o"},
   {OH,E,"..............x."},
   {SH,"..g...g...g...g.","..g...g...g...g."},
   {FT,E,"...............o"} } },
 { "Speedboat Dusk", 112, {   /* breezy retro synth-pop (original pattern):
                                   bouncy kick 1, and-of-2, 3; snare + clap 2 & 4; sparkling 16th hats; tambourine 16ths; conga splash on B */
   {K,"x.....x.x.......","x.....x.x.....x."},
   {SN,"....X.......X...","....X.......X..."},
   {CL,"....x.......x...","....x.......x..."},
   {CH,"x.xox.xox.xox.xo","x.xox.xox.xox.x."},
   {OH,"......o.......o.","......o.......o."},
   {SH,"gggggggggggggggg","gggggggggggggggg"},
   {CG,E,"...........o..o."} } },
 /* ---- more original synthwave grooves ---- */
 { "Lo-Fi Odyssey", 85, {   /* dreamy lo-fi synthwave in the spirit of HOME (original pattern; HOME's tracks often sit near 170,
                                felt here at 85): soft kick 1, and-of-2, 3; mellow snare 2 & 4; rim ghosts; 8th hats with 16th ghosts */
   {K,"x......x.x......","x......x.x....x."},
   {SN,"....x.......x...","....x.......x..g"},
   {RM,"..g.......g.....","..g.......g....."},
   {CH,"x.g.x.g.x.g.x.g.","x.g.x.g.x.g.x.oo"},
   {OH,E,"..............o."},
   {SH,".g.g.g.g.g.g.g.g",".g.g.g.g.g.g.g.g"} } },
 { "Autodrive", 122, {   /* night chase: pumping four-on-the-floor with a push into 3, snare+clap stack */
   {K,"x...x..xx...x...","x...x..xx...x.x."},
   {SN,"....X.......X...","....X.......X..."},
   {CL,"....X.......X...","....X.......X..."},
   {CH,"xo.oxo.oxo.oxo.o","xo.oxo.oxo.oxo.o"},
   {OH,"..x...x...x...x.","..x...x...x...x."},
   {SH,"gggggggggggggggg","gggggggggggggggg"} } },
 { "Sunset Kids", 98, {   /* sunset synthwave: round kick 1, 3 and the and-of-3, big backbeat, 8th hats, tambourine 16ths */
   {K,"x.......x.x.....","x.......x.x...x."},
   {SN,"....X.......X...","....X.......X..g"},
   {CL,"....o.......o...","....o.......o..."},
   {CH,"x.x.x.x.x.x.x.x.","x.x.x.x.x.x.x.x."},
   {OH,"......o.......o.","......o.......o."},
   {SH,".g.g.g.g.g.g.g.g",".g.g.g.g.g.g.g.g"} } },
 { "Endless Summer", 94, {   /* laid-back sunset drive: side-stick on 2, snare on 4, congas, swung-feel hats */
   {K,"x......x..x.....","x......x..x..x.."},
   {RM,"....x...........","....x......g...."},
   {SN,"............X...","............X..."},
   {CH,"x.o.x.o.x.o.x.o.","x.o.x.o.x.o.x.oo"},
   {OH,E,"..............o."},
   {CG,"...o......o.....","...o...o..o....."} } },
 { "After Hours", 118, {   /* 80s pop: bright kick on 1, and-of-2, 3 and 4-and, snare+clap, 16th hats, tambourine */
   {K,"x.....x...x.x...","x.....x...x.x..x"},
   {SN,"....X.......X...","....X.......X..."},
   {CL,"....X.......X...","....X.......X..."},
   {CH,"xoxoxoxoxoxoxoxo","xoxoxoxoxoxoxo.o"},
   {OH,E,"..............x."},
   {SH,"..g...g...g...g.","..g...g...g...g."} } },
 { "The Mountain", 100, {   /* epic mountain-top synthwave (original pattern): steady round kick on 1 and the and-of-2 and 3,
                                big gated snare + clap on 2 & 4, driving 8th hats with 16th ghosts, open hat into the bar, electronic tom pickup on B */
   {K,"x.....x.x.......","x.....x.x.....x."},
   {SN,"....X.......X...","....X.......X..."},
   {CL,"....x.......x...","....x.......x..."},
   {CH,"x.xgx.xgx.xgx.xg","x.xgx.xgx.xgx..."},
   {OH,"..............x.",E},
   {HT,E,"............x..."},
   {MT,E,".............x.."},
   {LT,E,"..............x."} } },
/* ---- 1.4 "MN" (modern) grooves, re-transcribed (b4): every 16th step of AnomalyCat's ten modern synthwave / outrun / darkwave /
 *      vaporwave drum examples was classified as kick / snare / hat from its onset spectrum (tools/mnlab), the most common bar
 *      became A and the most common close variation B. Hats under a kick / snare are kept only where the hat pulse runs through.
 *      Velocities use the same X / x / o / g scale as the vintage grooves.
 *      b7: hats the analysis could not separate from a kick / snare were filled in as soft 8th-note hats (o), so every MN groove has a steady hat bed
 *      and Energy only ever adds to it. ---- */
 { "MN Dark Pulse", 105, {   /* darkwave example: kick 1 & 3 (B adds 2 & 4 soft), gated snare 2 & 4, off-beat 8th hats */
   {K,"x.......x.......","x...o...x...o..."},
   {SN,"....X.......X...","....X.......X..."},
   {CH,"o.x.o.x.o.x.o.x.","o.x.o.x.o.x.o.x."} } },
 { "MN Midnight Run", 100, {   /* outrun example 1: four-on-the-floor, snare 2 & 4 (B: pickup on the last 16th), 3-hat runs into each beat 2 & 4 */
   {K,"x...x...x...x...","x...x...x...x..."},
   {SN,"....X.......X...","....X.......X..o"},
   {CH,"x.o.oooxx.o.ooox","x.o.oooxx.o.ooox"} } },
 { "MN Turbo Ghost", 120, {   /* outrun example 3: four-on-the-floor, snare 2 & 4 (B: ghost on the and-of-3), 8th hats accented off the beat */
   {K,"x...x...x...x...","x...x...x...x..."},
   {SN,"....X.......X...","....X.....g.X..."},
   {CH,"o.x.o.x.o.x.o.x.","o.x.o.x.o.x.o.x."} } },
 { "MN Laser Highway", 108, {   /* synthwave example 1: four-on-the-floor, snare 2 & 4, galloping hats that rest after each backbeat */
   {K,"x...x...x...x...","x...x...x...x..."},
   {SN,"....X.......X...","....X.......X..."},
   {CH,"ooxxo.oxooxxo.ox","ooxxo.oxooxxo.ox"} } },
 { "MN Neon Syncopate", 90, {   /* synthwave example 2: syncopated kick 1, a-of-1, and-of-2 (B: + beat 4), snare 2 & 4, offbeat hat runs */
   {K,"x..x..x.........","x..x..x.....x..."},
   {SN,"....x.......X...","....x.......X..."},
   {CH,"ooo.o.ooxoxoo.xo","ooo.o.ooxoxoo.xo"} } },
 { "MN Sunset Drive", 95, {   /* synthwave example 3: half-time kick 1 & 3 (B: double kick on 1 + a-of-3), snare 2 & 4, 8th hats */
   {K,"x.......x.......","xx......x....x.."},
   {SN,"....X.......X...","....X.......X..."},
   {CH,"o.o.x.o.o.o.x.o.","o.o.x.o.o.o.x.o."} } },
 { "MN Pickup Pulse", 108, {   /* synthwave example 4: four-on-the-floor, snare 2 & 4 with a 16th snare pickup into the next bar (A), plain on B */
   {K,"x...x...x...x...","x...x...x...x..."},
   {CH,"o.o.o.o.o.o.o.o.","o.o.o.o.o.o.o.o."},
   {SN,"....X.......x.xx","....X.......X..."} } },
 { "MN Mall Shuffle", 90, {   /* vaporwave example 1: four-on-the-floor (B: kick skip on the a-of-2 & and-of-4), snare 2 & 4, 3-on-1-off hats */
   {K,"x...x...x...x...","x...x...x..xx.o."},
   {SN,"....X.......X...","....X.......X..."},
   {CH,"xox.xox.xox.xox.","xox.xox.xox.xoo."} } },
 { "MN Plaza Glide", 85, {   /* vaporwave example 2: four-on-the-floor, snare 2 & 4, skipping 16th shaker pairs around every beat */
   {K,"x...x...x...x...","x...x...x...x..."},
   {SN,"....X.......X...","....X.......X..."},
   {SH,".oo..oo..oo..oo.",".oo..oo..oo..oo."} } },
};
#undef E
