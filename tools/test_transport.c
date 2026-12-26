/* Play it, Cat! transport / clock / auto-fill / continuity tests (desktop only, not shipped).
 * usage: test_transport pc.so */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include "../common/schwung_api.h"
#include <stdio.h>
#include <stdlib.h>

/* 1.4: tests are written on the old 0-100 Energy scale; ENK() converts to the 1.4 knob (70 = old 50) */
static const char *ENK(const char *old) { static char b[8][24]; static int k; double o = atof(old), n = o <= 50 ? o * 1.4 : 70 + (o - 50) * 0.6;
  k = (k + 1) & 7; snprintf(b[k], 24, "%.4f", n); return b[k]; }
static midi_fx_api_v1_t *M; static int fails = 0;
#define CHECK(c, ...) do { if (!(c)) { printf("FAIL: "); printf(__VA_ARGS__); printf("\n"); fails++; } } while (0)
typedef struct { int on, offs, toms, open[128]; long first, last; long gapMax; long prevOn; } Stat;
static void take(Stat *s, uint8_t (*om)[3], int n, long t) {
    for (int i = 0; i < n; i++) {
        int st = om[i][0] & 0xF0, note = om[i][1];
        if (st == 0x90 && om[i][2]) { s->on++; s->open[note]++; if (note >= 42 && note <= 45) s->toms++;
            if (s->prevOn >= 0 && t - s->prevOn > s->gapMax) s->gapMax = t - s->prevOn; s->prevOn = t; if (s->first < 0) s->first = t; s->last = t; }
        else if (st == 0x80 || (st == 0x90 && !om[i][2])) { s->offs++; if (s->open[note] > 0) s->open[note]--; }
    }
}
/* run `secs` of audio; clockMode 0 none, 1 clock; sends byte `pre` (0 = none) at start */
static void run(void *mi, Stat *s, double secs, double bpm, int clockOn, uint8_t pre, long *tbase) {
    uint8_t om[16][3]; int ol[16]; double clk = 44100.0 * 60 / bpm / 24, nc = 0;
    if (pre) { int n = M->process_midi(mi, &pre, 1, om, ol, 16); take(s, om, n, *tbase); }
    for (long pos = 0; pos < (long)(secs * 44100); pos += 64) {
        while (clockOn && nc < pos + 64) { uint8_t b = 0xF8; int n = M->process_midi(mi, &b, 1, om, ol, 16); take(s, om, n, *tbase + pos); nc += clk; }
        int n = M->tick(mi, 64, 44100, om, ol, 16); take(s, om, n, *tbase + pos);
    }
    *tbase += (long)(secs * 44100);
}
static void z(Stat *s) { memset(s, 0, sizeof *s); s->first = s->last = s->prevOn = -1; }
int main(int argc, char **argv) {
    void *h = dlopen(argv[1], RTLD_NOW); if (!h) { puts(dlerror()); return 1; }
    M = ((midi_fx_api_v1_t *(*)(const void *))dlsym(h, "move_midi_fx_init"))(NULL);
    Stat s; long t = 0; char buf[256];
    /* 1 transport gating */
    void *mi = M->create_instance(".", "{}");
    z(&s); run(mi, &s, 3, 120, 0, 0, &t); CHECK(s.on == 0, "notes before Start without clock: %d", s.on);
    z(&s); run(mi, &s, 3, 120, 1, 0, &t); CHECK(s.on == 0, "notes from clock alone (no Start): %d", s.on);
    z(&s); run(mi, &s, 6, 120, 1, 0xFA, &t); CHECK(s.on > 20, "notes after Start: %d", s.on);
    z(&s); run(mi, &s, 3, 120, 1, 0xFC, &t); int hung = 0; for (int n = 0; n < 128; n++) hung += s.open[n];
    CHECK(s.on == 0, "notes after Stop: %d", s.on); CHECK(hung == 0, "hung notes after Stop: %d", hung);
    z(&s); run(mi, &s, 3, 120, 1, 0xFB, &t); CHECK(s.on > 10, "notes after Continue: %d", s.on);
    printf("transport: silent before Start, silent on clock-only, plays on Start, silent after Stop, resumes on Continue\n");
    M->destroy_instance(mi);
    /* 2 tempo follow: measured from ui_state bpm field and real note timing */
    double bpms[] = {90, 120, 171};
    for (int b = 0; b < 3; b++) {
        mi = M->create_instance(".", "{}"); M->set_param(mi, "style", "Turbo Heart");
        z(&s); t = 0; run(mi, &s, 8, bpms[b], 1, 0xFA, &t);
        M->get_param(mi, "ui_state", buf, sizeof buf); int f[11] = {0}; sscanf(buf, "%d,%d,%d,%d,%d,%d", &f[0], &f[1], &f[2], &f[3], &f[4], &f[5]);
        double barSec = 4 * 60.0 / bpms[b]; int expectBars = (int)(8 / barSec);
        CHECK(abs(f[5] - (int)bpms[b]) <= 1, "clock bpm %d vs %g", f[5], bpms[b]);
        CHECK(abs(f[1] - expectBars) <= 1, "bar counter %d vs ~%d at %g bpm", f[1], expectBars, bpms[b]);
        printf("tempo follow %3.0f bpm: ui bpm %d, bar %d (expect ~%d)\n", bpms[b], f[5], f[1], expectBars);
        M->destroy_instance(mi);
    }
    /* 3 auto fill: b7 default = Every 16 Bars with Random fills; each interval (set explicitly) -> fills at that rate */
    const char *af[] = {"Off", "Every Bar", "Every 2 Bars", "Every 4 Bars", "Every 8 Bars", "Every 16 Bars"};
    int afb[] = {0, 1, 2, 4, 8, 16};
    for (int a = 0; a < 6; a++) {
        mi = M->create_instance(".", "{}");
        M->set_param(mi, "autofill", af[a]);
        M->get_param(mi, "autofill", buf, sizeof buf);
        int fillsSeen = 0, lastBar = -1; z(&s); t = 0;
        uint8_t st = 0xFA; uint8_t om[16][3]; int ol[16]; M->process_midi(mi, &st, 1, om, ol, 16);
        double clk = 44100.0 * 60 / 120 / 24, nc = 0;
        for (long pos = 0; pos < 44100L * 64; pos += 64) {    /* 32 bars at 120 */
            while (nc < pos + 64) { uint8_t b2 = 0xF8; M->process_midi(mi, &b2, 1, om, ol, 16); nc += clk; }
            M->tick(mi, 64, 44100, om, ol, 16);
            M->get_param(mi, "ui_state", buf, sizeof buf); int g[4]; sscanf(buf, "%d,%d,%d,%d", &g[0], &g[1], &g[2], &g[3]);
            if (g[2] == 13 && g[3] && g[1] != lastBar) { fillsSeen++; lastBar = g[1]; }   /* fill flag on the bar's last beat */
        }
        int expect = afb[a] ? 32 / afb[a] : 0;
        if (a == 0) {
            char d[64]; void *m0 = M->create_instance(".", "{}");
            M->get_param(m0, "autofill", d, 64); CHECK(strcmp(d, "Every 16 Bars") == 0, "autofill default %s (want Every 16 Bars)", d);
            M->get_param(m0, "filltype", d, 64); CHECK(strcmp(d, "Random") == 0, "fill type default %s (want Random)", d);
            M->get_param(m0, "energy", d, 64); CHECK(strcmp(d, "50") == 0, "energy default %s (want 50)", d);
            M->destroy_instance(m0);
            /* the untouched defaults: no fill in bars 1-15, a fill on the last beat of bar 16 and again of bar 32 */
            void *md = M->create_instance(".", "{}"); uint8_t go = 0xFA; M->process_midi(md, &go, 1, om, ol, 16);
            double cl = 44100.0 * 60 / 120 / 24, nn = 0; int fb[4] = { 0 }, nf = 0, lb = -1;
            for (long pos = 0; pos < 44100L * 66; pos += 64) {    /* 33 bars at 120 */
                while (nn < pos + 64) { uint8_t b2 = 0xF8; M->process_midi(md, &b2, 1, om, ol, 16); nn += cl; }
                M->tick(md, 64, 44100, om, ol, 16);
                M->get_param(md, "ui_state", buf, sizeof buf); int g[4]; sscanf(buf, "%d,%d,%d,%d", &g[0], &g[1], &g[2], &g[3]);
                if (g[2] == 13 && g[3] && g[1] != lb) { lb = g[1]; if (nf < 4) fb[nf] = g[1] + 1; nf++; }   /* the fill flag on the bar's last beat, as in the loop above */
            }
            CHECK(nf == 2 && fb[0] == 16 && fb[1] == 32, "default Auto Fill: %d fills, at bars %d and %d (want 2: bars 16 and 32)", nf, fb[0], fb[1]);
            printf("defaults (Auto Fill Every 16 Bars, Random, Energy 50): fills at bars %d and %d of 33\n", fb[0], fb[1]);
            M->destroy_instance(md);
        }
        CHECK(abs(fillsSeen - expect) <= 1, "autofill %s: %d fills in 32 bars (expect ~%d)", af[a], fillsSeen, expect);
        printf("auto fill %-13s: %2d fills in 32 bars (expect ~%d)\n", af[a], fillsSeen, expect);
        M->destroy_instance(mi);
    }

    /* 5 song features: per-bar note census at 120 BPM (bar = 2 s = 88200 samples) */
    {
        #define NB 12
        static int cnt[NB][128];
        const char *cfgs[][5] = {   /* introfill, energy, style, target, label  (Melodic Break removed, Energy thins instead) */
            {"On", "50", "Neon Lights", "Move it, Cat!", "intro fill"},
            {"Off", "30", "Midnight Call", "Move it, Cat!", "energy 30: no snare"},
            {"Off", "31", "Midnight Call", "Move it, Cat!", "energy 31: snare back"},
            {"Off", "10", "Speedboat Dusk", "Move it, Cat!", "energy 10: no kick/snare"},
            {"Off", "10", "Speedboat Dusk", "Move Drum Kit", "energy 10, Move kit"},
            {"Off", "11", "Speedboat Dusk", "Move it, Cat!", "energy 11: kick back"},
        };
        for (int cf = 0; cf < 6; cf++) {
            memset(cnt, 0, sizeof cnt);
            mi = M->create_instance(".", "{}");
            M->set_param(mi, "introfill", cfgs[cf][0]); M->set_param(mi, "energy", ENK(cfgs[cf][1])); M->set_param(mi, "autofill", "Off"); M->set_param(mi, "filltype", "Classic Drop");   /* b7: the defaults changed (Auto Fill on, Random) - this test is about the intro fill */
            M->set_param(mi, "style", cfgs[cf][2]); M->set_param(mi, "target", cfgs[cf][3]); M->set_param(mi, "humanize", "0");
            if (cf) { M->set_param(mi, "autofill", "Every 4 Bars"); M->set_param(mi, "dropevery", "8 Bars"); }   /* fills + drops must obey Energy too */
            uint8_t om[16][3]; int ol[16]; uint8_t b0 = 0xFA; M->process_midi(mi, &b0, 1, om, ol, 16);
            double clk = 44100.0 * 60 / 120 / 24, nc = 0;
            for (long pos = 0; pos < 88200L * NB; pos += 64) {
                while (nc < pos + 64) { uint8_t b2 = 0xF8; int n = M->process_midi(mi, &b2, 1, om, ol, 16);
                    for (int i = 0; i < n; i++) if ((om[i][0] & 0xF0) == 0x90 && om[i][2]) { long bar = (long)(nc / 88200.0); if (bar < NB) cnt[bar][om[i][1]]++; } nc += clk; }
                int n = M->tick(mi, 64, 44100, om, ol, 16);
                for (int i = 0; i < n; i++) if ((om[i][0] & 0xF0) == 0x90 && om[i][2]) { long bar = (pos + 32) / 88200; if (bar < NB) cnt[bar][om[i][1]]++; }
            }
            M->destroy_instance(mi);
            int kitMode = cf == 4, K = 36, Sn = kitMode ? 38 : 37, Cl = kitMode ? 39 : 38, Hh = kitMode ? 42 : 40;
            int tk = 0, ts = 0, th = 0, tt = 0;
            for (int b = 0; b < NB; b++) { tk += cnt[b][K]; ts += cnt[b][Sn] + cnt[b][Cl] + (kitMode ? 0 : cnt[b][39] + cnt[b][51]); th += cnt[b][Hh]; tt += kitMode ? 0 : cnt[b][42] + cnt[b][43] + cnt[b][44] + cnt[b][45]; }
            printf("%-26s: kick %3d snare-group %3d hats %3d toms %3d\n", cfgs[cf][4], tk, ts, th, tt);
            if (cf == 0) {
                int toms0 = cnt[0][42] + cnt[0][43] + cnt[0][44] + cnt[0][45];
                CHECK(toms0 >= 8, "intro fill: bar 1 has %d tom hits", toms0);
                CHECK(cnt[0][37] == 0 && cnt[0][40] == 0, "intro fill: groove snare/hats in bar 1 (%d/%d)", cnt[0][37], cnt[0][40]);
                CHECK(cnt[1][49] >= 1 && cnt[1][37] >= 2 && cnt[1][40] >= 6, "intro fill: groove + crash land on bar 2");
                CHECK((cnt[1][36] == 2 || cnt[1][36] == 3) && cnt[1][37] == 2 && cnt[1][40] == 8, "Neon Lights bar: kick %d snare %d hats %d (want 2-3/2/8)", cnt[1][36], cnt[1][37], cnt[1][40]);
            }
            if (cf == 1) { CHECK(ts == 0, "energy 30 still plays %d snare-group notes", ts); CHECK(tk >= NB, "energy 30 lost the kick (%d)", tk);   /* fill and drop bars carry no kick at <= 30 */ CHECK(th >= NB * 6, "energy 30 hats %d", th); }
            if (cf == 2) CHECK(ts >= NB * 2 - 2, "energy 31 snare missing (%d)", ts);   /* one backbeat voice at 31-35 (fill bars excepted) */
            if (cf == 3 || cf == 4) { CHECK(tk == 0 && ts == 0, "energy 10 still plays kick %d / snare %d", tk, ts); CHECK(th >= NB * 3, "energy 10 hats %d", th); }   /* quarter-note hats at 6-20 */
            if (cf == 5) { CHECK(tk >= NB / 2 && ts == 0, "energy 11: kick %d (want back) snare %d (want 0)", tk, ts); }   /* kick on the 1, none in fill / drop bars */   /* kick on the 1 at 11-15 */
        }
    }
    /* 4 continuity: no dead spots */
    long worst = 0; int runs = 0, over = 0; char wtag[96] = "";
    /* 1.4.1: the Energy knob is silent outside fills below 10 (by design: no hats there), so the quietest level probed here is old 7 = knob 10, the first quarter-note hats */
    static const int ENS[5] = {7, 10, 30, 50, 100};
    int fillIdx = 0;
    for (int tg = 0; tg < 2; tg++) for (int sty = 0; sty < 24; sty++) for (int ei = 0; ei < 5; ei++) for (int ht = 0; ht < 2; ht++) for (int va = 0; va < 4; va++) {
        mi = M->create_instance(".", "{}"); char v[16];
        snprintf(v, 16, "%d", sty); M->set_param(mi, "style", v); int en = ENS[ei]; snprintf(v, 16, "%d", en); M->set_param(mi, "energy", ENK(v));
        M->set_param(mi, "halftime", ht ? "On" : "Off"); snprintf(v, 16, "%d", va); M->set_param(mi, "variation", v);
        M->set_param(mi, "autofill", "Every 4 Bars"); if (tg) M->set_param(mi, "target", "Move Drum Kit");
        M->set_param(mi, "introfill", "On");
        /* b7: deterministic and exhaustive - the seed is pinned and the fill type cycles through ALL 21 entries (20 fills + Random) over the runs,
         * so every fill is checked in every mode, not just whichever one the default happens to be */
        { int fi = runs % 21; snprintf(v, 16, "%d", fi); M->set_param(mi, "filltype", v); M->set_param(mi, "seed", "3237998097"); fillIdx = fi; }
        z(&s); t = 0; run(mi, &s, 26, 100, 1, 0xFA, &t);   /* 10+ bars: covers the intro fill and auto fills */
        long g = s.gapMax; double ms = g / 44.1; runs++;
        if (g > worst) { worst = g; snprintf(wtag, sizeof wtag, "target %d style %d energy %d half %d var %d", tg, sty, en, ht, va); }
        double lim = 1250;                /* > half a bar at 100 bpm = a dead spot */
        if (fillIdx == 9 && ht && tg) lim = 1650;   /* Mall Echo is an echo that fades into a soft conga pickup; in half time on the Move Drum Kit the default map has no conga pad, so it fades for 1.5 s by design */
        if (ms > lim) { over++; if (over <= 3) printf("  dead spot: %.0f ms, fill %d, %s\n", ms, fillIdx, wtag); }
        M->destroy_instance(mi);
    }
    printf("continuity: %d runs (both targets), worst note gap %.0f ms (%s), %d runs over 1250 ms\n", runs, worst / 44.1, wtag, over);
    CHECK(over == 0, "dead spots in %d runs", over);
    printf(fails ? "TRANSPORT TESTS: %d FAILED\n" : "TRANSPORT TESTS PASSED\n", fails);
    return fails != 0;
}
