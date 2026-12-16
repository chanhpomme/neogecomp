#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
# Start training's select screen: player 1's controls choose player 1's side, then player 2's, and each side's choice
# is made by the presses (runtime/fight.cpp's NEOGECOMP_REPORT_SELECT: the frame each side's choice is done). The King
# of Fighters 2003's timings (a team of three a side, one press a pick): Start training once handed its select over
# with 5 of the select clock's 16 seconds left, and the game picked player 2's last two itself as it ran out.
# No window, no GPU.
#   tools/check_select.sh ROMS   (BUILDS=build: the folder of the game's build, BUILDS/kof2003/kof2003)
cd "$(dirname "$0")/.." || exit 1
ROMS=${1:?usage: tools/check_select.sh ROMS}
g=kof2003
BUILDS=${BUILDS:-./build}
[ -x "$BUILDS/$g/$g" ] || { echo "$g: not built"; exit 1; }
out=work/$g/select
rm -rf "$out"; mkdir -p "$out"
# (A picks, right or down moves on: three for player 1 as soon as the cursors take a press, then three for player 2,
# each a second apart; player 1's done with its third press, at 1090, player 2's with its own third, at 1270)
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy NEOGECOMP_HIDDEN_WINDOW=1 NEOGECOMP_REPORT_SELECT=1 "$BUILDS/$g/$g" --software \
    --mute --roms "$ROMS" --saves "$out" --settings "$out/settings.ini" --frames 1310 --features start_in=1,run_ahead=0 \
    --press 1010:4:0x10 --press 1030:4:8 --press 1050:4:0x10 --press 1070:4:8 --press 1090:4:0x10 \
    --press 1120:4:2 --press 1150:4:0x10 --press 1180:4:2 --press 1210:4:0x10 --press 1240:4:2 --press 1270:4:0x10 \
    > "$out/log.txt" 2>&1
got=$(sed -n 's/^select: //p' "$out/log.txt" | tr '\n' ';')
want="1 1091;2 1271;"
if [ "$got" = "$want" ]; then
    echo "$g: select: ok"
else
    echo "$g: select: FAIL ($out/log.txt)"; echo "  got  $got"; echo "  want $want"; exit 1
fi
