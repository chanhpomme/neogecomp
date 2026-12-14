// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Sengoku 3: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "asura_realm", "Asura Realm (China Stage)"},
        {0x22, "in_high_spirits", "In High Spirits (Japan Stage)"},
        {0x23, "blue_heaven", "Blue Heaven (Italy Stage)"},
        {0x24, "painful_hardships", "Painful Hardships (Kyoto Stage)"},
        {0x25, "limited_ability", "Limited Ability (Brazil Stage)"},
        {0x26, "the_detached_impure_world", "The Detached Impure World (USA Stage)"},
        {0x27, "crisis_approaching", "Crisis Approaching (Normal Boss Battle)"},
        {0x28, "success_after_perseverance", "Success After Perseverance (Last Boss Fight)"},
        {0x29, "hesitation_and_indecision", "Hesitation and Indecision (Character Select)"},
        {0x2A, "allies_yet_enemies", "Allies Yet Enemies (Opening Demo 1)", true},
        {0x2B, "self_introduction", "Self-introduction (Opening Demo 2)", true},
        {0x2C, "more_evil_than_good", "More Evil Than Good (Stage Clear)", true},
        {0x2D, "far_away_destination", "Far Away Destination (Map Screen)"},
        {0x2E, "sore_loser", "Sore Loser (Byakki & Okuni Fight Pre-Demo)"},
        {0x2F, "attained_enlightenment", "Attained Enlightenment (Byakki & Okuni Fight Post-Demo)"},
        {0x30, "sincere_loyalty", "Sincere Loyalty (Byakki & Okuni Join Demo)"},
        {0x31, "research_to_the_truth", "Research to the Truth (Last Boss Battle Pre-Demo)"},
        {0x32, "halcyon_days", "Halcyon Days (Ending Demo)", true},
        {0x33, "jumbled_together", "Jumbled Together (Credits)", true},
        {0x4F, "ruin_oneself", "Ruin Oneself (Game Over)", true},
    };
}

} // namespace neogecomp
