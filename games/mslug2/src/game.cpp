// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Metal Slug 2: Super Vehicle-001/II (1998, SNK). Metal Slug's engine (games/mslug), every address moved.
//
// Work RAM notes so far (from RAM logs, write watches and the game's 68000 code; the routine in brackets):
//   A5 = 0x108000 throughout (000858)
//   0x101344        : the mission's object: +0x70 (u16) the clock, seconds in the high byte, 2/256 off a frame (08F78C),
//                     set at the mission's start (08FCFA)
//   0x10FDB6 / B7   : P1 / P2: 1 playing, 2 at the continue screen, 3 over (the BIOS's, as in Metal Slug)
#include "../../../runtime/arcade.h"

namespace neogecomp {

const Game &ThisGame() {
    static const Game game = [] { return arcade::PlainGame(); }();
    return game;
}

} // namespace neogecomp
