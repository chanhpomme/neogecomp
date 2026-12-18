// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Metal Slug 3: its addresses (all of them here, none in the toolkit).
#include "../../../runtime/arcade.h"
#include "songs.h"

namespace neogecomp {

const Game &ThisGame() {
    static const Game game = [] {
        Game g = arcade::PlainGame();
        g.soundtrack = {Soundtrack::Driver::Nazca, 0x0084, 0, 0, 0x31, 0x06, 0};
        g.songs = GameSongs();
        return g;
    }();
    return game;
}

} // namespace neogecomp
