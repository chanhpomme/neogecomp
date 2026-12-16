// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Breakers Revenge: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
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
        {0x35, "game_over_2", "Game Over 2 (From Breakers)", true},
        {0x36, "untitled_36", "Untitled (4 seconds)", true},
        {0x37, "saizo_tobikageno_bgm", "Saizo Tobikageno BGM"},
        {0x5F, "neo_geo_logo", "Neo Geo Logo", true},
    };
}

} // namespace neogecomp
