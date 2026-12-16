#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
"""A piece of music timed, for a game's song list (games/<id>/src/songs.h): its length if it stops, or its loop and the
intro before it, from the sound alone (a 20 ms envelope's correlation with itself).
  build/<id>/neogecomp-headless --rom ROMS/<set> --frames N --only-song NN --wav song.wav
  tools/song_time.py song.wav START      (START: the seconds the game first asks for music, the frame / 59.1856)
Prints end=S, or loop=S intro=S total=S (intro + one loop, as VGMRips lists them), or noloop (run it longer)."""
import wave, array, math, sys
path, start = sys.argv[1], float(sys.argv[2])
w = wave.open(path); r = w.getframerate(); ch = w.getnchannels()
a = array.array('h', w.readframes(w.getnframes()))
first = int(start * r); k = r // 50
e = []
for i in range(first, len(a) // ch - k, k):
    seg = a[i * ch:(i + k) * ch:ch * 3]
    e.append(sum(abs(x) for x in seg) / len(seg))
n = len(e)
top = max(e) if e else 0
if top < 50:
    print('silent'); sys.exit()
loud = [i for i in range(n) if e[i] > top * 0.02]
begin, last = loud[0], loud[-1]
if n - last > 50 * 20:
    print('end=%.2f' % ((last + 1 - begin) / 50)); sys.exit()
mean = sum(e) / n
e = [x - mean for x in e]
W = 50 * 15
TH = float(sys.argv[3]) if len(sys.argv) > 3 else 0.97
tail = e[n - W:]
tt = math.sqrt(sum(x * x for x in tail)) or 1
def corr(P, t=None):
    t = n - W if t is None else t
    seg = e[t - P:t - P + W]; ref = e[t:t + W]
    ss = math.sqrt(sum(x * x for x in seg)) or 1; rr = math.sqrt(sum(x * x for x in ref)) or 1
    return sum(x * y for x, y in zip(seg, ref)) / ss / rr
best = None
for P in range(50 * 2, n - W):
    if corr(P) > TH:
        # (the local best near it)
        best = max(range(P, min(P + 10, n - W)), key=corr); break
if best is None:
    print('noloop'); sys.exit()
P = best
intro = next((t for t in range(begin, n - P - W) if corr(P, t + P) > TH), begin) - begin
print('loop=%.2f intro=%.2f total=%.2f' % (P / 50, intro / 50, (intro + P) / 50))
