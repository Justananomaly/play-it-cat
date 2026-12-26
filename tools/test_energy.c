/* Energy test (usage: test_energy pc.so [verbose-style])
 *  - 10 and below: never a kick; 30 and below: never a snare / clap / rim / snap (also during fills)
 *  - every Energy value 6..100 sounds clearly different from the value 5 below it: different notes, one instrument >= 6% louder, or >= 5% louder overall
 *  - the number of notes never goes DOWN as Energy goes up from 11 (within 10%: at 41-46 the plain hat pulse hands over to the groove's own hats), and 100 plays clearly more than 50
 * Runs 8 bars per value at 110 BPM with Humanize 0 so the result is exact. */
#include <stdio.h>
#include <string.h>
#include <dlfcn.h>
#include "../common/schwung_api.h"
#include <stdio.h>
#include <stdlib.h>

/* 1.4: tests are written on the old 0-100 Energy scale; ENK() converts to the 1.4 knob (70 = old 50) */
static const char *ENK(const char *old) { static char b[8][24]; static int k; double o = atof(old), n = o <= 50 ? o * 1.4 : 70 + (o - 50) * 0.6;
  k = (k + 1) & 7; snprintf(b[k], 24, "%.4f", n); return b[k]; }
static midi_fx_api_v1_t *M;
typedef struct { int n[64]; long vel[64]; int total; long vsum; } Rec;
static void run(const char *style, int energy, const char *autofill, Rec *r) {
    memset(r, 0, sizeof *r);
    void *mi = M->create_instance(".", "{}"); uint8_t om[64][3]; int ol[64]; char ev[8];
    snprintf(ev, sizeof ev, "%d", energy);
    M->set_param(mi, "style", style); M->set_param(mi, "energy", ENK(ev)); M->set_param(mi, "humanize", "0");
    M->set_param(mi, "autofill", autofill); M->set_param(mi, "swell", "Off");
    uint8_t b = 0xFA; M->process_midi(mi, &b, 1, om, ol, 64);
    double clk = 44100.0 * 60 / 110 / 24, nc = 0; long end = (long)(clk * 24 * 4 * 8);
    for (long pos = 0; pos < end; pos += 64) {
        while (nc < pos + 64) { uint8_t c = 0xF8; M->process_midi(mi, &c, 1, om, ol, 64); nc += clk; }
        int k = M->tick(mi, 64, 44100, om, ol, 64);
        for (int i = 0; i < k; i++) if ((om[i][0] & 0xF0) == 0x90 && om[i][2] > 0) { int nn = om[i][1] & 63; r->n[nn]++; r->vel[nn] += om[i][2]; r->total++; r->vsum += om[i][2]; }
    }
    M->destroy_instance(mi);
}
int main(int argc, char **argv) {
    void *h = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL); M = ((midi_fx_api_v1_t *(*)(const void *))dlsym(h, "move_midi_fx_init"))(NULL);
    /* the style names come from the module itself (b7): the old hand-typed table had 24 names and a stale "Turbo Heart", so the 8 newest grooves
     * (all of the MN ones) were read past the end of the array and never really tested */
    static char nm[32][48]; const char *st[32];
    for (int i = 0; i < 32; i++) { void *q = M->create_instance(".", "{}"); char idx[8]; snprintf(idx, 8, "%d", i); M->set_param(q, "style", idx); M->get_param(q, "style", nm[i], 48); st[i] = nm[i]; M->destroy_instance(q); }
    for (int i = 0; i < 32; i++) for (int j = i + 1; j < 32; j++) if (!strcmp(st[i], st[j])) { printf("FAIL style names %d and %d are the same: %s\n", i, j, st[i]); return 1; }
    int bad = 0, checks = 0;
    for (int s = 0; s < 32; s++) {
        static Rec hist[101]; Rec cur; int lastTotal = 0;
        for (int e = 1; e <= 100; e++) {
            run(st[s], e, "Every 2 Bars", &cur);                  /* with fills: the thresholds must hold inside fills too */
            checks++;
            if (e <= 10 && cur.n[36 - 0]) { bad++; printf("FAIL %s e=%d kick played\n", st[s], e); }
            if (e <= 30 && (cur.n[37] || cur.n[38] || cur.n[39] || cur.n[51])) { bad++; printf("FAIL %s e=%d snare group played\n", st[s], e); }
            run(st[s], e, "Off", &cur);
            hist[e] = cur;
            if (e > 5) {
                Rec *p5 = &hist[e - 5];
                int notesDiffer = memcmp(cur.n, p5->n, sizeof cur.n) != 0;
                for (int q = 0; q < 64 && !notesDiffer; q++)          /* ... or one instrument is >= 6% louder */
                    if (cur.n[q] && cur.vel[q] >= p5->vel[q] * 1.06) notesDiffer = 1;
                double va = p5->total ? (double)p5->vsum / p5->total : 0, vb = cur.total ? (double)cur.vsum / cur.total : 0;
                if (!notesDiffer && vb < va * 1.05) { bad++; printf("FAIL %s e=%d not clearly different from e=%d (vel %.1f vs %.1f)\n", st[s], e, e - 5, vb, va); }
            }
            if (e > 11 && cur.total < lastTotal - 2 - lastTotal / 10) { bad++; printf("FAIL %s e=%d plays fewer notes (%d) than e=%d (%d)\n", st[s], e, cur.total, e - 1, lastTotal); }
            if (e == 11 && !cur.n[36]) { bad++; printf("FAIL %s e=11 no kick\n", st[s]); }
            if (e == 31 && !(cur.n[37] || cur.n[38] || cur.n[39] || cur.n[51])) { bad++; printf("FAIL %s e=31 no snare\n", st[s]); }
            if (argc > 2 && !strcmp(argv[2], st[s]) && (e % 5 == 0 || e == 1 || e == 11 || e == 31 || e == 51 || e == 57 || e == 66 || e == 88 || e == 96))
                printf("  %-14s e=%3d notes/8 bars %4d  avg vel %5.1f  kick %3d snare+ %3d hats %3d perc %3d\n", st[s], e, cur.total, cur.total ? (double)cur.vsum / cur.total : 0,
                       cur.n[36], cur.n[37] + cur.n[38] + cur.n[39] + cur.n[51], cur.n[40] + cur.n[41] + cur.n[47], cur.total - cur.n[36] - cur.n[37] - cur.n[38] - cur.n[39] - cur.n[51] - cur.n[40] - cur.n[41] - cur.n[47]);
            lastTotal = cur.total;
        }
        Rec a, b; run(st[s], 50, "Off", &a); run(st[s], 100, "Off", &b);
        printf("  %-14s notes per 8 bars: e=1 %3d  e=30 %3d  e=50 %3d  e=100 %3d   avg vel e=50 %.0f  e=100 %.0f\n", st[s], hist[1].total, hist[30].total, a.total, b.total,
               a.total ? (double)a.vsum / a.total : 0, b.total ? (double)b.vsum / b.total : 0);
        if (b.total < a.total * 1.15) { bad++; printf("FAIL %s 100 (%d notes) is not clearly busier than 50 (%d)\n", st[s], b.total, a.total); }
    }
    printf("energy: %d styles x 100 values, %d failures\n", 32, bad);
    (void)checks; return bad != 0;
}
