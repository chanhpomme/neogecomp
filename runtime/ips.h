// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
// IPS patches: a hack the player has (a game's ROM file changed in places) applied to the file as it is loaded, so the
// patched file never has to be made, kept or shipped. Only the patch file's own bytes are read; nothing is written.
#pragma once

#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

namespace neogecomp::romset {

// Applies the IPS patch `ips` to `data` (grown where the patch writes beyond its end, cut where the patch says so).
// False if `ips` is not a well-formed IPS patch (`data` is then left as it was).
inline bool ApplyIps(std::vector<uint8_t> &data, const std::vector<uint8_t> &ips) {
    static const char kMagic[5] = {'P', 'A', 'T', 'C', 'H'};
    if (ips.size() < 8) {
        return false;
    }
    for (size_t i = 0; i < 5; i++) {
        if (ips[i] != static_cast<uint8_t>(kMagic[i])) {
            return false;
        }
    }
    std::vector<uint8_t> out = data;
    size_t at = 5;
    auto have = [&](size_t n) { return at + n <= ips.size(); };
    auto grow = [&](size_t size) {
        if (out.size() < size) {
            out.resize(size, 0);
        }
    };
    for (;;) {
        if (!have(3)) {
            return false;
        }
        if (ips[at] == 'E' && ips[at + 1] == 'O' && ips[at + 2] == 'F') {
            at += 3;
            break;
        }
        const size_t offset = static_cast<size_t>(ips[at]) << 16 | static_cast<size_t>(ips[at + 1]) << 8 | ips[at + 2];
        at += 3;
        if (!have(2)) {
            return false;
        }
        size_t size = static_cast<size_t>(ips[at]) << 8 | ips[at + 1];
        at += 2;
        if (size == 0) { // (a run of one byte)
            if (!have(3)) {
                return false;
            }
            size = static_cast<size_t>(ips[at]) << 8 | ips[at + 1];
            const uint8_t value = ips[at + 2];
            at += 3;
            grow(offset + size);
            for (size_t i = 0; i < size; i++) {
                out[offset + i] = value;
            }
        } else {
            if (!have(size)) {
                return false;
            }
            grow(offset + size);
            for (size_t i = 0; i < size; i++) {
                out[offset + i] = ips[at + i];
            }
            at += size;
        }
    }
    if (have(3)) { // (the optional length the file is cut to)
        const size_t cut = static_cast<size_t>(ips[at]) << 16 | static_cast<size_t>(ips[at + 1]) << 8 | ips[at + 2];
        if (cut < out.size()) {
            out.resize(cut);
        }
    }
    data = std::move(out);
    return true;
}

} // namespace neogecomp::romset
