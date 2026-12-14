// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
//
// The player's own cheats: other emulators' cheat files, named after the ROM set they are for (docs/CHEATS.md):
//   <set>.ini  FB Neo's
//   <set>.dat  Nebula's and Kawaks', which FB Neo reads too
//   <set>.xml  MAME's (the one of that name in cheat.7z)
// Each is read into steps on the board's work RAM (100000-10FFFF), made before a frame runs. What cannot be done that
// way (a change to the program, which is translated here; the sound processor's memory) is left out, and said why.
// Nothing here knows the port: port/main.cpp has the files found, the menu's rows made and BeforeFrame called.
#pragma once

#include <cstddef>
#include <cstdint>
#include <deque>
#include <filesystem>
#include <string>
#include <vector>

namespace neogecomp::cheats {

// An expression as MAME's cheats have them ("maincpu.pb@10A83A=60", "(frame % 120 == 0) AND (param != 2)"): its parts,
// each after those it is made of; the last is the whole
struct Node {
    enum Op : uint8_t {
        Number, Param, Frame, Temp, Memory,                 // (Memory: `size` bytes at a)
        Not, BitNot, Negate, ToBcd, FromBcd,                // of a
        Mul, Div, Mod, Add, Sub, Shl, Shr, Lt, Le, Gt, Ge,  // of a and b
        Eq, Ne, BitAnd, BitXor, BitOr, And, Or, Assign
    } op = Number;
    uint8_t size = 1;
    uint64_t number = 0; // (a Number's value, a Temp's place)
    int a = -1, b = -1;
};
using Expression = std::vector<Node>;

struct Step {
    int choice = 0;               // only with this choice; 0: with any
    Expression when;              // only while this is not 0; empty: always
    std::vector<Expression> what; // in order
};

struct Choice {
    std::string label;
    uint64_t param = 0;
};

struct Cheat {
    std::string title, description;
    std::vector<Choice> choices; // (Off is not one of them: a chosen value of 0 is Off, 1 the first of these)
    // As it is switched on; before every frame while it is on; as a choice is chosen; as it is switched off
    std::vector<Step> on, run, change, off;
    size_t temps = 0; // (how many of MAME's temp0, temp1, ... it uses)

    bool Once() const { return run.empty(); } // (does its work as it is chosen, and no more)
};

struct File {
    std::vector<Cheat> cheats;
    std::vector<std::string> skipped; // "title: why", each cheat left out
};

File ReadFbneo(const std::string &text);
File ReadNebula(const std::string &text);
File ReadMame(const std::string &text);

// Every cheat of the set's files in `folders`: of each kind of file, the first folder's that has one. A title two files
// share is told apart. What was read and what was left out is added to `log`, a line each
std::vector<Cheat> ReadFolders(const std::vector<std::filesystem::path> &folders, const std::string &set, std::vector<std::string> &log);

// The cheats in play
class InPlay {
  public:
    void Set(std::vector<Cheat> cheats);
    const std::vector<Cheat> &Cheats() const { return m_cheats; }
    // Before the board runs frame `frame`, shown or not: `chosen` is each cheat's choice, `ram` the 64 KB of work RAM as
    // the 68000 has it. A frame run again (run-ahead, early frame) finds the cheats as they were before it the first
    // time, so that what a cheat does once is not lost with the frame taken back, nor what it counts counted twice
    void BeforeFrame(uint8_t *ram, uint64_t frame, const std::vector<int> &chosen);

  private:
    struct State {
        uint64_t frame = 0;
        std::vector<int> chosen;
        std::vector<uint64_t> temps;
    };
    std::vector<Cheat> m_cheats;
    std::vector<size_t> m_tempsAt; // (each cheat's first temp in State::temps)
    State m_now;
    std::deque<State> m_before; // (as they were before each of the last frames)
};

} // namespace neogecomp::cheats
