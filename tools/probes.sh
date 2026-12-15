#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
# What one game's configure found out about this system (the headers, functions and types libarchive's configure asks
# for, some 180 small test programs), written as a CMake file the other games' configures begin with (cmake -C), so
# that `make games` asks once and not once a game. The answers are the compiler's and the system's: the same for every game.
#   tools/probes.sh BUILD_FOLDER OUT.cmake
set -eu
awk -F= '/^[A-Za-z0-9_]+:INTERNAL=/ {
    split($1, name, ":")
    if (name[1] !~ /^(CMAKE_|_|FIND_PACKAGE_|FETCHCONTENT_)/ && name[1] !~ /ADVANCED$/ &&
        name[1] ~ /^(HAVE_|SIZEOF_|ARCHIVE_CRYPTO_|MAJOR_IN_|SAFE_TO_|LIBMD_FOUND$|U?INT[A-Z0-9]*_T$|UNSIGNED___INT64$|(DEV|GID|ID|MODE|OFF|PID|SIZE|SSIZE|UID)_T$)/)
        printf "set(%s \"%s\" CACHE INTERNAL \"\")\n", name[1], substr($0, length($1) + 2)
}' "$1/CMakeCache.txt" > "$2"
