#!/usr/bin/env python3
"""Record the frog that Balrog becomes, for tests/grasstown-b/balfrog.cjs.

Usage: balfrog.py CSE2_DIR/game_english GAME_DIR OUT.json    see oracle.py and survey.py.
Places are in 1/32 of an original pixel, as ours, and times in our frames. rounds: from each time that it
begins to wait, to land after passing him, or to get ready for its leap, to the next such time, in ten
fights with someone who runs and jumps about and does not die: which way it faces, in each frame both
places, its act, its picture and whether its mouth can be shot, and when it left what. harms: what he lost in which act, and
how far from its middle he was. ends: its end, in each frame place, act and picture.
"""
import json
import random
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

FROG, MOUTH, BALL, SMALL, LARGE = 1000, 1001, 108, 110, 104
SEEDS, FRAME = 10, 3.2
BEGINS = {101: 'waits', 111: 'turns', 121: 'leaps'}


def one(t, kind):
    return next((n for n in t['npcs'] if n['type'] == kind), None)


def seen(t):
    it, mouth = one(t, FROG), one(t, MOUTH)
    return [t['x'] >> 4, t['y'] >> 4, it['x'] >> 4, it['y'] >> 4, it['act'], it['w'], mouth['c'] if mouth else 0]


def fight(oracle, stage, seed):
    chance = random.Random(seed)
    moves = ''.join(f"keys {chance.choice(['-', 'l', 'r', 'zl', 'zr', 'z'])} {chance.randrange(10, 60)}\n" for _ in range(70))
    ticks = run(oracle, f'warp {stage} 0 {chance.randrange(3, 18)} 12\nkeys - 60\nlife 999\nboss 10 0\nkeys - 60\nboss 100 0\nlog 1\n{moves}')
    acts = [one(t, FROG)['act'] for t in ticks]
    new = [[n for n in t['npcs'] if n['type'] in (BALL, SMALL, LARGE) and not any(o['type'] == n['type'] and abs(o['x'] - n['x']) < 0x800 and abs(o['y'] - n['y']) < 0x1000 for o in before['npcs'])]
           for before, t in zip(ticks[:1] + ticks, ticks)]
    starts = [i for i, act in enumerate(acts) if act in BEGINS and (not i or acts[i - 1] != act)]
    rounds = []
    for a, b in zip(starts, starts[1:]):
        part = ticks[a:b + 1]
        left = [(round(i / FRAME, 1), n['type'], n['x'] >> 4, n['y'] >> 4) for i in range(1, len(part)) for n in new[a + i]]
        rounds.append(dict(kind=BEGINS[acts[a]], right=one(part[0], FROG)['d'] == 2, then=BEGINS[acts[b]],
                           frames=[seen(part[min(len(part) - 1, max(0, round(FRAME * i) - 1))]) for i in range(int((b - a) / FRAME) + 2)], left=left))
    harms = [[acts[i], ticks[i - 1]['life'] - t['life'], (t['x'] - one(t, FROG)['x']) >> 4, (t['y'] - one(t, FROG)['y']) >> 4, sum(n['type'] == BALL for n in t['npcs'])]
             for i, t in enumerate(ticks) if i and t['life'] < ticks[i - 1]['life']]
    return rounds, harms


def main(oracle, source, out):
    stage = next(s['id'] for s in Game(source).stages if s['file'] == 'Frog')
    with ThreadPoolExecutor(3) as pool:
        fights = list(pool.map(lambda seed: fight(oracle, stage, seed), range(SEEDS)))
    rounds, harms = [r for f in fights for r in f[0]], [h for f in fights for h in f[1]]
    ticks = run(oracle, f'warp {stage} 0 12 12\nkeys - 60\nlife 999\nboss 10 0\nkeys - 60\nboss 130 0\nlog 1\nkeys - 420\n')
    ends = [[one(t, FROG)[k] >> (4 if k in 'xy' else 0) for k in ('x', 'y', 'act', 'w')] for t in ticks[2::16] if one(t, FROG)]
    Path(out).write_text(json.dumps(dict(rounds=rounds, harms=harms, ends=ends), separators=(',', ':')) + '\n')
    print(len(rounds), {k: sum(r['kind'] == k for r in rounds) for k in BEGINS.values()}, 'balls', sum(n[1] == BALL for r in rounds for n in r['left']))
    for kind in BEGINS.values():
        print(kind, sorted({len(r['frames']) for r in rounds if r['kind'] == kind}), sorted({r['then'] for r in rounds if r['kind'] == kind}))
    print(sorted({(h[0], h[1]) for h in harms}))
    print(ends)


if __name__ == '__main__':
    main(*sys.argv[1:])
