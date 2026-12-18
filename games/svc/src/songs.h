// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// SNK vs. Capcom: SVC Chaos: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are the soundtrack CD's (CPCA-1081), its Japanese ones in English. The stages', the title's, the select
// screen's and the fights' were matched by the screens they are asked for in; the last three stages' by the game's own
// table of songs by stage; the endings' by the CD's order (seven in a row, A to G); the staff roll's by its length.
// Ones nothing settles are listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "ruined_town", "Ruined Town (Abandoned Factory)"},
        {0x22, "church_groove", "Church Groove (Church)"},
        {0x23, "sacred_ground", "Sacred Ground (Temple)"},
        {0x24, "colors", "Colors (Forest)"},
        {0x25, "empty_sky", "Empty Sky (Abandoned Station)"},
        {0x26, "unknown_land", "From a Land Nobody Knows (Power Generation Room)"},
        {0x27, "last_struggle", "The Last Struggle (Boss)"},
        {0x28, "poem_of_heaven", "SVC Poem of Heaven (Heaven)"},
        {0x29, "poem_of_hell", "SVC Poem of Hell (Hell)"},
        {0x2A, "select", "Select (Player Select)"},
        {0x2B, "sign", "Sign (Stage Start)", true},
        {0x2C, "darkness", "Darkness (Boss Stage Start)", true},
        {0x2D, "overture_heaven", "Overture: Heaven (Heaven Stage Start)", true},
        {0x2E, "overture_hell", "Overture: Hell (Hell Stage Start)", true},
        {0x2F, "fate", "Fate (Before the Fight)", true},
        {0x30, "win_svc", "WIN SVC (Victory)", true},
        {0x31, "wind_of_struggle", "Wind of the Struggle (Title)", true},
        {0x32, "untitled_32", "Untitled (19 seconds, repeating)"},
        {0x33, "run_to_the_dark", "Run to the dark (Ending A)"},
        {0x34, "its_so_cool", "It's so Cool! (Ending B)"},
        {0x35, "moments_rest", "A Moment's Rest (Ending C)"},
        {0x36, "heyeyey", "Heyeyey! (Ending D)"},
        {0x37, "silence", "Silence (Ending E)"},
        {0x38, "preparedness", "Preparedness (Ending F)"},
        {0x39, "far_out", "Far out (Ending G)"},
        {0x3A, "untitled_3a", "Untitled (7 seconds, before the boss)", true},
        {0x3B, "ko", "KO", true},
        {0x3C, "left_bank", "Left Bank (Staff Roll)"},
        {0x3D, "countdown_to_defeat", "Countdown to Defeat (Continue)", true},
        {0x3E, "g_over", "G_Over (Game Over)", true},
        {0x3F, "untitled_3f", "Untitled (18 seconds)", true},
        {0x40, "unexpected_battle", "Unexpected Battle (Extra Stage)"},
    };
}

} // namespace neogecomp
