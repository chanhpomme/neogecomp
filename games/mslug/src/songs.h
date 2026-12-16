// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Metal Slug: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x20, "title_nazca_logo", "TITLE (Opening) ~ Nazca Logo", true},
        {0x21, "stage_1", "Stage 1"},
        {0x22, "stage_2", "Stage 2"},
        {0x23, "stage_3", "Stage 3"},
        {0x24, "stage_4", "Stage 4"},
        {0x25, "stage_5", "Stage 5"},
        {0x26, "stage_6", "Stage 6"},
        {0x27, "stage_clear", "Stage Clear", true},
        {0x28, "boss_stage", "Boss Stage"},
        {0x29, "final_scene_1p", "Final Scene 1P", true},
        {0x2A, "final_scene_2p", "Final Scene 2P"},
        {0x2B, "operation_explanation_ranking", "Operation Explanation, Ranking"},
        {0x2C, "game_over", "Game Over", true},
    };
}

} // namespace neogecomp
