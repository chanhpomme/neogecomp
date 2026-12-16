// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Samurai Shodown II: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "the_way_of_a_man", "The Way of a Man (Haohmaru)"},
        {0x22, "moon_petal", "Moon Petal (Ukyo Tachibana)"},
        {0x23, "black_heart", "Black Heart (Earthquake)"},
        {0x24, "evil_god", "Evil God (Mizuki Rashojin)"},
        {0x25, "banquet_of_nature_spring", "Banquet Of Nature -Spring- (Nakoruru)"},
        {0x26, "bluefin_tuna", "Bluefin Tuna (Galford)"},
        {0x27, "harmonious_rock_rhyming_six", "Harmonious Rock Rhyming Six Sentences (Kuroko)"},
        {0x28, "oni", "Oni (Genjuro Kibagami)"},
        {0x29, "stillness", "Stillness (Jubei Yagyu)"},
        {0x2A, "hesitation_fog", "Hesitation Fog (Nicotine Caffeine)"},
        {0x2B, "king_tiger", "King Tiger (Wan-Fu)"},
        {0x2C, "the_evil_way", "The Evil Way (Genan Shiranui)"},
        {0x2D, "shishimai", "Shishimai (Title)", true},
        {0x2E, "iza_jinjyouni", "Iza Jinjyouni", true},
        {0x2F, "shoubuari", "Shoubuari", true},
        {0x30, "magatama", "Magatama (Kyoshiro Senryo)"},
        {0x31, "the_true_shadow", "The True Shadow (Hanzo Hattori)"},
        {0x32, "exotic_lady", "Exotic Lady (Suite) (Charlotte)"},
        {0x33, "ritter", "Ritter (Neinhalt Seiger)"},
        {0x34, "brutal_woman", "Brutal Woman (Cham Cham)"},
        {0x35, "kachi_ikusa", "Kachi Ikusa (Winner Demo)", true},
        {0x36, "the_revived_one", "The Revived One (Interim Demo 1)", true},
        {0x37, "onryo", "Onryo (Interim Demo 2)", true},
        {0x38, "the_fifteen_challengers", "The Fifteen Challengers (Player Select)"},
        {0x39, "an_evil_eastern", "An Evil \"Eastern\" (Interim Demo 3-1 \"Eastern\")"},
        {0x3A, "an_evil_western", "An Evil \"Western\" (Interim Demo 3-1 \"Western\")"},
        {0x3B, "real_demon", "Real Demon (Interim Demo 3-2,4)"},
        {0x3C, "new_fight", "New Fight (Start Demo)", true},
        {0x3D, "the_new_western_way", "The New \"Western\" Way (\"Western\" Ending)"},
        {0x40, "the_new_eastern_way", "The New \"Eastern\" Way (\"Eastern\" Ending)"},
        {0x41, "last_battle", "Last Battle (Interim Demo 5-2)"},
        {0x42, "request_for_an_encore", "Request for an Encore (Continue)", true},
        {0x43, "iza", "Iza (Interim Demo 5-1)", true},
        {0x44, "the_festival_perfected", "The Festival Perfected (Staff Roll)"},
        {0x45, "mad_curiousness", "Mad Curiousness (Boss Elimination Demo)", true},
        {0x46, "the_curtain_falls", "The Curtain Falls (Game Over)", true},
        {0x47, "dojo_yaburi", "Dojo Yaburi (Here Comes a New Challenger)", true},
        {0x5F, "neo_geo_logo", "Neo Geo Logo", true},
    };
}

} // namespace neogecomp
