#!/bin/sh
# builds the play-it-cat Schwung install file (version: ./VERSION) into ./dist
# Needs: python3 + numpy + Pillow, and either zig (https://ziglang.org, or `pip install ziglang`)
#        or an aarch64-linux-gnu-gcc cross compiler.
set -e
cd "$(dirname "$0")"
VER=$(tr -d ' \r\n' < VERSION)
python3 tools/gen.py
python3 tools/sprites.py
python3 tools/build_ui.py
python3 tools/build_canvas.py
python3 tools/webui.py
if command -v zig >/dev/null 2>&1; then CC="zig cc -target aarch64-linux-gnu.2.28 -mcpu=cortex_a72"
elif python3 -c "import ziglang" 2>/dev/null; then CC="python3 -m ziglang cc -target aarch64-linux-gnu.2.28 -mcpu=cortex_a72"
else CC="aarch64-linux-gnu-gcc -mcpu=cortex-a72"; fi
rm -rf dist && mkdir -p dist/play-it-cat
$CC -O2 -fPIC -shared -fvisibility=hidden -Wall -Wextra -s -o dist/play-it-cat/dsp.so play-it-cat/play_it_cat.c -lm
cp play-it-cat/module.json play-it-cat/ui.js play-it-cat/ui_chain.js play-it-cat/help.json play-it-cat/web_ui.html dist/play-it-cat/
(cd dist && tar --owner=0 --group=0 -czf play-it-cat-v$VER.tar.gz play-it-cat)
ls -l dist/*.tar.gz
