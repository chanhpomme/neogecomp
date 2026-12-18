// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Metal Slug 3: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Its sound program has 32 pieces of music (0x20-0x3F: the table at the M1's 0x84). Each is named by the parts of the
// missions that ask for it (each part's record, 0ECE78: +0x10 its music); only Mission 1's theme has its soundtrack
// title here, the rest's titles not yet matched, and those no part asks for (jingles, bosses, the screens between) are
// named by their numbers.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x20, "song_20", "Song 20"},
        {0x21, "song_21", "Song 21"},
        {0x22, "song_22", "Song 22"},
        {0x23, "song_23", "Song 23"},
        {0x24, "mission_4_boss", "Mission 4, the boss"},
        {0x25, "blue_water_fangs", "BLUE WATER FANGS (Mission 1)"},
        {0x26, "mission_1_under_the_sea", "Mission 1, under the sea"},
        {0x27, "caves", "Mission 1, the cave; Mission 4, the green caves; Final Mission"},
        {0x28, "mission_2", "Mission 2"},
        {0x29, "mission_2_caves", "Mission 2, the caves and cliffs"},
        {0x2A, "mission_3_submarine", "Mission 3, the submarine"},
        {0x2B, "mission_4", "Mission 4, the desert"},
        {0x2C, "mission_4_pyramid", "Mission 4, the pyramid"},
        {0x2D, "final_mission_sky", "Final Mission, the sky"},
        {0x2E, "song_2e", "Song 2E"},
        {0x2F, "mission_3_harbour", "Mission 3, the harbour; Final Mission, the grassland"},
        {0x30, "final_mission_boss", "Final Mission, the last boss"},
        {0x31, "mission_4_halls", "Mission 4, inside the pyramid"},
        {0x32, "final_mission_mothership", "Final Mission, the mothership"},
        {0x33, "song_33", "Song 33"},
        {0x34, "final_mission_corridors", "Final Mission, the corridors"},
        {0x35, "mission_3_under_the_sea", "Mission 3, under the sea"},
        {0x36, "mission_4_temple", "Mission 4, the temple"},
        {0x37, "mission_3_wharf", "Mission 3, the wharf"},
        {0x38, "final_mission_flesh", "Final Mission, the flesh"},
        {0x39, "final_mission_halls", "Final Mission, the red halls"},
        {0x3A, "song_3a", "Song 3A"},
        {0x3B, "final_mission_rockets", "Final Mission, the rockets"},
        {0x3C, "mission_3", "Mission 3"},
        {0x3D, "mission_3_cave", "Mission 3, the flooded cave"},
        {0x3E, "final_mission", "Final Mission, the opening"},
        {0x3F, "song_3f", "Song 3F"},
    };
}

} // namespace neogecomp
