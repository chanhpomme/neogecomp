// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Metal Slug 5: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Its sound program is SNK's own of these years, with 48 songs (0x21-0x50: the table at the M1's 0x3038); and the
// missions' own music is recorded, samples the program plays by command 19 (D0 to E0, here 0x1D0 to 0x1E0). Each is named
// by where the game asks for it: the missions' parts (each part's record, 047540: +0x10 its sample) and the screens and
// moments it was heard asked for at (the sound program's requests logged as the game ran). Those not seen asked for
// keep their numbers; no soundtrack titles are matched here.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "song_21", "Song 21"},
        {0x22, "song_22", "Song 22"},
        {0x23, "song_23", "Song 23"},
        {0x24, "song_24", "Song 24"},
        {0x25, "song_25", "Song 25"},
        {0x26, "song_26", "Song 26"},
        {0x27, "song_27", "Song 27"},
        {0x28, "song_28", "Song 28"},
        {0x29, "song_29", "Song 29"},
        {0x2A, "song_2a", "Song 2A"},
        {0x2B, "song_2b", "Song 2B"},
        {0x2C, "song_2c", "Song 2C"},
        {0x2D, "song_2d", "Song 2D"},
        {0x2E, "song_2e", "Song 2E"},
        {0x2F, "song_2f", "Song 2F"},
        {0x30, "mission_1_beside", "Mission 1, beside its theme"},
        {0x31, "song_31", "Song 31"},
        {0x32, "song_32", "Song 32"},
        {0x33, "song_33", "Song 33"},
        {0x34, "mission_1_boss", "Mission 1, the boss"},
        {0x35, "song_35", "Song 35"},
        {0x36, "song_36", "Song 36"},
        {0x37, "song_37", "Song 37"},
        {0x38, "mission_5_beside", "Mission 5, beside its theme"},
        {0x39, "song_39", "Song 39"},
        {0x3A, "song_3a", "Song 3A"},
        {0x3B, "song_3b", "Song 3B"},
        {0x3C, "how_to_play", "How to play"},
        {0x3D, "song_3d", "Song 3D"},
        {0x3E, "soldier_select", "Soldier select"},
        {0x3F, "song_3f", "Song 3F"},
        {0x40, "song_40", "Song 40"},
        {0x41, "song_41", "Song 41"},
        {0x42, "song_42", "Song 42"},
        {0x43, "song_43", "Song 43"},
        {0x44, "song_44", "Song 44"},
        {0x45, "song_45", "Song 45"},
        {0x46, "song_46", "Song 46"},
        {0x47, "song_47", "Song 47"},
        {0x48, "song_48", "Song 48"},
        {0x49, "song_49", "Song 49"},
        {0x4A, "song_4a", "Song 4A"},
        {0x4B, "opening", "The opening"},
        {0x4C, "song_4c", "Song 4C"},
        {0x4D, "song_4d", "Song 4D"},
        {0x4E, "mission_2_boss", "Mission 2, the boss"},
        {0x4F, "song_4f", "Song 4F"},
        {0x50, "song_50", "Song 50"},
        {0x1D0, "mission_3", "Mission 3"},
        {0x1D1, "mission_4_sea", "Mission 4, under the sea"},
        {0x1D2, "mission_1", "Mission 1 (the jungle)"},
        {0x1D3, "mission_2_factory", "Mission 2, the lift and the passage"},
        {0x1D4, "song_1d4", "Song 1D4"},
        {0x1D5, "mission_5", "Mission 5"},
        {0x1D6, "song_1d6", "Song 1D6"},
        {0x1D7, "mission_1_ruins", "Mission 1, the ruins"},
        {0x1D8, "mission_2", "Mission 2 (the canyon)"},
        {0x1D9, "song_1d9", "Song 1D9"},
        {0x1DA, "song_1da", "Song 1DA"},
        {0x1DB, "song_1db", "Song 1DB"},
        {0x1DC, "song_1dc", "Song 1DC"},
        {0x1DD, "mission_4", "Mission 4 (the dock)"},
        {0x1DE, "mission_5_boss_inside", "Mission 5, inside the boss"},
        {0x1DF, "song_1df", "Song 1DF"},
        {0x1E0, "song_1e0", "Song 1E0"},
    };
}

} // namespace neogecomp
