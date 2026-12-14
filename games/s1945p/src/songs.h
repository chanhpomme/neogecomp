// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Strikers 1945 Plus: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x20, "in_the_name_of_strikers", "In The Name of Strikers (Main Title)"},
        {0x21, "strikers_scramble", "Strikers Scramble (Player Select)"},
        {0x22, "mission_1", "Mission 1"},
        {0x23, "mission_2", "Mission 2"},
        {0x24, "mission_3", "Mission 3"},
        {0x25, "mission_4", "Mission 4"},
        {0x26, "mission_5", "Mission 5"},
        {0x27, "mission_6", "Mission 6"},
        {0x28, "mission_7", "Mission 7"},
        {0x29, "mission_8", "Mission 8"},
        {0x2A, "bosses_2_4", "Bosses 2, 4"},
        {0x2B, "bosses_1_3", "Bosses 1, 3"},
        {0x2C, "bosses_5_6_7", "Bosses 5, 6, 7"},
        {0x2D, "last_boss", "Last Boss"},
        {0x2E, "mission_over", "Mission Over", true},
        {0x2F, "ranking", "Ranking"},
        {0x30, "end_report", "End Report"},
        {0x31, "neo_geo_logo", "Neo Geo Logo", true},
    };
}

} // namespace neogecomp
