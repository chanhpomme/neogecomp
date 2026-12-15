// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Street Hoop: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x01, "funky_heat", "Funky Heat (Beach Court)"},
        {0x02, "just_3_on_3", "Just 3 on 3 (Park Court)"},
        {0x03, "yo_whats_up", "Yo! What's Up? (Slam Court)"},
        {0x04, "friday_brother", "Friday Brother (Club Court)"},
        {0x05, "bodys_power", "Body's Power (Tournament Court)"},
        {0x06, "break_down", "Break Down (Team Select)"},
        {0x07, "brush_up", "Brush Up (Continue)", true},
        {0x08, "fine", "Fine (Clear)", true},
        {0x09, "magic_time", "Magic Time (Ending & Staff Roll)"},
        {0x0A, "over", "Over (Game Over)", true},
        {0x0B, "hoop_king", "Hoop King (Naming)"},
    };
}

} // namespace neogecomp
