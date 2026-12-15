// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Windjammers: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x02, "get_ready", "Get Ready (Select Screen)"},
        {0x03, "go_for_broke", "Go for Broke! (Round Start)", true},
        {0x04, "set_clear", "Set Clear", true},
        {0x05, "untitled_05", "Untitled (1 second)", true},
        {0x07, "next_round", "Next Round", true},
        {0x09, "untitled_09", "Untitled (3 seconds)", true},
        {0x0A, "lost_set", "Lost Set", true},
        {0x0B, "draw_set", "Draw Set", true},
        {0x0C, "untitled_0c", "Untitled (3 seconds)"},
        {0x0D, "continue", "Continue!? (Lost Set 2)", true},
        {0x0E, "game_over", "Game Over", true},
        {0x0F, "reach_for_the_top", "Reach for the Top (Clay Court)"},
        {0x10, "shoot", "Shoot!! (Tiled Court)"},
        {0x11, "windjammers", "Windjammers (Lawn Court)"},
        {0x12, "break_point_champs", "Break Point Champs (Stadium Court)"},
        {0x13, "you_got_a_power", "You Got a Power (Concrete Court)"},
        {0x14, "flying_power_disc", "Flying Power Disc (Beach Court)"},
        {0x1B, "the_winner", "The Winner (Ending)", true},
        {0x1C, "hurry", "Hurry! (Dog Distance & Disc Bowling)"},
    };
}

} // namespace neogecomp
