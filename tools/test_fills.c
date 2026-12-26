/* fill check (usage: test_fills pc.so): every fill x every length x normal / half time, at 120 BPM.
 * In the fill bar it checks: the fill plays (toms / snares / zaps inside the fill window), nothing hangs (every note-on gets its
 * note-off), the last hit of the fill lands in the final 16th-ish of the bar, the fill ends LOW (floor or low tom / kick,
 * never a high tom as the last tom), and the crash comes on the next downbeat. Also prints a one-line note map of each full-bar fill. */
#include <stdio.h>
#include <string.h>
#include <dlfcn.h>
#include "../common/schwung_api.h"
static midi_fx_api_v1_t *M;
static const char *FILLS[] = { "Classic Drop", "Hex Cascade", "Speedboat Wake", "Snare Riser", "Laser Drop",
                               "Sunset Triplets", "Neon Pulse Roll", "Mountain Thunder", "Vice Slam", "Mall Echo",
                               "MN Dark Syncopate", "MN Kick Climb", "MN Backbeat Drag", "MN Snare Run", "MN Kick Rush", "MN Neon Scatter", "MN Thunder Roll", "MN Flam Pickup", "MN Mall Skip", "MN Tape Flutter" };
int main(int argc, char **argv) {
    (void)argc; void *h = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL); M = ((midi_fx_api_v1_t *(*)(const void *))dlsym(h, "move_midi_fx_init"))(NULL);
    const char *LEN[] = { "1 Beat", "2 Beats", "Full Bar" };
    int bad = 0, runs = 0;
    for (int f = 0; f < 20; f++) for (int L = 0; L < 3; L++) for (int half = 0; half < 2; half++) {
        void *mi = M->create_instance(".", "{}"); uint8_t om[64][3]; int ol[64];
        M->set_param(mi, "style", "Retro Heart"); M->set_param(mi, "filltype", FILLS[f]); M->set_param(mi, "filllen", LEN[L]);
        M->set_param(mi, "autofill", "Every 2 Bars"); M->set_param(mi, "humanize", "0"); M->set_param(mi, "halftime", half ? "On" : "Off");
        M->set_param(mi, "swell", "Off");
        uint8_t b = 0xFA; M->process_midi(mi, &b, 1, om, ol, 64);
        double bpm = 120, clk = 44100.0 * 60 / bpm / 24, nc = 0;
        long bar = (long)(clk * 24 * 4 * (half ? 2 : 1));
        long fillStart = bar + bar - (L == 0 ? bar / 4 : L == 1 ? bar / 2 : bar);
        int fillNotes = 0, lastTom = -1, open[128] = { 0 }, crashNext = 0; long lastHit = -1; char map[200] = ""; int ml = 0;
        for (long pos = 0; pos < bar * 2 + bar / 8; pos += 64) {
            while (nc < pos + 64) { uint8_t c = 0xF8; M->process_midi(mi, &c, 1, om, ol, 64); nc += clk; }
            int k = M->tick(mi, 64, 44100, om, ol, 64);
            for (int i = 0; i < k; i++) {
                int st = om[i][0] & 0xF0, n = om[i][1];
                if (st == 0x90 && om[i][2]) {
                    open[n]++;
                    if (pos >= fillStart - 64 && pos < 2 * bar - 64) {
                        int fillVoice = (n >= 42 && n <= 45) || n == 37 || n == 38 || n == 50 || n == 48;
                        if (fillVoice) { fillNotes++; lastHit = pos; if (n >= 42 && n <= 45) lastTom = n; }
                        if (L == 2 && half == 0 && ml < 190) { const char *nm = n == 36 ? "K" : n == 37 ? "S" : n == 38 ? "C" : n == 42 ? "l" : n == 43 ? "m" : n == 44 ? "h" : n == 45 ? "F" : n == 50 ? "z" : n == 48 ? "g" : 0; if (nm) ml += snprintf(map + ml, sizeof map - ml, "%s", nm); }
                    }
                    if (n == 49 && pos >= 2 * bar - 64 && pos < 2 * bar + 2048) crashNext = 1;
                } else if (st == 0x80 || (st == 0x90 && !om[i][2])) { if (open[n] > 0) open[n]--; }
            }
        }
        /* let the last note-offs out */
        for (int t = 0; t < 40; t++) { int k = M->tick(mi, 64, 44100, om, ol, 64); for (int i = 0; i < k; i++) if ((om[i][0] & 0xF0) == 0x80 && open[om[i][1]] > 0) open[om[i][1]]--; }
        int hung = 0; for (int n = 0; n < 128; n++) hung += open[n];
        double landFrac = lastHit < 0 ? 0 : (double)(lastHit - (2 * bar - bar / 4)) / (bar / 4);   /* where in the last beat the last hit is (0..1) */
        int ok = fillNotes >= 3 && !hung && landFrac >= 0.45 && (lastTom == -1 || lastTom == 45 || lastTom == 42) && crashNext;
        runs++;
        if (!ok) { bad++; printf("FAIL %-16s %-8s %s: notes %d hung %d land %.2f lastTom %d crash %d\n", FILLS[f], LEN[L], half ? "half" : "norm", fillNotes, hung, landFrac, lastTom, crashNext); }
        if (L == 2 && half == 0) printf("  %-16s %s\n", FILLS[f], map);
        M->destroy_instance(mi);
    }
    printf("fills: %d of %d runs ok\n", runs - bad, runs);
    return bad != 0;
}
