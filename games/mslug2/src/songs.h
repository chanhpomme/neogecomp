// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Metal Slug 2: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are those of SNK's soundtrack of the game's 17 pieces of music. Each number was matched to its title by the
// screen it is asked for on (each mission's parts and bosses, the soldiers' choice, the operation explanation, game
// over); the three no screen settled were told apart by their lengths (the song played alone and timed).
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x20, "carry_out", "CARRY OUT (Stage Clear)", true},
        {0x21, "judgment", "JUDGMENT (Stage 1-1)"},
        {0x22, "prehistoric_site", "PREHISTORIC SITE (Stage 2-1)"},
        {0x23, "the_cenotaph", "THE CENOTAPH (Stage 2-3)"},
        {0x24, "livin_on_the_deck", "LIVIN ON THE DECK (Stage 3-1)"},
        {0x25, "back_to_the_china", "BACK TO THE CHINA (Stage 4-1)"},
        {0x26, "new_godokin_street", "NEW GODOKIN STREET (Stage 5-1)"},
        {0x27, "first_contact", "FIRST CONTACT (Boss Theme B, Stage 6-2)"},
        {0x28, "assault_theme", "ASSAULT THEME (Boss Theme C, Stage 6-1)"},
        {0x29, "final_attack", "FINAL ATTACK (Stage 6-3)"},
        {0x2A, "kiss_in_the_dark", "KISS IN THE DARK (Stage 5-2)"},
        {0x2B, "metamorphosis", "METAMORPHOSIS (Stage 5-3)"},
        {0x2C, "steel_beast_6beats", "STEEL BEAST 6BEATS (Boss Theme A)"},
        {0x2D, "gravestone", "GRAVESTONE (Game Over)", true},
        {0x2E, "barracks", "BARRACKS (Character Select)"},
        {0x2F, "end_title_again", "END TITLE AGAIN (Final Performance)", true},
        {0x30, "the_military_system", "THE MILITARY SYSTEM (Operation Explanation, Ranking)"},
    };
}

} // namespace neogecomp
