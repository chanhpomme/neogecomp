// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Metal Slug 2: Super Vehicle-001/II (1998, SNK): facts for the run-and-gun toolkit (runtime/runngun.h). Metal Slug's
// engine (games/mslug), much of it rewritten and every address moved.
//
// Work RAM notes (found from RAM logs, write watches and the game's 68000 code; the routine that says so in brackets):
//   A5 = 0x108000 throughout (000858)
//   Objects are 0xA8 bytes from 0x1010A4, in one ring by the long at +8 (08ED06 walks it)
//   0x1011F4 / 29C  : P1 / P2's status: +0x82 (u8) lives (shown as 1UP=)
//   0x101344        : the mission's object: +0x70 (u16) the clock, seconds in the high byte, 2/256 off a frame (08F78C),
//                     set at the mission's start (08FCFA); playing the mission while its routine is 08F6D4 (08F6A0)
//   0x101494 / 53C  : P1 / P2's soldier: +0x6E (u16) the side, +0x83 (u8) frames it cannot be hurt for, +0x91 (u8) its
//                     body (0 the soldier, 2 fat, 3 a mummy), +0x92 (u8) holding a weapon
//   0x10C31E (u16)  : the mission, 0..5 (08F04E sets it as a game begins, 08F55C goes to the next); 0x10C320 the part
//   0x10C340        : the soldiers' arms, by side: +6 the weapon (0xFF the pistol; 0 shotgun, 1 rockets, 2 flames,
//                     3 machine gun, 4 laser), +8 grenades, +0xC (u16) the weapon's shots (09249A gives a weapon: its
//                     shots from the table at 092468)
//   0x10E86E (u32)  : P1's score, BCD
//   0x10E89B / A1   : P1's vehicle: armour (0x30 full) and cannon shells; P2's 0x24 on
//   0x10E790 / 94   : the camera's x and y (16.16), moved by D0 and D1 at 09AE3C
//   0x10FDAF (u8)   : the BIOS's mode: 2 = a game, 1 = the attract show
//   0x10FDB6 / B7   : P1 / P2: 1 playing, 2 at the continue screen, 3 over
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

    constexpr uint32_t kMissionObject = 0x101344, kClock = 0x1013B4, kMission = 0x10C31E;
    constexpr uint32_t kBiosMode = 0x10FDAF, kBiosPlayer1 = 0x10FDB6, kBiosPlayer2 = 0x10FDB7;
    constexpr uint32_t kStatus[2] = {0x1011F4, 0x10129C}, kSoldier[2] = {0x101494, 0x10153C};
    constexpr uint32_t kArms = 0x10C340, kScore1 = 0x10E86E, kVehicle[2] = {0x10E882, 0x10E8A6};
    constexpr int kMissions = 6, kFullClock = 60, kFullArmour = 0x30, kFullShells = 10, kFullGrenades = 10, kFullLives = 2;

    // 08F6D4: the mission's object while the mission is played
    constexpr uint32_t kPlaying = 0x08F6D4;
    // 08EB16: a new game's first mission is about to be set from D0
    constexpr uint32_t kFirstMissionPc = 0x08EB16;
    // 092C42: a soldier (A6) coming in has been given what a life begins with (0929B2: ten grenades; 0929F2: the pistol)
    constexpr uint32_t kNewLifePc = 0x092C42;
    // The shots a weapon comes with, a word each by its number; and a byte each the game keeps beside the weapon
    constexpr uint32_t kWeaponShots = 0x092468, kWeaponKind = 0x092462;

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
    bool IsRom(uint32_t address) {
        return (address >= 0x400 && address < 0x100000) || (address >= 0x200000 && address < 0x300000);
    }
    int RomWord(const Board &b, uint32_t address) {
        return static_cast<int16_t>(Rom(b, address) << 8 | Rom(b, address + 1));
    }
    uint32_t RomLong(const Board &b, uint32_t address) {
        return static_cast<uint32_t>(static_cast<uint16_t>(RomWord(b, address))) << 16 | static_cast<uint16_t>(RomWord(b, address + 2));
    }

    bool FirstMission(M68K &c) {
        Board &b = static_cast<Board &>(c.bus);
        const int want = runngun::TargetStage(b);
        if (want >= 0 && want < kMissions && Byte(b, kBiosMode) == 2) {
            c.d[0] = (c.d[0] & 0xFFFF0000u) | static_cast<uint32_t>(want);
        }
        return false;
    }

    // ---- A vehicle on call ----
    // A soldier coming into a mission in a vehicle has it made beside him (092EA8: the vehicle's first routine by its
    // number, from the table at 092EF4: 1 the Slug, 2 the Camel Slug, 3 the Slugnoid, 4 the Slug Flyer; made by 2344
    // under 0x1013EC, put where he is by 2FFA, then he is drawn, 99D74). Called, a soldier standing (093966, the routine's
    // start) goes there that frame with the Slug's number: it stands empty where he is, to be jumped into, as one met in a
    // mission. While riding, a player's word at 0x10E882 / 0x10E8A6 is the vehicle's (its address's low word)
    constexpr uint32_t kStandingPc = 0x093966, kMakeVehiclePc = 0x092ED0, kVehicleFirst = 0x092EF4;
    constexpr uint32_t kSlugNumber = 1, kSlugCode = 0x087BE8, kSlugCodeEnd = 0x088C40; // (the Slug's routines)
    constexpr int kCalledWord = 32; // (Board::featureWords: 1 for each side whose call waits)
    bool SlugAbout(const Board &b) {
        for (uint32_t object = 0x1010A4; object < 0x105A00; object += 0xA8) {
            const uint32_t at = Long(b, object);
            if (at >= kSlugCode && at < kSlugCodeEnd) {
                return true;
            }
        }
        return false;
    }
    bool AsksForVehicle(const Board &b, int side) {
        return Playing(b, side) && (Byte(b, side ? 0x10FD9D : 0x10FD97) & 0x80) != 0;
    }
    void CallVehicle(Board &b, int side) {
        if (Word(b, kVehicle[side]) == 0 && !SlugAbout(b)) {
            b.featureWords[kCalledWord + side] = 1;
        }
    }
    bool Standing(M68K &c) {
        Board &b = static_cast<Board &>(c.bus);
        const int side = c.a[6] == kSoldier[1] ? 1 : c.a[6] == kSoldier[0] ? 0 : -1;
        if (side < 0 || !b.featureWords[kCalledWord + side]) {
            return false;
        }
        b.featureWords[kCalledWord + side] = 0;
        if (Word(b, kVehicle[side]) != 0 || !InStage(b) || SlugAbout(b)) {
            return false;
        }
        c.d[0] = RomLong(b, kVehicleFirst + kSlugNumber * 4);
        c.pc = kMakeVehiclePc;
        return true;
    }

    // ---- Hit boxes ----
    // The collision test (077F98, an attacker A6 testing a box of its own, A0): the box is x, y, width, height from where the
    // object is (+0x3C, +0x40: the picture's x, and y upwards from 0x1F0 its top), turned by +0x13's bits 0 and 1; +0xA a
    // list of the kinds it can hit (0 the players, 1 all else; a word of 0xFFFF the end), 4 bytes each. What can be hit is
    // in two lists of those kinds, made anew each frame (078186: a node of 8 bytes for each of a thing's boxes, the thing's
    // long and the next node's offset in either list, a word each, 0xFFFF the end), their heads at +0x302 and +0x304 of
    // one of two tables (0x106030, 0x105CDA: one made while the other is tested against, 077C02).
    // A thing's hurt boxes are a list at +0x50: from +2, 8 bytes each as the attack's, a word of 0x8000 the end. (One with
    // +0x14 bit 6 or 7 set is still hit, and stops the shot, but takes no damage: 077F16. Shown all the same)
    constexpr uint32_t kTestAttackPc = 0x077F98;
    // An item is taken when its box (A0, x, y, width and height from where it is, never turned) meets a soldier's (the same
    // as where the soldier is hit, kept at 0x105CC6 and 0x105CCE): 05DA6A, past the item's own reasons not to (05DA84)
    constexpr uint32_t kTestPickupPc = 0x05DA84;
    constexpr uint32_t kTargetTables[2] = {0x106030, 0x105CDA};

    void PushAt(const Board &b, uint32_t object, int x, int y, int w, int h, HitBox::Kind kind, std::vector<HitBox> &out) {
        const uint8_t turned = Byte(b, object + 0x13);
        if (turned & 1) {
            x = -(x + w);
        }
        if (turned & 2) {
            y = -(y + h);
        }
        const int left = SWord(b, object + 0x3C) + x, bottom = SWord(b, object + 0x40) + y;
        const HitBox made{static_cast<float>(left), static_cast<float>(0x1F0 - (bottom + h)), static_cast<float>(left + w),
                          static_cast<float>(0x1F0 - bottom), kind, 2};
        if (made.x1 > 0 && made.x0 < 320 && made.y1 > 0 && made.y0 < 224 && made.x1 > made.x0 && made.y1 > made.y0) {
            out.push_back(made);
        }
    }
    void PushHurt(const Board &b, uint32_t object, HitBox::Kind kind, std::vector<HitBox> &out) {
        const uint32_t list = Long(b, object + 0x50);
        if (!IsRom(list)) {
            return;
        }
        for (uint32_t at = list + 2, n = 0; n < 16 && RomWord(b, at) != -0x8000; at += 8, n++) {
            PushAt(b, object, RomWord(b, at), RomWord(b, at + 2), RomWord(b, at + 4), RomWord(b, at + 6), kind, out);
        }
    }

    // The attacks tested in each of the last frames, where they were then, by the frame's number as the board counts it
    // after it (one run again, by run-ahead or online, is tested anew)
    struct Tested {
        uint64_t frame = 0;
        std::vector<HitBox> boxes;
    } g_tested[4];
    void NothingTested(const Board &b) {
        Tested &t = g_tested[(b.frame + 1) % std::size(g_tested)];
        t.frame = b.frame + 1;
        t.boxes.clear();
    }
    bool TestAttack(M68K &c) {
        const Board &b = static_cast<Board &>(c.bus);
        const uint32_t box = c.a[0];
        if (!IsRom(box)) {
            return false;
        }
        bool players = false;
        for (uint32_t at = box + 0xA, n = 0; n < 8 && RomWord(b, at) != -1; at += 4, n++) {
            players |= RomWord(b, at) == 0;
        }
        PushAt(b, c.a[6], RomWord(b, box), RomWord(b, box + 2), RomWord(b, box + 4), RomWord(b, box + 6),
               players ? HitBox::Bullet : HitBox::Shot, g_tested[(b.frame + 1) % std::size(g_tested)].boxes);
        return false;
    }
    bool TestPickup(M68K &c) {
        const Board &b = static_cast<Board &>(c.bus);
        const uint32_t box = c.a[0];
        if (IsRom(box)) {
            std::vector<HitBox> &into = g_tested[(b.frame + 1) % std::size(g_tested)].boxes;
            const int x = RomWord(b, box), y = RomWord(b, box + 2), w = RomWord(b, box + 4), h = RomWord(b, box + 6);
            const int left = SWord(b, c.a[6] + 0x3C) + x, bottom = SWord(b, c.a[6] + 0x40) + y;
            const HitBox made{static_cast<float>(left), static_cast<float>(0x1F0 - (bottom + h)), static_cast<float>(left + w),
                              static_cast<float>(0x1F0 - bottom), HitBox::Pickup, 2};
            if (made.x1 > 0 && made.x0 < 320 && made.y1 > 0 && made.y0 < 224) {
                into.push_back(made);
            }
        }
        return false;
    }
    void ReadBoxes(const Board &b, std::vector<HitBox> &out) {
        if (!InStage(b)) {
            return;
        }
        // (both tables: the one being made this frame and the one tested against; each thing once, at its place now)
        std::vector<uint32_t> seen;
        for (int kind = 1; kind >= 0; kind--) {
            for (const uint32_t table : kTargetTables) {
                uint16_t at = Word(b, table + 0x302 + static_cast<uint32_t>(kind) * 2);
                for (int n = 0; n < 200 && at < 0x300; n++, at = Word(b, table + at + 4 + static_cast<uint32_t>(kind) * 2)) {
                    const uint32_t object = Long(b, table + at);
                    if (object >> 16 == 0x10 && std::find(seen.begin(), seen.end(), object) == seen.end()) {
                        seen.push_back(object);
                        PushHurt(b, object, kind ? HitBox::Body : HitBox::Ship, out);
                    }
                }
            }
        }
        const Tested &t = g_tested[b.frame % std::size(g_tested)];
        if (t.frame == b.frame) {
            out.insert(out.end(), t.boxes.begin(), t.boxes.end());
        }
    }

    // ---- Loadout ----
    // As 09249A gives a weapon picked up, without its sound
    void GiveWeapon(Board &b, int side, int weapon) {
        const uint32_t soldier = kSoldier[side];
        if (Byte(b, soldier + 0x91) == 3) { // (a mummy holds none)
            return;
        }
        SetByte(b, soldier + 0x93, 0);
        SetByte(b, soldier + 0x92, 1);
        SetByte(b, kArms + 6 + static_cast<uint32_t>(side), static_cast<uint8_t>(weapon));
        SetByte(b, kArms + 4 + static_cast<uint32_t>(side), Rom(b, kWeaponKind + static_cast<uint32_t>(weapon)));
        SetByte(b, kArms + 2 + static_cast<uint32_t>(side), 0);
        SetWord(b, kArms + 0xC + static_cast<uint32_t>(side) * 2,
                static_cast<uint16_t>(RomWord(b, kWeaponShots + static_cast<uint32_t>(weapon) * 2)));
    }
    bool NewLife(M68K &c) {
        Board &b = static_cast<Board &>(c.bus);
        const int weapon = runngun::StartWeapon(b);
        if (weapon >= 0 && Byte(b, kBiosMode) == 2 && (c.a[6] == kSoldier[0] || c.a[6] == kSoldier[1])) {
            GiveWeapon(b, c.a[6] == kSoldier[1] ? 1 : 0, weapon);
        }
        return false;
    }
    void InfiniteAmmo(Board &b) {
        for (int side = 0; side < 2; side++) {
            const int weapon = Byte(b, kArms + 6 + static_cast<uint32_t>(side));
            const uint32_t shots = kArms + 0xC + static_cast<uint32_t>(side) * 2;
            if (InStage(b) && Playing(b, side) && weapon < 5) {
                const int full = RomWord(b, kWeaponShots + static_cast<uint32_t>(weapon) * 2);
                if (SWord(b, shots) < full) {
                    SetWord(b, shots, static_cast<uint16_t>(full));
                }
            }
        }
    }

    // Invincibility: the game's own switch for it (a bit its developers' settings kept, cleared at power-on: 000898), which
    // every soldier and vehicle reads before it can be hurt (094D5C, 088920, 06B78C, 0D36AE)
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

    // A vehicle's armour is its rider's word at +0x18 (0D42D8: 0x10 off it a hit; the vehicle's +0x4E is set from it)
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
            if (InStage(b) && Playing(b, side) && Byte(b, kStatus[side] + 0x82) < kFullLives) {
                SetByte(b, kStatus[side] + 0x82, kFullLives);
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
                AddHook(kTestAttackPc, "attack tested", TestAttack);
                AddHook(kTestPickupPc, "item tested", TestPickup);
                AddHook(kStandingPc, "standing", Standing);
            }
        };
        f.stage = CurrentStage;
        f.inStage = InStage;
        f.inGame = InGame;
        f.unseenTo = UnseenTo;
        f.weapons = {"Shotgun", "Rocket Launcher", "Flame Shot", "Heavy Machine Gun", "Laser Gun"};
        f.infiniteAmmo = InfiniteAmmo;
        f.invincible = Invincible;
        f.infiniteHealth = InfiniteArmour;
        f.infiniteLives = InfiniteLives;
        f.infiniteBombs = InfiniteGrenades;
        f.infiniteTime = InfiniteTime;
        f.boxes = ReadBoxes;
        f.boxKinds = (1u << HitBox::Ship) | (1u << HitBox::Bullet) | (1u << HitBox::Body) | (1u << HitBox::Shot) |
                     (1u << HitBox::Pickup);
        f.vehicle = "Slug";
        f.vehicleButton = "D";
        f.asks = AsksForVehicle;
        f.callVehicle = CallVehicle;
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
        say("hit_box_ship", "Player", "Where a soldier, and a vehicle, can be hit.");
        say("hit_box_bullet", "Enemy attacks", "Enemy fire, blasts and blades, on the frames they can hit.");
        say("hit_box_body", "Enemies", "Enemies and whatever else your shots can hit.");
        say("hit_box_shot", "Player attacks", "Your shots, grenades, blasts and knife, as the game tests them.");
        say("hit_box_pickup", "Pickups", "Where an item is taken: it meets the soldier's box.");
        static const auto before = g.beforeFrame;
        g.beforeFrame = [](Board &b, const std::vector<int> &values) {
            NothingTested(b);
            before(b, values);
        };
        return g;
    }();
    return game;
}

} // namespace neogecomp
