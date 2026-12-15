// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Waku Waku 7: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "waku_waku_7_opening", "Waku Waku 7 Opening", true},
        {0x22, "waku_waku_battle_ze", "Waku Waku Battle-ze!"},
        {0x24, "rais_stage_opening", "Rai's Stage Opening"},
        {0x25, "go_fight_venturous_kid_rai", "Go Fight ! Venturous Kid, Rai"},
        {0x27, "rais_ending_1", "Rai's Ending 1"},
        {0x29, "rais_ending_2", "Rai's Ending 2"},
        {0x2B, "politank_zs_stage_opening", "Politank-Z's Stage Opening"},
        {0x2C, "go_go_politank_z", "Go! Go! Politank-Z"},
        {0x2E, "politank_zs_ending_1", "Politank-Z's Ending 1"},
        {0x2F, "politank_zs_ending_2", "Politank-Z's Ending 2"},
        {0x31, "arinas_stage_opening", "Arina's Stage Opening"},
        {0x32, "waku_waku_doesnt_stop", "Waku Waku doesn't Stop"},
        {0x34, "untitled_34", "Untitled (4 seconds)", true},
        {0x35, "arinas_ending_1", "Arina's Ending 1"},
        {0x36, "arinas_ending_2", "Arina's Ending 2"},
        {0x38, "maurus_stage_opening", "Mauru's Stage Opening"},
        {0x39, "forest_of_memories", "Forest of Memories"},
        {0x3B, "maurus_ending_1", "Mauru's Ending 1"},
        {0x3D, "maurus_ending_2", "Mauru's Ending 2"},
        {0x3E, "dandy_js_stage_opening", "Dandy-J's Stage Opening"},
        {0x3F, "the_sun_also_sets", "The Sun Also Sets"},
        {0x41, "dandy_js_ending_1", "Dandy-J's Ending 1"},
        {0x43, "dandy_js_ending_2", "Dandy-J's Ending 2"},
        {0x45, "tesses_stage_opening", "Tesse's Stage Opening"},
        {0x46, "dream_waltz", "Dream Waltz"},
        {0x48, "tesses_ending", "Tesse's Ending"},
        {0x49, "slashs_stage_opening", "Slash's Stage Opening"},
        {0x4A, "portrait_of_fate", "Portrait of Fate"},
        {0x4B, "slashs_ending_1", "Slash's Ending 1"},
        {0x4C, "slashs_ending_2", "Slash's Ending 2"},
        {0x4E, "fernandezs_stage_opening", "Fernandez's Stage Opening"},
        {0x50, "prologue_of_death", "Prologue of Death"},
        {0x51, "bonus_stage_opening", "Bonus Stage Opening"},
        {0x52, "let_off_sweetly", "Let off Sweetly"},
        {0x53, "relief", "Relief"},
        {0x55, "fairy", "Fairy"},
        {0x57, "challenger_appeared", "Challenger Appeared !", true},
        {0x58, "winning_theme", "Winning Theme", true},
        {0x59, "untitled_59", "Untitled (5 seconds)", true},
        {0x5A, "continue", "Continue", true},
        {0x5B, "untitled_5b", "Untitled (4 seconds)", true},
        {0x5C, "untitled_5c", "Untitled (5 seconds)", true},
        {0x5D, "vs", "VS", true},
        {0x5E, "credits", "Credits", true},
        {0x5F, "neo_geo_logo", "Neo Geo Logo", true},
    };
}

} // namespace neogecomp
