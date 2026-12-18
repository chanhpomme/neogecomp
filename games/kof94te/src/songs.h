// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// The King of Fighters '94: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "jungle_bouncer", "Jungle Bouncer (Brazil)"},
        {0x22, "hey", "Hey! (England)"},
        {0x23, "ryuuko_no_hen", "Ryuuko no Hen (Mexico)"},
        {0x24, "slum_no_5", "Slum No. 5 (America)"},
        {0x25, "napolitan_blues", "Napolitan Blues (Italy)"},
        {0x26, "esaka", "Esaka (Japan)"},
        {0x27, "fear", "Fear (Korea)"},
        {0x28, "psycho_soldier_k_o_f_version", "Psycho Soldier \"K.O.F Version\" (China)"},
        {0x29, "duel_r_d", "Duel R&D (Boss 1)"},
        {0x2A, "the_king_of_fighters_94", "The King of Fighters '94 (Title)", true},
        {0x2B, "showdown_r_d", "Showdown R&D (Boss 2)"},
        {0x2C, "sunset_sky_part_4_papaya", "Sunset Sky Part 4 \"PAPAYA Version\" (Ending 2-2)"},
        {0x2D, "the_king_of_fighters_94_2d", "The King of Fighters '94 (MVS Title)"},
        {0x30, "clear", "Clear", true},
        {0x31, "continue_game_over", "Continue ~ Game Over", true},
        {0x32, "the_choice_of_death_or", "The Choice of Death or Humiliation (Player Selection)"},
        {0x34, "um", "Um... (Demo After Boss 1)"},
        {0x35, "going_to_r_d", "Going to R&D (Intermission)"},
        {0x40, "pre_bon", "Pre Bon (Ending 1)", true},
        {0x41, "happy_jah_dont_you_have_it", "HAPPY JAH! Don't You Have It? (Ending 2-1)"},
        {0x50, "untitled_50", "Untitled (37 seconds)", true},
        {0x51, "opening", "Opening (attract mode)", true},
        {0x52, "untitled_52", "Untitled (42 seconds)", true},
        {0x53, "untitled_53", "Untitled (60 seconds)", true},
        {0x54, "untitled_54", "Untitled (60 seconds)", true},
        {0x55, "untitled_55", "Untitled (60 seconds)", true},
        {0x5F, "neo_geo_logo", "Neo Geo Logo", true},
    };
}

} // namespace neogecomp
