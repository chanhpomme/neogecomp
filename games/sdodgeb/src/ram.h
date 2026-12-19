// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Super Dodge Ball's work RAM, as game.cpp and coop.cpp read it (game.cpp's header says how each was found).
#pragma once

#include "../../../runtime/sports.h"

#include <cstdint>

namespace neogecomp::sdodgeb {

using sports::Byte;
using sports::SetByte;
using sports::SetWord;
using sports::SWord;
using sports::Word;

constexpr uint32_t kState = 0x106562, kStep = 0x106564, kRoundOn = 0x1022FC;
constexpr uint32_t kClock = 0x1065AB, kClockFrames = 0x1065AA;
// (each side's state: bit 0 a person plays it; the left side's, then the right's)
constexpr uint32_t kSideLeft = 0x1067D3, kSideRight = 0x1067D5;
constexpr uint32_t kHp = 0x105CBC, kPow = 0x105FD2, kCharacters = 0x10554C;
constexpr uint32_t kWinsLeft = 0x1010DE, kWinsRight = 0x1010DC;
constexpr uint32_t kCourt = 0x10651C;
constexpr uint32_t kAnimations = 0x10563C, kAcross = 0x1059FC, kDown = 0x105A2C, kHeight = 0x105A5C;
constexpr uint32_t kToBall = 0x1059EC;
constexpr uint32_t kBall = 8;
constexpr uint32_t kBiosMode = 0x10FDAF, kBiosPlayers = 0x10FDB6;
constexpr uint16_t kStateTeamSelect = 0x0A, kStateRound = 7;
// (each fighter's word at kCharacters + 2 n: the character in the low byte; bit 15 in play, bit 13 on the court, bit 10
// controlled by a person (the per-fighter loop at 0x03EAC6 runs the computer's control, 0x045330, for those without it),
// bit 9 the computer's side's controlled one (0x0190EE); the ball's (n = 8) bits 8 to 11: the fighter holding it, 8 nobody)
constexpr uint16_t kOnCourt = 0x2000, kByPerson = 0x0400;
constexpr uint32_t kSlots[6] = {0, 1, 2, 4, 5, 6};

// (bit 15 is set from a state's first frame on)
inline uint16_t State(const Board &b) {
    return Word(b, kState) & 0x7FFF;
}

// A person's game (the BIOS's mode 2; 1 is the attract show), the BIOS done with its RAM test
inline bool InGame(const Board &b) {
    return b.l.cartVectors && b.frame >= 600 && Byte(b, kBiosMode) == 2;
}

inline bool InRound(const Board &b) {
    return InGame(b) && State(b) == kStateRound && Word(b, kRoundOn) != 0;
}

// The fighter holding the ball (0 to 2 the left team, 4 to 6 the right), or 8: nobody
inline uint32_t Holder(const Board &b) {
    return (Word(b, kCharacters + 2 * kBall) >> 8) & 0x0F;
}

// A fighter still playing the round: on the court and not knocked out
inline bool Alive(const Board &b, uint32_t n) {
    return (Word(b, kCharacters + 2 * n) & kOnCourt) && SWord(b, kHp + 2 * n) >= 0;
}

// Where a thing on the court's floor is on the 320 x 224 picture, as the game places its sprites (0x01D5A0, which draws
// the 1P mark over a fighter: across by the picture's scale (0x1062F4, 0x100 = 1) less its left (0x106304); down the
// court is up the picture, the court's top (0x106300) at the picture's line 240 less 0x10630C, by the same scale)
struct Spot {
    float x, y;
};
inline Spot Place(const Board &b, uint32_t n) {
    const float zoom = static_cast<float>(Word(b, 0x1062F4)) / 256.0f;
    const float across = static_cast<float>(Word(b, kAcross + 2 * n)), down = static_cast<float>(Word(b, kDown + 2 * n));
    return {across * zoom - static_cast<float>(SWord(b, 0x106304)),
            240.0f - (down - static_cast<float>(SWord(b, 0x106300))) * zoom - static_cast<float>(SWord(b, 0x10630C))};
}

} // namespace neogecomp::sdodgeb
