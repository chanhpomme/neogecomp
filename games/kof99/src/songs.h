// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// The King of Fighters '99: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed: tools/song_time.py) and by the screens it is asked for in, where those were
// seen; songs of the same length that were not seen go by their order. Ones nothing settles (the short jingles of the
// same few seconds) are listed as untitled; 2F and 47 to 56 play nothing.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "untitled_21", "Untitled (18 seconds)", true},
        {0x22, "kd_0079", "KD-0079 (Hero Team)"},
        {0x23, "176th_street", "176th Street (Fatal Fury Team)"},
        {0x24, "ryu_ko", "Ryu-Ko (Art of Fighting Team)"},
        {0x25, "w_w_iii", "W.W. III (Ikari Team)"},
        {0x26, "psycho_sonic_trip", "Psycho Sonic Trip ~Dance at the Paddy Field~ (Psycho Soldier Team)"},
        {0x27, "sha_la_la", "Sha-La-La (Women Fighters Team)"},
        {0x28, "the_way_to_rebirth", "The Way to Rebirth (Korea Team)"},
        {0x29, "mechanical_bless", "Mechanical Bless (Midboss Stage)"},
        {0x2A, "dear_falling_angel", "Dear Falling Angel (Boss Stage)"},
        {0x2B, "untitled_2b", "Untitled (49 seconds)"},
        {0x2C, "tears", "Tears (Kyo Kusanagi)"},
        {0x2D, "sadistic_eyes", "Sadistic Eyes (Iori Yagami)"},
        {0x2E, "esaka_acid_mix", "Esaka? (Acid Mix) (Kyo-1 and Kyo-2)"},
        {0x30, "dangerous_toys", "Dangerous Toys (Intermission)"},
        {0x31, "untitled_31", "Untitled (37 seconds)"},
        {0x32, "hello_goodbye", "Hello, Goodbye (Boss Appearance Demo)"},
        {0x33, "untitled_33", "Untitled (37 seconds)"},
        {0x34, "mysterious_drop", "Mysterious Drop (Ending 2)"},
        {0x35, "good_afternoon", "Good Afternoon (Ending 3)"},
        {0x36, "c_c_trick", "C.C. Trick (Ending 4)"},
        {0x37, "without_saying_goodbye", "Without Saying Goodbye (Ending 5)"},
        {0x38, "untitled_38", "Untitled (61 seconds)"},
        {0x39, "untitled_39", "Untitled (3 seconds)"},
        {0x3A, "untitled_3a", "Untitled (9 seconds)", true},
        {0x3B, "melting_point", "Melting Point (Continue)", true},
        {0x3C, "will_you_marry_me", "Will You Marry Me? (Ending 6)"},
        {0x3D, "untitled_3d", "Untitled (3 seconds)"},
        {0x3E, "untitled_3e", "Untitled (8 seconds)"},
        {0x3F, "untitled_3f", "Untitled (7 seconds)", true},
        {0x40, "untitled_40", "Untitled (19 seconds)"},
        {0x41, "untitled_41", "Untitled (8 seconds)"},
        {0x42, "untitled_42", "Untitled (3 seconds)"},
        {0x43, "untitled_43", "Untitled (66 seconds)"},
        {0x44, "silver_lining", "Silver Lining (Ending 1)"},
        {0x45, "burning_dna", "Burning D.N.A. (Title)", true},
        {0x46, "untitled_46", "Untitled (64 seconds)"},
    };
}

} // namespace neogecomp
