/* 1.4.1 checks (usage: test_v141 pc.so) - the bottom of the Energy KNOB (the number on the screen):
 *   knob 0-9    no hats outside fills (all 32 grooves, Offbeat Hats on and off), and fills / drops play half their toms
 *   knob 10-19  quarter-note hats (hat notes only on pattern steps 0, 4, 8, 12)
 *   knob 20 up  the normal hats: 8th-note hats (every even step, never an odd one) up to where the groove's own hats join (knob 57)
 * Runs at 120 BPM with Humanize 0 / Swing 0, so every note lands exactly on its pattern step. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <dlfcn.h>
#include "../common/schwung_api.h"

static midi_fx_api_v1_t *M; static int bad = 0, checks = 0;
#define CHECK(c, ...) do { checks++; if (!(c)) { bad++; printf("FAIL " __VA_ARGS__); printf("\n"); } } while (0)

typedef struct { long stamp; int note; } Ev;
static Ev ev[20000]; static int nev;

/* runs `bars` bars; stamp = number of clock pulses processed when the note came out (the note belongs to pulse stamp-1) */
static void run(void *mi, int bars) {
    uint8_t om[64][3]; int ol[64]; nev = 0;
    uint8_t b = 0xFA; M->process_midi(mi, &b, 1, om, ol, 64);
    double clk = 44100.0 * 60 / 120 / 24, nc = 0; long pulse = 0, end = (long)(44100.0 * 2 * bars);
    for (long pos = 0; pos < end; pos += 64) {
        while (nc < pos + 64) { uint8_t c = 0xF8; M->process_midi(mi, &c, 1, om, ol, 64); nc += clk; pulse++; }
        int k = M->tick(mi, 64, 44100, om, ol, 64);
        for (int i = 0; i < k; i++) if ((om[i][0] & 0xF0) == 0x90 && om[i][2] && nev < 20000) { ev[nev].stamp = pulse; ev[nev].note = om[i][1]; nev++; }
    }
}
static int step_of(long stamp) { return (int)(((stamp - 1) % 96) / 6); }
static int bar_of(long stamp) { return (int)((stamp - 1) / 96); }
static void *mk(const char *style, int knob, int offhats, const char *autofill) {
    void *mi = M->create_instance(".", ""); char v[16];
    M->set_param(mi, "seed", "3237998097");
    M->set_param(mi, "style", style); snprintf(v, sizeof v, "%d", knob); M->set_param(mi, "energy", v);
    M->set_param(mi, "humanize", "0"); M->set_param(mi, "swing", "0"); M->set_param(mi, "swell", "Off");
    M->set_param(mi, "offhats", offhats ? "On" : "Off"); M->set_param(mi, "autofill", autofill);
    M->set_param(mi, "introfill", "Off"); M->set_param(mi, "startcrash", "Off"); M->set_param(mi, "variation", "A/B");
    return mi;
}
static int is_hat(int n) { return n == 40 || n == 41 || n == 47; }
static int is_tom(int n) { return n >= 42 && n <= 45; }

int main(int argc, char **argv) {
    (void)argc; void *h = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL); M = ((midi_fx_api_v1_t *(*)(const void *))dlsym(h, "move_midi_fx_init"))(NULL);
    static char nm[32][48]; const char *st[32];
    for (int i = 0; i < 32; i++) { void *q = M->create_instance(".", ""); char idx[8]; snprintf(idx, 8, "%d", i); M->set_param(q, "style", idx); M->get_param(q, "style", nm[i], 48); st[i] = nm[i]; M->destroy_instance(q); }

    /* 1 - knob 0-9: no hats in the groove (and Offbeat Hats cannot bring them back) */
    int knobsLow[] = { 0, 1, 5, 9 }, quiet = 0;
    for (int s = 0; s < 32; s++) for (int k = 0; k < 4; k++) for (int oh = 0; oh < 2; oh++) {
        void *mi = mk(st[s], knobsLow[k], oh, "Off"); run(mi, 6); int hats = 0; for (int i = 0; i < nev; i++) hats += is_hat(ev[i].note);
        CHECK(hats == 0, "%s knob %d offhats %d: %d hat notes outside fills", st[s], knobsLow[k], oh, hats); quiet++; M->destroy_instance(mi);
    }
    printf("knob 0-9: %d runs (32 grooves x 4 knob values x Offbeat Hats on / off), no hat outside fills\n", quiet);

    /* 2 - knob 10-19: quarter-note hats only */
    int knobsQ[] = { 10, 14, 19 }, qruns = 0;
    for (int s = 0; s < 32; s++) for (int k = 0; k < 3; k++) {
        void *mi = mk(st[s], knobsQ[k], 0, "Off"); run(mi, 6); int ch = 0, off = 0, other = 0;
        for (int i = 0; i < nev; i++) { int n = ev[i].note; if (n == 40) { ch++; if (step_of(ev[i].stamp) % 4) off++; } else if (n == 41 || n == 47) other++; }
        CHECK(ch >= 6 * 4 - 2 && off == 0 && other == 0, "%s knob %d: %d closed hats, %d off the quarter steps, %d other hats", st[s], knobsQ[k], ch, off, other); qruns++; M->destroy_instance(mi);
    }
    printf("knob 10-19: %d runs, closed hats on every quarter step and nowhere else\n", qruns);

    /* 3 - knob 20 and up: 8th-note hats */
    int knobsN[] = { 20, 25, 28, 29, 40, 56 }, nruns = 0;
    for (int s = 0; s < 32; s++) for (int k = 0; k < 6; k++) {
        void *mi = mk(st[s], knobsN[k], 0, "Off"); run(mi, 6); int perBar[6] = { 0 }, odd = 0, other = 0;
        for (int i = 0; i < nev; i++) { int n = ev[i].note; if (n == 40) { if (step_of(ev[i].stamp) & 1) odd++; else if (bar_of(ev[i].stamp) < 6) perBar[bar_of(ev[i].stamp)]++; } else if (n == 41 || n == 47) other++; }
        int full = 1; for (int b = 0; b < 6; b++) if (perBar[b] != 8) full = 0;
        CHECK(full && odd == 0 && other == 0, "%s knob %d: hats per bar %d %d %d %d %d %d (want 8), %d on odd steps, %d other hats", st[s], knobsN[k], perBar[0], perBar[1], perBar[2], perBar[3], perBar[4], perBar[5], odd, other); nruns++; M->destroy_instance(mi);
    }
    printf("knob 20 and up: %d runs, 8th-note hats on every even step of every bar\n", nruns);

    /* 4 - fills: below 10 a fill keeps half its toms (the last one always stays); drops too */
    const char *FILLS[20] = { "Classic Drop", "Hex Cascade", "Speedboat Wake", "Snare Riser", "Laser Drop", "Sunset Triplets", "Neon Pulse Roll", "Mountain Thunder", "Vice Slam", "Mall Echo",
        "MN Dark Syncopate", "MN Kick Climb", "MN Backbeat Drag", "MN Snare Run", "MN Kick Rush", "MN Neon Scatter", "MN Thunder Roll", "MN Flam Pickup", "MN Mall Skip", "MN Tape Flutter" };
    const char *LEN[3] = { "1 Beat", "2 Beats", "Full Bar" }; int knobsF[] = { 0, 4, 9 }, fruns = 0, tomFills = 0, removed = 0;
    for (int f = 0; f < 20; f++) for (int L = 0; L < 3; L++) for (int k = 0; k < 3; k++) {
        int cnt[2] = { 0, 0 }; long lastStamp[2] = { -1, -1 }; int lastNote[2] = { 0, 0 };
        for (int w = 0; w < 2; w++) {
            void *mi = mk("Retro Heart", w ? 10 : knobsF[k], 0, "Every 2 Bars"); M->set_param(mi, "filltype", FILLS[f]); M->set_param(mi, "filllen", LEN[L]); run(mi, 2);
            for (int i = 0; i < nev; i++) if (bar_of(ev[i].stamp) == 1 && is_tom(ev[i].note)) { cnt[w]++; lastStamp[w] = ev[i].stamp; lastNote[w] = ev[i].note; }
            M->destroy_instance(mi);
        }
        int want = cnt[1] - cnt[1] / 2;                     /* half of them removed (rounded down), the last one kept */
        CHECK(cnt[0] == want, "fill %s %s knob %d: %d toms (knob 10 plays %d, want %d)", FILLS[f], LEN[L], knobsF[k], cnt[0], cnt[1], want);
        CHECK(cnt[1] == 0 || (lastStamp[0] == lastStamp[1] && lastNote[0] == lastNote[1]), "fill %s %s knob %d: the landing tom moved", FILLS[f], LEN[L], knobsF[k]);
        if (cnt[0]) CHECK(lastNote[0] == 45 || lastNote[0] == 42, "fill %s %s knob %d: ends on tom %d (want floor / low)", FILLS[f], LEN[L], knobsF[k], lastNote[0]);
        if (cnt[1] > 1) tomFills++;
        removed += cnt[1] - cnt[0]; fruns++;
    }
    printf("fills: %d runs (20 fills x 3 lengths x knob 0 / 4 / 9): exactly half the toms removed, landing tom kept (%d of the 60 fill / length combinations have toms; %d toms removed in all)\n", fruns, tomFills / 3, removed);
    { int cnt[2] = { 0, 0 };
      for (int w = 0; w < 2; w++) {
          void *mi = mk("Retro Heart", w ? 10 : 3, 0, "Off"); M->set_param(mi, "dropevery", "4 Bars"); M->set_param(mi, "droptype", "Tom Avalanche"); run(mi, 4);
          for (int i = 0; i < nev; i++) if (bar_of(ev[i].stamp) == 3 && is_tom(ev[i].note)) cnt[w]++;
          M->destroy_instance(mi);
      }
      CHECK(cnt[1] > 4 && cnt[0] == cnt[1] - cnt[1] / 2, "Tom Avalanche drop: knob 3 plays %d toms, knob 10 plays %d (want half)", cnt[0], cnt[1]);
      printf("drop (Tom Avalanche): knob 10 plays %d toms, knob 3 plays %d\n", cnt[1], cnt[0]); }

    /* 5 - an MN fill at the very bottom still ticks (no silent bar): the soft hat tick is part of the fill */
    { void *mi = mk("Retro Heart", 0, 0, "Every 2 Bars"); M->set_param(mi, "filltype", "MN Kick Climb"); M->set_param(mi, "filllen", "Full Bar"); run(mi, 2);
      int inFill = 0, all = 0; for (int i = 0; i < nev; i++) { if (bar_of(ev[i].stamp) == 1) inFill++; all++; }
      CHECK(bar_of(1) == 0 && inFill >= 6, "MN fill at knob 0: only %d notes in the fill bar", inFill); printf("MN fill at knob 0: %d notes in the fill bar (hats only)\n", inFill); M->destroy_instance(mi); }

    printf("%s: %d checks, %d failures\n", bad ? "V1.4.1 TESTS FAILED" : "V1.4.1 TESTS PASSED", checks, bad);
    return bad != 0;
}
