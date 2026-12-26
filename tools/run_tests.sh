#!/bin/sh
# builds a desktop copy of the Play it, Cat! engine and runs its tests. usage: tools/run_tests.sh [old_pc.so]
# The optional reference build (an earlier build of the engine) is used for the Energy-compatibility check; without it the current build is compared with itself.
set -e
cd "$(dirname "$0")/.."
python3 tools/check_common.py
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
cc -O2 -fPIC -shared -o "$T/pc.so" play-it-cat/play_it_cat.c -lm
OPC=${1:-$T/pc.so}
for t in test_transport energy_same test_energy test_fills test_lowfill test_v14 test_v141; do cc -O2 -w -o "$T/$t" tools/$t.c -ldl -lm; done
"$T/test_transport" "$T/pc.so" | tail -1
"$T/energy_same" "$OPC" "$T/pc.so" | tail -1
"$T/test_energy" "$T/pc.so" | tail -1
"$T/test_fills" "$T/pc.so" | tail -1
"$T/test_lowfill" "$T/pc.so" | tail -1
"$T/test_v14" "$T/pc.so"
"$T/test_v141" "$T/pc.so" | tail -1
node tools/mock.js | tail -2 && rm -f frames.json
node tools/robust.js | tail -3
node tools/uitest.js
node tools/pageorder.js
cc -O2 -w -o "$T/test_rsnap" tools/test_rsnap.c -ldl
"$T/test_rsnap" "$T/pc.so" > "$T/snap.json" && node tools/webuicheck.mjs play-it-cat "$T/snap.json"
node tools/spottest.mjs play-it-cat/ui_chain.js
node tools/tagtest.mjs play-it-cat/ui_chain.js
for m in move-it-cat play-it-cat; do [ -f $m/ui_chain.js ] && node tools/chaintest.mjs $m/ui_chain.js | tail -1; done
node tools/energytest.mjs play-it-cat/ui_chain.js    # 1.4.2: the Energy knob moves 0.64 per detent, default 50
true
