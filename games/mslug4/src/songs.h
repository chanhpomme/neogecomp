// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Metal Slug 4: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Its sound program is SNK's own of these years, with 19 pieces of music (0x21-0x33: the table at the M1's 0x3038).
// Each is named by where the game asks for it: the missions' parts (each part's record, 0B972C: +0x10 its music), and
// the screens and moments it was heard asked for at (the sound program's requests logged as the game ran). Those not
// seen asked for keep their numbers; no soundtrack titles are matched here.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "mission_3", "Mission 3"},
        {0x22, "mission_2", "Mission 2"},
        {0x23, "song_23", "Song 23"},
        {0x24, "how_to_play", "How to play"},
        {0x25, "mission_complete", "Mission complete"},
        {0x26, "song_26", "Song 26"},
        {0x27, "soldier_select", "Soldier select"},
        {0x28, "mission_4", "Mission 4"},
        {0x29, "mission_5", "Mission 5"},
        {0x2A, "mission_1", "Mission 1"},
        {0x2B, "final_mission", "Final Mission"},
        {0x2C, "final_mission_boss", "Final Mission, the boss"},
        {0x2D, "final_mission_before_the_boss", "Final Mission, before the boss"},
        {0x2E, "final_mission_end", "Final Mission, the end"},
        {0x2F, "song_2f", "Song 2F"},
        {0x30, "song_30", "Song 30"},
        {0x31, "song_31", "Song 31"},
        {0x32, "opening", "The opening"},
        {0x33, "boss", "A boss (Missions 2 and 5)"},
    };
}

} // namespace neogecomp
