// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Breakers: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// The sound program is the same Visco driver as Breakers Revenge's, with the same music entries 21-36 and 5F (without
// Saizo's 37, who was added in Breakers Revenge).
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "opening", "Opening", true},
        {0x22, "how_to_play", "How To Play"},
        {0x23, "character_select", "Character Select"},
        {0x24, "vs_screen", "VS Screen", true},
        {0x25, "you_win", "You Win", true},
        {0x26, "winner_screen", "Winner Screen", true},
        {0x27, "untitled_27", "Untitled (4 seconds)", true},
        {0x28, "sho_kamui_bgm", "Sho Kamui BGM"},
        {0x29, "lee_dao_long_bgm", "Lee Dao-Long BGM"},
        {0x2A, "condor_heads_bgm", "Condor Heads BGM"},
        {0x2B, "tia_langray_bgm", "Tia Langray BGM"},
        {0x2C, "rila_estansia_bgm", "Rila Estansia BGM"},
        {0x2D, "alsion_iii_bgm", "Alsion III BGM"},
        {0x2E, "pielle_montario_bgm", "Pielle Montario BGM"},
        {0x2F, "shiek_maherl_bgm", "Shiek Maherl BGM"},
        {0x30, "huang_bai_hu_bgm", "Huang Bai-Hu BGM"},
        {0x31, "ending_bgm", "Ending BGM"},
        {0x32, "continue_screen", "Continue Screen"},
        {0x33, "game_over", "Game Over", true},
        {0x34, "end_of_a_round", "End of a round", true},
        {0x35, "game_over_2", "Game Over 2", true},
        {0x36, "untitled_36", "Untitled (4 seconds)", true},
        {0x5F, "neo_geo_logo", "Neo Geo Logo", true},
    };
}

} // namespace neogecomp
