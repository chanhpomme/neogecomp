// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Magical Drop III: its songs for a custom soundtrack (runtime/game.h, Song), in their numbers' order.
// Titles are VGMRips' for the game's music. Each number was matched to its title by its length (the sound program run on
// its own, the song's intro and loop timed) and by the screens it is asked for in, where those were seen; songs of the
// same length that were not seen go by their order. One nothing settles is listed as untitled.
#pragma once

#include "../../../runtime/game.h"

namespace neogecomp {

inline std::vector<Song> GameSongs() {
    return {
        {0x21, "explanation_ver_2", "Explanation Ver.2"},
        {0x22, "select", "Select"},
        {0x23, "events_of_one_day", "Events of One Day (Introduction)"},
        {0x24, "fools_dream_ver_2", "Fool's Dream Ver.2 (Fool)"},
        {0x25, "goddess_whisper_ver_2", "Goddess' Whisper Ver.2 (World)"},
        {0x26, "wild_beast_ver_2", "Wild Beast Ver.2 (Father Strength)"},
        {0x27, "hero_of_legend_ver_2", "Hero of Legend Ver.2 (Chariot)"},
        {0x28, "world_conquest", "World Conquest (Black Pierrot)"},
        {0x29, "towers_appearance", "Tower's Appearance!"},
        {0x2A, "pretty_hunter", "Pretty Hunter (Daughter Strength)"},
        {0x2B, "just_a_moment_ver_2", "Just a Moment Ver.2 (Rival Entry!)", true},
        {0x2C, "i_won_ver_2", "I Won! Ver.2", true},
        {0x2D, "i_lost_ver_2", "I Lost! Ver.2", true},
        {0x2E, "game_over", "Game Over", true},
        {0x2F, "this_is_utopia", "This is Utopia (Credits Roll)"},
        {0x30, "challenger_ver_2", "Challenger Ver.2 (Challenge Mode)"},
        {0x31, "endless_worker_ver_2", "Endless Worker Ver.2 (Endurance Mode)"},
        {0x32, "stars_holiday_ver_2", "Star's Holiday Ver.2 (Star)"},
        {0x33, "mischief_rock_n_roll_ver_2", "Mischief Rock 'n Roll Ver.2 (Devil)"},
        {0x34, "im_the_best_ver_2", "I'm The Best! Ver.2 (Empress)"},
        {0x35, "daydream_travels_ver_2", "Daydream Travels Ver.2 (High Priestess)"},
        {0x36, "exuding_courage_ver_2", "Exuding Courage Ver.2 (Justice)"},
        {0x37, "lonely_battle_ver_2", "Lonely Battle Ver.2 (Magician)"},
        {0x38, "beginning_ver_2", "Beginning Ver.2 (Title)", true},
        {0x39, "opening", "Opening", true},
        {0x3A, "ending", "Ending"},
        {0x3B, "im_mysterious", "I'm Mysterious (Emperor)"},
        {0x3C, "in_the_wind", "In the Wind (Hierophant)"},
        {0x3D, "love2_march", "Love2 March (Lovers)"},
        {0x3E, "no_matter_what_happens", "No Matter What Happens (Temperance)"},
        {0x3F, "road_to_the_strongest", "Road to The Strongest (Hermit)"},
        {0x40, "final_battle", "Final Battle (Fortune)"},
        {0x41, "shadow", "Shadow (Hunged Man)"},
        {0x42, "death_match", "Death Match (Death)"},
        {0x43, "dangerous_zone", "Dangerous Zone (Tower)"},
        {0x44, "ki_ma_gu_re_whimsy", "Ki.Ma.Gu.Re [Whimsy] (Moon)"},
        {0x45, "suns_afternoon_nap", "Sun's Afternoon Nap (Sun)"},
        {0x46, "without_turning_around", "Without Turning Around (Judgement)"},
        {0x47, "hurry_up", "Hurry Up! (Adventure)"},
        {0x48, "proceed", "Proceed! (Adventure Map)"},
        {0x49, "step_1", "Step 1 (Adventure, Intermission 1)"},
        {0x4A, "fight", "Fight! (Adventure, Boss)"},
        {0x4B, "fortunes_entry", "Fortune's Entry!"},
        {0x4C, "continue", "Continue", true},
        {0x4D, "lucky_today", "Lucky Today (Fortune Telling)"},
        {0x4E, "step_2", "Step 2 (Adventure, Intermission 2)"},
        {0x4F, "step_3", "Step 3 (Adventure, Intermission 3)"},
        {0x50, "step_4", "Step 4 (Adventure, Intermission 4)"},
        {0x5F, "neo_geo_logo", "Neo Geo Logo", true},
    };
}

} // namespace neogecomp
