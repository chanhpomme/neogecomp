// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Twinkle Star Sprites: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x04, "applicot_ground", "Applicot Ground (Forest Stage 1)"},
        {0x05, "holidays", "Holidays (Forest Stage 2)"},
        {0x06, "rosselian", "Rosselian (Temple Stage 1)"},
        {0x07, "neo_life", "Neo Life (Temple Stage 2)"},
        {0x08, "twinkle_star", "Twinkle Star (Opening 2)", true},
        {0x09, "untitled_09", "Untitled (30 seconds)", true},
        {0x0A, "continue", "Continue", true},
        {0x0B, "love_me", "Love Me (Sky Stage 1)"},
        {0x0C, "love_will_never_die", "Love will Never Die (Last Stage)"},
        {0x0F, "respiration", "Respiration (Opening 1)", true},
        {0x10, "disagreeable", "Disagreeable (Water Stage 1)"},
        {0x11, "curiouser_and_curiouser", "Curiouser and Curiouser (Water Stage 2)"},
        {0x12, "both_you_and_me", "Both You and Me (Ice Stage 2)"},
        {0x13, "like_sisters_like", "Like Sisters Like (Ice Stage 1)"},
        {0x18, "game_over", "Game Over", true},
        {0x19, "victory_demo", "Victory Demo", true},
        {0x1A, "demo_bgm_2", "Demo BGM 2"},
        {0x1B, "vs_eyecatch", "VS Eyecatch", true},
        {0x1C, "map", "Map"},
        {0x1D, "intrusion_demo", "Intrusion Demo", true},
        {0x1E, "character_select", "Character Select"},
        {0x1F, "demo_bgm_1", "Demo BGM 1"},
        {0x20, "longing_rebirth", "Longing ~ Rebirth (Ending & Staff Roll)"},
        {0x21, "love_so_radio_active_mix", "Love So \"Radio Active Mix\" (Sky Stage 2)"},
        {0x22, "untitled_22", "Untitled (5 seconds)", true},
        {0x28, "applicot_ground_28", "Applicot Ground (Forest Stage 1) (another version)"},
        {0x29, "holidays_29", "Holidays (Forest Stage 2) (another version)"},
        {0x2A, "rosselian_2a", "Rosselian (Temple Stage 1) (another version)"},
        {0x2B, "neo_life_2b", "Neo Life (Temple Stage 2) (another version)"},
        {0x2C, "longing_rebirth_2c", "Longing ~ Rebirth (Ending & Staff Roll) (another version)"},
        {0x30, "longing_rebirth_30", "Longing ~ Rebirth (Ending & Staff Roll) (another version)"},
        {0x31, "untitled_31", "Untitled (162 seconds)", true},
        {0x3A, "love_me_3a", "Love Me (Sky Stage 1) (another version)"},
    };
}

} // namespace neogecomp
