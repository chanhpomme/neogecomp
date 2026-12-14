// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// The King of Fighters 2002: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "2002", "2002 (Title)", true},
        {0x22, "2002_30sec", "2002 [30sec] (30-Second Title)", true},
        {0x23, "tears", "Tears ('99 Kyo)"},
        {0x24, "stormy_saxophone_2", "Stormy Saxophone 2 ('96 Iori)"},
        {0x25, "lets_go_to_seoul", "Let's Go to Seoul (Kim \"Fatal Fury 2\")"},
        {0x26, "bloody", "Bloody ('98 New Face Team)"},
        {0x27, "jungle_bouncer", "Jungle Bouncer (Ikari Team)"},
        {0x28, "esaka", "Esaka? ('98 Kyo)"},
        {0x29, "continue", "Continue (Continue ~ Game Over)", true},
        {0x2A, "j", "J (Japan Stage)"},
        {0x2B, "deserted_town", "Deserted Town (Cambodia Stage)"},
        {0x2C, "how_to_play", "How to Play"},
        {0x2D, "select", "Select (Player Select)"},
        {0x2E, "progress", "Progress (Korea Stage)"},
        {0x2F, "revival", "Revival (Rugal Entrance Demo)", true},
        {0x30, "last_dance", "Last Dance (Boss Stage)"},
        {0x31, "challenger", "Challenger (Joining In)", true},
        {0x32, "untitled_32", "Untitled (21 seconds)", true},
        {0x33, "medley_raging_flame_of_the", "Medley: Raging Flame of the Earth ('98 Secret Orochi Team)"},
        {0x34, "the_netherlands", "The Netherlands (Holland Stage)"},
        {0x35, "kd_0079", "KD-0079 ('99 Team)"},
        {0x36, "at_last", "At Last (Rugal Elimination Demo ~ Ending)", true},
        {0x37, "tacos_dance", "Tacos Dance (Mexico Stage)"},
        {0x38, "red_wind", "Red Wind (China Stage)"},
        {0x39, "moment_of_temptation", "Moment of Temptation ('97 Team)"},
        {0x3A, "napolitan_trance", "Napolitan Trance (Italy Stage)"},
        {0x3B, "festive_mood", "Festive Mood (Staff Roll)"},
        {0x3C, "kurikinton", "Kurikinton (Fatal Fury Team)"},
        {0x3D, "kd_0084", "KD-0084 (2000 Hero Team)"},
        {0x3E, "psycho_soldier", "Psycho Soldier (Psycho Soldier Team)"},
        {0x3F, "beauty_the_beast", "Beauty & the Beast (Art of Fighting Team)"},
        {0x40, "diet", "Diet (Women Fighters Team)"},
    };
}

} // namespace neogecomp
