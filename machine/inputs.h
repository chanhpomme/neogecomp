// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// The cabinet's controls as every board here is given them: a bit each, set while held.
#pragma once

#include <cstdint>

namespace neogecomp {

enum : uint32_t {
    kInUp = 1u << 0,
    kInDown = 1u << 1,
    kInLeft = 1u << 2,
    kInRight = 1u << 3,
    kInButton1 = 1u << 4,
    kInButton2 = 1u << 5,
    kInButton3 = 1u << 6,
    kInButton4 = 1u << 7,
};
enum : uint32_t {
    kSysService = 1u << 0, // the service coin
    kSysTest = 1u << 1,    // the test button on the JAMMA edge
    kSysCoin1 = 1u << 2,
    kSysCoin2 = 1u << 3,
    kSysStart1 = 1u << 4,
    kSysStart2 = 1u << 5,
    kSysTestButton = 1u << 8, // the board's test button (the MVS's, by the JAMMA edge)
    // A third player's controls, for a game whose game.cfg says `players = 3` (the port reads a third pad for it): the
    // board has two controller ports, so they ride in the switches' high bits, which nothing of the board reads and every
    // record of the controls keeps (replays, input logs, rewind, run-ahead): the stick and buttons as a player's bits
    // (kInUp..kInButton4) shifted up by kSysPlayer3Shift, and the player's Start. The game's own code reads them
    // (games/sdodgeb/src/coop.cpp). Not online: only two players' controls go between the machines
    kSysPlayer3 = 0xFFu << 16,
    kSysStart3 = 1u << 24,
};
constexpr int kSysPlayer3Shift = 16;
// (the third player's stick and buttons, as a player's bits, from the switches)
constexpr uint32_t Player3(uint32_t system) {
    return (system & kSysPlayer3) >> kSysPlayer3Shift;
}

} // namespace neogecomp
