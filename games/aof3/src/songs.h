// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Art of Fighting 3: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "back_fight_again", "Back Fight Again (Theme of Art of Fighting)", true},
        {0x22, "liberation_hallucination", "Liberation Hallucination (Piano Ver.)"},
        {0x23, "get_high", "Get High (Theme of Ryo)"},
        {0x24, "get_high_24", "Get High (Rare Groove Mix)"},
        {0x25, "get_high_25", "Get High (B-Mix)"},
        {0x26, "get_high_26", "Get High (Goa Trance)"},
        {0x27, "mojo", "Mojo (Theme of Robert)"},
        {0x28, "mojo_28", "Mojo (Mojo Boogie)"},
        {0x2A, "mojo_2a", "Mojo (Mojo Ramble)"},
        {0x2B, "muzika_jungle_wylers_theme_1", "MUZIKA JUNGLE (edition1) - Wyler's Theme 1"},
        {0x2C, "muzika_jungle_wylers_theme_2", "MUZIKA JUNGLE (edition2) - Wyler's Theme 2"},
        {0x2D, "stone_in_santana", "Stone in Santana (Bass Groove)"},
        {0x2E, "untitled_2e", "Untitled"},
        {0x2F, "clear", "Clear", true},
        {0x30, "player_select", "Player Select"},
        {0x31, "start_demo", "Start Demo (Day 1 - Day 8)"},
        {0x32, "traveler", "Traveler"},
        {0x33, "con_tin_ue", "Con-Tin-Ue", true},
        {0x34, "here_comes_a_new_challenger", "Here Comes A New Challenger", true},
        {0x35, "liberation_hallucination_35", "Liberation Hallucination (Theme of Freia)", true},
        {0x36, "untitled_36", "Untitled (4 seconds)"},
        {0x37, "get_high_prelude", "Get High Prelude"},
        {0x38, "mojo_prelude", "Mojo Prelude"},
        {0x39, "untitled_39", "Untitled (99 seconds)", true},
        {0x3A, "untitled_3a", "Untitled (25 seconds)", true},
        {0x3B, "ultimate_k_o", "Ultimate K.O.", true},
        {0x3C, "game_over_over_over", "GAME Over Over Over", true},
        {0x3D, "title_screen", "Title screen"},
        {0x5F, "neo_geo_logo", "Neo Geo Logo", true},
    };
}

} // namespace neogecomp
