// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Magical Drop III (1997, Data East): the facts of its matches, 1P against the computer (Challenge Mode) or 2P, for the
// 1v1 games' toolkit (runtime/sports.h): match replays, taking over a side and online sets. Survival Mode and Magical
// Journey are played alone and are no matches.
//
// Work RAM notes (found from RAM logs of scripted matches, checked in the game's 68000 code):
//   0x1000BA (u8)   : the round's result: 0 while it is played; bits 0 / 1 = 1P / 2P lost, 5 / 6 = the match is 1P's / 2P's
//                     (set from 0x0050CE on; cleared as the next round is set up)
//   0x1000BB bit 3  : a match is over and the next one not set up yet (cleared at 0x003BFA), its boards left as they were
//   0x1000F9 (u8)   : 0 in a match; not 0 in Survival Mode and Magical Journey (the round's end tests it at 0x0050DA)
//   0x1000FC, FD    : rounds 1P / 2P won (0x00512E, 0x0051EE, 0x005230); FFFF once the match is over
//   0x100074 (u16)  : the rounds that win the match (0x00513C)
//   0x100400, 0x100500 : each side's clown; bit 5 of its first byte = a person plays it: 0x018B76 reads the side's
//                     controls then, and has the computer play it (0x027888) otherwise
//   0x100600, 0x100640 : each side's board; its first byte's bit 7 = in use
//     +0x02 (u8) its character, +0x03 (u8) the other side's character, +0x10 (u16) its quota left
#include "../../../runtime/sports.h"

namespace neogecomp {

using sports::Byte;
using sports::SetByte;
using sports::Word;

namespace {
    constexpr uint32_t kResult = 0x1000BA;
    constexpr uint32_t kOver = 0x1000BB;
    constexpr uint32_t kAlone = 0x1000F9;
    constexpr uint32_t kWins = 0x1000FC;
    constexpr uint32_t kClown = 0x100400, kClownSize = 0x100;
    constexpr uint32_t kSide = 0x100600, kSideSize = 0x40;
    constexpr uint8_t kPerson = 0x20;

    bool Person(const Board &b, uint32_t side) {
        return (Byte(b, kClown + side * kClownSize) & kPerson) != 0;
    }

    // Both boards set up with a person at one at least (the attract show's are the computer's both), before the BIOS is
    // done with the RAM test: no
    bool InMatch(const Board &b) {
        return b.l.cartVectors && b.frame >= 600 && Byte(b, kAlone) == 0 && (Byte(b, kSide) & 0x80u) != 0 &&
               (Byte(b, kSide + kSideSize) & 0x80u) != 0 && (Person(b, 0) || Person(b, 1));
    }

    bool Playing(Board &b) {
        return InMatch(b) && Byte(b, kResult) == 0 && (Byte(b, kOver) & 0x08u) == 0;
    }

    int Wins(const Board &b, uint32_t side) {
        const uint8_t wins = Byte(b, kWins + side);
        return wins == 0xFF ? 0 : wins;
    }

    // (the rounds won, then the quota: the side with less of it left is ahead)
    void Lives(const Board &b, int out[2]) {
        for (uint32_t side = 0; side < 2; side++) {
            out[side] = Wins(b, side) * 1000 + 999 - static_cast<int>(Word(b, kSide + side * kSideSize + 0x10));
        }
    }

    int Round(const Board &b) {
        return InMatch(b) ? 1 + Wins(b, 0) + Wins(b, 1) : 0;
    }

    // (1P's matches are one round each against the next character: the two characters say which)
    int Match(const Board &b) {
        return InMatch(b) ? 1 + Word(b, kSide + 2) : 0;
    }

    void GivenToPerson(Board &b, int side) {
        if ((side == 0 || side == 1) && InMatch(b)) {
            const uint32_t clown = kClown + static_cast<uint32_t>(side) * kClownSize;
            SetByte(b, clown, Byte(b, clown) | kPerson);
        }
    }

    sports::Facts Facts() {
        sports::Facts f;
        f.playing = Playing;
        f.lives = Lives;
        f.round = Round;
        f.match = Match;
        f.givenToPerson = GivenToPerson;
        return f;
    }
} // namespace

const Game &ThisGame() {
    static const Game game = [] {
        Game g = sports::MakeGame(Facts());
        // SNK's driver (Ver 3.0 by MAKOTO): the commands' types at M1 5395. The effects are two bytes, 1A, 1C or 1E and a
        // number (the 68000's table at 0x011450), and 0E with a level makes the music quieter or puts it back (0x011272)
        g.soundtrack = {Soundtrack::Driver::SnkTable, 0x5395, 0x00, 0, 0, 0x20, 0};
        g.soundtrack.paramCmds = 1u << 0x0E | 1u << 0x1A | 1u << 0x1C | 1u << 0x1E;
        return g;
    }();
    return game;
}

} // namespace neogecomp
