#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
# One frame less (machine/neogeo.cpp, RedrawAhead): each frame's picture with it on must be, pixel for pixel, the
# picture the board itself shows a frame later (the setting off). Blazing Star's charged shot, released: its vertical
# blank goes on writing the sprites into the next frame's top border, and a picture drawn before that showed them
# half changed (white shapes, sprites cut short). No window, no GPU.
#   tools/check_one_frame_less.sh ROMS   (BUILDS=build: the folder of the game's build, BUILDS/blazstar/blazstar)
cd "$(dirname "$0")/.." || exit 1
ROMS=${1:?usage: tools/check_one_frame_less.sh ROMS}
g=blazstar
BUILDS=${BUILDS:-./build}
[ -x "$BUILDS/$g/$g" ] || { echo "$g: not built"; exit 1; }
T=$(mktemp -d) || exit 1
trap 'rm -rf "$T"' EXIT
# (a coin, Start through the screens to the ship, the shot held from 2600 and let go at 2690: the charged shot)
IN="--system 1000:5:4 --system 1100:5:0x10 --press 1300:5:0x10 --press 1500:5:0x10 --press 1700:5:0x10 --press 1900:5:0x10 --press 2600:90:0x10"
FIRST=2686
LAST=2712
for on in 0 1; do
    mkdir -p "$T/$on"
    SHOTS=
    f=$FIRST
    while [ "$f" -le "$LAST" ]; do
        SHOTS="$SHOTS --shot $f:$T/$on/$f.png"
        f=$((f + 1))
    done
    # shellcheck disable=SC2086
    SDL_VIDEODRIVER=dummy "$BUILDS/$g/$g" --roms "$ROMS" --saves "$T/$on" --settings "$T/$on/s.ini" --software --mute \
        --features one_frame_less=$on,run_ahead=0 $IN $SHOTS --frames $((LAST + 1)) >/dev/null 2>&1
done
fail=0
f=$FIRST
while [ "$f" -lt "$LAST" ]; do
    if ! [ -s "$T/1/$f.png" ] || ! cmp -s "$T/1/$f.png" "$T/0/$((f + 1)).png"; then
        echo "frame $f: One frame less's picture is not the board's next"
        fail=1
    fi
    f=$((f + 1))
done
[ $fail = 0 ] && echo "check-one-frame-less: ok ($((LAST - FIRST)) frames)"
exit $fail
