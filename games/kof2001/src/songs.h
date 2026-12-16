// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// The King of Fighters 2001: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed: tools/song_time.py) and by the screens it is asked for in, where those were
// seen; songs of the same length that were not seen go by their order. Ones nothing settles are listed as untitled; 39
// plays nothing.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "nests_opening_1", "NESTS Body Enhancement Project Theme <Opening Ver. 1.0>", true},
        {0x22, "untitled_22", "Untitled (20 seconds)"},
        {0x23, "20_0", "20 0"},
        {0x24, "i_am_the_strongest", "I Am the Strongest"},
        {0x25, "untitled_25", "Untitled"},
        {0x26, "kyokugen_fight", "Kyokugen Fight"},
        {0x27, "the_undying_sun", "The Undying Sun"},
        {0x28, "untitled_28", "Untitled"},
        {0x29, "untitled_29", "Untitled (78 seconds)"},
        {0x2A, "the_invincible_flame", "The Invincible Flame"},
        {0x2B, "the_queen_of_fighters", "The Queen of Fighters"},
        {0x2C, "untitled_2c", "Untitled"},
        {0x2D, "psycho_guys", "Psycho Guys"},
        {0x2E, "naeryeo_chagi", "Naeryeo Chagi"},
        {0x2F, "untitled_2f", "Untitled"},
        {0x30, "all_ok", "All OK!"},
        {0x31, "my_whip", "My Whip"},
        {0x32, "fighting_spirit_no_1", "Fighting Spirit No. 1", true},
        {0x33, "fighting_spirit_no_3", "Fighting Spirit No. 3"},
        {0x34, "fighting_spirit_no_2", "Fighting Spirit No. 2", true},
        {0x35, "untitled_35", "Untitled (168 seconds)"},
        {0x36, "untitled_36", "Untitled (16 seconds)"},
        {0x37, "untitled_37", "Untitled (52 seconds)"},
        {0x38, "untitled_38", "Untitled (18 seconds)"},
        {0x3A, "ending_joy", "The King of Fighters 2001 Ending (Joy)"},
        {0x3B, "ending_anger", "The King of Fighters 2001 Ending (Anger)"},
        {0x3C, "ending_sadness", "The King of Fighters 2001 Ending (Sadness)"},
        {0x3D, "ending_pleasure", "The King of Fighters 2001 Ending (Pleasure)"},
        {0x3E, "untitled_3e", "Untitled (122 seconds)"},
    };
}

} // namespace neogecomp
