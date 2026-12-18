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
//   0x10554C + 2 n  : each fighter's character in its low byte (same n); bit 13 = on the court; n = 8 is the ball
//   0x1059FC, 0x105A2C, 0x105A5C + 2 n : across the court (0x38 to 0x247), down it (0x28 to 0xBF), height
//   0x1059EC + 2 n  : how far from the ball on the court's floor (0x039832, from the two distances at 0x105F0C, 0x105F1C)
//   0x1062F4, 0x106304, 0x106300, 0x106308 (u16) : the picture's scale (0x100 = 1), left, and the court's top and the
//                     picture's down (the ground shadow's place, 0x001CD4 to 0x001CDC, is the one the sprites follow)
//   ROM 0x03F1B0    : each character's table of frames' flags (0x018FC2): the flags' longword of the frame shown; bit 25 marks
//                     the frames that take part in a contact. The test between the ball's holder and the other team's
//                     fighter (0x018F70) is: the ball no more than 0x10 away down the court, the fighter within 0x30 of
//                     it on the floor (0x1059EC), and that bit set in both fighters' frames
#include "../../../runtime/native68k.h"
#include "../../../runtime/sports.h"

#include "songs.h"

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
    constexpr uint32_t kAnimations = 0x10563C, kAcross = 0x1059FC, kDown = 0x105A2C;
    constexpr uint32_t kBall = 8;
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

    // Where a thing on the court's floor is on the 320 x 224 picture: across by the picture's scale less its left (the
    // ground shadow's place, 0x001CA0 to 0x001CDC), down by the scale about the middle of the court (found by measuring the
    // picture's fighters at two scales)
    struct Spot {
        float x, y;
    };
    Spot Place(const Board &b, uint32_t n) {
        const float zoom = static_cast<float>(Word(b, 0x1062F4)) / 256.0f;
        const float across = static_cast<float>(Word(b, kAcross + 2 * n)), down = static_cast<float>(Word(b, kDown + 2 * n));
        return {across * zoom - static_cast<float>(SWord(b, 0x106304)), 174.0f + (down - 134.0f) * zoom};
    }

    // What the game tests, on the floor: the ball's reach while nobody holds it (a fighter no more than 0x30 from it, and
    // no more than 0x10 down the court from it, on frames that take part: 0x018F70) and each fighter's own place (what is
    // measured to the ball)
    void ReadBoxes(const Board &b, std::vector<HitBox> &out) {
        if (!InRound(b)) {
            return;
        }
        const float zoom = static_cast<float>(Word(b, 0x1062F4)) / 256.0f;
        for (uint32_t n = 0; n < 6; n++) {
            const uint32_t slot = kSlots[n];
            if (!(Word(b, kCharacters + 2 * slot) & 0x2000u) || SWord(b, kHp + 2 * slot) < 0) {
                continue;
            }
            const Spot at = Place(b, slot);
            out.push_back({at.x - 6.0f, at.y - 3.0f, at.x + 6.0f, at.y + 3.0f, n < 3 ? HitBox::Ship : HitBox::Body,
                           static_cast<uint8_t>(n < 3 ? 0 : 1)});
        }
        // (nobody holds the ball: 0x10555C's holder nibble is 8, 0x0194 76)
        if ((Word(b, kCharacters + 2 * kBall) & 0x0F00u) == 0x0800u && (Word(b, kAnimations + 2 * kBall) & 0x7FFFu) != 0) {
            const Spot at = Place(b, kBall);
            const float wide = 48.0f * zoom, deep = 16.0f * zoom;
            out.push_back({at.x - wide, at.y - deep, at.x + wide, at.y + deep, HitBox::Zone, 2});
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
        f.boxes = ReadBoxes;
        f.boxKinds = 1u << HitBox::Ship | 1u << HitBox::Body | 1u << HitBox::Zone;
        f.boxNames = {
            {HitBox::Ship, "Left team's places",
             "Where each fighter of the team on the left stands on the court's floor: what the game measures to the ball."},
            {HitBox::Body, "Right team's places",
             "Where each fighter of the team on the right stands on the court's floor: what the game measures to the ball."},
            {HitBox::Zone, "Ball's reach",
             "The ball's reach on the floor while nobody holds it: a fighter has to be inside it (no more than 48 from the ball, 16 down the court) for the game to count a contact."},
        };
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
        // (Technos' sound driver: one song table in M1 at 0x3C00 for songs and effects alike; the songs are the long
        // entries, commands 0x82 to 0x90; 04 is a silent entry, which the game itself sends to stop its music; a command
        // from F0 up takes a parameter byte (FA, then a song or effect: its second channel), 05 does nothing)
        g.soundtrack = {Soundtrack::Driver::Range, 0, 0, 0x82, 0x91, 0x04, 0};
        g.soundtrack.prefixFrom = 0xF0;
        g.soundtrack.noopCmd = 0x05;
        g.songs = GameSongs();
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
