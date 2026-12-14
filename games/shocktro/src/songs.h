// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Shock Troopers: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "neo_tokyo_2015_21", "Neo Tokyo 2015 (another version)"},
        {0x22, "dark_matter", "Dark Matter"},
        {0x23, "jungle_rhythm", "Jungle Rhythm"},
        {0x24, "nu_era_of_technology", "Nu Era of Technology"},
        {0x25, "bumpers", "Bumpers"},
        {0x26, "ride_on", "Ride On"},
        {0x27, "undercover", "Undercover"},
        {0x28, "neo_tokyo_2015", "Neo Tokyo 2015"},
        {0x29, "neo_tokyo_2015_29", "Neo Tokyo 2015 (another version)"},
        {0x2A, "nu_era_of_technology_2a", "Nu Era of Technology (another version)"},
        {0x2B, "nu_era_of_technology_2b", "Nu Era of Technology (another version)"},
        {0x2C, "bumpers_2c", "Bumpers (another version)"},
        {0x2D, "bumpers_2d", "Bumpers (another version)"},
        {0x30, "breakbeat_science", "Breakbeat Science"},
        {0x31, "last_stage", "Last Stage"},
        {0x32, "remark_1", "Remark #1"},
        {0x33, "talk_dirty_to_me", "Talk Dirty to Me"},
        {0x34, "talk_dirty_to_me_34", "Talk Dirty to Me (another version)"},
        {0x40, "select", "Select"},
        {0x41, "stage_clear", "Stage Clear", true},
        {0x42, "last_boss", "Last Boss"},
        {0x43, "remark_1_43", "Remark #1 (another version)"},
        {0x44, "remark_1_44", "Remark #1 (another version)"},
        {0x45, "remark_1_45", "Remark #1 (another version)"},
        {0x46, "last_stage_clear", "Last Stage Clear", true},
        {0x47, "shock_troopers", "Shock Troopers", true},
        {0x48, "remark_2", "Remark #2"},
        {0x49, "ranking", "Ranking"},
        {0x4A, "operation_explanation", "Operation Explanation"},
        {0x4B, "talk_dirty_to_me_4b", "Talk Dirty to Me (another version)"},
        {0x5F, "neo_geo_logo", "Neo Geo Logo", true},
    };
}

} // namespace neogecomp
