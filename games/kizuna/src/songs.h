// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Kizuna Encounter: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "slum_quarters", "Slum Quarters"},
        {0x22, "highway_tollgate", "Highway Tollgate"},
        {0x23, "under_construction_skyscraper", "Under Construction Skyscraper 150F"},
        {0x24, "rear_waterway", "Rear Waterway"},
        {0x25, "extraordinary", "Extraordinary (Bonus Stage)"},
        {0x2B, "king_leos_palace", "King Leo's Palace"},
        {0x2C, "strange_dimension", "Strange Dimension"},
        {0x2D, "sorrow", "Sorrow (Staff Roll)"},
        {0x2E, "full_name", "Full Name (Name Entry)"},
        {0x2F, "super_fighting_techniques_2f", "Super Fighting Techniques (Opening Demo, Fuu'un Super Tag Battle) (another version)", true},
        {0x30, "arrival_3", "Arrival 3 (After Staff Roll, King Leo Enters)"},
        {0x31, "arrival_1", "Arrival 1 (King Leo Enters)"},
        {0x32, "selection", "Selection (Character Select)"},
        {0x33, "completion", "Completion (Any Stage Clear)"},
        {0x34, "arrival_2", "Arrival 2 (Jyazu Enters)"},
        {0x35, "the_end_of_the_battle", "The End of the Battle (Ending)"},
        {0x36, "again", "Again (Continue)"},
        {0x37, "super_fighting_techniques", "Super Fighting Techniques (Opening Demo, Fuu'un Super Tag Battle)", true},
        {0x38, "defeat_1", "Defeat 1 (Any Stage Lost 1 / For King Leo, Jyazu)"},
        {0x39, "defeat_2", "Defeat 2 (Any Stage Lost 2 / Except King Leo, Jyazu)"},
        {0x3A, "super_fighting_techniques_3a", "Super Fighting Techniques (Opening Demo, Kizuna Encounter)", true},
        {0x3B, "super_fighting_techniques_3b", "Super Fighting Techniques (MVS Title)", true},
        {0x50, "regret", "Regret (Game Over)", true},
    };
}

} // namespace neogecomp
