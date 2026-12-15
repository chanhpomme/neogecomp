// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Samurai Shodown V Special: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "bushido", "Bushido (Title)"},
        {0x22, "ending", "Ending"},
        {0x23, "player_select", "Player Select"},
        {0x24, "untitled_24", "Untitled (10 seconds)", true},
        {0x25, "iza_jinjyouni", "Iza Jinjyouni", true},
        {0x26, "pre_war_demo", "Pre-War Demo", true},
        {0x27, "untitled_27", "Untitled (18 seconds)", true},
        {0x28, "overkill", "Overkill"},
        {0x29, "request_for_an_encore", "Request for an Encore (Continue)", true},
        {0x2A, "the_curtain_falls", "The Curtain Falls (Game Over)", true},
        {0x2B, "untitled_2b", "Untitled"},
        {0x2C, "sunpu_fujiminoma_stage", "Sunpu, Fujiminoma Stage (Shogun)"},
        {0x2D, "ryukyu_kingdom_shuri_castle", "Ryukyu Kingdom, Shuri Castle Stage (Papillon)"},
        {0x2E, "sado_gedohs_lair_stage", "Sado, Gedoh's Lair Stage"},
        {0x2F, "qing_millenary_daibutsu_stage", "Qing, Millenary Daibutsu Stage (Ceremony)"},
        {0x30, "untitled_30", "Untitled (92 seconds)"},
        {0x31, "rocky_mountain_stage", "Rocky Mountain Stage"},
        {0x32, "yomigahara_kassemba_stage", "Yomigahara Kassemba Stage (Hero)"},
        {0x33, "osorezan_stage", "Osorezan Stage"},
        {0x34, "untitled_34", "Untitled"},
        {0x35, "sounds_35", "Background sounds of a stage"},
        {0x36, "sounds_36", "Background sounds of a stage"},
        {0x37, "sounds_37", "Background sounds of a stage"},
        {0x38, "sounds_38", "Background sounds of a stage"},
        {0x39, "sounds_39", "Background sounds of a stage"},
        {0x40, "shoubuari", "Shoubuari", true},
        {0x41, "sounds_41", "Background sounds of a stage"},
        {0x42, "sounds_42", "Background sounds of a stage"},
        {0x43, "sounds_43", "Background sounds of a stage"},
        {0x44, "bushido_44", "Bushido (Title) (with lyrics)"},
    };
}

} // namespace neogecomp
