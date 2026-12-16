// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// Neo Turf Masters: no mode of its own yet (no training mode), only what the toolkit gives every game (runtime/arcade.h).
#include "../../../runtime/arcade.h"
#include "songs.h"

namespace neogecomp {

const Game &ThisGame() {
    static const Game game = [] {
        Game g = arcade::PlainGame();
        g.soundtrack = {Soundtrack::Driver::Nazca, 0x0084, 0, 0, 0x36, 0x06, 0};
        g.songs = GameSongs();
        return g;
    }();
    return game;
}

} // namespace neogecomp
