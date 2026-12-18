// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Super Dodge Ball (1996, Technos Japan; Kunio no Nekketsu Toukyuu Densetsu in Japan): facts for the arcade sports
// toolkit (runtime/sports.h).
//
// Work RAM notes (found from RAM logs of scripted games, each checked in the game's 68000 code):
//   0x106562 (u16)  : what the game is doing (dispatch at 0x000BEA): 4 the title, 0x0A the team select (0x00297C),
//                     6 the court shown before a round (0x00122C), 7 a round played (0x001762), 0x10 a round over
//   0x106564 (u16)  : the state's step; in state 7, 1 = the round is being played (0x0016D8's table, 0x00179C)
//   0x1022FC (u16)  : not 0 while a round is on (set at 0x0017CE, cleared when it is decided at 0x001E74)
//   0x1065AB (u8)   : the clock, BCD, 0xFF stopped; 0x1065AA (u8) frames into the second, 0x1065AC (u8) the second's
//                     length in frames (0x75: a clock second is 117 frames; 0x00470E counts it)
//   0x1067D3, 0x1067D5 (u8) : each side's state: bit 0 a person plays it, bit 2 lost the round, bit 3 won it (0x001D44)
//   0x105CBC + 2 n  : each fighter's life now, 0 to 0xFF, 0xFFFF knocked out (n = 0..2 the left team, 4..6 the right;
//                     0x018D8E applies damage queued at 0x105CDC + 2 n); 0x105CAC and 0x1022FE are the gauge as it drains to it
//   0x105FD2, 0x105FDA (u16) : each side's POW gauge, full at 0x0FFF (the game sets bit 15 when it is ready)
//   0x1010DE, 0x1010DC (u16) : rounds won by the left, the right side (0x001D86, 0x001D44); 0x1010E0 how many win the match
//   0x10651C (u16)  : the court, 0 to 6 (0x001A276 sets the scroll from it, 0x001392 loads its sprites)
//   0x10554C + 2 n  : each fighter's character in its low byte (same n)
#include "../../../runtime/native68k.h"
#include "../../../runtime/sports.h"

#include <string>

namespace neogecomp {

namespace {
    using sports::Byte;
    using sports::SetByte;
    using sports::SetWord;
    using sports::SWord;
    using sports::Word;

    constexpr uint32_t kState = 0x106562, kStep = 0x106564, kRoundOn = 0x1022FC;
    constexpr uint32_t kClock = 0x1065AB, kClockFrames = 0x1065AA;
    constexpr uint32_t kSideState = 0x1067D3, kSideBefore = 0x1067D5;
    constexpr uint32_t kHp = 0x105CBC, kPow = 0x105FD2, kCharacters = 0x10554C;
    constexpr uint32_t kWinsLeft = 0x1010DE, kWinsRight = 0x1010DC;
    constexpr uint32_t kCourt = 0x10651C;
    constexpr uint32_t kBiosMode = 0x10FDAF, kBiosPlayers = 0x10FDB6;
    constexpr uint16_t kStateTeamSelect = 0x0A, kStateRound = 7;
    constexpr uint16_t kPowFull = 0x0FFF;
    constexpr int kCourts = 7;
    constexpr uint32_t kSlots[6] = {0, 1, 2, 4, 5, 6};

    // (bit 15 is set from a state's first frame on)
    uint16_t State(const Board &b) {
        return Word(b, kState) & 0x7FFF;
    }

    // A person's game (the BIOS's mode 2; 1 is the attract show), the BIOS done with its RAM test
    bool InGame(const Board &b) {
        return b.l.cartVectors && b.frame >= 600 && Byte(b, kBiosMode) == 2;
    }

    bool InRound(const Board &b) {
        return InGame(b) && State(b) == kStateRound && Word(b, kRoundOn) != 0;
    }

    bool Playing(Board &b) {
        const uint8_t clock = Byte(b, kClock);
        return InRound(b) && (Word(b, kStep) & 0x7FFF) == 1 && clock != 0 && clock != 0xFF;
    }

    // As a round's court is shown: the court chosen (before its sprites are loaded at 0x001392)
    bool CourtHook(M68K &c) {
        Board &b = static_cast<Board &>(c.bus);
        const int want = sports::TargetStage(b);
        if (want >= 0 && want < kCourts && InGame(b)) {
            SetWord(b, kCourt, static_cast<uint16_t>(want));
        }
        return false;
    }

    int CurrentCourt(const Board &b) {
        const int court = Word(b, kCourt);
        return InRound(b) && court < kCourts ? court : -1;
    }

    // To the team select (the player's own choice; the round after it is on the court chosen)
    int UnseenTo(Board &b, int) {
        if (b.frame >= 4000 || (InGame(b) && State(b) == kStateTeamSelect)) {
            return -1;
        }
        if (b.frame < 800) {
            return 0;
        }
        const uint64_t t = (b.frame - 800) % 40;
        if (Byte(b, kBiosPlayers) == 0) {
            return t < 4 ? kUnseenCoin : t >= 16 && t < 20 ? kUnseenStart : 0;
        }
        return t < 4 ? static_cast<int>(kInButton1) : 0; // (past the screen that says what the buttons do)
    }

    // A side's life: what its fighters have left (a knocked out one, 0xFFFF, has none)
    int Life(const Board &b, int side) {
        int sum = 0;
        for (int n = 0; n < 3; n++) {
            const int16_t hp = SWord(b, kHp + 2 * kSlots[side * 3 + n]);
            sum += hp > 0 ? hp : 0;
        }
        return sum;
    }

    // Rounds won come first (a round is won by the side with more life left, or by knocking the others out)
    void Lives(const Board &b, int out[2]) {
        out[0] = Word(b, kWinsLeft) * 1000 + Life(b, 0);
        out[1] = Word(b, kWinsRight) * 1000 + Life(b, 1);
    }

    int Round(const Board &b) {
        return InGame(b) && State(b) == kStateRound ? Word(b, kWinsLeft) + Word(b, kWinsRight) + 1 : 0;
    }

    // (the six fighters too: the next opponent's team is another match)
    int Match(const Board &b) {
        if (!(InGame(b) && State(b) == kStateRound)) {
            return 0;
        }
        int m = 1;
        for (uint32_t slot : kSlots) {
            m = m * 31 + (Word(b, kCharacters + 2 * slot) & 0xFF);
        }
        return m & 0x7FFFFFFF;
    }

    void GivenToPerson(Board &b, int side) {
        if ((side != 0 && side != 1) || !InGame(b)) {
            return;
        }
        const uint32_t s = static_cast<uint32_t>(side);
        SetByte(b, kBiosPlayers + s, 1);
        SetByte(b, side == 0 ? kSideState : kSideBefore, Byte(b, side == 0 ? kSideState : kSideBefore) | 1);
    }

    void InfiniteTime(Board &b) {
        if (Playing(b)) {
            SetByte(b, kClockFrames, 1);
        }
    }

    void FullPow(Board &b) {
        if (Playing(b)) {
            SetWord(b, kPow, kPowFull);
            SetWord(b, kPow + 8, kPowFull);
        }
    }

    // Every fighter still standing back to full life (0x018D8E takes the damage queued from it a frame later)
    void FullLife(Board &b) {
        if (Playing(b)) {
            for (uint32_t slot : kSlots) {
                if (SWord(b, kHp + 2 * slot) > 0) {
                    SetWord(b, kHp + 2 * slot, 0xFF);
                }
            }
        }
    }

    // The numbers behind the game's bars, where a round is on ("" between rounds)
    std::string Number(const Board &b, int v) {
        return InRound(b) ? std::to_string(v) : std::string();
    }
    std::string LifeLeft(const Board &b) {
        return Number(b, Life(b, 0));
    }
    std::string LifeRight(const Board &b) {
        return Number(b, Life(b, 1));
    }
    std::string PowLeft(const Board &b) {
        return Number(b, Word(b, kPow) & 0x0FFF);
    }
    std::string PowRight(const Board &b) {
        return Number(b, Word(b, kPow + 8) & 0x0FFF);
    }
    std::string ClockSeconds(const Board &b) {
        const uint8_t c = Byte(b, kClock);
        return InRound(b) && c != 0xFF ? std::to_string((c >> 4) * 10 + (c & 15)) : std::string();
    }

    sports::Facts Facts() {
        sports::Facts f;
        f.stages = {"Sunrise arena", "Fountain plaza", "Night stage", "Disco floor", "Stone garden", "Crystal hall", "Cloud ring"};
        f.stageLabel = "Start at court";
        f.start = [](Board &) {
            static bool added = false;
            if (!added) {
                added = true;
                AddHook(0x001240, "court shown", CourtHook);
            }
        };
        f.stage = CurrentCourt;
        f.playing = Playing;
        f.unseenTo = UnseenTo;
        f.lives = Lives;
        f.round = Round;
        f.match = Match;
        f.givenToPerson = GivenToPerson;
        f.infiniteTime = InfiniteTime;
        f.aids = {{"full_life", "Life always full",
                   "Keeps every fighter's life full, to practise throws and catches without anyone going down.", FullLife},
                  {"full_pow", "POW always full",
                   "Keeps both teams' POW gauges full, to practise the special throws and stopping them.", FullPow}};
        return f;
    }
} // namespace

const Game &ThisGame() {
    static const Game game = [] {
        Game g = sports::MakeGame(Facts());
        g.readouts = {{"Left life (of 765)", LifeLeft},
                      {"Right life (of 765)", LifeRight},
                      {"Left POW (of 4095)", PowLeft},
                      {"Right POW (of 4095)", PowRight},
                      {"Clock", ClockSeconds}};
        g.readoutsWhat = "each team's life as the game keeps it (the three fighters' added up), the POW gauges and the clock";
        return g;
    }();
    return game;
}

} // namespace neogecomp
