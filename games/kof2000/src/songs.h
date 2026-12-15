// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// The King of Fighters 2000: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed: tools/song_time.py) and by the screens it is asked for in, where those were
// seen; songs of the same length that were not seen go by their order (VGMRips', which is the soundtrack's). Ones
// nothing settles are listed as untitled; 2F plays nothing.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "00", "00", true},
        {0x22, "kd_0084", "KD-0084"},
        {0x23, "terry_115", "Terry 115"},
        {0x24, "beauty_and_the_beast", "Beauty & the Beast"},
        {0x25, "the_trooper", "The Trooper"},
        {0x26, "will", "Will"},
        {0x27, "come_up_smiling", "Come Up Smiling"},
        {0x28, "wild_party", "Wild Party"},
        {0x29, "untitled_29", "Untitled (8 seconds)"},
        {0x2A, "slasher_zero", "Slasher Zero"},
        {0x2B, "untitled_2b", "Untitled (5 seconds)"},
        {0x2C, "goodbye_esaka", "Goodbye Esaka"},
        {0x2D, "inner_shade", "Inner Shade"},
        {0x2E, "stormy_scream", "Stormy Scream"},
        {0x31, "cat_tail", "Cat Tail"},
        {0x32, "untitled_32", "Untitled (125 seconds)"},
        {0x33, "untitled_33", "Untitled (8 seconds)"},
        {0x34, "untitled_34", "Untitled (2 seconds)", true},
        {0x35, "dream_eater", "Dream Eater"},
        {0x38, "be_ta_force", "Be-Ta Force"},
        {0x39, "be_ta_force_loop", "Be-Ta Force (loop only)"},
        {0x3A, "lv_4", "LV-4", true},
        {0x3B, "sukuwarelu", "Sukuwarelu", true},
        {0x3C, "lv_1", "LV-1", true},
        {0x40, "crystal_type_1", "Crystal <Type 1>", true},
        {0x41, "crystal_type_2", "Crystal <Type 2>", true},
        {0x42, "crystal_type_3", "Crystal <Type 3>", true},
        {0x43, "crystal_type_4", "Crystal <Type 4>", true},
        {0x44, "crystal_type_5", "Crystal <Type 5>", true},
        {0x45, "untitled_45", "Untitled (123 seconds)", true},
        {0x46, "crystal_type_6", "Crystal <Type 6>", true},
        {0x47, "crystal_type_7", "Crystal <Type 7>", true},
        {0x48, "crystal_type_8", "Crystal <Type 8>", true},
        {0x49, "crystal_type_9", "Crystal <Type 9>", true},
        {0x4A, "crystal_type_a", "Crystal <Type A>", true},
    };
}

} // namespace neogecomp
