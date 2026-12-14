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
//     +0x0C (u16) frames until a line drops by itself (counted down at 0x012B18; 0x0129F0 drops one at 0)
//   0x100070 (u8)   : the mode (0 = Challenge Mode), 0x100071 (u8) its level (0 = Easy, 1 = Normal)
//   0x100072 (u8)   : Challenge Mode's match (0 = the first): the place in the level's list of opponents, 0x00545A (Easy)
//                     or 0x00546A (Normal), read at 0x0039C4; a quick win skips places
//   0x100076, 78    : the quota a match against the computer / of two players starts with (0x0127E4)
//   0x1000F7 (u8)   : who plays: bit 0 = 1P, bit 1 = 2P
#include "../../../runtime/native68k.h"
#include "../../../runtime/sports.h"
#include "songs.h"

#include <iterator>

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
    constexpr uint32_t kMode = 0x100070, kLevel = 0x100071, kMatch = 0x100072;
    constexpr uint32_t kQuota = 0x100076, kQuotaTwo = 0x100078;
    constexpr uint32_t kPlayers = 0x1000F7;
    constexpr uint32_t kEasyList = 0x00545A, kNormalList = 0x00546A;
    constexpr int kEasyMatches = 16, kNormalMatches = 27;

    // The opponents as the Normal level meets them (Start at opponent), and each one's number in the game
    struct Opponent {
        const char *name;
        uint8_t id;
    };
    constexpr Opponent kOpponents[] = {
        {"Devil", 15},      {"Lovers", 6},     {"Justice", 11},    {"Emperor", 4},      {"Star", 17},     {"Chariot", 7},
        {"Fool", 0},        {"Death", 13},     {"Hermit", 9},      {"Moon", 18},        {"Hanged Man", 12}, {"Judgement", 20},
        {"Magician", 1},    {"Hierophant", 5}, {"Sun", 19},        {"High Priestess", 2}, {"Temperance", 14}, {"Empress", 3},
        {"World", 21},      {"Strength", 8},   {"Black Pierrot", 22}, {"Tower", 16},    {"Fortune", 10}};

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

    // Start at opponent: the first match of a Challenge Mode game begins at the place of the one chosen in its level's
    // list, so the matches after it go on from there as the board's do. One the level has not got (Easy has 16): as the
    // board.
    void ChooseMatch(Board &b) {
        const int want = sports::TargetStage(b);
        if (want < 0 || want >= static_cast<int>(std::size(kOpponents)) || Byte(b, kMode) != 0 || Byte(b, kMatch) != 0 ||
            Byte(b, kPlayers) == 3) {
            return;
        }
        const bool easy = Byte(b, kLevel) == 0;
        for (int i = 0; i < (easy ? kEasyMatches : kNormalMatches); i++) {
            const uint32_t at = (easy ? kEasyList : kNormalList) + static_cast<uint32_t>(i);
            if ((b.Read8(at) & 0x1Fu) == kOpponents[want].id) {
                SetByte(b, kMatch, static_cast<uint8_t>(i));
                return;
            }
        }
    }

    // (0x003928: a match is set up, its level of play from the match's number first)
    bool MatchSetUp(M68K &c) {
        ChooseMatch(static_cast<Board &>(c.bus));
        return false;
    }

    // Endless quota: both sides' stay where the match starts them, so that no number of drops ends it
    void EndlessQuota(Board &b) {
        if (!Playing(b)) {
            return;
        }
        const uint16_t quota = Word(b, Byte(b, kPlayers) == 3 ? kQuotaTwo : kQuota);
        for (uint32_t side = 0; side < 2; side++) {
            sports::SetWord(b, kSide + side * kSideSize + 0x10, quota);
        }
    }

    // Lines wait: no line drops by itself on a person's side. The button and the other side's attacks still drop them
    void LinesWait(Board &b) {
        for (uint32_t side = 0; side < 2 && Playing(b); side++) {
            const uint32_t timer = kSide + side * kSideSize + 0x0C;
            if (Person(b, side) && Word(b, timer) < 0x40) {
                sports::SetWord(b, timer, 0x40);
            }
        }
    }

    sports::Facts Facts() {
        sports::Facts f;
        for (const Opponent &o : kOpponents) {
            f.stages.emplace_back(o.name);
        }
        f.stageLabel = "Start at opponent";
        f.stageHelp = "A new Challenge Mode game starts against the opponent chosen and goes on from there (Off: as the board). "
                      "The Easy level has 16 of them; with one it has not got, it starts as the board.";
        f.start = [](Board &) {
            static bool added = false;
            if (!added) {
                added = true;
                AddHook(0x003928, "match set up", MatchSetUp);
            }
        };
        f.aids = {{"endless_quota", "Endless quota",
                   "Both sides' quotas stay full in a match, so it goes on until somebody's drops reach the bottom.", EndlessQuota},
                  {"lines_wait", "Lines wait",
                   "No line drops by itself on your side of a match. Your Add a line button and the other side's attacks still "
                   "drop them.", LinesWait}};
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
        // (the driver takes the byte after each of these as a voice's or a sound's number or a setting, not as music)
        g.soundtrack.paramCmds = 1u << 0x0A | 1u << 0x0E | 1u << 0x15 | 1u << 0x18 | 1u << 0x19 | 1u << 0x1A | 1u << 0x1B | 1u << 0x1C | 1u << 0x1D | 1u << 0x1E;
        g.soundtrack.twoParamCmds = 1u << 0x14; // (a bank's command and its voice, both)
        g.songs = GameSongs();
        return g;
    }();
    return game;
}

} // namespace neogecomp
