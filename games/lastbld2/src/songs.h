// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// The Last Blade 2: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "sounds_21", "Background sounds of a stage"},
        {0x22, "sounds_22", "Background sounds of a stage"},
        {0x23, "sounds_23", "Background sounds of a stage"},
        {0x24, "sounds_24", "Background sounds of a stage"},
        {0x25, "sounds_25", "Background sounds of a stage"},
        {0x26, "sounds_26", "Background sounds of a stage"},
        {0x27, "sounds_27", "Background sounds of a stage"},
        {0x28, "sounds_28", "Background sounds of a stage"},
        {0x29, "sounds_29", "Background sounds of a stage"},
        {0x2A, "sounds_2a", "Background sounds of a stage"},
        {0x2B, "untitled_2b", "Untitled (3 seconds)", true},
        {0x2C, "untitled_2c", "Untitled (3 seconds)", true},
        {0x2D, "second_movement_afterwards", "Second Movement 'Afterwards' (After Destiny)"},
        {0x30, "first_movement_flowers", "First Movement 'Flowers Blooming on the Moon' (Title I)", true},
        {0x31, "second_movement_flowers", "Second Movement 'Flowers Scattered by the Wind' (Title II)", true},
        {0x32, "interlude_swordsmen", "Interlude 'Swordsmen' (Select)"},
        {0x33, "interlude_intermission", "Interlude 'Intermission' (Victory Demo)", true},
        {0x34, "first_movement_moonlight", "First Movement 'Moonlight Swordsmen -Decision at Dawn-' (Theme I)"},
        {0x35, "second_movement_vortex", "Second Movement 'Vortex' (Theme II)"},
        {0x36, "third_movement_the_scent_of", "Third Movement 'The Scent of Bloodstained Blades on the Wind' (Theme III)"},
        {0x37, "first_movement_passion", "First Movement 'Passion' (Destiny)"},
        {0x38, "interlude_descent", "Interlude 'Descent' (Middle Demo)", true},
        {0x39, "first_movement_kouryu_fate", "First Movement 'Kouryu - Fate' (Kouryu I)"},
        {0x3A, "second_movement_kouryu_distant", "Second Movement 'Kouryu - Distant Thoughts' (Kouryu II)"},
        {0x3B, "first_movement_parting", "First Movement 'Parting' (Ending I)"},
        {0x3C, "first_movement_moonlight_3c", "First Movement 'Moonlight' (Staff Roll I)"},
        {0x3D, "second_movement_blue_sky", "Second Movement 'Blue Sky' (Staff Roll II)"},
        {0x3E, "second_movement_termination", "Second Movement 'Termination' (Ending II)", true},
    };
}

} // namespace neogecomp
