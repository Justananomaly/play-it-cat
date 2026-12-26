/* Energy 30 and below: fills / drops may only play hi-hats, toms and crashes (usage: test_lowfill pc.so).
 * Every fill x every length, plus every drop type and the intro fill, at Energy 0, 5, 11, 20, 25, 30: inside the fill / drop
 * window only notes 40/41 (hats), 42-45 (toms), 49 (crash) and 52 (reverse swell) may appear. At 31 the fill keeps its snares.
 * Also checks Auto Fill "Every 32 Bars" / "Every 64 Bars" fill exactly once per 32 / 64 bars, in the last bar. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <dlfcn.h>
#include "../common/schwung_api.h"
#include <stdio.h>
#include <stdlib.h>

/* 1.4: tests are written on the old 0-100 Energy scale; ENK() converts to the 1.4 knob (70 = old 50) */
static const char *ENK(const char *old) { static char b[8][24]; static int k; double o = atof(old), n = o <= 50 ? o * 1.4 : 70 + (o - 50) * 0.6;
  k = (k + 1) & 7; snprintf(b[k], 24, "%.4f", n); return b[k]; }
static midi_fx_api_v1_t *M;
static const char *FILLS[] = { "Classic Drop", "Hex Cascade", "Speedboat Wake", "Snare Riser", "Laser Drop",
                               "Sunset Triplets", "Neon Pulse Roll", "Mountain Thunder", "Vice Slam", "Mall Echo",
                               "MN Dark Syncopate", "MN Kick Climb", "MN Backbeat Drag", "MN Snare Run", "MN Kick Rush", "MN Neon Scatter", "MN Thunder Roll", "MN Flam Pickup", "MN Mall Skip", "MN Tape Flutter" };
static int allowed(int n) { return n == 40 || n == 41 || (n >= 42 && n <= 45) || n == 49 || n == 52; }
/* runs `bars` bars at 120 BPM; counts notes in bars where ui_state says fill/drop is active */
static int run(void *mi, int bars, int lenBeats, int *bad, int *snares, int *fillBars, int *lastFillBar) {
    uint8_t om[64][3]; int ol[64]; uint8_t b = 0xFA; M->process_midi(mi, &b, 1, om, ol, 64);
    double clk = 44100.0 * 60 / 120 / 24, nc = 0; long bar = 88200; int notes = 0, prevFlag = 0;
    for (long pos = 0; pos < bar * bars; pos += 64) {
        while (nc < pos + 64) { uint8_t c = 0xF8; M->process_midi(mi, &c, 1, om, ol, 64); nc += clk; }
        int k = M->tick(mi, 64, 44100, om, ol, 64);
        char st[128]; M->get_param(mi, "ui_state", st, sizeof st);
        int f[11] = { 0 }; sscanf(st, "%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d", &f[0], &f[1], &f[2], &f[3], &f[4], &f[5], &f[6], &f[7], &f[8], &f[9], &f[10]);
        long inBar = pos % bar; int inFill = (f[3] && f[2] >= 16 - 4 * lenBeats) || f[8];   /* fill: from its first step (engine step); drop: the whole bar */
        if (f[3] && !prevFlag) { (*fillBars)++; *lastFillBar = (int)((pos + bar / 8) / bar); }
        prevFlag = f[3];
        for (int i = 0; i < k; i++) if ((om[i][0] & 0xF0) == 0x90 && om[i][2]) {
            int n = om[i][1]; notes++;
            if (inFill && !(f[2] == 0 && !f[8] && inBar < 64 * 4)) {          /* skip the bar's very first block (crash / downbeat of the previous phrase) */
                if (!allowed(n)) { (*bad)++; if (getenv("V")) printf("    note %d bar %.3f fill %d drop %d engine bar %d step %d\n", n, pos / (double)bar, f[3], f[8], f[1], f[2]); }
                if (n == 37 || n == 38 || n == 39 || n == 51) (*snares)++;
            }
        }
    }
    return notes;
}
int main(int argc, char **argv) {
    (void)argc; void *h = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL); M = ((midi_fx_api_v1_t *(*)(const void *))dlsym(h, "move_midi_fx_init"))(NULL);
    const char *LEN[] = { "1 Beat", "2 Beats", "Full Bar" }; const int EN[] = { 0, 5, 11, 20, 25, 30 };
    int fails = 0, runs = 0, totalFillNotes = 0;
    for (int e = 0; e < 6; e++) for (int f = 0; f < 20; f++) for (int L = 0; L < 3; L++) {
        void *mi = M->create_instance(".", "{}"); char ev[8]; snprintf(ev, 8, "%d", EN[e]);
        M->set_param(mi, "energy", ENK(ev)); M->set_param(mi, "filltype", FILLS[f]); M->set_param(mi, "filllen", LEN[L]);
        M->set_param(mi, "autofill", "Every 2 Bars"); M->set_param(mi, "introfill", "On"); M->set_param(mi, "dropevery", "4 Bars");
        M->set_param(mi, "droptype", L == 0 ? "Snare Build" : L == 1 ? "Tom Avalanche" : "Random");
        int bad = 0, sn = 0, fb = 0, lf = 0; run(mi, 9, L == 0 ? 1 : L == 1 ? 2 : 4, &bad, &sn, &fb, &lf); runs++; totalFillNotes += fb;
        if (bad) { fails++; printf("FAIL energy %d %s %s: %d kick / snare / perc notes inside fills or drops\n", EN[e], FILLS[f], LEN[L], bad); }
        M->destroy_instance(mi);
    }
    printf("low energy: %d runs (Energy 0-30 x 20 fills x 3 lengths, with intro fill and drops), %d failures\n", runs, fails);
    {   /* at 31 a snare fill keeps its snares */
        void *mi = M->create_instance(".", "{}"); M->set_param(mi, "energy", ENK("31")); M->set_param(mi, "filltype", "Snare Riser");
        M->set_param(mi, "autofill", "Every 2 Bars"); M->set_param(mi, "filllen", "Full Bar");
        int bad = 0, sn = 0, fb = 0, lf = 0; run(mi, 4, 4, &bad, &sn, &fb, &lf);
        printf("energy 31 Snare Riser: %d snare-family notes in fills (want > 0)\n", sn); if (sn == 0) fails++;
        M->destroy_instance(mi);
    }
    {   /* at 30 the same fill is a hat roll: still plenty of notes */
        void *mi = M->create_instance(".", "{}"); M->set_param(mi, "energy", ENK("30")); M->set_param(mi, "filltype", "Snare Riser");
        M->set_param(mi, "autofill", "Every 2 Bars"); M->set_param(mi, "filllen", "Full Bar");
        int bad = 0, sn = 0, fb = 0, lf = 0; run(mi, 4, 4, &bad, &sn, &fb, &lf);
        printf("energy 30 Snare Riser: %d snare notes, %d disallowed (want 0 / 0)\n", sn, bad); if (sn || bad) fails++;
        M->destroy_instance(mi);
    }
    for (int w = 0; w < 2; w++) {   /* Auto Fill every 32 / 64 bars */
        int every = w ? 64 : 32; void *mi = M->create_instance(".", "{}");
        M->set_param(mi, "autofill", w ? "Every 64 Bars" : "Every 32 Bars");
        int bad = 0, sn = 0, fb = 0, lf = 0; run(mi, every * 2, 2, &bad, &sn, &fb, &lf);
        printf("Auto Fill every %d bars: %d fills in %d bars, in bars %d and %d (want 2 fills, %d bars apart)\n", every, fb, every * 2, lf + 1 - every, lf + 1, every);
        if (fb != 2) fails++;
        M->destroy_instance(mi);
    }
    printf("%s (%d failures)\n", fails ? "LOW-ENERGY FILL TESTS FAILED" : "LOW-ENERGY FILL TESTS PASSED", fails);
    return fails != 0;
}
