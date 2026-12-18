// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Rage of the Dragons: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are the soundtrack CD's (NF-0001) and VGMRips' (which says whose stage each is), matched by the songs' lengths,
// by the screens they play on and, for the endings, by their order.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "cheer_up", "Cheer Up! (Pepe & Pupa)"},
        {0x22, "funky_togetherness", "Funky Togetherness (Mr. Jones & Kang)"},
        {0x23, "dragons_blues", "Dragons Blues (Jimmy & Sonia)"},
        {0x24, "exorcism", "Exorcism (Elias & Alice)"},
        {0x25, "beat_out", "Beat Out (Radel & Annie)"},
        {0x26, "exclamation", "Exclamation (Abubo)"},
        {0x27, "violent_death", "Violent Death (Oni & Cassandra)"},
        {0x28, "splendid_string", "Splendid String From China (Billy & Lynn)"},
        {0x29, "statelessness", "Statelessness (Johann)"},
        {0x2A, "come_on", "Come On! (Player Select)"},
        {0x2B, "confrontation", "Confrontation (Versus)", true},
        {0x2C, "all_over_the_place", "All Over The Place (Stage Start)"},
        {0x2D, "you_win", "You Win!", true},
        {0x2E, "dont_stop", "Don't Stop! (Continue)"},
        {0x2F, "heavy_fellow", "Heavy Fellow (Abubo Appears)"},
        {0x30, "yohan_demo", "Yohan Demo (Johann Appears)"},
        {0x31, "in_the_result", "In The Result (Ending 1)"},
        {0x32, "become_lively", "Become Lively (Ending 2)"},
        {0x33, "sad_to_say", "Sad To Say (Ending 3)"},
        {0x34, "since_then", "Since Then (Ending 4)"},
        {0x35, "several_minds", "Several Minds (Ending 5)"},
        {0x36, "challenger", "Challenger", true},
        {0x37, "game_over", "Game Over", true},
        {0x38, "rage_of_the_dragons", "Rage Of The Dragons (Opening)", true},
        {0x39, "glorious_heart", "Glorious Heart (Staff Roll)", true},
        {0x3A, "an_underdog", "An Underdog (Abubo Loses)"},
        {0x3B, "silence_3b", "Silence", true},
        {0x4F, "silence_4f", "Silence", true},
    };
}

} // namespace neogecomp
