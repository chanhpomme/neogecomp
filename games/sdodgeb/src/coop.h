// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Chanh Allaux. Part of neogecomp.
// Super Dodge Ball's co-op: players 2 and 3 on player 1's team against the computer's (coop.cpp says how).
#pragma once

#include "../../../runtime/game.h"

#include <vector>

namespace neogecomp::sdodgeb {

// The Game page's "Two players" setting: Versus (as the cartridge) or Co-op
recomp::FeatureInfo CoopFeature();
// The board made (and made anew): co-op's hooks on its 68000 (once) and its afterInputRead
void CoopStart(Board &b);
// Before each frame, with the setting's value
void CoopBeforeFrame(Board &b, int setting);
// The Alternative modes page's Start co-op chosen (true), or the board made anew for anything else (false): the next
// board made has player 2 join as soon as player 1's game has begun
void CoopCommand(bool chosen);
// A join, said at the top of the picture for a few seconds
void CoopOverlay(const Board &b, std::vector<OverlayText> &out);
// Player 3's mark over their fighter, 3P, drawn as the game's own 1P and 2P marks over players 1 and 2's are
void CoopMarks(const Board &b, std::vector<OverlayMark> &out);

} // namespace neogecomp::sdodgeb
