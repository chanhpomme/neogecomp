// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Metal Slug: Super Vehicle-001 (1996, Nazca): facts for the run-and-gun toolkit (runtime/runngun.h).
//
// Work RAM notes (found from RAM logs and the game's 68000 code; the routine that says so in brackets):
//   0x106E92 (u16)  : the mission's clock, binary, counts down from 60 (001B4C sets it, 001BFC takes one)
//   0x106E94 / 9C   : P1 / P2 score, eight bytes of a digit each (051914 adds to them)
//   0x106ECE (u8)   : the scene: 0..5 the missions' places (001922 on), more for How to play and the rest
//   0x106ED0 (u8)   : the mission, 0..5 (001482 starts it from the table at 000C0A, 001554 goes to the next)
//   0x106ED3 (u8)   : set while the mission is being played, cleared as its boss goes down (0018C0; 001B88 holds the clock)
//   0x10FDAF (u8)   : the BIOS's mode: 2 = a game, 1 = the attract show
//   0x10FDB6 / B7   : P1 / P2: 1 playing, 2 at the continue screen, 3 over
// Objects are 0xA0 bytes, in one ring by the long at +8, sorted by the byte at +0x10:
//   0x100300 / 3A0  : P1 / P2's status: +0x77 (u8) lives, the one being played among them (02598A takes one)
//   0x100440 / 4E0  : P1 / P2's soldier: +0x80 (u8) grenades (032FCE), +0x82 (u16) the weapon's shots (032FBA)
//   0x100580        : the Slug: +0x66 (u16) its armour, 0x30 full (02A2BA), +0x90 (u8) its cannon's shells (02A2AC)
//   0x100800 / 8A0  : where the two lists of things the players' shots can hit begin (0284C2, 028518), each until the
//                     byte at +0x10 changes
//   in each: +0x13 bit 3 already hit, +0x22 / +0x24 (s16) x and y (y upwards, 0x1F0 the picture's top: 028930),
//            +0x3A bits 0 and 1 turned left-right and upside down, +0x45 (u8) frames it cannot be hurt for,
//            +0x48 its hurt boxes, +0x4C its attacks (-1: none)
// The collision test (0283D8, called by each attacker for itself, A6) goes through the attacker's list: 0x50 bytes each,
//   +0 whom it can hit (0 both players and the Slug, 1 P1, 2 P2, 3 and 4 the two lists; 0xFF the end), +5 4 for a box
//   and 0 for a point, +0xA its x0, x1, y0, y1. The hurt lists (028576) are 0x50 bytes each too, a long of -1 the end,
//   their box at +0xA as well
#include "../../../runtime/native68k.h"
#include "../../../runtime/runngun.h"

#include <algorithm>
#include <iterator>

namespace neogecomp {

namespace {
    using runngun::Byte;
    using runngun::Long;
    using runngun::SetByte;
    using runngun::SetWord;
    using runngun::SWord;
    using runngun::Word;

    constexpr uint32_t kClock = 0x106E92, kScore1 = 0x106E94;
    constexpr uint32_t kScene = 0x106ECE, kMission = 0x106ED0, kMissionOn = 0x106ED3;
    constexpr uint32_t kBiosMode = 0x10FDAF, kBiosPlayer1 = 0x10FDB6, kBiosPlayer2 = 0x10FDB7;
    constexpr uint32_t kStatus[2] = {0x100300, 0x1003A0}, kSoldier[2] = {0x100440, 0x1004E0}, kSlug = 0x100580;
    constexpr uint32_t kTargets = 0x100800, kTargets2 = 0x1008A0;
    constexpr int kMissions = 6, kFullClock = 60, kFullArmour = 0x30, kFullGrenades = 10;

    // 00146C: a new game has chosen its mission (051696) and is about to begin it
    constexpr uint32_t kFirstMissionPc = 0x00146C;
    // 0283D8: an object (A6) tests its attacks
    constexpr uint32_t kTestAttacksPc = 0x0283D8;
    // 028618: an attack (A6) has landed on something (A1); 0286D4: the end of it for one that cannot be hurt just now
    constexpr uint32_t kLandedPc = 0x028618, kNotHurtPc = 0x0286D4;

    bool Playing(const Board &b, int side) {
        return Byte(b, side ? kBiosPlayer2 : kBiosPlayer1) == 1;
    }
    bool InGame(const Board &b) {
        const uint8_t one = Byte(b, kBiosPlayer1), two = Byte(b, kBiosPlayer2);
        return b.l.cartVectors && b.frame >= 800 && Byte(b, kBiosMode) == 2 && (one == 1 || one == 2 || two == 1 || two == 2);
    }
    bool InStage(const Board &b) {
        return InGame(b) && Byte(b, kScene) < kMissions && Byte(b, kMission) < kMissions && Byte(b, kMissionOn) != 0;
    }
    int CurrentStage(const Board &b) {
        return InStage(b) ? Byte(b, kMission) : -1;
    }

    bool FirstMission(M68K &c) {
        Board &b = static_cast<Board &>(c.bus);
        const int want = runngun::TargetStage(b);
        if (want >= 0 && want < kMissions && Byte(b, kBiosMode) == 2) {
            SetByte(b, kMission, static_cast<uint8_t>(want));
        }
        return false;
    }

    // Invincibility: an attack that lands on a soldier or the Slug ends as it does on one that has just come back to
    // life (028624), without the flashing that goes with the game's own count of those frames
    bool Landed(M68K &c) {
        const uint32_t victim = c.a[1];
        if (!runngun::Protected(static_cast<Board &>(c.bus)) || (victim != kSoldier[0] && victim != kSoldier[1] && victim != kSlug)) {
            return false;
        }
        c.a[0] -= 0xA;
        c.a[2] -= 0xA;
        c.pc = kNotHurtPc;
        return true;
    }

    void InfiniteArmour(Board &b) {
        if (InStage(b) && SWord(b, kSlug + 0x66) > 0 && SWord(b, kSlug + 0x66) < kFullArmour) {
            SetWord(b, kSlug + 0x66, kFullArmour);
        }
    }
    void InfiniteLives(Board &b) {
        for (int side = 0; side < 2; side++) {
            if (InStage(b) && Playing(b, side) && Byte(b, kStatus[side] + 0x77) < 3) {
                SetByte(b, kStatus[side] + 0x77, 3);
            }
        }
    }
    void InfiniteGrenades(Board &b) {
        if (!InStage(b)) {
            return;
        }
        for (int side = 0; side < 2; side++) {
            if (Playing(b, side) && Byte(b, kSoldier[side] + 0x80) < kFullGrenades) {
                SetByte(b, kSoldier[side] + 0x80, kFullGrenades);
            }
        }
        if (SWord(b, kSlug + 0x66) > 0 && Byte(b, kSlug + 0x90) < kFullGrenades) {
            SetByte(b, kSlug + 0x90, kFullGrenades);
        }
    }
    void InfiniteTime(Board &b) {
        if (InStage(b) && SWord(b, kClock) > 0 && SWord(b, kClock) < kFullClock) {
            SetWord(b, kClock, kFullClock);
        }
    }

    // ---- Hit boxes ----
    // A byte of the cartridge as the 68000 sees it (the second megabyte at 200000)
    uint8_t Rom(const Board &b, uint32_t address) {
        const size_t at = address >= 0x200000 ? address - 0x100000 : address;
        return at < b.program.size() ? b.program[at] : 0xFF;
    }
    int RomWord(const Board &b, uint32_t address) {
        return static_cast<int16_t>(Rom(b, address) << 8 | Rom(b, address + 1));
    }
    bool IsRom(uint32_t address) {
        return (address >= 0x400 && address < 0x100000) || (address >= 0x200000 && address < 0x300000);
    }

    // The box at `box` (x0, x1, y0, y1) of the object, as 02876E places it; a point (028886) shown as 3 dots square
    void PushBox(const Board &b, uint32_t object, uint32_t box, bool point, HitBox::Kind kind, std::vector<HitBox> &out) {
        int x0 = RomWord(b, box), x1 = RomWord(b, box + 2), y0 = RomWord(b, box + 4), y1 = RomWord(b, box + 6);
        if (point) {
            x1 = x0 + 1, x0 -= 1, y1 = y0 + 1, y0 -= 1;
        } else {
            const uint8_t turned = Byte(b, object + 0x3A);
            if (turned & 1) {
                std::swap(x0, x1);
                x0 = -x0, x1 = -x1;
            }
            if (turned & 2) {
                std::swap(y0, y1);
                y0 = -y0, y1 = -y1;
            }
        }
        const int x = SWord(b, object + 0x22), y = 0x1F0 - SWord(b, object + 0x24);
        const HitBox made{static_cast<float>(x + x0), static_cast<float>(y - y1), static_cast<float>(x + x1 + 1),
                          static_cast<float>(y - y0 + 1), kind, 2};
        if (made.x1 > 0 && made.x0 < 320 && made.y1 > 0 && made.y0 < 224 && made.x1 > made.x0 && made.y1 > made.y0) {
            out.push_back(made);
        }
    }
    void PushHurt(const Board &b, uint32_t object, HitBox::Kind kind, std::vector<HitBox> &out) {
        const uint32_t list = Long(b, object + 0x48);
        if (!IsRom(list) || (Byte(b, object + 0x13) & 8)) {
            return;
        }
        for (uint32_t at = list, n = 0; n < 16 && (RomWord(b, at) != -1 || RomWord(b, at + 2) != -1); at += 0x50, n++) {
            PushBox(b, object, at + 0xA, false, kind, out);
        }
    }
    void PushAttacks(const Board &b, uint32_t object, std::vector<HitBox> &out) {
        const uint32_t list = Long(b, object + 0x4C);
        if (!IsRom(list)) {
            return;
        }
        for (uint32_t at = list, n = 0; n < 16 && Rom(b, at) < 5; at += 0x50, n++) {
            PushBox(b, object, at + 0xA, Rom(b, at + 5) == 0, Rom(b, at) >= 3 ? HitBox::Shot : HitBox::Bullet, out);
        }
    }
    void PushTargets(const Board &b, uint32_t head, HitBox::Kind kind, std::vector<HitBox> &out) {
        const uint8_t order = Byte(b, head + 0x10);
        uint32_t object = Long(b, head + 8);
        for (int n = 0; n < 200 && (object >> 16) == 0x10 && order < Byte(b, object + 0x10); n++, object = Long(b, object + 8)) {
            PushHurt(b, object, kind, out);
        }
    }

    // The attacks tested in each of the last frames, where they were then (a shot that has landed is gone when the
    // frame ends), by the frame's number as the board counts it after it
    struct Tested {
        uint64_t frame = 0;
        std::vector<HitBox> boxes;
    } g_tested[4];
    bool TestAttacks(M68K &c) {
        Board &b = static_cast<Board &>(c.bus);
        Tested &t = g_tested[(b.frame + 1) % std::size(g_tested)];
        if (t.frame != b.frame + 1) {
            t.frame = b.frame + 1;
            t.boxes.clear();
        }
        PushAttacks(b, c.a[6], t.boxes);
        return false;
    }
    void ReadBoxes(const Board &b, std::vector<HitBox> &out) {
        if (!InStage(b)) {
            return;
        }
        PushTargets(b, kTargets2, HitBox::Ground, out);
        PushTargets(b, kTargets, HitBox::Body, out);
        for (int side = 0; side < 2; side++) {
            if (Playing(b, side) && Byte(b, kSoldier[side] + 0x45) == 0) {
                PushHurt(b, kSoldier[side], HitBox::Ship, out);
            }
        }
        PushHurt(b, kSlug, HitBox::Ship, out);
        const Tested &t = g_tested[b.frame % std::size(g_tested)];
        if (t.frame == b.frame) {
            out.insert(out.end(), t.boxes.begin(), t.boxes.end());
        }
    }

    // From power-on to a mission's beginning, or (stage -1, Score attack) to player 1's game begun: a coin and Start at
    // the title, then A past How to play
    int UnseenTo(Board &b, int stage, bool /*toBoss*/) {
        if (b.frame >= 3000 || (stage < 0 ? b.frame >= 900 && InGame(b) : InStage(b))) {
            return -1;
        }
        if (b.frame < 900) {
            return 0;
        }
        const uint64_t t = (b.frame - 900) % 60;
        if (!InGame(b)) {
            // (a coin only where one is needed: the board's free play off. Score attack's is its only credit)
            return t < 4 && (b.dips & 0x40u) && (stage >= 0 || b.frame < 960) ? kUnseenCoin : t >= 30 && t < 34 ? kUnseenStart : 0;
        }
        return t % 30 < 4 ? static_cast<int>(kInButton1) : 0;
    }

    uint32_t Score(const Board &b) {
        uint32_t score = 0;
        for (uint32_t i = 0; InGame(b) && i < 8; i++) {
            score = score * 10 + std::min<uint32_t>(Byte(b, kScore1 + i), 9);
        }
        return score;
    }

    runngun::Facts Facts() {
        runngun::Facts f;
        f.stages = {"Mission 1", "Mission 2", "Mission 3", "Mission 4", "Mission 5", "Final Mission"};
        f.start = [](Board &) {
            static bool added = false;
            if (!added) {
                added = true;
                AddHook(kFirstMissionPc, "first mission", FirstMission);
                AddHook(kTestAttacksPc, "attacks tested", TestAttacks);
                AddHook(kLandedPc, "attack landed", Landed);
            }
        };
        f.stage = CurrentStage;
        f.inStage = InStage;
        f.inGame = InGame;
        f.unseenTo = UnseenTo;
        f.invincible = [](Board &, bool) {}; // (Landed asks runngun::Protected)
        f.infiniteHealth = InfiniteArmour;
        f.infiniteLives = InfiniteLives;
        f.infiniteBombs = InfiniteGrenades;
        f.infiniteTime = InfiniteTime;
        f.boxes = ReadBoxes;
        f.boxKinds = (1u << HitBox::Ship) | (1u << HitBox::Bullet) | (1u << HitBox::Body) | (1u << HitBox::Shot) | (1u << HitBox::Ground);
        f.score = Score;
        return f;
    }
} // namespace

const Game &ThisGame() {
    static const Game game = [] {
        Game g = runngun::MakeGame(Facts());
        // (the shared words speak of a ship and of health: here they are a soldier and the Slug)
        const auto say = [&g](const char *name, const char *title, const char *description) {
            for (recomp::FeatureInfo &info : g.features) {
                if (info.name == name) {
                    info.title = title;
                    info.description = description;
                }
            }
        };
        say("infinite_health", "Infinite Slug armour", "The Slug never breaks down: its armour is full again after every hit.");
        say("infinite_bombs", "Infinite grenades", "Grenades, and the Slug's cannon shells, are refilled as they are used.");
        say("hit_box_ship", "Player", "Where a soldier, and the Slug, can be hit.");
        say("hit_box_bullet", "Enemy attacks", "Enemy fire, blasts and blades, on the frames they can hit.");
        say("hit_box_body", "Enemies", "Enemies and whatever else your shots can hit (prisoners' ropes and barrels too).");
        say("hit_box_shot", "Player attacks", "Your shots, grenades, blasts and knife, as the game tests them.");
        say("hit_box_ground", "Scenery", "Parts of the scenery your shots can break.");
        // (its sound program's table at 815F has 13 pieces of music, commands 20 to 2C, and then other data)
        g.soundtrack = {Soundtrack::Driver::Nazca, 0x0084, 0, 0, 0x2D, 0x06, 0};
        return g;
    }();
    return game;
}

} // namespace neogecomp
