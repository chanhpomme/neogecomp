// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// The Last Blade: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed: tools/song_time.py) and by the screens it is asked for in, where those were
// seen; songs of the same length that were not seen go by their order. Ones nothing settles are listed as untitled: most
// of 21 to 2C never repeat, likely the stages' ambience, which VGMRips leaves out.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "untitled_21", "Untitled"},
        {0x22, "untitled_22", "Untitled"},
        {0x23, "untitled_23", "Untitled (63 seconds)"},
        {0x24, "untitled_24", "Untitled"},
        {0x25, "untitled_25", "Untitled"},
        {0x26, "untitled_26", "Untitled"},
        {0x27, "untitled_27", "Untitled (7 seconds)"},
        {0x28, "untitled_28", "Untitled (45 seconds)"},
        {0x29, "untitled_29", "Untitled (5 seconds)"},
        {0x2A, "untitled_2a", "Untitled"},
        {0x2B, "untitled_2b", "Untitled"},
        {0x2C, "untitled_2c", "Untitled"},
        {0x2D, "untitled_2d", "Untitled (14 seconds)"},
        {0x2E, "sword_master", "Sword Master"},
        {0x2F, "untitled_2f", "Untitled (65 seconds)"},
        {0x30, "gate_of_the_evil_god", "Gate of the Evil God"},
        {0x31, "moonlight_swordsmen_before_dawn", "Moonlight Swordsmen ~Before Dawn~ (Theme Music 1)"},
        {0x32, "change", "Change (Theme Music 2)"},
        {0x33, "vicissitudes", "Vicissitudes (Theme Music 3)"},
        {0x34, "gate_of_the_four_gods_an_omen_of_war", "Gate of the Four Gods ~An Omen of War~ (Title)", true},
        {0x35, "resurrection_the_first", "Resurrection ~The First~", true},
        {0x36, "untitled_36", "Untitled (3 seconds)", true},
        {0x37, "a_man_of_acclaim", "A Man of Acclaim (Normal Winner Demo)", true},
        {0x38, "untitled_38", "Untitled (4 seconds)"},
        {0x39, "untitled_39", "Untitled (3 seconds)", true},
        {0x3A, "death", "Death", true},
        {0x3B, "demize", "Demize (Ending 1)"},
        {0x3C, "streaming_light", "Streaming Light (Ending 2-1)"},
        {0x3D, "afterwards", "Afterwards... (Ending 2-2)"},
        {0x3E, "gate_of_the_four_gods_an_omen_of_war_3e", "Gate of the Four Gods ~An Omen of War~ (Title, short)", true},
        {0x3F, "neo_geo_logo", "Neo Geo Logo", true},
        {0x40, "resurrection_the_second", "Resurrection ~The Second~", true},
        {0x41, "the_story_continues", "The Story Continues (Continue)", true},
        {0x42, "villa_below_the_cliff", "Villa Below the Cliff", true},
        {0x43, "untitled_43", "Untitled (3 seconds)", true},
        {0x44, "destiny_conversation", "Destiny ~Conversation~"},
        {0x45, "untitled_45", "Untitled (472 seconds)"},
        {0x46, "destiny", "Destiny (Theme Music 4)"},
        {0x47, "untitled_47", "Untitled"},
        {0x50, "untitled_50", "Untitled (3 seconds)"},
        {0x53, "untitled_53", "Untitled (7 seconds)", true},
    };
}

} // namespace neogecomp
