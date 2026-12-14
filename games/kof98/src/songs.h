// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// The King of Fighters '98: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "cipher", "Cipher (Title)", true},
        {0x22, "cipher_beta", "Cipher β (MVS Title)"},
        {0x23, "the_king_of_fighters", "The King of Fighters (Player Select)"},
        {0x24, "w", "W (Victory Demo)", true},
        {0x25, "intrusion", "Intrusion (Joining In Player Select)"},
        {0x26, "revive", "Revive (Continue)", true},
        {0x28, "ok", "OK? (Operation Explanation)"},
        {0x29, "untitled_29", "Untitled"},
        {0x2A, "zero", "Zero (Staff Roll)"},
        {0x2B, "get_advantage", "Get Advantage (Continue Service)"},
        {0x2C, "untitled_2c", "Untitled (4 seconds)", true},
        {0x2D, "last_dance", "Last Dance (Boss Termination Demo 1)", true},
        {0x2E, "untitled_2e", "Untitled (12 seconds)", true},
        {0x2F, "untitled_2f", "Untitled (12 seconds)", true},
        {0x30, "esaka", "Esaka? (Hero Team)"},
        {0x31, "kurikinton_gomame_guitar_ver", "Kurikinton ~Gomame Guitar Ver.~ (Fatal Fury Team)"},
        {0x32, "art_of_fight", "Art of Fight (Art of Fighting Team)"},
        {0x33, "rumbling_on_the_city", "Rumbling on the City (Ikari Team)"},
        {0x34, "tremble_shuddering_gong", "Tremble! Shuddering Gong (Psycho Soldier Team)"},
        {0x35, "fairy", "Fairy (Women Fighters Team)"},
        {0x36, "soul_town", "Soul Town (Kim Team)"},
        {0x37, "bloody", "Bloody (Orochi Team)"},
        {0x38, "stormy_saxophone_2", "Stormy Saxophone 2 (Yagami Team)"},
        {0x39, "in_spite_of_ones_age", "In Spite of One's Age (Oyaji Team)"},
        {0x3A, "slum_no_5", "Slum No.5 (American Sport Team)"},
        {0x3B, "xxx", "XXX (Boss Stage)"},
        {0x3C, "c62_3c", "C62 (Ryuji Yamazaki)"},
        {0x3D, "blue_marys_blues", "Blue Mary's Blues (Blue Mary)"},
        {0x3E, "london_march", "London March (Billy Kane)"},
        {0x3F, "stormy_saxophone", "Stormy Saxophone (Iori Yagami)"},
        {0x40, "still_green", "Still Green (Shingo Yabuki)"},
        {0x41, "the_rr", "The RR (Rugal Bernstein)"},
        {0x42, "esaka_42", "Esaka (Kyo Kusanagi)"},
        {0x43, "rhythmic_hallucination", "Rhythmic Hallucination (Yashiro of the Dried Earth)"},
        {0x44, "fanatic_waltz", "Fanatic Waltz (Shermie of the Raging Lightning)"},
        {0x45, "mad_fantasy", "Mad Fantasy (Chris of the Flames of Destiny)"},
        {0x46, "hey", "Hey! ('94 Women Fighters Team)"},
        {0x47, "esaka_forever", "Esaka Forever (Kyo Kusanagi vs Iori Yagami)"},
        {0x48, "cool_jam", "Cool Jam (Iori Yagami vs Kyo Kusanagi)"},
        {0x49, "blacknoah", "Blacknoah (Boss Stage Intro)", true},
        {0x4A, "x", "X (Before Boss Order Select)"},
        {0x4B, "cipher_4b", "Cipher (Title) (another version)", true},
        {0x50, "choi_bounge_ondo", "Choi Bounge Ondo (Choi Bounge Entry)", true},
        {0x51, "sounds_51", "Background sounds of a stage"},
        {0x52, "spain", "Spain (Spain Stage Introduction SE)"},
        {0x53, "sounds_53", "Background sounds of a stage"},
        {0x54, "sounds_54", "Background sounds of a stage"},
        {0x55, "sounds_55", "Background sounds of a stage"},
        {0x56, "untitled_56", "Untitled (12 seconds)", true},
    };
}

} // namespace neogecomp
