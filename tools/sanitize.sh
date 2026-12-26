#!/bin/sh
# Memory + undefined-behaviour check: builds the engine with AddressSanitizer and UndefinedBehaviorSanitizer and runs every C test against it.
# Any out-of-bounds access, use-after-free, signed overflow, bad shift, NaN-to-int conversion ... stops the test with a stack trace.  usage: sh tools/sanitize.sh
set -e
cd "$(dirname "$0")/.."
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
ASAN=$(gcc -print-file-name=libasan.so); UBSAN=$(gcc -print-file-name=libubsan.so)
export ASAN_OPTIONS=detect_leaks=0:abort_on_error=0:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1
gcc -g -O1 -fno-omit-frame-pointer -fno-sanitize-recover=all -fsanitize=address,undefined -fPIC -shared -Wall -Wextra -o "$T/pc.so" play-it-cat/play_it_cat.c -lm
run() { LD_PRELOAD="$ASAN:$UBSAN" "$@" 2>&1 | tail -3; }
for t in test_transport test_energy test_fills test_lowfill test_v14 test_v141; do cc -O2 -w -o "$T/$t" tools/$t.c -ldl -lm; done
echo "sanitizers: test_transport"; run "$T/test_transport" "$T/pc.so"
echo "sanitizers: test_energy";    run "$T/test_energy" "$T/pc.so"
echo "sanitizers: test_fills";     run "$T/test_fills" "$T/pc.so"
echo "sanitizers: test_lowfill";   run "$T/test_lowfill" "$T/pc.so"
echo "sanitizers: test_v14";       run "$T/test_v14" "$T/pc.so"
echo "sanitizers: test_v141";      run "$T/test_v141" "$T/pc.so"
