#!/bin/sh
# builds a desktop copy of the Play it, Cat! engine and runs its tests. usage: tools/run_tests.sh [old_pc.so]
# The optional reference build (an earlier build of the engine) is used for the Energy-compatibility check; without it the current build is compared with itself.
set -e
cd "$(dirname "$0")/.."
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
cc -O2 -fPIC -shared -o "$T/pc.so" play-it-cat/play_it_cat.c -lm
OPC=${1:-$T/pc.so}
for t in test_transport energy_same test_energy test_fills test_lowfill; do cc -O2 -w -o "$T/$t" tools/$t.c -ldl -lm; done
"$T/test_transport" "$T/pc.so" | tail -1
"$T/energy_same" "$OPC" "$T/pc.so" | tail -1
"$T/test_energy" "$T/pc.so" | tail -1
"$T/test_fills" "$T/pc.so" | tail -1
"$T/test_lowfill" "$T/pc.so" | tail -1
node tools/mock.js | tail -2 && rm -f frames.json
node tools/robust.js | tail -3
node tools/uitest.js
node tools/pageorder.js
