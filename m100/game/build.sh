#!/usr/bin/env bash
# Build build/CAVE1.CO and build/CAVE1.wav, the same for CAVE2, CAVE3A to CAVE3C, CAVE4A to CAVE4C, CAVE5A to CAVE5C, CAVE6A, CAVE6B, CAVE7A to CAVE7C, CAVE8A to CAVE8C, CAVE9A, CAVE9B, CAV10A to CAV10D, CAV11A to CAV11E, and check that they fit in memory.
#     game/build.sh [1|2|3|4|5|6|7|8|9|10|11|12|13|14|15|16|17|18|19|20|21|22|23|24|25|26|27|28|29|30]
# CAVESTORY names a folder with the original game, which is not in this repository.
set -euo pipefail
cd "$(dirname "$0")/.."
assembler=${SBASM:-../tools/sbasm/sbasm3/sbasm.py}
game=${CAVESTORY:-../study/agtpp/game}
mkdir -p build/2 build/3 build/4 build/5 build/6 build/7 build/8 build/9 build/10 build/11 build/12 build/13 build/14 build/15 build/16 build/17 build/18 build/19 build/20 build/21 build/22 build/23 build/24 build/25 build/26 build/27 build/28 build/29 build/30
[ -d "$game/data" ] || { echo "Set CAVESTORY to a folder with Cave Story and its data/" >&2; exit 1; }

build() {                        # chapter, folder in build/, name of the program there, and of the tape
    local at=build/$2 program=build/$2$3
    python3 tools/export.py "$game" "$at" --chapter "$1" > "${at}export.log" || { cat "${at}export.log" >&2; return 1; }
    tail -1 "${at}export.log"
    python3 "$assembler" "game/${4,,}.asm" > "$program.log" || { cat "$program.log" >&2; return 1; }
    grep -q '^0 Errors' "$program.log" || { cat "$program.log" >&2; return 1; }
    python3 make_media.py "$4" 8500 F5F0 "$2$3.bin"
    python3 - "$program.sym" <<'PY'
import re
import sys
start, top = 0x8500, 0xF5F0
symbols = {name.upper(): int(value, 16) for name, value in
           re.findall(r'^(\w+) +\.EQ +\$([0-9A-Fa-f]+) ', open(sys.argv[1]).read(), re.M)}
image, low, fixed = symbols['IMAGEEND'] - start, symbols['RAMEND'] - start, top - symbols['KEPT']
total = low + fixed
print(f'{image} image + {total - image} working RAM = {total} of {top - start} bytes')
# The tables in map.inc have only this much room.
if symbols['MOSTBLOCKS'] > symbols['ROWLOW'] % 256 or symbols['MAPCELLS'] + symbols['MAPCELLSUSED'] > symbols['BLOCKS']:
    raise SystemExit('A map is too big')
if total > top - start:
    raise SystemExit('Too big for the Model 100')
PY
}
if [ "${1:-1}" = 1 ]; then
    build 1 "" opening CAVE1
    # What only a later chapter needs must not change an earlier one. When that itself is to change, so does its sum.
    sha256sum --quiet -c tests/chapter1.sha256
fi
if [ "${1:-2}" = 2 ]; then
    build 2 2/ cave CAVE2
    sha256sum --quiet -c tests/chapter2.sha256
fi
if [ "${1:-3}" = 3 ]; then
    build 3 3/ cave CAVE3A
    sha256sum --quiet -c tests/chapter3.sha256
fi
if [ "${1:-4}" = 4 ]; then
    build 4 4/ cave CAVE3B
    sha256sum --quiet -c tests/chapter4.sha256
fi
if [ "${1:-5}" = 5 ]; then
    build 5 5/ cave CAVE3C
    sha256sum --quiet -c tests/chapter5.sha256
fi
if [ "${1:-6}" = 6 ]; then
    build 6 6/ cave CAVE4A
    sha256sum --quiet -c tests/chapter6.sha256
fi
if [ "${1:-7}" = 7 ]; then
    build 7 7/ cave CAVE4B
    sha256sum --quiet -c tests/chapter7.sha256
fi
if [ "${1:-8}" = 8 ]; then
    build 8 8/ cave CAVE4C
    sha256sum --quiet -c tests/chapter8.sha256
fi
if [ "${1:-9}" = 9 ]; then
    build 9 9/ cave CAVE5A
    sha256sum --quiet -c tests/chapter9.sha256
fi
if [ "${1:-10}" = 10 ]; then
    build 10 10/ cave CAVE5B
    sha256sum --quiet -c tests/chapter10.sha256
fi
if [ "${1:-11}" = 11 ]; then
    build 11 11/ cave CAVE5C
    sha256sum --quiet -c tests/chapter11.sha256
fi
if [ "${1:-12}" = 12 ]; then
    build 12 12/ cave CAVE6A
    sha256sum --quiet -c tests/chapter12.sha256
fi
if [ "${1:-13}" = 13 ]; then
    build 13 13/ cave CAVE6B
    sha256sum --quiet -c tests/chapter13.sha256
fi
if [ "${1:-14}" = 14 ]; then
    build 14 14/ cave CAVE7A
    sha256sum --quiet -c tests/chapter14.sha256
fi
if [ "${1:-15}" = 15 ]; then
    build 15 15/ cave CAVE7B
    sha256sum --quiet -c tests/chapter15.sha256
fi
if [ "${1:-16}" = 16 ]; then
    build 16 16/ cave CAVE7C
    sha256sum --quiet -c tests/chapter16.sha256
fi
if [ "${1:-17}" = 17 ]; then
    build 17 17/ cave CAVE8A
    sha256sum --quiet -c tests/chapter17.sha256
fi
if [ "${1:-18}" = 18 ]; then
    build 18 18/ cave CAVE8B
    sha256sum --quiet -c tests/chapter18.sha256
fi
if [ "${1:-19}" = 19 ]; then
    build 19 19/ cave CAVE8C
    sha256sum --quiet -c tests/chapter19.sha256
fi
if [ "${1:-20}" = 20 ]; then
    build 20 20/ cave CAVE9A
    sha256sum --quiet -c tests/chapter20.sha256
fi
if [ "${1:-21}" = 21 ]; then
    build 21 21/ cave CAVE9B
    sha256sum --quiet -c tests/chapter21.sha256
fi
if [ "${1:-22}" = 22 ]; then
    build 22 22/ cave CAV10A
    sha256sum --quiet -c tests/chapter22.sha256
fi
if [ "${1:-23}" = 23 ]; then
    build 23 23/ cave CAV10B
    sha256sum --quiet -c tests/chapter23.sha256
fi
if [ "${1:-24}" = 24 ]; then
    build 24 24/ cave CAV10C
    [ ! -f tests/chapter24.sha256 ] || sha256sum --quiet -c tests/chapter24.sha256
fi
if [ "${1:-25}" = 25 ]; then
    build 25 25/ cave CAV10D
    [ ! -f tests/chapter25.sha256 ] || sha256sum --quiet -c tests/chapter25.sha256
fi
if [ "${1:-26}" = 26 ]; then
    build 26 26/ cave CAV11A
    [ ! -f tests/chapter26.sha256 ] || sha256sum --quiet -c tests/chapter26.sha256
fi
if [ "${1:-27}" = 27 ]; then
    build 27 27/ cave CAV11B
    [ ! -f tests/chapter27.sha256 ] || sha256sum --quiet -c tests/chapter27.sha256
fi
if [ "${1:-28}" = 28 ]; then
    build 28 28/ cave CAV11C
    [ ! -f tests/chapter28.sha256 ] || sha256sum --quiet -c tests/chapter28.sha256
fi
if [ "${1:-29}" = 29 ]; then
    build 29 29/ cave CAV11D
    [ ! -f tests/chapter29.sha256 ] || sha256sum --quiet -c tests/chapter29.sha256
fi
if [ "${1:-30}" = 30 ]; then
    build 30 30/ cave CAV11E
    [ ! -f tests/chapter30.sha256 ] || sha256sum --quiet -c tests/chapter30.sha256
fi
