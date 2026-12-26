/* 1.4 checks (usage: test_v14 pc.so):
 *  1. Stutter Gate is gone: the Fill Type list has 11 fills + Random (1.4 MN: 21 + Random) and "Stutter Gate" is not accepted.
 *  2. Snare Riser is on the grid: across every fill length, normal / half time and several grooves, every kick in the fill
 *     window starts exactly on a 16th step (no swing, no humanize), the landing kick is on the last 16th of the bar, and
 *     no kick ever falls between beats except that landing.
 *  3. Saved sets: an old (v14) set with Stutter Gate loads Snare Riser; later fills move up one slot; Random stays Random.
 *  4. Ext Knob removed in b4: CC 71-78 pass through; old saved sets with knob keys still load.
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <dlfcn.h>
#include "../common/schwung_api.h"
static midi_fx_api_v1_t *M; static int bad = 0;
#define CHECK(c, ...) do { if (!(c)) { bad++; printf("FAIL " __VA_ARGS__); printf("\n"); } } while (0)
static void get(void *mi, const char *k, char *b) { M->get_param(mi, k, b, 256); }
int main(int argc, char **argv) {
    (void)argc; void *h = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL); M = ((midi_fx_api_v1_t *(*)(const void *))dlsym(h, "move_midi_fx_init"))(NULL);
    char b[256]; uint8_t om[64][3]; int ol[64];
    /* 1 */
    { void *mi = M->create_instance(".", "{}");
      M->set_param(mi, "filltype", "Snare Riser"); M->set_param(mi, "filltype", "Stutter Gate"); get(mi, "filltype", b); CHECK(strcmp(b, "Snare Riser") == 0, "Stutter Gate still accepted (%s)", b);   /* an unknown name is ignored: the value stays */
      M->set_param(mi, "filltype", "Random"); get(mi, "filltype", b); CHECK(strcmp(b, "Random") == 0, "Random");
      M->set_param(mi, "filltype", "9"); get(mi, "filltype", b); CHECK(strcmp(b, "Mall Echo") == 0, "slot 9 = Mall Echo (%s)", b);
      M->set_param(mi, "filltype", "20"); get(mi, "filltype", b); CHECK(strcmp(b, "Random") == 0, "slot 20 = Random (%s)", b);
      M->set_param(mi, "filltype", "10"); get(mi, "filltype", b); CHECK(strcmp(b, "MN Dark Syncopate") == 0, "slot 10 = MN Dark Syncopate (%s)", b);
    M->set_param(mi, "filltype", "Classic Drop"); M->set_param(mi, "filltype", "Drive Gate"); get(mi, "filltype", b); CHECK(strcmp(b, "Classic Drop") == 0, "Drive Gate is gone and is not accepted (%s)", b);
      M->set_param(mi, "state", "{\"_v\":15,\"filltype\":11}"); get(mi, "filltype", b); CHECK(strcmp(b, "Random") == 0, "1.4-beta Random -> %s", b);
      M->set_param(mi, "state", "{\"_v\":15,\"filltype\":10}"); get(mi, "filltype", b); CHECK(strcmp(b, "Mall Echo") == 0, "1.4-beta Mall Echo -> %s", b);
      M->destroy_instance(mi); }
    /* 2 */
    const char *LEN[] = { "1 Beat", "2 Beats", "Full Bar" }, *ST[] = { "Retro Heart", "Midnight Call", "Chrome Rush", "Lo-Fi Odyssey", "Velvet Vice" };
    int riserRuns = 0, kicksSeen = 0;
    for (int s = 0; s < 5; s++) for (int L = 0; L < 3; L++) for (int half = 0; half < 2; half++) {
        void *mi = M->create_instance(".", "{}");
        M->set_param(mi, "style", ST[s]); M->set_param(mi, "filltype", "Snare Riser"); M->set_param(mi, "filllen", LEN[L]);
        M->set_param(mi, "autofill", "Every 2 Bars"); M->set_param(mi, "humanize", "0"); M->set_param(mi, "swing", "0");
        M->set_param(mi, "halftime", half ? "On" : "Off"); M->set_param(mi, "swell", "Off"); M->set_param(mi, "density", "100");
        uint8_t st = 0xFA; M->process_midi(mi, &st, 1, om, ol, 64);
        double clk = 44100.0 * 60 / 120 / 24, nc = 0; long bar = (long)(clk * 96 * (half ? 2 : 1)), step = bar / 16;
        long fillStart = bar + bar - (L == 0 ? bar / 4 : L == 1 ? bar / 2 : bar);
        int landed = 0, snares = 0;
        for (long pos = 0; pos < 2 * bar; pos++) {           /* one sample at a time: exact note times */
            while (nc <= pos) { uint8_t c = 0xF8; M->process_midi(mi, &c, 1, om, ol, 64); nc += clk; }
            int k = M->tick(mi, 1, 44100, om, ol, 64);
            for (int i = 0; i < k; i++) if ((om[i][0] & 0xF0) == 0x90 && om[i][2]) {
                if (pos < fillStart - 2) continue;
                long rel = pos - bar; double s16 = (double)rel / step;
                long nearest = (long)(s16 + 0.5);
                int onGrid = labs(rel - (long)(nearest * (double)bar / 16)) <= 2;
                if (om[i][1] == 37) snares++;
                if (om[i][1] == 36) {
                    kicksSeen++;
                    CHECK(onGrid, "riser kick off the 16th grid: %s %s %s at 16th %.2f", ST[s], LEN[L], half ? "half" : "norm", s16);
                    int onBeat = onGrid && (nearest % 4) == 0;
                    if (onGrid && nearest == 15) landed = 1;
                    CHECK(onBeat || (onGrid && nearest == 15), "riser kick between beats: %s %s %s at 16th %.2f", ST[s], LEN[L], half ? "half" : "norm", s16);
                }
            }
        }
        CHECK(landed, "riser does not land on the last 16th: %s %s %s", ST[s], LEN[L], half ? "half" : "norm");
        CHECK(snares >= (L == 0 ? 5 : 8), "riser too few snares (%d): %s %s", snares, ST[s], LEN[L]);
        riserRuns++;
        M->destroy_instance(mi);
    }
    /* 3 */
    { void *mi = M->create_instance(".", "{}");
      M->set_param(mi, "state", "{\"_v\":14,\"filltype\":5}"); get(mi, "filltype", b); CHECK(strcmp(b, "Snare Riser") == 0, "old Stutter Gate -> %s", b);
      M->set_param(mi, "state", "{\"_v\":14,\"filltype\":11}"); get(mi, "filltype", b); CHECK(strcmp(b, "Mall Echo") == 0, "old Mall Echo -> %s", b);
      M->set_param(mi, "state", "{\"_v\":14,\"filltype\":12}"); get(mi, "filltype", b); CHECK(strcmp(b, "Random") == 0, "old Random -> %s", b);
      M->set_param(mi, "state", "{\"_v\":14,\"filltype\":3}"); get(mi, "filltype", b); CHECK(strcmp(b, "Snare Riser") == 0, "old Snare Riser -> %s", b);
      M->set_param(mi, "state", "{\"_v\":13,\"filltype\":6}"); get(mi, "filltype", b); CHECK(strcmp(b, "Random") == 0, "v13 Random -> %s", b);
      M->set_param(mi, "filltype", "Vice Slam"); char sv[4096]; M->get_param(mi, "state", sv, sizeof sv);
      void *m2 = M->create_instance(".", "{}"); M->set_param(m2, "state", sv); get(m2, "filltype", b); CHECK(strcmp(b, "Vice Slam") == 0, "1.4 round trip -> %s", b);
      CHECK(strstr(sv, "knob") == NULL, "state has no Ext Knob keys");
      M->destroy_instance(m2); M->destroy_instance(mi); }
    /* 4: Ext Knob removed - CC 71-78 pass straight through, an old saved set with knob keys still loads */
    { void *mi = M->create_instance(".", "{}");
      CHECK(M->get_param(mi, "knobctl", b, sizeof b) < 0, "no knobctl param");
      uint8_t cc[3] = { 0xB0, 78, 1 };
      int n = M->process_midi(mi, cc, 3, om, ol, 64); get(mi, "energy", b);
      CHECK(n == 1 && om[0][1] == 78 && atoi(b) == 50, "CC 78 passes through, Energy stays at its default 50 (n %d, energy %s)", n, b);
      M->set_param(mi, "state", "{\"_v\":17,\"knobctl\":1,\"knobsel\":7,\"energy\":80}"); get(mi, "energy", b);
      CHECK(atoi(b) == 80, "old set with knob keys loads (energy %s)", b);
      M->destroy_instance(mi); }
    /* 5: saved sets from before the groove clean-up: removed grooves open the groove they matched, the rest follow their names */
    { void *mi = M->create_instance(".", "{}");
      struct { int old; const char *want; } T[] = { { 3, "Retro Heart" }, { 15, "Autodrive" }, { 16, "Velvet Vice" }, { 23, "The Mountain" }, { 24, "MN Dark Pulse" },
                                                    { 26, "MN Pickup Pulse" }, { 27, "MN Turbo Ghost" }, { 31, "MN Pickup Pulse" }, { 33, "MN Plaza Glide" } };
      for (unsigned i = 0; i < sizeof T / sizeof T[0]; i++) {
          char st[96]; snprintf(st, sizeof st, "{\"_v\":17,\"style\":%d}", T[i].old); M->set_param(mi, "state", st); get(mi, "style", b);
          CHECK(strcmp(b, T[i].want) == 0, "old style %d -> %s (want %s)", T[i].old, b, T[i].want);
      }
      M->set_param(mi, "state", "{\"_v\":18,\"style\":26}"); get(mi, "style", b); CHECK(strcmp(b, "MN Laser Highway") == 0, "current set keeps its style (%s)", b);
      M->destroy_instance(mi); }
  
  /* 1.4 final: Drive Gate removed. Sets saved by v18 (the 22-entry list): Drive Gate -> Mountain Thunder, the later fills move up one, Random stays Random */
  { void *mi = M->create_instance(".", "");
    struct { int old; const char *want; } F[] = { { 0, "Classic Drop" }, { 4, "Laser Drop" }, { 5, "Mountain Thunder" }, { 6, "Sunset Triplets" }, { 8, "Mountain Thunder" },
                                                  { 9, "Vice Slam" }, { 10, "Mall Echo" }, { 11, "MN Dark Syncopate" }, { 20, "MN Tape Flutter" }, { 21, "Random" } };
    for (unsigned i = 0; i < sizeof F / sizeof F[0]; i++) {
        char st[96]; snprintf(st, sizeof st, "{\"_v\":18,\"filltype\":%d}", F[i].old); M->set_param(mi, "state", st); get(mi, "filltype", b);
        CHECK(strcmp(b, F[i].want) == 0, "v18 fill slot %d -> %s (want %s)", F[i].old, b, F[i].want);
    }
    M->set_param(mi, "state", "{\"_v\":14,\"filltype\":5}"); get(mi, "filltype", b); CHECK(strcmp(b, "Snare Riser") == 0, "an old Stutter Gate set still plays Snare Riser (%s)", b);
    M->set_param(mi, "state", "{\"_v\":14,\"filltype\":12}"); get(mi, "filltype", b); CHECK(strcmp(b, "Random") == 0, "an old Random set is still Random (%s)", b);
    M->set_param(mi, "state", "{\"_v\":15,\"filltype\":9}"); get(mi, "filltype", b); CHECK(strcmp(b, "Vice Slam") == 0, "a v15 Vice Slam set (slot 9 there) is still Vice Slam (%s)", b);
    M->set_param(mi, "filltype", "Mountain Thunder"); char sv2[4096]; M->get_param(mi, "state", sv2, sizeof sv2);
    CHECK(strstr(sv2, "\"_v\":19") != NULL, "state is saved as version 19");
    void *m3 = M->create_instance(".", ""); M->set_param(m3, "state", sv2); get(m3, "filltype", b); CHECK(strcmp(b, "Mountain Thunder") == 0, "v19 round trip (%s)", b);
    M->destroy_instance(m3); M->destroy_instance(mi); }

  /* 1.4 final defaults: groove MN Pickup Pulse, Energy 50, Auto Fill every 16 bars, Fill Random */
  { void *mi = M->create_instance(".", ""); get(mi, "style", b); CHECK(strcmp(b, "MN Pickup Pulse") == 0, "default groove %s (want MN Pickup Pulse)", b);
    get(mi, "energy", b); CHECK(atoi(b) == 50, "default energy %s", b); get(mi, "autofill", b); CHECK(strcmp(b, "Every 16 Bars") == 0, "default auto fill %s", b);
    get(mi, "filltype", b); CHECK(strcmp(b, "Random") == 0, "default fill %s", b); M->destroy_instance(mi); }
  printf("v1.4 checks: Stutter Gate removed, Snare Riser on grid (%d runs, %d kicks), saved-set remap, Ext Knob removed - %d failures\n", riserRuns, kicksSeen, bad);
    return bad != 0;
}
