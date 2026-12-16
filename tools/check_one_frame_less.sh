#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
# One frame less (machine/neogeo.cpp, RedrawAhead): each frame's picture with it on must be, pixel for pixel, the
# picture the board itself shows a frame later (the setting off). Blazing Star's charged shot, released: its vertical
# blank goes on writing the sprites into the next frame's top border; Metal Slug 2 slowed down, writing them while the
# picture is drawn. A picture drawn from the video memory as the frame ends showed them half changed (white shapes,
# sprites cut short). No window, no GPU.
#   tools/check_one_frame_less.sh ROMS [GAME...]   (blazstar mslug2; BUILDS=build: BUILDS/<id>/<id>)
cd "$(dirname "$0")/.." || exit 1
ROMS=${1:?usage: tools/check_one_frame_less.sh ROMS [GAME...]}
shift
[ $# -gt 0 ] || set -- blazstar mslug2
BUILDS=${BUILDS:-./build}
T=$(mktemp -d) || exit 1
trap 'rm -rf "$T"' EXIT
fail=0
for g in "$@"; do
    [ -x "$BUILDS/$g/$g" ] || { echo "$g: not built"; fail=1; continue; }
    # (a coin, then Start through the screens to the game)
    IN="--system 1000:5:4 --system 1100:5:0x10"
    case $g in
    blazstar) # (the shot held from 2600 and let go at 2690: the charged shot)
        IN="$IN --press 1300:5:0x10 --press 1500:5:0x10 --press 1700:5:0x10 --press 1900:5:0x10 --press 2600:90:0x10"
        FIRST=2686 LAST=2712 ;;
    mslug2) # (Marco walks right through mission 1 shooting, a grenade and a jump each second: the game slows down)
        IN="$IN --press 1400:5:0x10 --press 1600:5:0x10 --press 1800:5:0x10 --press 2000:5:0x10 --press 2200:5:0x10 --press 2400:2000:8"
        f=2500; while [ $f -le 4400 ]; do IN="$IN --press $f:6:0x10"; f=$((f + 20)); done
        f=2510; while [ $f -le 4400 ]; do IN="$IN --press $f:4:0x40 --press $((f + 30)):4:0x20"; f=$((f + 60)); done
        FIRST=3500 LAST=3760 ;;
    *) echo "$g: no moment to check"; fail=1; continue ;;
    esac
    for on in 0 1; do
        rm -rf "$T/$on"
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
    bad=0
    f=$FIRST
    while [ "$f" -lt "$LAST" ]; do
        if ! [ -s "$T/1/$f.png" ] || ! cmp -s "$T/1/$f.png" "$T/0/$((f + 1)).png"; then
            bad=$((bad + 1))
        fi
        f=$((f + 1))
    done
    if [ $bad = 0 ]; then
        echo "$g: one frame less: ok ($((LAST - FIRST)) frames)"
    else
        echo "$g: one frame less: $bad of $((LAST - FIRST)) pictures are not the board's next"
        fail=1
    fi
done
exit $fail
