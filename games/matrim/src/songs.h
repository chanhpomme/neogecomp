// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Power Instinct Matrimelee: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "our_secret", "Our Secret"},
        {0x22, "untitled_22", "Untitled (505 seconds)", true},
        {0x23, "100_kan", "100 Kan"},
        {0x24, "lets_go_onmyouji", "Let's Go! Onmyouji"},
        {0x25, "fighting_game_of_youth", "Fighting Game of Youth"},
        {0x26, "wonderful_internet", "Wonderful Internet"},
        {0x27, "delight", "Delight! (Waiting Room Battle 1)"},
        {0x28, "anger", "Anger! (Waiting Room Battle 2)"},
        {0x29, "sorrow", "Sorrow! (Waiting Room Battle 3)"},
        {0x2A, "heavy", "Heavy! (Waiting Room Battle 4)"},
        {0x2B, "matrimelee_march", "Matrimelee March (Final Boss Stage)"},
        {0x2C, "untitled_2c", "Untitled (23 seconds)"},
        {0x2D, "tokimeki_overclock", "Tokimeki Overclock"},
        {0x2E, "secret_affair_gouketsuji", "Secret Affair Gouketsuji"},
        {0x2F, "poor_man_the_kanenaiger", "Poor Man The Kanenaiger"},
        {0x30, "sissy_appearance_demo", "Sissy Appearance Demo"},
        {0x31, "haiii", "Haiii! (Player Select)"},
        {0x32, "face_off", "Face Off! (VS Screen)", true},
        {0x33, "kick_the_door", "Kick The Door! (Before Waiting Room)"},
        {0x34, "are_you_gonna_continue", "Are You Gonna Continue!? (Continue)"},
        {0x35, "its_over", "It's Over! (Normal Game Over)", true},
        {0x36, "all_over", "All Over! (Completed Game Over)", true},
        {0x37, "respective_matrimelees", "Respective Matrimelees (Ending)"},
        {0x38, "gonna_knock_you_down", "Gonna Knock You Down! (Join)", true},
        {0x39, "rakugao", "Rakugao! (Result)", true},
        {0x3A, "toukon_matrimelee", "Toukon ~Matrimelee~ (Opening Demo)", true},
        {0x3B, "matrimelee_unplugged_medley", "Matrimelee Unplugged Medley (Credit Roll)", true},
        {0x3C, "voice_maniacs", "Voice Maniacs (Credit Roll for Korea)", true},
        {0x3D, "untitled_3d", "Untitled (12 seconds)"},
        {0x40, "neo_geo_logo", "Neo Geo Logo", true},
        {0x41, "untitled_41", "Untitled (2 seconds)", true},
        {0x42, "untitled_42", "Untitled (2 seconds)", true},
        {0x43, "untitled_43", "Untitled (2 seconds)", true},
        {0x44, "untitled_44", "Untitled (2 seconds)", true},
        {0x45, "untitled_45", "Untitled (3 seconds)", true},
        {0x46, "untitled_46", "Untitled (59 seconds)", true},
    };
}

} // namespace neogecomp
