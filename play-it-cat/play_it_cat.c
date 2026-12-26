/*
 * Play it, Cat!  1.4.1  -  synthwave / retrowave / darkwave / vaporwave drum pattern player for Schwung (Ableton Move)
 * MIDI FX, API v1. Generates drum notes 36-53 for "Move it, Cat!" (or Move's own Drum Rack via the pad map):
 * 24 grooves (slow + fast synthwave, modern synthwave, retrowave, darkwave, vaporwave), A/B variations, swing, humanize,
 * an Energy knob that builds the groove in layers from 1 to 100 (30 and below: no snare group, 10 and below: no kick),
 * 11 fills with Fill Tom Pitch, auto fills every 1-64 bars, phrase-end drops, an intro fill, a start crash, and reverse
 * swells (note 52, held until the downbeat) leading into fills and drops.
 * Plays ONLY while Move's transport runs (MIDI Start / Continue .. Stop) and follows Move's MIDI clock (24 ppqn):
 * no internal clock and no tempo knob. Needs Move Setup > MIDI > Clock Out on.
 * (c) 2026 AnomalyCat. MIT license.
 */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include "../common/schwung_api.h"
#include "params_gen.h"
#include "patterns.h"

enum { P_PLAY, P_STYLE, P_ENERGY, P_AUTOFILL, P_VAR, P_SWING, P_FTYPE, P_FLEN, P_DENS, P_HUMAN, P_HALF,
       P_VELO, P_CRASH, P_FNOW, P_THRU, P_KICK, P_SNARE, P_HATS, P_PERC, P_CHAN,
       P_DEVERY, P_DTYPE, P_DNOW, P_SWELL,
       P_TARGET, P_MP_KICK, P_MP_SNARE, P_MP_CLAP, P_MP_CHAT, P_MP_OHAT, P_MP_CRASH, P_MP_RIM, P_MP_FTOM, P_MP_LTOM, P_MP_MTOM, P_MP_HTOM, P_MP_PERC, P_MP_RIDE,
       P_INTRO, P_SCRASH, P_FTUNE, P_RATE, P_OFFH, P_COUNT_ };
#define FILL_TOM_CC 102   /* Fill Tom Pitch -> Move it, Cat! (64 = no change) */
#define NFILLTYPES 20  /* 10 synthwave / retrowave / darkwave / vaporwave fills + 10 "MN" (modern) fills; Random picks one of these (1.4 final: Drive Gate removed) */
#define NDROPTYPES 4
#define QLEN 256
#define MAXFILL 128
typedef struct { int delay; uint8_t m[3]; int len; } Ev;
typedef struct { int tick; uint8_t note, vel; } FillEv;

typedef struct {
    float p[PC_NPARAMS];
    int sr;
    int running, sawClock;
    double phase;
    int pos, bar;
    long long sampleClock, lastClockAt; double clockInterval; int blockPos;
    long long clkTs[25]; int clkN, clkW;
    int barIsFill, fillArmed, prevBarFill, variantB, fillStart, curFillType;
    int barIsDrop, dropArmed, prevBarDrop, muteStart, swellTick, dropMask;
    int introPending;
    int lastFill, startCrashPending;
    int ccSent, ccFresh;                                                                   /* last Fill Tom Pitch CC value sent */
    FillEv fills[MAXFILL]; int nFills;
    Ev q[QLEN]; int nq;
    uint32_t rng;
    int curStep;
    int hatsInFill;                 /* 1.4.1: set while the groove plan is read for an MN fill (the soft hat tick may play there) */
} PCat;

static inline uint32_t xr(uint32_t *s) { uint32_t x = *s; x ^= x << 13; x ^= x >> 17; x ^= x << 5; return *s = x; }
static inline float frand(uint32_t *s) { return (xr(s) & 0xFFFFFF) / 16777216.0f; }
static inline float clampf(float x, float a, float b) { return x < a ? a : (x > b ? b : x); }

static int on(PCat *c, int p) { return c->p[p] >= 0.5f; }
/* 1.4 Rate: how long one pattern step is (24 ppqn ticks): 1/4, 1/8, 1/8T, 1/16 (default), 1/16T, 1/32, 1/32T.
 * A pattern is 16 steps, so at 1/8 it spans two bars and at 1/32 half a bar; Half Time doubles whatever is chosen. */
static const int RATE_TICKS[7] = { 24, 12, 8, 6, 4, 3, 2 };
static int step_ticks(PCat *c) { int r = (int)c->p[P_RATE]; if (r < 0 || r > 6) r = 3; return RATE_TICKS[r] * (on(c, P_HALF) ? 2 : 1); }
static int bar_ticks(PCat *c) { return 16 * step_ticks(c); }
static double pulse_samples(PCat *c) {
    if (c->clockInterval > 1.0) return c->clockInterval;
    return (double)c->sr * 60.0 / (120.0 * 24.0);           /* until the first clocks arrive */
}
/* 1.4 Energy curve: the knob defaults to 50; 70 sounds exactly like the old 50 (the groove as written); 0-70 covers
 * the old 0-50 (gentler: 1.4 knob steps per old step) and 70-100 covers the old 51-100 build-up. Everything below works
 * on the old scale through eff_energy(). */
static float eff_energy(PCat *c) { float e = c->p[P_ENERGY]; return e <= 70.f ? e * (50.f / 70.f) : 50.f + (e - 70.f) * (50.f / 30.f); }
static float energy(PCat *c) { return eff_energy(c) * 0.01f; }
static int group_of(int note) {
    if (note == 36) return 0;
    if (note == 37 || note == 38 || note == 39 || note == 51) return 1;
    if (note == 40 || note == 41 || note == 47) return 2;
    return 3;
}
static const int GROUP_PARAM[4] = { P_KICK, P_SNARE, P_HATS, P_PERC };

static void push(PCat *c, int delay, uint8_t a, uint8_t b, uint8_t d, int len) {
    if (c->nq >= QLEN) return;
    Ev *e = &c->q[c->nq++];
    e->delay = delay < 0 ? 0 : delay; e->m[0] = a; e->m[1] = b; e->m[2] = d; e->len = len;
}
/* Move it, Cat! voice (note 36+v) -> pad-map param for "Move Drum Kit" target */
static const int VOICE_MAP[16] = { P_MP_KICK, P_MP_SNARE, P_MP_CLAP, P_MP_RIM, P_MP_CHAT, P_MP_OHAT, P_MP_LTOM, P_MP_MTOM,
                                   P_MP_HTOM, P_MP_FTOM, P_MP_PERC, P_MP_PERC, P_MP_PERC, P_MP_CRASH, P_MP_PERC, P_MP_PERC };
/* Energy gating: 30 and below = no snare group (snare / clap / rim / snap), 10 and below = no kick either.
 * Everything that plays a drum goes through emit_note_len(), so lanes, fills, drops, crash-kicks and pickups all obey it. */
static int energy_pct(PCat *c) { return (int)(eff_energy(c) + 0.5f); }
/* 1.4.1: the bottom of the Energy KNOB (the number on the screen, 0-100; the thresholds above and below work on the old scale):
 *   0-9    no hats outside fills, and fills / drops play half their toms
 *   10-19  quarter-note hats
 *   20 up  the normal hats: the 8th-note hat pulse (as the groove builds, its own hats join it) */
#define KNOB_QUARTER_HATS 10
#define KNOB_NORMAL_HATS  20
static int knob_pct(PCat *c) { return (int)(c->p[P_ENERGY] + 0.5f); }
static int energy_mutes(PCat *c, int note) {
    int g = group_of(note), e = energy_pct(c);
    if (g == 0) return e <= 10;
    if (g == 1) return e <= 30;
    return 0;
}
static void emit_note_len(PCat *c, int note, int vel, int delay, int lenSamples) {
    int ch = ((int)c->p[P_CHAN] - 1) & 15;
    if (energy_mutes(c, note)) return;
    if ((int)c->p[P_TARGET] == 1) {                       /* Move's own Drum Rack: pads 1-16 = notes 36-51 */
        int pad;
        if (note == RD) pad = (int)c->p[P_MP_RIDE];           /* ride (53) -> its own pad */
        else if (note < 36 || note > 51) return;          /* swell (52) is Move it, Cat!-only */
        else pad = (int)c->p[VOICE_MAP[note - 36]];
        if (pad < 1 || pad > 16) return;                  /* drum set to Off */
        note = 35 + pad;
    }
    if (vel < 1) vel = 1;
    if (vel > 127) vel = 127;
    if (c->nq > QLEN - 2) return;                         /* never queue a note-on without room for its note-off */
    push(c, delay, (uint8_t)(0x90 | ch), (uint8_t)note, (uint8_t)vel, 3);
    push(c, delay + lenSamples, (uint8_t)(0x80 | ch), (uint8_t)note, 0, 3);
}
static void send_tom_cc(PCat *c, int val, int delay) {
    if ((int)c->p[P_TARGET] != 0 || (val == c->ccSent && !c->ccFresh) || c->nq > QLEN - 1) return;   /* Move's own kit: no CC */
    int ch = ((int)c->p[P_CHAN] - 1) & 15;
    push(c, delay, (uint8_t)(0xB0 | ch), FILL_TOM_CC, (uint8_t)val, 3);
    c->ccSent = val; c->ccFresh = 0;
}
static int is_tom(int n) { return n == LT || n == MT || n == HT || n == FT; }
static void emit_note(PCat *c, int note, int vel, int delay) { emit_note_len(c, note, vel, delay, c->sr / 25); }
static int char_vel(char ch) {
    switch (ch) { case 'X': return 127; case 'x': return 100; case 'o': return 72; case 'g': return 48; default: return 0; }
}
/* Energy velocity: about -8 dB at 1, as written at 50, +2.6 dB at 100 (with the extra layers on top) */
static float energy_gain(PCat *c) {
    float e = eff_energy(c);
    if (e <= 50.f) return 0.40f + 0.60f * (e / 50.f);
    return 1.0f + 0.35f * ((e - 50.f) / 50.f);
}
static int humanize_vel(PCat *c, int v) {
    float h = c->p[P_HUMAN] * 0.01f;
    float vv = v * c->p[P_VELO] / 110.f * energy_gain(c);
    vv += (frand(&c->rng) - 0.5f) * h * 40.f;
    return (int)clampf(vv, 1.f, 127.f);
}


/* ---------------- Energy ----------------
 * Every step of the bar is planned from the groove plus the Energy knob, in layers that build up all the way from 1 to 100.
 * The same plan drives playback and the pattern display. 50 = the groove exactly as written.
 *   1-5   very soft quarter-note hats          6-10  the hats come up
 *   11-15 + kick on the 1                       16-25 kick on 1 and 3 (where the groove has them); 21+ hats go to 8ths
 *   26-45 kick on every pattern quarter          31-35 + one backbeat snare voice (accents)   36-40 + the full snare / clap stack
 *   41-45 + the groove's own hats, ride and crash   46-50 full groove (syncopated kicks, ghosts, shaker, toms, perc)
 *   51 open-hat lift every other bar (every bar from 75)   57-78 16th hats fill in one by one (every 3)
 *   58 / 64 / 70 / 76 / 82 / 88 soft snare ghosts added one by one   70 kick pickup every other bar (every bar from 85)   80 shaker 16ths
 *   53 crash at the top of every 8-bar phrase (every 4 bars from 96)   62 clap stacked on the backbeat snare
 *   88 kick push into beat 3   94 double kick on the and-of-4   90 low-tom pickup into each 4-bar phrase   92 open hat on the and-of-2   98 drag ghost before beat 4
 *   (where the groove already has a hat on a 16th the hat layer accents it instead of adding one)
 * Velocity follows too: about -8 dB at 1, as written at 50, about +2 dB plus harder accents at 100.
 * 30 and below still drop the whole snare group, 10 and below drop the kick (energy_mutes covers fills and drops too). */
#define PLAN_MAX 40
typedef struct { uint8_t note, vel; char ch; uint8_t lane; } PlanEv;
static void plan_add(PlanEv *pl, int *n, int note, int vel, char ch, int lane) {
    if (*n >= PLAN_MAX) return;
    pl[*n].note = (uint8_t)note; pl[*n].vel = (uint8_t)vel; pl[*n].ch = ch; pl[*n].lane = (uint8_t)lane; (*n)++;
}
static char lane_char(PCat *c, const Lane *ln, int step) {
    const char *pat = (c->variantB && ln->b) ? ln->b : ln->a;
    return pat[step];
}
static int groove_has(PCat *c, int step, int grp, int note) {   /* does the written groove have a hit here? (note 0 = any in group) */
    const Style *s = &STYLES[(int)c->p[P_STYLE]];
    for (int l = 0; l < 8; l++) {
        const Lane *ln = &s->lanes[l];
        if (!ln->note || !ln->a || lane_char(c, ln, step) == '.') continue;
        if (note ? ln->note == note : group_of(ln->note) == grp) return 1;
    }
    return 0;
}
static int plan_step(PCat *c, int step, int bar, PlanEv *pl) {
    int n = 0, e = energy_pct(c);
    const Style *s = &STYLES[(int)c->p[P_STYLE]];
    int snareTaken = 0;
    for (int l = 0; l < 8; l++) {
        const Lane *ln = &s->lanes[l];
        if (!ln->note || !ln->a) continue;
        char ch = lane_char(c, ln, step);
        if (ch == '.') continue;
        int g = group_of(ln->note), acc = (ch == 'X' || ch == 'x'), keep = 1;
        if (g == 0) keep = e <= 10 ? 0 : e <= 15 ? step == 0 : e <= 25 ? (step == 0 || step == 8) : e <= 45 ? (step & 3) == 0 : 1;
        else if (g == 1) keep = e <= 30 ? 0 : e <= 35 ? (acc && !snareTaken) : e <= 40 ? acc : 1;
        else if (g == 2) keep = e <= 40 ? 0 : e <= 45 ? ln->note != SH : 1;
        else keep = e <= 40 ? 0 : e <= 45 ? (ln->note == RD || ln->note == CR) : 1;
        if (!keep) continue;
        if (g == 1) snareTaken = 1;
        plan_add(pl, &n, ln->note, char_vel(ch), ch, 1);
    }
    /* below 41 the groove's hats are replaced by a simple pulse (very soft quarters up to 5, quarters up to 20, 8ths from 21);
       41-45 the groove's own hats come in and the pulse only fills the 8ths they leave empty */
    {   /* 1.4.1: knob 0-9 = no pulse hats (only inside MN fills, which keep their soft quarter tick), 10-19 = quarters, 20 up = 8ths */
        int kb = knob_pct(c), hatsOn = kb >= KNOB_QUARTER_HATS || c->hatsInFill, quarter = kb < KNOB_NORMAL_HATS;
        if (hatsOn && (e <= 40 || (e <= 45 && !groove_has(c, step, 2, CH) && !groove_has(c, step, 2, OH))) && (quarter ? (step & 3) == 0 : (step & 1) == 0))
            plan_add(pl, &n, CH, (step & 3) == 0 ? (e <= 5 ? 40 : e <= 20 ? 58 : 64) : 46, 'o', 0);
    }
    /* 1.4 Offbeat Hats: the classic synthwave / italo open hat on the "and" of every beat (from old Energy 21 up, where hats play) */
    if (on(c, P_OFFH) && e > 20 && (step & 3) == 2 && !groove_has(c, step, 2, OH)) plan_add(pl, &n, OH, (step == 14 ? 86 : 74), 'x', 0);
    if (e <= 50) return n;
    int hatHere = groove_has(c, step, 2, 0);
    int liftStep = !groove_has(c, 14, 2, OH) ? 14 : !groove_has(c, 6, 2, OH) ? 6 : !groove_has(c, 10, 2, OH) ? 10 : 15;   /* the groove may already open on the off-beats */
    if (step == liftStep && ((e >= 51 && (bar & 1)) || e >= 75) && !groove_has(c, step, 2, OH)) plan_add(pl, &n, OH, 80, 'x', 0);
    if (step == 6 && e >= 92 && liftStep != 6 && !groove_has(c, step, 2, OH)) plan_add(pl, &n, OH, 74, 'o', 0);
    static const int HAT_RANK[8] = { 7, 15, 3, 11, 5, 13, 1, 9 };
    int nh = e < 57 ? 0 : (e - 54) / 3; if (nh > 8) nh = 8;
    for (int i = 0; i < nh; i++) if (HAT_RANK[i] == step && !(step == 14 || step == 6)) {
        if (!hatHere) plan_add(pl, &n, CH, 42, 'o', 0);
        else for (int k = 0; k < n; k++) if (group_of(pl[k].note) == 2 && pl[k].vel < 100) { pl[k].vel = 100; pl[k].ch = 'x'; }   /* groove already has a hat here: accent it */
    }
    if (e >= 53 && step == 0 && (bar & 7) == 0 && !groove_has(c, 0, 3, CR) && !(c->prevBarFill || c->prevBarDrop) && !(e >= 96 && (bar & 3) == 0))
        plan_add(pl, &n, CR, 88, 'x', 0);                                               /* crash at the top of every 8-bar phrase */
    if (e >= 62 && (step == 4 || step == 12) && groove_has(c, step, 1, SN) && !groove_has(c, step, 1, CL)) plan_add(pl, &n, CL, 92, 'x', 0);   /* snare + clap stack */
    if (e >= 90 && step == 15 && (bar & 3) == 3) plan_add(pl, &n, LT, 92, 'x', 0);      /* low-tom pickup into each 4-bar phrase */
    if (e >= 94 && step == 14 && !groove_has(c, 14, 0, K) && !groove_has(c, 15, 0, K)) plan_add(pl, &n, K, 80, 'o', 0);   /* double kick on the and-of-4 */
    if (e >= 98 && step == 11 && !groove_has(c, 11, 1, 0)) plan_add(pl, &n, SN, 52, 'o', 0);   /* drag ghost before beat 4 */
    static const int GHOST_RANK[10] = { 15, 7, 10, 2, 13, 5, 3, 9, 1, 11 };   /* the first ng FREE slots get a ghost */
    int ng = e < 58 ? 0 : 1 + (e - 58) / 6; if (ng > 6) ng = 6;
    for (int i = 0, got = 0; i < 10 && got < ng; i++) {
        if (groove_has(c, GHOST_RANK[i], 1, 0) || (GHOST_RANK[i] == 11 && e >= 98)) continue;
        got++;
        if (GHOST_RANK[i] == step) plan_add(pl, &n, SN, 40, 'o', 0);
    }
    if (step == 15 && ((e >= 70 && (bar & 1)) || e >= 85) && !groove_has(c, step, 0, K)) plan_add(pl, &n, K, 84, 'x', 0);
    if (e >= 80 && !groove_has(c, step, 2, SH)) plan_add(pl, &n, SH, (step & 3) == 0 ? 50 : 34, 'o', 0);
    if (step == 10 && e >= 88 && !groove_has(c, 9, 0, K) && !groove_has(c, 10, 0, K) && !groove_has(c, 11, 0, K)) plan_add(pl, &n, K, 92, 'x', 0);
    if (step == 0 && e >= 96 && (bar & 3) == 0 && !groove_has(c, 0, 3, CR) && !(c->prevBarFill || c->prevBarDrop)) plan_add(pl, &n, CR, 96, 'x', 0);
    return n;
}

/* ---------------- fills & drops ---------------- */
static const int TOMS[4] = { HT, MT, LT, FT };   /* high -> floor */
static void addf(PCat *c, int tick, int note, int vel) {
    if (c->nFills >= MAXFILL || tick < 0) return;
    c->fills[c->nFills].tick = tick; c->fills[c->nFills].note = (uint8_t)note; c->fills[c->nFills].vel = (uint8_t)clampf((float)vel, 1, 127);
    c->nFills++;
}
static int tom_for(int i, int n) { int t = n > 0 ? i * 4 / n : 0; return TOMS[t > 3 ? 3 : t]; }
static int ramp(int i, int n, int lo, int hi) { return n <= 1 ? hi : lo + (hi - lo) * i / (n - 1); }

/* fills. Each fill fits whatever length is chosen (1 beat, 2 beats, full bar) and always ends on the last step of the bar.
 * Toms fall high -> floor, beat downbeats are accented, and the last hit lands with a kick unison so the crash on the next
 * downbeat feels earned.
 * All are synthwave / retrowave / darkwave / vaporwave, original patterns by AnomalyCat. */
static int acc(int t, int g, int v) { return (t % (4 * g)) == 0 ? v + 8 : v; }
static void land(PCat *c, int t) { addf(c, t, FT, 127); addf(c, t, K, 122); }

/* 1.4 "MN" (modern) fills, re-transcribed (b4) from the busy / phrase-end bars of AnomalyCat's ten modern synthwave / outrun /
 * darkwave / vaporwave drum examples (tools/mnlab): kick and snare as found, closing on a strong hit on the last step.
 * One bar of 16 steps per lane (X 124, x 104, o 84, g 60, . rest); a shorter Fill Length plays the last 4 or 8 steps, so every
 * fill still ends on the last step of the bar. Kicks on a beat the groove already plays are left to the groove. */
typedef struct { int note; const char *s; } MnLane;
typedef struct { MnLane l[4]; } MnFill;
static const MnFill MN_FILLS[10] = {
    { { {SN,"....X......xX.xX"}, {K,"x.......x......X"}, {CH,"..x...x...x....."}, {0,0} } },   /* MN Dark Syncopate  (darkwave)      */
    { { {K,"x.x.x.x.x.xx.xxX"}, {SN,"....X..x....X.xX"}, {0,0}, {0,0} } },                      /* MN Kick Climb      (outrun 1)      */
    { { {SN,"..o.X.o...o.X.xX"}, {K,"x...x...x...x..X"}, {CH,"o.x.o.x.o.x....."}, {0,0} } },    /* MN Backbeat Drag   (outrun 3)      */
    { { {SN,".oo.xxx..ooxxxxX"}, {K,"x...x...x...x..X"}, {SH,".oo..oo..oo....."}, {0,0} } },    /* MN Snare Run       (vaporwave 2)   */
    { { {K,"x...x...x.x..xxX"}, {SN,"....X.x...o.xxxX"}, {CH,"ooxx...xoo......"}, {0,0} } },    /* MN Kick Rush       (synthwave 1)   */
    { { {K,"x....ox.....o..X"}, {SN,"..x..x..ox..X.xX"}, {CH,".o.....o........"}, {0,0} } },    /* MN Neon Scatter    (synthwave 2)   */
    { { {K,"xx......x..x.x.X"}, {SN,"..x.X....x..xxxX"}, {0,0}, {0,0} } },                      /* MN Thunder Roll    (synthwave 3)   */
    { { {SN,"....X.......X.oX"}, {K,"x...x...x..xx.x."}, {CH,"xox.xox.xox....."}, {0,0} } },    /* MN Flam Pickup     (vaporwave 1)   */
    { { {K,"xx......x.x.x..X"}, {SN,"....X...xxx.X.xX"}, {0,0}, {0,0} } },                      /* MN Mall Skip       (synthwave 3 b) */
    { { {K,"x..x..x.....x..X"}, {SN,"....x.....x.XoxX"}, {0,0}, {0,0} } },                      /* MN Tape Flutter    (synthwave 2/4) */
};
static int mn_vel(char ch) { return ch == 'X' ? 124 : ch == 'x' ? 104 : ch == 'o' ? 84 : ch == 'g' ? 60 : 0; }
static void mn_fill(PCat *c, int idx, int ws, int be) {
    int g = step_ticks(c), n = (be - ws) / g; if (n > 16) n = 16; if (n < 1) n = 1;
    const MnFill *f = &MN_FILLS[idx];
    for (int li = 0; li < 4 && f->l[li].s; li++)
        for (int k = 0; k < n; k++) {
            int st = 16 - n + k, v = mn_vel(f->l[li].s[st]);
            if (!v) continue;
            int t = be - (n - k) * g;
            if (f->l[li].note == K && (st & 3) == 0 && groove_has(c, st, 0, K)) continue;   /* the groove plays its own beat kick */
            addf(c, t, f->l[li].note, v);
        }
}
static void build_fill(PCat *c, int type, int ws, int be) {
    int g = step_ticks(c), beat = 4 * g, h = g / 2 > 0 ? g / 2 : 1;
    int W = be - ws;
    c->nFills = 0;
    switch (type) {
    case 0: { /* Classic Drop: straight 16ths high -> floor, kick under every beat, lands on floor tom + kick */
        int n = W / g;
        for (int i = 0; i < n - 1; i++) { int t = ws + i * g; addf(c, t, tom_for(i, n), acc(t, g, ramp(i, n, 88, 118))); if ((t % beat) == 0) addf(c, t, K, 100); }
        land(c, be - g);
        break; }
    case 1: { /* Hex Cascade: every beat sweeps high -> floor, the sweep gets louder each beat */
        int n = W / g;
        for (int i = 0; i < n; i++) { int t = ws + i * g; addf(c, t, TOMS[i & 3], ramp(i, n, 84, 124) - ((i & 3) == 0 ? 0 : 7)); if ((i & 3) == 0) addf(c, t, K, 100); }
        addf(c, be - g, K, 116);                                /* land the last floor tom with a kick */
        break; }
    case 2: { /* Speedboat Wake: breezy tambourine 16ths under an 8th-note
                 tom run high -> floor, claps on the beats, ending in a bright snare + clap splash that lands with the kick */
        int n = W / g;
        for (int i = 0; i < n - 1; i++) {
            int t = ws + i * g;
            addf(c, t, SH, ramp(i, n, 58, 96));
            if (!(i & 1)) addf(c, t, tom_for(i, n), acc(t, g, ramp(i, n, 92, 120)));
            if ((t % beat) == 0) addf(c, t, CL, ramp(i, n, 84, 104));
        }
        { int t = be - g; addf(c, t, SN, 124); addf(c, t, CL, 108); land(c, t); }
        break; }
    case 3: { /* Snare Riser: a classic build. 16th snares crescendo with the kick on every beat (on the grid, never off-beat),
                 claps double the 8ths for weight, the last beat rolls in 32nds, and the final 16th slams snare + clap + kick together */
        int lastBeat = be - beat; if (lastBeat < ws) lastBeat = ws;
        int n1 = (lastBeat - ws) / g;
        for (int i = 0; i < n1; i++) {
            int t = ws + i * g, v = ramp(i, n1 > 1 ? n1 : 2, 52, 104);
            addf(c, t, SN, (t % beat) == 0 ? v + 10 : v);
            if ((t % beat) == 0 && !groove_has(c, t / g, 0, K)) addf(c, t, K, 104);   /* kick on the beat only (the groove's own beat kick keeps playing) */
            if (((t - ws) % (2 * g)) == 0 && i >= n1 / 2) addf(c, t, CL, ramp(i, n1 > 1 ? n1 : 2, 64, 96));
        }
        int last16 = be - g;                                        /* the landing: exactly on the last 16th step */
        int n2 = (last16 - lastBeat) / h;                           /* 32nd roll up to (not including) the landing */
        for (int i = 0; i < n2; i++) {
            int t = lastBeat + i * h;
            addf(c, t, SN, ramp(i, n2 > 1 ? n2 : 2, 90, 124));
            if ((t % beat) == 0 && !groove_has(c, t / g, 0, K)) addf(c, t, K, 108);
        }
        addf(c, last16, SN, 127); addf(c, last16, CL, 116); addf(c, last16, K, 124);
        break; }
    case 4: { /* Laser Drop: zap / tom call and response, landing on floor tom + kick */
        int n = W / g;
        for (int i = 0; i < n - 1; i++) {
            int t = ws + i * g;
            if (i & 1) addf(c, t, tom_for(i, n), ramp(i, n, 95, 124)); else addf(c, t, ZP, ramp(i, n, 80, 112));
        }
        land(c, be - g);
        break; }
    case 5: { /* Sunset Triplets: 8th-note triplet tom descents, three toms per beat, kick on each beat */
        int n = W * 3 / beat;                                   /* 3 per beat */
        for (int i = 0; i < n - 1; i++) {
            int t = ws + i * beat / 3, inBeat = i % 3, b = i / 3, nb = n / 3;
            int top = (b == nb - 1) ? 1 : 0;                    /* the last beat drops a step lower */
            addf(c, t, TOMS[inBeat + top > 3 ? 3 : inBeat + top], ramp(i, n, 90, 120) + (inBeat == 0 ? 6 : 0));
            if (inBeat == 0) addf(c, t, K, 104);
        }
        land(c, ws + (n - 1) * beat / 3);
        break; }
    case 6: { /* Neon Pulse Roll (80s pop): snare 16ths with claps on the 8ths, the last beat turns into
                 a fast tom run */
        int toms = be - beat; if (toms < ws) toms = ws;
        int n1 = (toms - ws) / g;
        for (int i = 0; i < n1; i++) { int t = ws + i * g; addf(c, t, SN, acc(t, g, ramp(i, n1, 70, 108))); if (!(i & 1)) addf(c, t, CL, ramp(i, n1, 72, 104)); }
        int n2 = (be - toms) / g;
        for (int i = 0; i < n2 - 1; i++) addf(c, toms + i * g, TOMS[i > 3 ? 3 : i], 112 + i * 4);
        addf(c, toms, K, 112);
        land(c, be - g);
        break; }
    case 7: { /* Mountain Thunder: half the fill is floor-tom + kick 8ths with snare on the beats,
                 then a 16th cascade high -> floor into a snare + floor + kick slam */
        int mid = W >= 2 * beat ? be - W / 2 : ws;
        int n1 = (mid - ws) / (2 * g);
        for (int i = 0; i < n1; i++) { int t = ws + i * 2 * g; addf(c, t, FT, ramp(i, n1, 104, 120)); addf(c, t, K, 112); if ((t % beat) == 0) addf(c, t, SN, 118); }
        int n2 = (be - mid) / g;
        for (int i = 0; i < n2 - 1; i++) { int t = mid + i * g; addf(c, t, tom_for(i, n2), acc(t, g, ramp(i, n2, 96, 120))); }
        { int t = be - g; addf(c, t, SN, 127); land(c, t); }
        break; }
    case 8: { /* Vice Slam: dark French-touch pressure - kick + snare
                  8th-note unisons that build under driving 16th hats, then the last beat turns into a 16th snare / floor-tom
                  hammer that slams down with the kick */
        int last = be - beat; if (last < ws) last = ws;
        int n1 = (last - ws) / (2 * g);
        for (int i = 0; i < n1; i++) {
            int t = ws + i * 2 * g;
            addf(c, t, K, 110); addf(c, t, SN, acc(t, g, ramp(i, n1, 78, 112)));
            addf(c, t, CH, 74); addf(c, t + g, CH, 62);
        }
        int n2 = (be - last) / g;
        for (int i = 0; i < n2 - 1; i++) addf(c, last + i * g, (i & 1) ? FT : SN, 108 + i * 6);
        { int t = be - g; addf(c, t, SN, 127); land(c, t); }
        break; }
    case 9: { /* Mall Echo (vaporwave): a snare that echoes in dotted 8ths and fades like a tape delay, then a soft
                  conga / low-tom pickup into the downbeat */
        int pick = be - beat; if (pick < ws) pick = ws;
        int v = 112;
        for (int t = ws; t < pick; t += 3 * g, v -= 14) addf(c, t, (((t - ws) / (3 * g)) & 1) ? CL : SN, v < 46 ? 46 : v);
        int n = (be - pick) / g;
        static const int P[4] = { CG, CG, LT, FT };
        for (int i = 0; i < n; i++) addf(c, pick + i * g, P[i > 3 ? 3 : i], 80 + i * 10);
        addf(c, be - g, K, 104);
        break; }
    default:
        if (type >= 10 && type < NFILLTYPES) mn_fill(c, type - 10, ws, be);
        break;
    }
}

/* drops: phrase-end breakdowns. From muteStart the groups in dropMask (bit0 kick, bit1 snare/clap,
 * bit2 hats/shaker, bit3 perc/toms) are replaced; everything else keeps playing, so a drop is never silent. */
static void build_drop(PCat *c, int type, int bt) {
    int g = step_ticks(c), beat = bt / 4, h = g / 2 > 0 ? g / 2 : 1;
    c->nFills = 0;
    switch (type) {
    case 0: { /* Riser Lift: kick drops out for beats 3-4, 16th hats climb, snare keeps the backbeat */
        c->muteStart = 2 * beat; c->dropMask = 1 | 4;
        int n = 2 * beat / g;
        for (int i = 0; i < n; i++) addf(c, 2 * beat + i * g, CH, ramp(i, n, 46, 104));
        addf(c, bt - g, SN, 92);
        c->swellTick = 2 * beat;
        break; }
    case 1: { /* Snare Build: kick + hats keep the groove, snare rolls 8ths -> 16ths -> 32nds */
        c->muteStart = 0; c->dropMask = 2 | 8;
        int n = 2 * beat / (2 * g);
        for (int i = 0; i < n; i++) addf(c, i * 2 * g, SN, ramp(i, n, 58, 84));
        n = beat / g;
        for (int i = 0; i < n; i++) addf(c, 2 * beat + i * g, SN, ramp(i, n, 86, 104));
        n = beat / h;
        for (int i = 0; i < n; i++) { addf(c, 3 * beat + i * h, SN, ramp(i, n, 104, 127)); if (i & 1) addf(c, 3 * beat + i * h, CL, 100); }
        c->swellTick = 2 * beat;
        break; }
    case 2: { /* Tom Avalanche: two beats of 16th toms with kick unisons and snare accents */
        c->muteStart = 2 * beat; c->dropMask = 15;
        int n = 2 * beat / g;
        for (int i = 0; i < n - 1; i++) {
            int t = 2 * beat + i * g;
            addf(c, t, tom_for(i, n), ramp(i, n, 98, 127));
            if ((i & 1) == 0) addf(c, t, K, 112);
            if ((i & 3) == 0) addf(c, t, SN, 110);
        }
        addf(c, bt - g, FT, 127); addf(c, bt - g, K, 124); addf(c, bt - g, CL, 118);
        c->swellTick = 2 * beat;
        break; }
    case 3: /* Short Stop: groove runs to the last 8th, one 16th of air, snare pickup into the downbeat */
        c->muteStart = bt - 2 * g; c->dropMask = 15;
        addf(c, bt - g, SN, 100); addf(c, bt - g, CL, 90);
        c->swellTick = 3 * beat;
        break;
    }
}

/* 1.4.1: at the very bottom of the Energy knob (0-9) a fill (and a drop breakdown, which plays as a fill down there) keeps half of its toms:
 * the LAST tom - the landing - always stays, and every other tom before it goes, so the fill still falls onto its final tom on the same step. */
static void thin_low_toms(PCat *c) {
    if (knob_pct(c) >= KNOB_QUARTER_HATS) return;
    int idx[MAXFILL], n = 0;
    /* below Energy 31 the engine turns zaps and congas into toms (low_energy_fill), so those count as toms here too */
    for (int i = 0; i < c->nFills; i++) { int fn = c->fills[i].note; if (is_tom(fn) || fn == ZP || fn == CG) idx[n++] = i; }
    for (int a = 1; a < n; a++) {                                   /* order by time (ties keep their build order) */
        int v = idx[a], b = a - 1;
        while (b >= 0 && (c->fills[idx[b]].tick > c->fills[v].tick || (c->fills[idx[b]].tick == c->fills[v].tick && idx[b] > v))) { idx[b + 1] = idx[b]; b--; }
        idx[b + 1] = v;
    }
    for (int r = 0; r < n; r++) if (((n - 1 - r) & 1) == 1) c->fills[idx[r]].note = 0;
    int w = 0;
    for (int i = 0; i < c->nFills; i++) if (c->fills[i].note) c->fills[w++] = c->fills[i];
    c->nFills = w;
}

/* Energy 30 and below: fills (and drop breakdowns) play ONLY hi-hats, toms and crashes - no kick, snare, clap, rim or snap.
 * Snare-family hits turn into closed hats (so a snare roll becomes a hat roll), zaps / congas / cowbell / shaker become toms or
 * hats, the ride becomes an open hat, and kicks (including the landing kick) are dropped. Returns 0 when the note is dropped. */
static int low_energy_fill(PCat *c, int *note, int *vel) {
    if (energy_pct(c) > 30) return 1;
    switch (*note) {
    case K: return 0;
    case SN: case CL: case RM: case SP: *note = CH; *vel = *vel * 85 / 100; return 1;
    case SH: case CB: *note = CH; return 1;
    case ZP: *note = HT; return 1;
    case CG: *note = LT; return 1;
    case RD: *note = OH; return 1;
    default: return 1;                                   /* hats, toms, crash */
    }
}
static int pick_fill(PCat *c) {           /* "Random" never plays the same fill twice in a row */
    int type = (int)c->p[P_FTYPE];
    if (type >= NFILLTYPES) {
        type = (int)(xr(&c->rng) % NFILLTYPES);
        if (type == c->lastFill) type = (type + 1 + (int)(xr(&c->rng) % (NFILLTYPES - 1))) % NFILLTYPES;
    }
    c->lastFill = type;
    return type;
}
static void start_bar(PCat *c) {
    static const int DROP_EVERY[5] = { 0, 4, 8, 16, 32 };
    static const int AF_EVERY[8] = { 0, 1, 2, 4, 8, 16, 32, 64 };
    int every = AF_EVERY[(int)c->p[P_AUTOFILL] % 8];
    int bt = bar_ticks(c);
    c->prevBarFill = c->barIsFill;
    c->prevBarDrop = c->barIsDrop;
    c->swellTick = -1;
    int var = (int)c->p[P_VAR];
    c->variantB = var == 1 ? 1 : var == 2 ? (c->bar & 1) : var == 3 ? ((c->bar & 3) == 2) : 0;
    if (c->p[P_FNOW] >= 0.5f) c->p[P_FNOW] = 0.f;
    if (c->p[P_DNOW] >= 0.5f) c->p[P_DNOW] = 0.f;
    /* Start With Fill: the first bar after Play is a full-bar tom fill, the groove lands on bar 2 */
    if (c->introPending) {
        c->introPending = 0;
        if (on(c, P_INTRO) && c->bar == 0) {
            c->barIsDrop = 0; c->muteStart = bt; c->dropMask = 0;
            c->barIsFill = 1; c->fillArmed = 0; c->fillStart = 0;
            int type = pick_fill(c);
            c->curFillType = type;
            build_fill(c, type, 0, bt);
            thin_low_toms(c);
            return;
        }
    }
    int de = DROP_EVERY[(int)c->p[P_DEVERY]];
    int isDrop = c->dropArmed || (de && ((c->bar + 1) % de) == 0);
    c->dropArmed = 0;
    if (isDrop) {
        c->barIsDrop = 1; c->barIsFill = 0; c->fillArmed = 0;
        int type = (int)c->p[P_DTYPE];
        if (type >= NDROPTYPES) type = (int)(xr(&c->rng) % NDROPTYPES);
        build_drop(c, type, bt);
        thin_low_toms(c);
        c->fillStart = c->muteStart;
        return;
    }
    c->barIsDrop = 0;
    c->muteStart = bt; c->dropMask = 0;
    int autoFill = every > 0 && ((c->bar + 1) % every) == 0;
    c->barIsFill = autoFill || c->fillArmed;
    c->fillArmed = 0;
    if (c->barIsFill) {
        int fl = (int)c->p[P_FLEN];
        int beats = fl == 0 ? 1 : (fl == 1 ? 2 : 4);
        c->fillStart = bt - beats * (bt / 4);
        int type = pick_fill(c);
        c->curFillType = type;
        build_fill(c, type, c->fillStart, bt);
        thin_low_toms(c);
        if (on(c, P_SWELL)) { int s = bt - 2 * (bt / 4); c->swellTick = c->fillStart > s ? c->fillStart : s; }
    } else { c->nFills = 0; c->fillStart = bt; }
}

static void do_pulse(PCat *c, int offset) {
    int bt = bar_ticks(c), stp = step_ticks(c);
    if (c->pos >= bt) c->pos = 0;
    if (c->pos == 0) {
        start_bar(c);
        send_tom_cc(c, 64, offset);                              /* groove toms are back at normal pitch */
        if (c->barIsFill || c->barIsDrop) c->ccFresh = 1;        /* re-send the fill pitch once per fill bar */
        if ((c->prevBarFill || c->prevBarDrop) && on(c, P_CRASH) && on(c, P_PLAY)) emit_note(c, CR, humanize_vel(c, 118), offset);
        if (c->prevBarDrop && on(c, P_PLAY) && energy_pct(c) > 30) emit_note(c, K, 127, offset);   /* the drop lands on a kick (not at Energy <= 30) */
        if (c->startCrashPending) {               /* Start Crash: first downbeat after Play (after the intro fill if that is on) */
            if (!c->barIsFill || c->bar > 0) {
                c->startCrashPending = 0;
                if (on(c, P_SCRASH) && on(c, P_PLAY) && !(c->prevBarFill && on(c, P_CRASH))) emit_note(c, CR, humanize_vel(c, 118), offset);
            }
        }
    }
    if (on(c, P_PLAY)) {
        double ps = pulse_samples(c);
        if (c->pos == c->swellTick)
            emit_note_len(c, SWELL, 110, offset, (int)((bt - c->pos) * ps) - 8 > 1 ? (int)((bt - c->pos) * ps) - 8 : 1);
        if (c->pos % stp == 0) {
            int step = c->pos / stp;
            c->curStep = step;
            int inFill = c->barIsFill && c->pos >= c->fillStart;
            int inDrop = c->barIsDrop && c->pos >= c->muteStart;
            int swingDelay = (step & 1) ? (int)(c->p[P_SWING] * 0.01f * ps * stp / 3.0) : 0;
            float dens = clampf(c->p[P_DENS] * 0.01f * (0.55f + 0.9f * energy(c)), 0.f, 1.f);
            PlanEv pl[PLAN_MAX];
            c->hatsInFill = inFill && c->curFillType >= 10;     /* 1.4.1: only MN fills keep a hat tick below Energy 10 */
            int np = plan_step(c, step, c->bar, pl);
            c->hatsInFill = 0;
            for (int i = 0; i < np; i++) {
                int grp = group_of(pl[i].note);
                if (!on(c, GROUP_PARAM[grp])) continue;
                if (inDrop && (c->dropMask & (1 << grp))) continue;
                if (c->barIsDrop && grp == 0 && energy_pct(c) <= 30) continue;   /* Energy <= 30: a drop bar is a fill - no kick */
                if (inDrop && !pl[i].lane && energy_pct(c) > 50) continue;   /* high-energy extras sit out drops */
                /* b7: at Energy <= 30 the MN fills (kick + snare only: both are muted or turned into hats down there) leave long rests, so the
                 * groove's soft pulse hats keep ticking through them - otherwise a fill bar could go silent for 1.5 s and more */
                if (inFill && !(pl[i].note == K && pl[i].lane && (c->pos % (bt / 4)) == 0 && energy_pct(c) > 30)
                           && !(energy_pct(c) <= 30 && c->curFillType >= 10 && pl[i].note == CH && !pl[i].lane)) continue;
                if (pl[i].ch == 'g' && pl[i].lane && frand(&c->rng) > clampf((dens - 0.35f) / 0.4f, 0.f, 1.f)) continue;
                if (pl[i].ch == 'o' && pl[i].lane && frand(&c->rng) > clampf(dens / 0.3f, 0.f, 1.f)) continue;
                int hd = (int)(frand(&c->rng) * c->p[P_HUMAN] * 0.0003f * c->sr);
                emit_note(c, pl[i].note, humanize_vel(c, pl[i].vel), offset + swingDelay + hd);
            }
        }
        for (int i = 0; i < c->nFills; i++)
            if (c->fills[i].tick == c->pos) {
                int fn = c->fills[i].note, fv = c->fills[i].vel;
                if (!low_energy_fill(c, &fn, &fv)) continue;
                if (is_tom(fn)) send_tom_cc(c, 64 + (int)c->p[P_FTUNE], offset);   /* fill toms take the Fill Tom Pitch */
                emit_note(c, fn, humanize_vel(c, fv), offset);
            }
    }
    c->pos++;
    if (c->pos >= bt) { c->pos = 0; c->bar++; }
}

static void reset_transport(PCat *c) {
    c->pos = 0; c->bar = 0; c->phase = 0; c->barIsFill = 0; c->prevBarFill = 0; c->nFills = 0; c->curStep = 0;
    c->barIsDrop = 0; c->prevBarDrop = 0; c->swellTick = -1; c->dropMask = 0;
    c->introPending = 1; c->startCrashPending = 1;
}

/* ---------------- API ---------------- */
static void *create_instance(const char *module_dir, const char *config_json) {
    (void)module_dir; (void)config_json;
    PCat *c = (PCat *)calloc(1, sizeof(PCat));
    if (!c) return NULL;
    for (int i = 0; i < PC_NPARAMS; i++) c->p[i] = (float)PC_PARAMS[i].def;
    c->sr = 44100;
    /* b7: every session gets its own seed, so "Random" fills (and the humanize jitter) are different each time you load the module. Before b7 the
     * seed was a constant: the first Random fill - at bar 16 with the new default - was the same fill every single session. The hidden "seed"
     * setting pins it (the tests use it, and 3237998097 reproduces the old constant exactly). */
    { uint32_t sd = (uint32_t)time(NULL) * 2654435761u ^ (uint32_t)(uintptr_t)c ^ ((uint32_t)clock() * 40503u); c->rng = sd ? sd : 0xC0FFEE11u; }
    c->lastFill = -1;
    c->ccSent = 64;
    reset_transport(c);
    c->running = 0;                     /* silent until Move's Play sends MIDI Start/Continue */
    return c;
}
static void destroy_instance(void *inst) { free(inst); }


static int flush_ready(PCat *c, int frames, uint8_t out[][3], int lens[], int max_out, int n) {
    int j = 0;
    for (int i = 0; i < c->nq; i++) {
        Ev *e = &c->q[i];
        if (e->delay < frames && n < max_out) {
            out[n][0] = e->m[0]; out[n][1] = e->m[1]; out[n][2] = e->m[2]; lens[n] = e->len; n++;
        } else {
            if (e->delay < frames) e->delay = 0; else e->delay -= frames;
            c->q[j++] = *e;
        }
    }
    c->nq = j;
    return n;
}

static void release_swell(PCat *c) {
    /* transport stopped: drop note-ons still scheduled ahead (swing/humanize/flams) and send every
       pending note-off right away, so nothing sounds or hangs after Stop */
    int w = 0;
    for (int i = 0; i < c->nq; i++) {
        Ev e = c->q[i];
        if ((e.m[0] & 0xF0) == 0x90 && e.m[2] > 0) {
            /* a note-on that never plays takes its own note-off with it (no orphan note-offs) */
            for (int j = i + 1; j < c->nq; j++)
                if ((c->q[j].m[0] & 0xF0) == 0x80 && c->q[j].m[1] == e.m[1] && (c->q[j].m[0] & 15) == (e.m[0] & 15) && c->q[j].delay >= e.delay) { c->q[j].m[0] = 0; break; }
            continue;
        }
        if (e.m[0] == 0) continue;
        if ((e.m[0] & 0xF0) == 0x80 || (e.m[0] & 0xF0) == 0x90) e.delay = 0;
        c->q[w++] = e;
    }
    c->nq = w;
}

static void set_one(PCat *c, int pi, float f);
static int process_midi(void *inst, const uint8_t *in, int in_len, uint8_t out[][3], int lens[], int max_out) {
    PCat *c = (PCat *)inst;
    if (!c || in_len < 1) return 0;
    int n = 0;
    uint8_t st = in[0];
    if (st == 0xF8 || st == 0xFA || st == 0xFB || st == 0xFC) {
        if (st == 0xFA) { reset_transport(c); c->running = 1; }          /* Move: Play */
        else if (st == 0xFB) c->running = 1;                               /* Continue */
        else if (st == 0xFC) { c->running = 0; release_swell(c); send_tom_cc(c, 64, 0); }   /* Stop */
        else if (st == 0xF8) {                                             /* 24 ppqn clock */
            long long now = c->sampleClock + c->blockPos;
            c->sawClock = 1;
            /* tempo = average pulse spacing over the last beat (24 pulses); robust to block jitter
               and follows Move's tempo changes within one beat */
            if (c->lastClockAt > 0 && now - c->lastClockAt > c->sr) c->clkN = 0;   /* long gap: restart */
            c->clkTs[c->clkW] = now; c->clkW = (c->clkW + 1) % 25; if (c->clkN < 25) c->clkN++;
            if (c->clkN >= 4) {
                int span = c->clkN - 1;
                long long oldest = c->clkTs[(c->clkW + 25 - c->clkN) % 25];
                double d = (double)(now - oldest) / span;
                if (d > 0) c->clockInterval = d;
            }
            c->lastClockAt = now;
            if (c->running) do_pulse(c, 0);
        }
        if (max_out > 0) { out[0][0] = st; out[0][1] = 0; out[0][2] = 0; lens[0] = 1; n = 1; }
        return n;
    }
    int isNote = (st & 0xE0) == 0x80;
    if (!isNote || on(c, P_THRU)) {
        if (max_out > 0) {
            int l = in_len > 3 ? 3 : in_len;
            for (int i = 0; i < 3; i++) out[0][i] = i < l ? in[i] : 0;
            lens[0] = l; n = 1;
        }
    }
    return n;
}

static int tick(void *inst, int frames, int sample_rate, uint8_t out[][3], int lens[], int max_out) {
    PCat *c = (PCat *)inst;
    if (!c) return 0;
    if (sample_rate > 8000) c->sr = sample_rate;
    /* no internal clock: timing comes only from Move's MIDI clock (process_midi) */
    c->sampleClock += frames;
    return flush_ready(c, frames, out, lens, max_out, 0);
}

static int find_param(const char *key) {
    for (int i = 0; i < PC_NPARAMS; i++) if (strcmp(PC_PARAMS[i].key, key) == 0) return i;
    return -1;
}
static int str_ieq(const char *a, const char *b) {
    while (*a && *b) { if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0; a++; b++; }
    return *a == *b;
}
static float parse_value(int pi, const char *val) {
    const ParamDef *d = &PC_PARAMS[pi];
    if (d->is_enum) for (int o = 0; o <= d->max; o++) if (str_ieq(d->opts[o], val)) return (float)o;
    char *end = NULL;
    double x = strtod(val, &end);
    if (end == val || !isfinite(x)) return -99999.f;
    return clampf(floorf((float)x + 0.5f), (float)d->min, (float)d->max);
}
static void set_one(PCat *c, int pi, float f) {
    float old = c->p[pi];
    c->p[pi] = f;
    (void)old;
    if (pi == P_PLAY && f < 0.5f) release_swell(c);
    if (pi == P_FNOW && f >= 0.5f) c->fillArmed = 1;
    if (pi == P_DNOW && f >= 0.5f) c->dropArmed = 1;
}
static void apply_state(PCat *c, const char *js) {
    const char *s = js; char key[48];
    /* sets saved by (no "_v" marker) used the old 9-entry Fill Type list - map them onto the new one */
    static const int OLD_FILL[9] = { 0, 1, 0, 2, 3, 4, 2, 5, 6 };   /* earliest test builds' 9-entry Fill Type list mapped onto today's slots */
    const char *vp = strstr(js, "\"_v\"");
    int ver = 10;                                                    /* no marker = saved by the earliest test builds */
    if (vp) { vp += 4; while (*vp == ' ' || *vp == ':') vp++; ver = atoi(vp); }
    int legacy = ver < 11;
    while ((s = strchr(s, '"')) != NULL) {
        s++;
        const char *e = strchr(s, '"'); if (!e) break;
        int kl = (int)(e - s);
        if (kl >= (int)sizeof(key)) { s = e + 1; continue; }
        memcpy(key, s, (size_t)kl); key[kl] = 0; s = e + 1;
        while (*s == ' ' || *s == ':') s++;
        char *end = NULL; double x = strtod(s, &end);
        if (end == s) continue;
        if (!isfinite(x)) { s = end; continue; }
        int pi = find_param(key);
        if (legacy && pi == P_FTYPE) { int o = (int)floor(x + 0.5); x = OLD_FILL[o < 0 ? 0 : (o > 8 ? 8 : o)]; }
        if (ver < 14 && pi == P_FTYPE && (int)floor(x + 0.5) >= 6) x = 12;           /* "Random" moved from 6 to 12 */
        if (ver < 15 && pi == P_FTYPE) { int o = (int)floor(x + 0.5); x = o == 5 ? 3 : (o > 5 ? o - 1 : o); }   /* 1.4: Stutter Gate removed -> Snare Riser; later slots move up one */
        if (ver < 16 && pi == P_FTYPE && (int)floor(x + 0.5) >= 11) x = 21;    /* 1.4: ten MN fills added before "Random" (slot numbers below are the 22-entry list of sets saved by v16-v18) */
        if (ver < 19 && pi == P_FTYPE) { int o = (int)floor(x + 0.5); x = o == 5 ? 7 : (o > 5 ? o - 1 : o); }   /* 1.4 final: Drive Gate removed -> Mountain Thunder; every later slot moves up one */
        if (ver < 18 && pi == P_STYLE) { static const int ST_OLD[34] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 18, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 29, 25, 26, 27, 28, 29, 30, 31 }; int o = (int)floor(x + 0.5); if (o >= 0 && o < 34) x = ST_OLD[o]; }   /* 1.4: two near-duplicate grooves removed - their slots open the groove they matched */
        if (ver < 17 && pi == P_ENERGY) x = x <= 50 ? x * 70.0 / 50.0 : 70.0 + (x - 50.0) * 30.0 / 50.0;   /* 1.4 Energy curve: same sound */
        if (pi >= 0 && pi != P_FNOW && pi != P_DNOW) c->p[pi] = clampf(floorf((float)x + 0.5f), (float)PC_PARAMS[pi].min, (float)PC_PARAMS[pi].max);
        s = end;
    }
}
static void set_param(void *inst, const char *key, const char *val) {
    PCat *c = (PCat *)inst;
    if (!c || !key || !val) return;
    if (strcmp(key, "seed") == 0) { uint32_t sd = (uint32_t)strtoul(val, NULL, 10); c->rng = sd ? sd : 0xC0FFEE11u; return; }   /* hidden: pins the Random / humanize sequence */
    if (strcmp(key, "state") == 0) { apply_state(c, val); return; }
    int pi = find_param(key);
    if (pi < 0) return;
    float f = parse_value(pi, val);
    if (f < -99990.f) return;
    set_one(c, pi, f);
}
static int get_param(void *inst, const char *key, char *buf, int buf_len) {
    PCat *c = (PCat *)inst;
    if (!c || !key || !buf || buf_len <= 0) return -1;
    if (strncmp(key, "pc_screen", 9) == 0 || strcmp(key, "cat_screen") == 0) return snprintf(buf, (size_t)buf_len, "0");
    if (strcmp(key, "chain_params") == 0) return snprintf(buf, (size_t)buf_len, "%s", PC_CHAIN_PARAMS_JSON);
    /* 1.4: no "ui_hierarchy" - Schwung then loads our ui_chain.js (space-cat pages, no duplicate stock grids).
     * External control surfaces read the same document as "ui_pages". */
    if (strcmp(key, "ui_hierarchy") == 0) return -1;
    if (strcmp(key, "ui_pages") == 0) return snprintf(buf, (size_t)buf_len, "%s", PC_UI_HIER_JSON);
    if (strcmp(key, "name") == 0) return snprintf(buf, (size_t)buf_len, "Play it, Cat!");
    if (strcmp(key, "version") == 0) return snprintf(buf, (size_t)buf_len, "%s", CAT_VERSION);
    if (strcmp(key, "ui_state") == 0) {
        double ps = pulse_samples(c);
        int bpm = (int)(c->sr * 60.0 / (ps * 24.0) + 0.5);
        int playing = on(c, P_PLAY) && c->running;
        int clockOk = c->sawClock && (c->sampleClock - c->lastClockAt) < c->sr;
        /* b4: field 12 = one pattern step in ms (follows Rate / Half Time), field 13 = ms since that step started, so the
         * NEON BOOTH sequencer lights can run in time with Move between UI polls */
        int stepMs = (int)(ps * step_ticks(c) * 1000.0 / c->sr + 0.5);
        int intoMs = (int)(((c->pos + step_ticks(c) - 1) % step_ticks(c)) * ps * 1000.0 / c->sr + 0.5);   /* pos has moved past the step's pulse */
        return snprintf(buf, (size_t)buf_len, "%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d", playing, c->bar, c->curStep,
                        c->barIsFill, c->fillArmed, c->sawClock ? bpm : 0, clockOk, c->pos * 4 / bar_ticks(c), c->barIsDrop, c->dropArmed,
                        (int)c->p[P_ENERGY], stepMs, intoMs);
    }
    if (strcmp(key, "tempo") == 0) {
        double ps = pulse_samples(c);
        return snprintf(buf, (size_t)buf_len, "%.1f", c->sawClock ? c->sr * 60.0 / (ps * 24.0) : 0.0);
    }
    if (strcmp(key, "ui_grid") == 0) {
        char rows[4][17];
        for (int r = 0; r < 4; r++) { memset(rows[r], '.', 16); rows[r][16] = 0; }
        for (int i = 0; i < 16; i++) {
            PlanEv pl[PLAN_MAX];
            int np = plan_step(c, i, c->bar, pl);
            for (int k = 0; k < np; k++) {
                int g = group_of(pl[k].note);
                char ch = pl[k].ch, cur = rows[g][i];
                if (char_vel(ch) > char_vel(cur)) rows[g][i] = ch;
            }
        }
        if (c->barIsFill || c->barIsDrop) {
            int fs = (c->barIsDrop ? c->muteStart : c->fillStart) / step_ticks(c);
            for (int i = fs; i < 16; i++) {
                if (c->barIsDrop) { for (int r = 0; r < 4; r++) if (c->dropMask & (1 << r)) rows[r][i] = '.'; rows[3][i] = 'F'; }
                else { rows[3][i] = 'F'; if (i % 4) rows[0][i] = '.'; rows[1][i] = '.'; rows[2][i] = '.'; }
            }
        }
        return snprintf(buf, (size_t)buf_len, "%s,%s,%s,%s", rows[0], rows[1], rows[2], rows[3]);
    }
    if (strcmp(key, "state") == 0) {
        int n = snprintf(buf, (size_t)buf_len, "{\"_v\":19");
        for (int i = 0; i < PC_NPARAMS && n < buf_len - 32; i++)
            n += snprintf(buf + n, (size_t)(buf_len - n), ",\"%s\":%d", PC_PARAMS[i].key, (int)c->p[i]);
        if (n < buf_len - 1) n += snprintf(buf + n, (size_t)(buf_len - n), "}");
        return n;
    }
    if (strcmp(key, "rsnap") == 0) {
        /* b5: every parameter (enums as their index) plus the transport status, for the browser's Remote UI. The manager re-reads this key
         * (declared as a viz extra_key on the Play param) on every change and on a heartbeat; "_st" = the ui_state fields (playing, bar,
         * step, fill, fill armed, BPM, clock ok, position in bar, drop, drop armed, energy, step ms, ms into step). */
        if (buf_len < 16) return -1;
        int n = snprintf(buf, (size_t)buf_len, "{\"_v\":1");
        for (int i = 0; i < PC_NPARAMS; i++) {
            char item[64]; int m = snprintf(item, sizeof item, ",\"%s\":%d", PC_PARAMS[i].key, (int)c->p[i]);
            if (n + m >= buf_len - 160) break;
            memcpy(buf + n, item, (size_t)m + 1); n += m;
        }
        char st[160]; st[0] = 0; get_param(inst, "ui_state", st, sizeof st);
        n += snprintf(buf + n, (size_t)(buf_len - n), ",\"_st\":\"%s\"}", st);
        return n;
    }
    int pi = find_param(key);
    if (pi < 0) return -1;
    const ParamDef *d = &PC_PARAMS[pi];
    if (d->is_enum) return snprintf(buf, (size_t)buf_len, "%s", d->opts[(int)c->p[pi]]);
    return snprintf(buf, (size_t)buf_len, "%d", (int)c->p[pi]);
}

static midi_fx_api_v1_t g_api = {
    MIDI_FX_API_VERSION, create_instance, destroy_instance, process_midi, tick, set_param, get_param, { 0 }
};
CAT_EXPORT midi_fx_api_v1_t *move_midi_fx_init(const host_api_v1_t *host) {
    (void)host;
    return &g_api;
}
_Static_assert(P_COUNT_ == PC_NPARAMS, "param enum out of sync with tools/gen.py");
