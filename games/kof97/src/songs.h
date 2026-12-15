// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// The King of Fighters '97: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "4th_fire", "4th Fire (Title)", true},
        {0x22, "winner", "Winner (Victory Demo)", true},
        {0x23, "order", "Order (Player Select)"},
        {0x24, "h_c_c", "H.C.C (Joining In Player Select)"},
        {0x25, "satella_view", "Satella View (Pre-Bout Demo)", true},
        {0x26, "memory", "Memory (Demo 1-1)"},
        {0x27, "everything_is_for_the", "Everything is for the Awakening (Demo 2)"},
        {0x28, "enlightenment", "Enlightenment (Demo 3)"},
        {0x29, "episode_i", "Episode I (Ending 1)"},
        {0x2A, "episode_ii", "Episode II (Ending 2)"},
        {0x2B, "episode_iii", "Episode III (Ending 3)"},
        {0x2C, "count_down", "Count Down (Continue)", true},
        {0x2D, "s_n_n_w", "S.N.N.W (Midway Demo)"},
        {0x2E, "untitled_2e", "Untitled (23 seconds)"},
        {0x2F, "maniac_sense", "Maniac Sense (Demo 1-2)"},
        {0x30, "japan", "Japan (Japan Stage)"},
        {0x31, "bari", "Bari (Bali Stage)"},
        {0x32, "china", "China (China Stage)"},
        {0x33, "korea", "Korea (Korea Stage)"},
        {0x34, "monaco", "Monaco (Monaco Stage)"},
        {0x35, "america", "America (America Stage)"},
        {0x36, "futari", "Futari (?\??\? Stage)"},
        {0x37, "episode_x", "Episode X (Ending 4-1)", true},
        {0x38, "crime_and_punishment", "Crime and Punishment (Ending 4-2)"},
        {0x39, "last_fire", "Last Fire (Ending 4-3)", true},
        {0x3A, "4th_fire_beta", "4th Fire β (MVS Title)"},
        {0x40, "esaka_forever", "Esaka Forever (Kyo Kusanagi)"},
        {0x41, "cool_jam_stormy_saxophone_3", "Cool Jam ~Stormy Saxophone 3~ (Iori Yagami)"},
        {0x42, "still_green", "Still Green (Shingo Yabuki)"},
        {0x43, "psycho_soldier_remix_97", "Psycho Soldier Remix '97 (Athena Asamiya)"},
        {0x44, "bloody", "Bloody (New Face Team)"},
        {0x45, "with_kuri_forever", "With Kuri Forever (Terry Bogard)"},
        {0x46, "c62_shirokuni", "C62 -Shirokuni- (Ryuji Yamazaki)"},
        {0x47, "blue_marys_blues", "Blue Mary's Blues (Blue Mary)"},
        {0x48, "london_march", "London March (Billy Kane)"},
        {0x49, "control_crisis", "Control Crisis (? Stage)"},
        {0x4A, "rhythmic_hallucination", "Rhythmic Hallucination (?\? Stage)"},
        {0x4B, "the_origin_of_mind", "The Origin of Mind (?\?? Stage)"},
        {0x4C, "mirthless", "Mirthless (Staff Roll)"},
        {0x50, "nothingness", "Nothingness (Demo 4)"},
        {0x51, "everything_is_for_the_51", "Everything is for the Awakening -Short Version- (Demo 2)"},
    };
}

} // namespace neogecomp
