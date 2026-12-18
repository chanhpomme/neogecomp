// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Super Dodge Ball: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order. Named for where
// the game asks for them (found by playing and logging the sound commands); no titles could be sourced. The match
// songs are one for each court (four of them were met in play: 83, 86, 87 and 84).
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x82, "untitled_82", "Untitled"},
        {0x83, "match_83", "Match (a court)"},
        {0x84, "match_84", "Match (a court)"},
        {0x85, "untitled_85", "Untitled"},
        {0x86, "match_86", "Match (a court)"},
        {0x87, "match_87", "Match (a court)"},
        {0x88, "untitled_88", "Untitled"},
        {0x89, "untitled_89", "Untitled"},
        {0x8A, "team_select", "Team select (and Continue)"},
        {0x8B, "cutscene", "Opponent's cutscene"},
        {0x8C, "untitled_8c", "Untitled"},
        {0x8D, "untitled_8d", "Untitled", true},
        {0x8E, "untitled_8e", "Untitled"},
        {0x8F, "untitled_8f", "Untitled"},
        {0x90, "title", "Title"},
    };
}

} // namespace neogecomp
