#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
# The training dummy's recordings (runtime/fight.cpp), made and played with Coin in a training round:
#   exact     what is recorded is what was pressed, with run-ahead and the input lag readout on (whose measure runs the
#             game on with a direction nobody pressed)
#   over      a recording is still there after Start over, and plays
#   midway    Start over in the middle of one keeps what was made of it
#   nothing   one with nothing pressed in it leaves the slot's as it was
#   stray     one tap with nothing recorded: the dummy goes on doing what the Dummy page says (Jumps here)
#   menu      the Select of Start and Select together, a frame before the menu opens, is not a tap
# Samurai Shodown V Special's timings (its select screen and round). No window, no GPU.
#   tools/check_dummy.sh ROMS   (BUILDS=build: the folder of the game's build, BUILDS/samsh5sp/samsh5sp)
cd "$(dirname "$0")/.." || exit 1
ROMS=${1:?usage: tools/check_dummy.sh ROMS}
g=samsh5sp
BUILDS=${BUILDS:-./build}
[ -x "$BUILDS/$g/$g" ] || { echo "$g: not built"; exit 1; }
fail=0
MORE=
# (both fighters chosen with A)
PLAY=""
for f in 2800 2900 3000 3100 3200 3300 3400 3500 3600 3700 3800 3900 4000; do PLAY="$PLAY --press $f:4:0x10"; done
RECORD="--system 4300:3:4 --system 4308:3:4"
MOVES=""
f=4330
while [ $f -lt 5100 ]; do
    MOVES="$MOVES --press $f:6:2 --press $((f + 6)):6:6 --press $((f + 12)):6:4 --press $((f + 16)):4:0x10"
    f=$((f + 60))
done
check() { # name frames what-it-must-say args...
    name=$1; frames=$2; want=$3; shift 3
    out=work/$g/dummy-$name
    rm -rf "$out"; mkdir -p "$out"
    SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy NEOGECOMP_HIDDEN_WINDOW=1 NEOGECOMP_REPORT_DUMMY=1 "$BUILDS/$g/$g" --software --mute \
        --roms "$ROMS" --saves "$out" --settings "$out/settings.ini" --frames "$frames" \
        --features start_in=1,run_ahead=2,input_lag=1,early_frame=1$MORE $PLAY "$@" > "$out/log.txt" 2>&1
    got=$(sed -n 's/^dummy: //p' "$out/log.txt" | tr '\n' ';')
    if [ "$got" = "$want" ]; then
        echo "$g: $name: ok"
    else
        echo "$g: $name: FAIL ($out/log.txt)"; echo "  got  $got"; echo "  want $want"; fail=1
    fi
}
MOVE="6x02 6x06 4x04 2x14 2x10"
ALL="22x00 $MOVE"
for n in 1 2 3 4 5 6 7 8 9 10 11 12; do ALL="$ALL 40x00 $MOVE"; done
ONE="--press 4330:40:4 --press 4380:4:0x10"
check exact 5200 "recorded 1: $ALL;playing 1;" $RECORD $MOVES --system 5140:3:4
check over 4900 "recorded 1: 22x00 40x04 10x00 4x10;playing 1;playing 1;" $RECORD $ONE --system 4500:3:4 --press 4600:3:0x800 --system 4700:3:4
check midway 4900 "recorded 1: 22x00 40x04 10x00 4x10;playing 1;" $RECORD $ONE --press 4600:3:0x800 --system 4700:3:4
check nothing 4900 "recorded 1: 22x00 40x04 10x00 4x10;playing 1;playing 1;" $RECORD $ONE --system 4500:3:4 \
    --system 4600:3:4 --system 4608:3:4 --system 4700:3:4
MORE=,dummy_does=3 # (Jumps)
check stray 4600 "nothing to replay, still 3;" --system 4300:2:4
MORE=
check menu 4900 "recorded 1: 22x00 40x04 10x00 4x10;playing 1;" $RECORD $ONE --system 4500:3:4 --system 4600:3:4 \
    --system 4700:2:4 --menu 4701:b:work/$g/dummy-menu/menu.png
exit $fail
