#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Chanh Allaux. Part of neogecomp.
"""Super Dodge Ball's co-op check (games/sdodgeb/src/coop.cpp), from the board's work RAM as the game keeps it:

  rules        scripted games, each rule as coop.cpp says it: player 2 joins at the team select and plays a fighter of
               their own (their stick moves it, the computer's the third); a pass to the computer's fighter goes to the
               other player; joining in a round; Start switching (player 2's, player 1's); player 1's Start the game's
               while nobody has joined; three players, player 3's stick from the switches' high bits; co-op off: player
               2's Start a challenger's, as the cartridge has it; Start co-op's run (the Alternative modes page)
  invariants   made-up play for two and three players: every frame of a co-op round, a fighter played by a person is its
               own controlled one and the computer's is not, no player keeps a fighter knocked out while the computer's is
               standing, and the computer's fighter never holds the ball more than two frames (a player takes it: an
               outfielder too, the fighter knocked out playing on from behind the other team)
  native       a three-player game's state hash every frame, translated code and the interpreter alike (the hooks)
  replay       a game recorded from power-on with players 2 and 3 joining, played again: exactly as recorded; and played
               with run-ahead 2 (each frame run again from a kept state, as rollback does): every frame's state the same
  off          (BASE=a neogecomp-headless built without co-op) made-up play with co-op off: work RAM the same every frame,
               and the same pictures

  tools/check_coop.py ROMS [PART...]   (every part by default; B=build/sdodgeb: the game's build; the files in
                                       work/sdodgeb/coop; the replay part and Start co-op open a hidden window)
"""
import os
import shutil
import subprocess
import sys

ROMS = sys.argv[1] if len(sys.argv) > 1 else sys.exit(__doc__)
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
B = os.environ.get("B", os.path.join(ROOT, "build", "sdodgeb"))
HEADLESS, GAME = os.path.join(B, "neogecomp-headless"), os.path.join(B, "sdodgeb")
BASE = os.environ.get("BASE")
OUT = os.path.join(ROOT, "work", "sdodgeb", "coop")
os.makedirs(OUT, exist_ok=True)
failed = []

# (work RAM: games/sdodgeb/src/ram.h)
CHARS, CONTROLLED, CONTROLS, HP = 0x554C, 0x55AC, 0x55CC, 0x5CBC
ACROSS, STATE, ROUND_ON, LEFT, RIGHT = 0x59FC, 0x6562, 0x22FC, 0x67D3, 0x67D5


class Ram:
    """Work RAM after each of some frames (--ramlog) or after one (--dump)"""

    def __init__(self, path, first):
        self.data, self.first = open(path, "rb").read(), first
        self.frames = len(self.data) // 65536

    def w(self, frame, a):
        o = (frame - self.first) * 65536 + (a & 0xFFFF)
        return self.data[o] << 8 | self.data[o + 1]

    def b(self, frame, a):
        return self.data[(frame - self.first) * 65536 + (a & 0xFFFF)]

    def by_person(self, f):
        return [bool(self.w(f, CHARS + 2 * n) & 0x400) for n in range(3)]

    def alive(self, f, n):
        return bool(self.w(f, CHARS + 2 * n) & 0x2000) and self.w(f, HP + 2 * n) < 0x8000

    def in_round(self, f):
        return self.w(f, STATE) & 0x7FFF == 7 and self.w(f, ROUND_ON) != 0

    def holder(self, f):
        return self.w(f, CHARS + 16) >> 8 & 15


def check(name, ok, why=""):
    print("coop: %s: %s%s" % (name, "ok" if ok else "FAIL", "" if ok else " (%s)" % why))
    if not ok:
        failed.append(name)


def headless(frames, presses, *more, cpu="native", exe=None, features=True):
    args = [exe or HEADLESS, "--cpu", cpu, "--roms", ROMS, "--frames", str(frames)]
    args += ["--features"] if features else []
    # (from a file: made-up play is longer than Windows' command line may be. BASE's build may not know --press-file: the
    # off part gives an exe, and its shorter play fits)
    script = os.path.join(OUT, "presses-%d.txt" % os.getpid())
    if exe:
        for p in presses:
            args += ["--press", p]
    else:
        with open(script, "w") as f:
            f.write("".join(p + "\n" for p in presses))
        args += ["--press-file", script]
    r = subprocess.run(args + list(more), stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True, errors="replace", check=False)
    if not exe:
        os.remove(script)
    if r.returncode:  # (or an earlier run's files would be read as this one's)
        sys.exit("coop: %s failed (%d): %s" % (args[0], r.returncode, r.stderr[-500:].strip()))


# A one-player game begun: a coin and Start, and A through the screens to the team select and its choice
START = ["800:4:0:0:4", "830:4:0:0:10"] + ["%d:4:10:0:0" % f for f in range(900, 1421, 40)]


def played(name, frames, presses, first, coop=1):
    path = os.path.join(OUT, name + ".bin")
    headless(frames, START + presses, "--feature", "coop=%d" % coop, "--ramlog", path, "%d-%d" % (first, frames))
    return Ram(path, first)


def rules():
    # (player 2's Start at the team select; their stick right from 1520: fighter 1 is theirs, fighter 2 the computer's)
    r = played("join", 1700, ["1100:3:0:0:20", "1520:150:0:8:0"], 1300)
    check("join: each player a fighter", r.by_person(1300) == [True, True, False] and
          [r.w(1300, CONTROLLED + 2 * n) // 2 for n in range(3)] == [0, 1, 0])
    check("join: player 2's stick", r.w(1690, ACROSS + 2) > r.w(1500, ACROSS + 2) + 0x40 and r.w(1690, ACROSS) == r.w(1500, ACROSS))
    # (player 1 catches at 1444 and passes (B) at 1480 to fighter 2, the computer's: player 2 takes it, theirs to the computer)
    r = played("pass", 1560, ["1100:3:0:0:20", "1480:3:20:0:0"], 1500)
    check("pass: to the other player", r.holder(1520) == 2 and r.by_person(1520) == [True, False, True])
    r = played("late", 1400, ["1300:3:0:0:20"], 1290)
    check("join in a round", r.by_person(1290) == [True, False, False] and r.by_person(1310) == [True, True, False])
    r = played("switch2", 1400, ["1100:3:0:0:20", "1350:3:0:0:20"], 1340)
    check("player 2's Start: to the computer's fighter", r.by_person(1340) == [True, True, False] and r.by_person(1360) == [True, False, True])
    r = played("switch1", 1400, ["1100:3:0:0:20", "1350:3:0:0:10"], 1340)
    check("player 1's Start: to the computer's fighter", r.by_person(1360) == [False, True, True])
    r = played("alone", 1400, ["1350:3:0:0:10"], 1340)
    check("nobody joined: the game's own", r.by_person(1360) == [True, False, False] and r.b(1399, LEFT) & 1)
    # (player 3: Start and the stick in the switches' high bits, machine/inputs.h)
    r = played("three", 1750, ["1100:3:0:0:20", "1150:3:0:0:1000000", "1520:200:0:0:80000"], 1300)
    check("three players", r.by_person(1300) == [True, True, True] and r.w(1740, ACROSS + 4) > r.w(1500, ACROSS + 4) + 0x40)
    r = played("off", 1700, ["1300:3:0:0:20"], 1600, coop=0)
    check("co-op off: a challenger", r.b(1699, RIGHT) & 1 and r.w(1699, STATE) & 0x7FFF == 0x0A)
    # (Start co-op: the menu's command on the Modes tab, the seventh after Game (Controls, Display, Sound, Online, Training,
    # Replays, Modes), then A through the team select: player 2 on the team with no press of theirs)
    folder = os.path.join(OUT, "command")
    shutil.rmtree(folder, ignore_errors=True)
    os.makedirs(folder)
    dump = os.path.join(OUT, "command.bin")
    args = [GAME, "--roms", ROMS, "--saves", folder, "--mute", "--frames", "2500", "--menu", "300:nnnnnnnc:" + os.path.join(folder, "menu.png"),
            "--dump-ram", "2400:" + dump]
    for f in range(500, 1501, 40):
        args += ["--press", "%d:4:0x10" % f]
    subprocess.run(args, env=dict(os.environ, NEOGECOMP_HIDDEN_WINDOW="1"), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, check=False)
    r = Ram(dump, 2400) if os.path.exists(dump) else None
    check("Start co-op", r is not None and r.in_round(2400) and r.by_person(2400)[:2] == [True, True])


# Made-up play: player 1's game begun alone, then every 6 frames each player's stick and buttons, players 2 and 3 pressing
# Start now and then (joining, then switching), player 1 too
def made_up(seed, frames, players):
    import random
    r = random.Random(seed)
    out = ["800:4:0:0:4", "830:4:0:0:10"]

    def stick():
        v = r.getrandbits(8)
        v &= ~2 if v & 3 == 3 else ~0
        v &= ~8 if v & 12 == 12 else ~0
        return v

    for f in range(900, frames, 6):
        p1, p2, p3 = stick(), stick() if players >= 2 else 0, stick() if players >= 3 else 0
        system = p3 << 16
        system |= 0x20 if players >= 2 and r.random() < 0.02 else 0
        system |= 0x1000000 if players >= 3 and r.random() < 0.02 else 0
        system |= 0x10 if r.random() < 0.01 else 0
        out.append("%d:6:%x:%x:%x" % (f, p1, p2, system))
    return out


def invariants():
    for seed, players in ((1, 2), (2, 2), (3, 3), (4, 3)):
        path = os.path.join(OUT, "made-up.bin")
        headless(12000, made_up(seed, 12000, players), "--feature", "coop=1", "--ramlog", path, "1000-12000")
        r = Ram(path, 1000)
        bad, engaged, streak, held_long, outfield = [], 0, 0, 0, 0
        for f in range(1002, 1000 + r.frames):
            if not r.in_round(f) or not r.b(f, LEFT) & 1 or r.b(f, RIGHT) & 1:
                streak = 0
                continue
            own = r.by_person(f)
            if sum(own) < 2:
                streak = 0
                continue
            engaged += 1
            h = r.holder(f)
            for n in range(3):
                if own[n] != (r.w(f, CONTROLLED + 2 * n) == 2 * n):
                    bad.append("%d: fighter %d's controlled word" % (f, n))
                down = not any(r.alive(g, n) for g in (f, f - 1, f - 2))
                held = n in (h, r.holder(f - 1), r.holder(f - 2))
                if own[n] and down and not held and any(r.alive(f, m) and not own[m] for m in range(3)):
                    bad.append("%d: fighter %d knocked out, kept" % (f, n))
            streak = streak + 1 if h <= 2 and not own[h] else 0
            held_long += streak == 3
            outfield += h <= 2 and own[h] and not r.alive(f, h)
        os.remove(path)
        check("made-up play, seed %d, %d players (%d frames of co-op, %d an outfielder played)" % (seed, players, engaged, outfield),
              engaged > 3000 and not bad and not held_long, "; ".join(bad[:3]) + (" the computer's fighter held the ball" if held_long else ""))


def native():
    logs = []
    for cpu in ("interpreter", "native"):
        logs.append(os.path.join(OUT, "hashes-%s.txt" % cpu))
        headless(9000, made_up(7, 9000, 3), "--feature", "coop=1", "--hash-log", logs[-1], cpu=cpu)
    same = open(logs[0]).read() == open(logs[1]).read() and os.path.getsize(logs[0]) > 0
    check("translated code = the interpreter, three players", same)


def game(log, *args):
    # (each run its own saves folder, made anew: the board's backup RAM one run leaves is not the next one's start)
    folder = os.path.join(OUT, "replay")
    saves = os.path.join(folder, log)
    shutil.rmtree(saves, ignore_errors=True)
    os.makedirs(saves)
    with open(os.path.join(folder, log + ".log"), "w") as f:
        subprocess.run([GAME, "--roms", ROMS, "--saves", saves, "--mute"] + list(args), stdout=f, stderr=subprocess.STDOUT,
                       env=dict(os.environ, NEOGECOMP_HIDDEN_WINDOW="1", NEOGECOMP_REPORT_STATE="1"), check=False)
    return open(os.path.join(folder, log + ".log")).read()


def replay():
    # (the windowed game's flags: --press FRAME:COUNT:BITS[:2] for players 1 and 2, --system FRAME:COUNT:BITS)
    play = ["--system", "830:4:0x10", "--system", "1100:3:0x20", "--system", "1150:3:0x1000000"]
    play += sum((["--press", "%d:4:0x10" % f] for f in range(900, 1261, 40)), [])
    f, i = 1300, 0
    while f < 2600:
        k = 3 + (i * 7) % 9
        play += ["--press", "%d:%d:%d" % (f, k, 1 << (i % 6)), "--press", "%d:%d:%d:2" % (f + 2, k, 1 << ((i + 2) % 6)),
                 "--system", "%d:%d:%d" % (f + 1, k, (1 << ((i + 4) % 6)) << 16)]
        f, i = f + k + i % 3, i + 1
    folder = os.path.join(OUT, "replay")
    os.makedirs(folder, exist_ok=True)
    recorded = os.path.join(folder, "coop-replay.bin")
    states = [os.path.join(folder, "ahead-%d.states" % n) for n in (0, 2)]
    game("record", "--frames", "2700", "--features", "coop=1", "--record-replay", "1:" + recorded, *play)
    log = game("play", "--frames", "2900", "--play-replay", "10:" + recorded)
    check("a replay of three players, from power-on", "exactly as recorded" in log and "not as recorded" not in log)
    # (as tools/check_tools.sh's: the practice point and rewind off in both, which keep moments of their own)
    for n, path in zip((0, 2), states):
        game("ahead-%d" % n, "--frames", "2700", "--features", "coop=1,-practice_point,-rewind,run_ahead=%d" % n, "--state-log", path, *play)
    a, b = (open(s).read().splitlines() for s in states)
    check("run-ahead 2: every frame as without it", len(a) > 2000 and a == b[:len(a)], "%d and %d frames" % (len(a), len(b)))


def off():
    if not BASE:
        print("coop: off: not checked (BASE=a neogecomp-headless built without co-op)")
        return
    rams = []
    for name, exe, more in (("off-now", HEADLESS, ["--feature", "coop=0"]), ("off-base", BASE, [])):
        rams.append(os.path.join(OUT, name + ".bin"))
        shots = sum((["--shot", "%d:%s-%d.png" % (f, rams[-1], f)] for f in (2000, 4000, 6000)), [])
        headless(6000, made_up(5, 6000, 2), *more, "--ramlog", rams[-1], "0-6000", *shots, exe=exe)
    same = open(rams[0], "rb").read() == open(rams[1], "rb").read()
    pictures = all(open("%s-%d.png" % (rams[0], f), "rb").read() == open("%s-%d.png" % (rams[1], f), "rb").read() for f in (2000, 4000, 6000))
    for path in rams:
        os.remove(path)
    check("co-op off: work RAM and pictures as before co-op (6000 frames)", same and pictures)


for part in (rules, invariants, native, replay, off):
    if len(sys.argv) <= 2 or part.__name__ in sys.argv[2:]:
        part()
print("coop: %s" % ("FAILED: " + ", ".join(failed) if failed else "ok"))
sys.exit(1 if failed else 0)
