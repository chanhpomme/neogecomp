// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Garou: Mark of the Wolves: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "sympathy_for_the_wolves", "Sympathy For The Wolves", true},
        {0x22, "choose_me", "Choose Me!"},
        {0x23, "untitled_23", "Untitled (7 seconds)", true},
        {0x24, "dark_lightning", "Dark Lightning", true},
        {0x25, "dark_lightning_emergence", "Dark Lightning -Emergence-", true},
        {0x26, "dark_lightning_collapse", "Dark Lightning -Collapse-", true},
        {0x27, "mysterious_charisma_emergence", "Mysterious Charisma -Emergence-", true},
        {0x28, "mysterious_charisma_to_the_new", "Mysterious Charisma -To The New Battle-"},
        {0x29, "mysterious_charisma_to_the_new_29", "Mysterious Charisma -To The New Battle-"},
        {0x2A, "in_peace", "In Peace"},
        {0x2B, "sorrow", "Sorrow"},
        {0x2C, "do_you_do", "Do You Do?"},
        {0x2D, "awesome", "Awesome!"},
        {0x2E, "sympathy_for_the_wolves_2e", "Sympathy For The Wolves", true},
        {0x2F, "as_you_wish", "As You Wish"},
        {0x30, "sunrise_on_the_train", "Sunrise On The Train"},
        {0x31, "spread_the_wings", "Spread The Wings"},
        {0x32, "loose_genius", "Loose Genius"},
        {0x33, "too_honest", "Too Honest"},
        {0x34, "fullmoon_heartfull", "Fullmoon - Heartfull"},
        {0x35, "fullmoon_a_groan", "Fullmoon - A Groan"},
        {0x36, "bad_girl", "Bad Girl?"},
        {0x37, "from_brazil", "From Brazil"},
        {0x38, "ninja_or_monkey", "Ninja? Or Monkey?"},
        {0x39, "all_over_with_blood", "All Over With Blood"},
        {0x3A, "matchless_mask_man", "Matchless Mask-Man"},
        {0x3B, "wilderness_policeman", "Wilderness Policeman"},
        {0x3C, "destruction_maniac", "Destruction Maniac"},
        {0x3D, "dignity_palace", "Dignity Palace"},
        {0x3E, "sunset_sky_again", "Sunset Sky Again"},
        {0x3F, "what_to_do", "What To Do?"},
        {0x40, "untitled_40", "Untitled (5 seconds)", true},
        {0x41, "sounds_41", "Background sounds of a stage"},
        {0x42, "sounds_42", "Background sounds of a stage"},
        {0x43, "sounds_43", "Background sounds of a stage"},
        {0x44, "sounds_44", "Background sounds of a stage", true},
        {0x45, "sounds_45", "Background sounds of a stage"},
        {0x46, "sounds_46", "Background sounds of a stage", true},
        {0x47, "sounds_47", "Background sounds of a stage"},
        {0x48, "sounds_48", "Background sounds of a stage"},
        {0x49, "sounds_49", "Background sounds of a stage"},
        {0x4A, "sounds_4a", "Background sounds of a stage"},
        {0x4B, "sounds_4b", "Background sounds of a stage"},
        {0x4C, "sounds_4c", "Background sounds of a stage", true},
        {0x4D, "sounds_4d", "Background sounds of a stage", true},
        {0x4E, "dark_lightning_fabrication", "Dark Lightning -Fabrication-", true},
        {0x4F, "your_pleasure", "Your Pleasure"},
        {0x50, "sounds_50", "Background sounds of a stage"},
        {0x51, "sounds_51", "Background sounds of a stage"},
        {0x52, "sounds_52", "Background sounds of a stage"},
        {0x53, "sounds_53", "Background sounds of a stage"},
        {0x54, "sounds_54", "Background sounds of a stage"},
        {0x56, "sounds_56", "Background sounds of a stage"},
        {0x57, "sounds_57", "Background sounds of a stage"},
        {0x58, "sounds_58", "Background sounds of a stage"},
        {0x59, "sounds_59", "Background sounds of a stage"},
        {0x5A, "sounds_5a", "Background sounds of a stage"},
        {0x5B, "sounds_5b", "Background sounds of a stage"},
        {0x5C, "tense", "Tense"},
        {0x5D, "wolfs_bane", "Wolf's Bane", true},
        {0x5E, "wolfs_bane_5e", "Wolf's Bane", true},
        {0x60, "all_right", "All Right!"},
        {0x61, "got_you", "Got You!"},
        {0x62, "sounds_62", "Background sounds of a stage"},
    };
}

} // namespace neogecomp
