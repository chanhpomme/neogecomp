// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Metal Slug X: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Metal Slug X plays Metal Slug 2's 17 pieces of music under the same numbers, so the titles are those of SNK's soundtrack
// of Metal Slug 2. Each number was matched by the screens it is asked for on (each mission's parts and bosses, the
// soldiers' choice, the operation explanation, game over); those no screen asked for keep Metal Slug 2's.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x20, "carry_out", "CARRY OUT (Mission Complete)", true},
        {0x21, "judgment", "JUDGMENT (Mission 1)"},
        {0x22, "prehistoric_site", "PREHISTORIC SITE (Mission 2)"},
        {0x23, "the_cenotaph", "THE CENOTAPH (Mission 2, the tomb)"},
        {0x24, "livin_on_the_deck", "LIVIN ON THE DECK (Mission 3)"},
        {0x25, "back_to_the_china", "BACK TO THE CHINA (Mission 4)"},
        {0x26, "new_godokin_street", "NEW GODOKIN STREET (Mission 5)"},
        {0x27, "first_contact", "FIRST CONTACT (Mission 2 boss, Final Mission)"},
        {0x28, "assault_theme", "ASSAULT THEME (Mission 3 boss, Final Mission)"},
        {0x29, "final_attack", "FINAL ATTACK"},
        {0x2A, "kiss_in_the_dark", "KISS IN THE DARK (Mission 5, the subway)"},
        {0x2B, "metamorphosis", "METAMORPHOSIS (Mission 5, the sewer; Final Mission)"},
        {0x2C, "steel_beast_6beats", "STEEL BEAST 6BEATS (Boss Theme)"},
        {0x2D, "gravestone", "GRAVESTONE (Game Over)", true},
        {0x2E, "barracks", "BARRACKS (Character Select)"},
        {0x2F, "end_title_again", "END TITLE AGAIN (Final Performance)", true},
        {0x30, "the_military_system", "THE MILITARY SYSTEM (Operation Explanation, Ranking)"},
    };
}

} // namespace neogecomp
