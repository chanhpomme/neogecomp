// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Metal Slug X: Super Vehicle-001 (1999, SNK): facts for the run-and-gun toolkit (runtime/runngun.h). Metal Slug 2's
// engine (games/mslug2) remade: its objects 8 bytes longer and their fields moved, its work RAM laid out anew, and some
// 160 checks of the cartridge's protection chip (machine/neogeo_cart.cpp MslugxRead) put through its code.
//
// Work RAM notes (found from RAM logs and the game's 68000 code beside Metal Slug 2's; the routine that says so in
// brackets):
//   A5 = 0x108000 throughout
//   Objects are 0xB0 bytes from 0x1010A4, in one ring by the long at +8
//   0x101204 / 2B4  : P1 / P2's status: +0x84 (u8) lives (shown as 1UP=)
//   0x101364        : the mission's object: +0x7A (u16) the clock, seconds in the high byte, 2/256 off a frame (01876A),
//                     set at the mission's start (019130); playing the mission while its routine is 0186A0
//   0x1014C4 / 574  : P1 / P2's soldier: +0x70 (u16) the side, +0x93 (u8) its body (3 a mummy), +0x94 (u8) holding a weapon
//   0x10C2F4 (u16)  : the mission, 0..5 (017F2A sets it from the level number at 0x10C2FC)
//   0x10C608 / 62C  : P1 / P2's vehicle: its address's low word while riding; +0x18 (u16) armour, +0x1F (u8) shells
//   0x10C718        : the soldiers' arms, by side: +6 the weapon (0xFF the pistol), +8 grenades, +0xC (u16) the weapon's
//                     shots (0C0928 gives a weapon: its kind from the table at 0C08A8, its shots from 0C08B8)
//   0x10F000 (u8)   : the developers' switches: bit 7 nothing hurts the soldiers (0AE288, 0C3684, 093722, 094902)
//   0x10FDAF (u8)   : the BIOS's mode: 2 = a game, 1 = the attract show
//   0x10FDB6 / B7   : P1 / P2: 1 playing, 2 at the continue screen, 3 over
#include "../../../runtime/native68k.h"
#include "../../../runtime/runngun.h"
#include "songs.h"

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

    constexpr uint32_t kMissionObject = 0x101364, kClock = 0x1013DE, kMission = 0x10C2F4;
    constexpr uint32_t kBiosMode = 0x10FDAF, kBiosPlayer1 = 0x10FDB6, kBiosPlayer2 = 0x10FDB7;
    constexpr uint32_t kStatus[2] = {0x101204, 0x1012B4}, kSoldier[2] = {0x1014C4, 0x101574};
    constexpr uint32_t kArms = 0x10C718, kScore1 = 0x10C46A, kVehicle[2] = {0x10C608, 0x10C62C};
    constexpr int kMissions = 6, kFullClock = 60, kFullArmour = 0x30, kFullShells = 10, kFullGrenades = 10, kFullLives = 2;

    // 0186A0: the mission's object while the mission is played
    constexpr uint32_t kPlaying = 0x0186A0;
    // 016B9E: a new game's first level is about to be set from D0 (017F20)
    constexpr uint32_t kFirstMissionPc = 0x016B9E;
    // 0C1108: a soldier (A6) coming in has been given what a life begins with (0C0E6E: ten grenades; 0C0EAA: the pistol)
    constexpr uint32_t kNewLifePc = 0x0C1108;
    // The shots a weapon comes with, a word each by its number; and a byte each the game keeps beside the weapon
    constexpr uint32_t kWeaponShots = 0x0C08B8, kWeaponKind = 0x0C08A8;
    // The weapons a player may begin with, by the game's numbers (Facts::weapons in the same order; each seen fired, its
    // voice from the table at 0C08F8: 2-6 Metal Slug 2's five, 12-15 the four this game adds. 7-11 are the first five again
    // with other shots, 1 a pistol)
    constexpr int kWeaponNumbers[] = {2, 3, 4, 5, 6, 12, 13, 14, 15};

    bool Playing(const Board &b, int side) {
        return Byte(b, side ? kBiosPlayer2 : kBiosPlayer1) == 1;
    }
    bool InGame(const Board &b) {
        const uint8_t one = Byte(b, kBiosPlayer1), two = Byte(b, kBiosPlayer2);
        return b.l.cartVectors && b.frame >= 1000 && Byte(b, kBiosMode) == 2 && (one == 1 || one == 2 || two == 1 || two == 2);
    }
    bool InStage(const Board &b) {
        return InGame(b) && Word(b, kMission) < kMissions && Long(b, kMissionObject) == kPlaying;
    }
    int CurrentStage(const Board &b) {
        return InStage(b) ? Word(b, kMission) : -1;
    }

    // A byte of the cartridge as the 68000 sees it now (the second program's bank at 200000)
    uint8_t Rom(const Board &b, uint32_t address) {
        const size_t at = address >= 0x200000 && address < 0x300000 ? b.l.bankBase + (address & 0xFFFFF) : address;
        return address < 0x100000 || (address >= 0x200000 && address < 0x300000) ? (at < b.program.size() ? b.program[at] : 0xFF) : 0xFF;
    }
    int RomWord(const Board &b, uint32_t address) {
        return static_cast<int16_t>(Rom(b, address) << 8 | Rom(b, address + 1));
    }

    bool FirstMission(M68K &c) {
        Board &b = static_cast<Board &>(c.bus);
        const int want = runngun::TargetStage(b);
        if (want >= 0 && want < kMissions && Byte(b, kBiosMode) == 2) {
            c.d[0] = (c.d[0] & 0xFFFF0000u) | static_cast<uint32_t>(want);
        }
        return false;
    }

    // ---- Loadout ----
    // As 0C0928 gives a weapon picked up, without its sound
    void GiveWeapon(Board &b, int side, int weapon) {
        const uint32_t soldier = kSoldier[side];
        if (Byte(b, soldier + 0x93) == 3) { // (a mummy holds none)
            return;
        }
        SetByte(b, soldier + 0x95, 0);
        SetByte(b, soldier + 0x94, 1);
        SetByte(b, kArms + 6 + static_cast<uint32_t>(side), static_cast<uint8_t>(weapon));
        SetByte(b, kArms + 4 + static_cast<uint32_t>(side), Rom(b, kWeaponKind + static_cast<uint32_t>(weapon)));
        SetByte(b, kArms + 2 + static_cast<uint32_t>(side), 0);
        SetWord(b, kArms + 0xC + static_cast<uint32_t>(side) * 2,
                static_cast<uint16_t>(RomWord(b, kWeaponShots + static_cast<uint32_t>(weapon) * 2)));
    }
    bool NewLife(M68K &c) {
        Board &b = static_cast<Board &>(c.bus);
        const int pick = runngun::StartWeapon(b);
        if (pick >= 0 && pick < static_cast<int>(std::size(kWeaponNumbers)) && Byte(b, kBiosMode) == 2 &&
            (c.a[6] == kSoldier[0] || c.a[6] == kSoldier[1])) {
            GiveWeapon(b, c.a[6] == kSoldier[1] ? 1 : 0, kWeaponNumbers[pick]);
        }
        return false;
    }
    void InfiniteAmmo(Board &b) {
        for (int side = 0; side < 2; side++) {
            const int weapon = Byte(b, kArms + 6 + static_cast<uint32_t>(side));
            const uint32_t shots = kArms + 0xC + static_cast<uint32_t>(side) * 2;
            if (InStage(b) && Playing(b, side) && weapon > 0 && weapon < 16) {
                const int full = RomWord(b, kWeaponShots + static_cast<uint32_t>(weapon) * 2);
                if (full > 0 && SWord(b, shots) < full) {
                    SetWord(b, shots, static_cast<uint16_t>(full));
                }
            }
        }
    }

    // Invincibility: the game's own switch for it (a bit its developers' settings kept), which every soldier and vehicle
    // reads before it can be hurt
    constexpr uint32_t kDebugSwitches = 0x10F000;
    void Invincible(Board &b, bool on) {
        const uint8_t now = Byte(b, kDebugSwitches);
        if (!InGame(b)) { // (the BIOS's memory test fills it in its turn)
            return;
        }
        if (on && !(now & 0x80)) {
            SetByte(b, kDebugSwitches, now | 0x80);
        } else if (!on && (now & 0x80)) {
            SetByte(b, kDebugSwitches, now & 0x7F);
        }
    }

    // A vehicle's armour is its rider's word at +0x18 (0AAA42: 0x10 off it a hit)
    void InfiniteArmour(Board &b) {
        for (int side = 0; side < 2; side++) {
            const uint32_t armour = kVehicle[side] + 0x18;
            if (InStage(b) && Word(b, kVehicle[side]) != 0 && SWord(b, armour) > 0 && SWord(b, armour) < kFullArmour) {
                SetWord(b, armour, kFullArmour);
            }
        }
    }
    void InfiniteLives(Board &b) {
        for (int side = 0; side < 2; side++) {
            if (InStage(b) && Playing(b, side) && Byte(b, kStatus[side] + 0x84) < kFullLives) {
                SetByte(b, kStatus[side] + 0x84, kFullLives);
            }
        }
    }
    void InfiniteGrenades(Board &b) {
        if (!InStage(b)) {
            return;
        }
        for (int side = 0; side < 2; side++) {
            if (Playing(b, side) && Byte(b, kArms + 8 + static_cast<uint32_t>(side)) < kFullGrenades) {
                SetByte(b, kArms + 8 + static_cast<uint32_t>(side), kFullGrenades);
            }
            const uint32_t shells = kVehicle[side] + 0x1F;
            if (Word(b, kVehicle[side]) != 0 && Byte(b, shells) < kFullShells) {
                SetByte(b, shells, kFullShells);
            }
        }
    }
    void InfiniteTime(Board &b) {
        if (InStage(b) && Byte(b, kClock) > 0 && Byte(b, kClock) < kFullClock) {
            SetByte(b, kClock, kFullClock);
        }
    }

    // From power-on to a mission's beginning, or (stage -1, Score attack) to player 1's game begun: a coin and Start at
    // the title, then A through the soldier select
    int UnseenTo(Board &b, int stage, bool /*toBoss*/) {
        if (b.frame >= 4000 || (stage < 0 ? b.frame >= 1100 && InGame(b) : InStage(b))) {
            return -1;
        }
        if (b.frame < 1100) {
            return 0;
        }
        const uint64_t t = (b.frame - 1100) % 60;
        if (!InGame(b)) {
            return t < 4 && (b.dips & 0x40u) && (stage >= 0 || b.frame < 1160) ? kUnseenCoin : t >= 30 && t < 34 ? kUnseenStart : 0;
        }
        return t % 30 < 4 ? static_cast<int>(kInButton1) : 0;
    }

    uint32_t Score(const Board &b) {
        return InGame(b) ? runngun::FromBcd(Long(b, kScore1)) : 0;
    }

    runngun::Facts Facts() {
        runngun::Facts f;
        f.stages = {"Mission 1", "Mission 2", "Mission 3", "Mission 4", "Mission 5", "Final Mission"};
        f.start = [](Board &) {
            static bool added = false;
            if (!added) {
                added = true;
                AddHook(kFirstMissionPc, "first mission", FirstMission);
                AddHook(kNewLifePc, "new life", NewLife);
            }
        };
        f.stage = CurrentStage;
        f.inStage = InStage;
        f.inGame = InGame;
        f.unseenTo = UnseenTo;
        f.weapons = {"Shotgun", "Rocket Launcher", "Flame Shot", "Heavy Machine Gun", "Laser Gun", "Enemy Chaser", "Iron Lizard",
                     "Drop Shot", "Super Grenade"};
        f.infiniteAmmo = InfiniteAmmo;
        f.invincible = Invincible;
        f.infiniteHealth = InfiniteArmour;
        f.infiniteLives = InfiniteLives;
        f.infiniteBombs = InfiniteGrenades;
        f.infiniteTime = InfiniteTime;
        f.score = Score;
        return f;
    }
} // namespace

const Game &ThisGame() {
    static const Game game = [] {
        Game g = runngun::MakeGame(Facts());
        const auto say = [&g](const char *name, const char *title, const char *description) {
            for (recomp::FeatureInfo &info : g.features) {
                if (info.name == name) {
                    info.title = title;
                    info.description = description;
                }
            }
        };
        say("infinite_health", "Infinite vehicle armour", "No vehicle breaks down: its armour is full again after every hit.");
        say("infinite_bombs", "Infinite grenades", "Grenades, and a vehicle's cannon shells, are refilled as they are used.");
        return g;
    }();
    return game;
}

} // namespace neogecomp
