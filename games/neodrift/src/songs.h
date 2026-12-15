// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Neo Drift Out: New Technology: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "opening_practice_stage", "Opening, Practice Stage"},
        {0x22, "how_to_play_race_entry_car", "How To Play, Race Entry, Car Select"},
        {0x23, "stage_start", "Stage Start", true},
        {0x24, "european", "European (Stage 1)"},
        {0x25, "african", "African (Stage 2)"},
        {0x26, "snow_land", "Snow Land (Stage 3)"},
        {0x27, "southern_hemisphere", "Southern Hemisphere (Stage 4)"},
        {0x28, "scandinavian", "Scandinavian (Stage 5)"},
        {0x29, "great_britain", "Great Britain (Stage 6)"},
        {0x2A, "ending", "Ending"},
        {0x2B, "game_over", "Game Over", true},
        {0x2C, "game_completed", "Game Completed"},
        {0x2D, "results", "Results"},
        {0x2E, "continue", "Continue"},
        {0x5F, "neo_geo_logo", "Neo Geo Logo", true},
    };
}

} // namespace neogecomp
