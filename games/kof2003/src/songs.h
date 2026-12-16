// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// The King of Fighters 2003: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed: tools/song_time.py) and by the screens it is asked for in, where those were
// seen (a fight plays the left team's theme); songs of the same length that were not seen go by their order. Ones nothing
// settles are listed as untitled; 3F plays nothing.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "cool_jam_2", "Cool Jam 2 (Iori)"},
        {0x22, "blaze", "Blaze (Kyo)"},
        {0x23, "fairy", "Fairy (Chizuru Kagura)"},
        {0x24, "kd", "KD (K' Team)"},
        {0x25, "r_ii", "R II (Adelheid)"},
        {0x26, "inside_skinny", "Inside Skinny (Ikari Team)"},
        {0x27, "prolongation", "Prolongation (New Fatal Fury Team 1)"},
        {0x28, "villainous", "Villainous (New Fatal Fury Team 2)"},
        {0x29, "kyoku_gen", "Kyoku-Gen (Art of Fighting Team)"},
        {0x2A, "splendid_evil", "Splendid Evil (New Hero Team)"},
        {0x2B, "esaka_03", "Esaka? 03 (Kusanagi)"},
        {0x2C, "joyrider", "Joyrider (Japan Team)"},
        {0x2D, "im_hot_for_you", "I'm Hot for You (Women Fighters Team 1)"},
        {0x2E, "you_feel_for_me", "You Feel for ME (Women Fighters Team 2)"},
        {0x2F, "seoul_love", "Seoul Love (Kim Team)"},
        {0x30, "stage_effect_2", "Stage Effect 2 (Mid Boss, Adelheid)", true},
        {0x31, "revolutionary_etude_r_ii", "Revolutionary Etude ~ R II (Mid Boss, Adelheid)"},
        {0x32, "stage_effect_3", "Stage Effect 3 (Mid Boss, Chizuru and Maki)", true},
        {0x33, "sacredness_fairy", "Sacredness ~ Fairy (Mid Boss, Chizuru and Maki)"},
        {0x34, "styx", "Styx (Boss)"},
        {0x35, "2003", "2003 (Title)", true},
        {0x36, "select", "Select (Player Select)"},
        {0x37, "stage_effect_1", "Stage Effect 1 (Stage Screen In ~ Fight)", true},
        {0x38, "winner", "Winner (Winner Demo)"},
        {0x39, "the_next_assassin_1", "The Next Assassin 1 (Intermission Demo 1)", true},
        {0x3A, "the_next_assassin_2", "The Next Assassin 2 (Intermission Demo 2)", true},
        {0x3B, "heartless_world", "Heartless World (Before Chizuru and Maki)", true},
        {0x3C, "the_final_door", "The Final Door (Before Boss Demo)", true},
        {0x3D, "untitled_3d", "Untitled (4 seconds)", true},
        {0x3E, "the_neverending_battle", "The Neverending Battle (After Boss Demo)", true},
        {0x40, "prelude_to_fate", "Prelude to Fate (Before Adelheid)", true},
        {0x41, "melody_of_sorrow", "Melody of Sorrow (After Adelheid Demo)", true},
        {0x42, "serious", "Serious (Ending 1)"},
        {0x43, "presentiment", "Presentiment (Ending 2)"},
        {0x44, "conclusion", "Conclusion (Ending 3)"},
        {0x45, "pops_beat", "Pops Beat (Ending 4)"},
        {0x46, "a_new_current", "A New Current (Hakkesshu Demo)", true},
        {0x47, "continue", "Continue", true},
        {0x48, "heavens", "Heavens (Staff Roll)"},
        {0x49, "beats", "Beats (How to Play and Ranking)"},
        {0x4A, "untitled_4a", "Untitled (4 seconds)", true},
        {0x4B, "ko", "KO (Final Character KO)", true},
        {0x4C, "game_over", "Game Over", true},
    };
}

} // namespace neogecomp
