/* Energy 50 must still play exactly the groove as written / as played it (usage: energy_same old_pc.so new_pc.so).
 * Fills are off here because re-voiced them; 100 is no longer compared because builds it up on purpose. */
#include <stdio.h>
#include <string.h>
#include <dlfcn.h>
#include "../common/schwung_api.h"
static midi_fx_api_v1_t *ld(const char *p) { void *h = dlopen(p, RTLD_NOW | RTLD_LOCAL); return ((midi_fx_api_v1_t *(*)(const void *))dlsym(h, "move_midi_fx_init"))(NULL); }
static int rec(midi_fx_api_v1_t *M, const char *style, const char *en, const char *fill, unsigned char *log, int cap) {
    void *mi = M->create_instance(".", "{}"); int n = 0; uint8_t om[16][3]; int ol[16];
    M->set_param(mi, "seed", "3237998097"); M->set_param(mi, "style", style); M->set_param(mi, "energy", en); M->set_param(mi, "autofill", "Off"); M->set_param(mi, "filltype", fill);
    uint8_t b = 0xFA; M->process_midi(mi, &b, 1, om, ol, 16); double clk = 44100.0 * 60 / 110 / 24, nc = 0;
    for (long pos = 0; pos < 44100L * 30; pos += 64) {
        while (nc < pos + 64) { uint8_t c = 0xF8; int k = M->process_midi(mi, &c, 1, om, ol, 16); for (int i = 0; i < k && n + 7 < cap; i++) if (ol[i] == 3) { memcpy(log + n, om[i], 3); n += 3; } nc += clk; }
        int k = M->tick(mi, 64, 44100, om, ol, 16);
        for (int i = 0; i < k && n + 7 < cap; i++) { memcpy(log + n, om[i], 3); log[n + 3] = (unsigned char)(pos >> 6); n += 4; }
    }
    M->destroy_instance(mi); return n;
}
int main(int c, char **v) {
    (void)c; midi_fx_api_v1_t *A = ld(v[1]), *B = ld(v[2]);
    /* a reference built before the 1.4 Energy curve plays "the groove as written" at 50; a newer one at 70 (its default changed to 50 in b5, so ask it by the value, not the default) */
    /* the reference's saved-state marker says which Energy scale it uses: _v >= 17 = the 1.4 curve (as written at 70), older = as written at 50 */
    char probe[2048]; void *pm = A->create_instance(".", "{}"); probe[0] = 0; A->get_param(pm, "state", probe, sizeof probe);
    const char *vp = strstr(probe, "\"_v\":"); const char *refEn = (vp && atoi(vp + 5) >= 17) ? "70" : "50"; A->destroy_instance(pm);
    const char *st[] = {"Midnight Call", "Neon Lights", "Retro Heart", "Chrome Rush", "After Hours", "Sunset Kids", "Autodrive", "The Mountain", "Velvet Vice", "Mallsoft"};
    const char *fl[] = {"Classic Drop", "Hex Cascade", "Speedboat Wake", "Snare Riser", "Laser Drop"};
    static unsigned char la[400000], lb[400000]; int bad = 0, runs = 0;
    for (int s = 0; s < 10; s++) for (int e = 0; e < 1; e++) for (int f = 0; f < 1; f++) {
        const char *en = e ? "100" : refEn;
        int na = rec(A, st[s], en, fl[f], la, sizeof la), nb = rec(B, st[s], e ? "100" : "70", fl[f], lb, sizeof lb); runs++;
        if (na != nb || memcmp(la, lb, (size_t)na)) { bad++; printf("DIFF: %s energy %s fill %s (%d vs %d bytes)\n", st[s], en, fl[f], na, nb); }
    }
    printf("reference energy %s == new energy 70 (the groove as written), identical to the reference build: %d of %d runs\n", refEn, runs - bad, runs);
    return bad != 0;
}
