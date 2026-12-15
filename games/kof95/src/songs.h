// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// The King of Fighters '95: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "k_o_f_95", "K.O.F. '95 (Title)", true},
        {0x22, "funky_esaka", "Funky Esaka (Japan Stage)"},
        {0x23, "prisoner", "Prisoner (Korea Stage)"},
        {0x24, "desert_requiem", "Desert Requiem (Middle East Stage)"},
        {0x25, "shuddering_gong", "Shuddering Gong (China Stage)"},
        {0x26, "club_m_flute_in_the_sky", "Club-M ~Flute in the Sky~ (Mediterranean Sea Stage)"},
        {0x27, "art_and_fighting_to_sway_a", "Art and Fighting ~To Sway a Man's Heart~ (USA Stage)"},
        {0x28, "bass_crawling_on_the_ground", "Bass Crawling on the Ground (UK Stage)"},
        {0x29, "stormy_saxophone", "Stormy Saxophone (USA Stage)"},
        {0x2A, "hal_bass_and_melody", "HAL, Bass and Melody (Final Boss Stage 1)"},
        {0x2B, "the_sunset_sky_part_vi_liebe", "The Sunset Sky Part VI ~ Liebe (Staff Roll)"},
        {0x2C, "raging_waves_select", "Raging Waves Select (Team Select)"},
        {0x2D, "weeping_r_sorrowful_d", "Weeping R - Sorrowful D (Rugal Demo 1, 3)"},
        {0x2E, "weeping_r_sorrowful_d_2e", "Weeping R - Sorrowful D (Rugal Demo 2)"},
        {0x30, "spring_of_this_world", "Spring of this World (Victory Demo)", true},
        {0x31, "vortex_of_desire", "Vortex of Desire (Game Over)", true},
        {0x33, "hymn_for_rugal", "Hymn for Rugal (Rugal Appearance Demo)"},
        {0x34, "kid", "Kid (Ending 1)"},
        {0x35, "goodbye_mr_tear", "Goodbye Mr. Tear (Ending 2)"},
        {0x36, "farewell_youth", "Farewell! Youth (Ending 3)"},
        {0x37, "guitar_omega_and_rugal", "Guitar, Omega and Rugal (Final Boss Stage 2)"},
        {0x38, "demon_select", "Demon Select (Game Select)"},
        {0x39, "rugal_elimination", "Rugal Elimination (Rugal Elimination Demo)"},
        {0x3A, "k_o_f_95_3a", "K.O.F. '95 (MVS Title)"},
        {0x50, "shuddering_gong_50", "Shuddering Gong (China Stage) (another version)"},
        {0x5F, "neo_geo_opening_theme", "Neo-Geo Opening Theme", true},
    };
}

} // namespace neogecomp
