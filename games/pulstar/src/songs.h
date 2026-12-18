// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Pulstar: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order. Each is named for where
// the game asks for it (found by playing every stage and screen and logging the sound commands); no titles are given
// because none could be sourced. 8D and 8F were not met in play (the ending's, perhaps).
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x80, "stage_1", "Stage 1"},
        {0x81, "stage_3", "Stage 3"},
        {0x82, "stage_7", "Stage 7"},
        {0x83, "stage_4", "Stage 4"},
        {0x84, "stage_5", "Stage 5"},
        {0x85, "stage_2", "Stage 2"},
        {0x86, "stage_6", "Stage 6"},
        {0x87, "stage_8", "Stage 8"},
        {0x88, "title", "Title"},
        {0x89, "game_over", "Game over", true},
        {0x8A, "best_pilots", "Best pilots"},
        {0x8B, "stage_clear", "Stage clear", true},
        {0x8C, "boss", "Boss"},
        {0x8D, "untitled_8d", "Untitled"},
        {0x8E, "final_boss", "Stage 9's second boss"},
        {0x8F, "untitled_8f", "Untitled"},
        {0x90, "stage_select", "Stage select", true},
        {0x91, "stage_9", "Stage 9"},
    };
}

} // namespace neogecomp
