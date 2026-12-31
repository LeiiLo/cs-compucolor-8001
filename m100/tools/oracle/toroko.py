#!/usr/bin/env python3
"""Record Toroko's fight in the storehouse, her blocks and the flowers, for tests/sandzone-c/toroko.cjs.

Usage: toroko.py CSE2_DIR/game_english GAME_DIR OUT.json COMBAT.json    see oracle.py and survey.py. The second is what sand.py writes, for part C's rooms.
Places are in 1/32 of an original pixel, as ours, and times in our frames of 3.2 ticks, unless it says ticks.
rounds: from each time that she stands still to the next, while he runs and jumps about and does not die: in each frame both places,
what she does (as numbered there) and the way she looks (1 right), and when a block leaves her hands, from where and how fast.
flowers: from each time that one is on the floor to the next: its places and what it does, and which way he is.
blocks: how long after it hit something a block becomes a flower, in ticks. wakes, falls: when each act begins, in ticks, once she has grown and once she is beaten.
"""
import json
import random
import sys
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent), str(Path(__file__).resolve().parent.parent)]
import sand                          # noqa: E402
from curly import FRAME, moves, rounds       # noqa: E402
from oracle import run               # noqa: E402
from sandzone import EVENTS_C        # noqa: E402
from survey import Game              # noqa: E402

TOROKO, BLOCK, FLOWER = 140, 141, 142
WAITS, FLIES, BREAKS, FALLS, LANDS, SPRINGS = 11, 10, 20, 20, 21, 11
FLOOR = 9


def begin(stage, chance, kind, column, act=0):
    return (f'warp {stage} 0 {chance.randrange(7, 23)} {FLOOR}\nkeys - 1\nclear\nkeys - 60\nlife 999\n'
            f'npc {kind} {column} {FLOOR - 1}\nkeys - 30\ndo {kind} {act} 0 0\nlog 1\n')


def fight(oracle, stage, seed):
    chance = random.Random(seed)
    logged = run(oracle, begin(stage, chance, TOROKO, chance.randrange(8, 22), 10) + moves(chance, 40))
    thrown, flowers, before = [], [], {}
    for i, t in enumerate(logged):
        now = {n['type']: n for n in t['npcs']}
        block = now.get(BLOCK)
        if block and block['act'] == FLIES and before.get(BLOCK, {'act': 0})['act'] != FLIES:
            thrown.append((i, block['x'] >> 4, block['y'] >> 4))
        before = now
    after = lambda i: next((n for n in logged[i + 1]['npcs'] if n['type'] == BLOCK), None)
    way = {i: (after(i)['x'] / 16 - x, after(i)['y'] / 16 - y) if after(i) else (0, 0) for i, x, y in thrown}
    return [dict(frames=frames, thrown=[[round((i - a) / FRAME, 1), x, y, *(round(v) for v in way[i])] for i, x, y in thrown if a <= i < b])
            for a, b, frames in rounds(logged, TOROKO, WAITS)]


def blocks(oracle, stage, seed):
    """One is thrown at him who stands or runs. When does it break, and when is it a flower?"""
    chance = random.Random(300 + seed)
    logged = run(oracle, begin(stage, chance, TOROKO, chance.randrange(8, 22), 50) + moves(chance, 3) + 'keys - 100\n')
    acts = [next((n['act'] for n in t['npcs'] if n['type'] == BLOCK), None) for t in logged]
    if BREAKS not in acts:
        return None
    first = acts.index(BREAKS)
    return next(i for i, act in enumerate(acts[first:]) if act != BREAKS)


def flower(oracle, stage, seed):
    chance = random.Random(200 + seed)
    logged = run(oracle, begin(stage, chance, FLOWER, chance.randrange(8, 22), 10) + moves(chance, 20))
    return [dict(frames=frames) for _, _, frames in rounds(logged, FLOWER, SPRINGS)]


def begins(oracle, stage, act, ticks):
    logged = run(oracle, f'warp {stage} 0 8 {FLOOR}\nkeys - 1\nclear\nkeys - 60\nlife 999\nnpc {TOROKO} 16 {FLOOR - 1}\nkeys - 30\nlog 1\ndo {TOROKO} {act} 0 0\nkeys - {ticks}\n')
    seen = {}
    for i, t in enumerate(logged):
        for n in t['npcs']:
            if n['type'] == TOROKO:
                seen.setdefault(n['act'], i)
        if not any(n['type'] == TOROKO for n in t['npcs']):
            seen.setdefault('gone', i)
    return list(seen.items())


# What begins in the scene before the fight, and the number that it has with us: (group, act) -> (kind, act).
SCENE = {('T', 144, 4): (144, 17), ('T', 60, 4): (60, 1), ('T', 60, 11): (60, 3), ('T', 60, 12): (60, 4), ('T', 140, 1): (140, 0),
         ('B', 9, 2): (9, 2), ('B', 12, 61): (12, 18), ('B', 12, 50): (12, 19), ('B', 12, 12): (12, 12),
         ('K', 61, 61): (61, 5), ('K', 61, 11): (61, 1), ('K', 61, 31): (61, 6), ('K', 61, 7): (61, 7), ('K', 61, 5): (61, 4), ('D', 139, 21): (139, 12), ('D', 139, 31): (139, 8)}
GROUPS = {144: 'T', 60: 'T', 140: 'T', 9: 'B', 12: 'B', 61: 'K', 139: 'D'}


def scene(oracle, stage):
    """From when he comes in: where each is when it begins one of these acts, and in which tick."""
    last, out = {}, []
    for i, t in enumerate(run(oracle, f'warp {stage} 500 5 9\nlog 1\n' + 'keys z 2\nkeys - 14\n' * 330)):
        for n in t['npcs']:
            group = GROUPS.get(n['type'])
            if group and last.get(group) != (n['type'], n['act']):
                last[group] = n['type'], n['act']
                ours = SCENE.get((group, n['type'], n['act']))
                if ours and [*ours] not in [o[1:3] for o in out]:
                    out.append([i, *ours, n['x'] >> 4, n['y'] >> 4])
    return out


# The same outside, where Quote is an actor too.
OUTSIDE = {('Q', 150, 2): (150, 21), ('Q', 150, 11): (150, 22), ('Q', 150, 21): (150, 23), ('B', 9, 2): (9, 2), ('B', 12, 30): (12, 27), ('B', 12, 71): (12, 8),
           ('M', 67, 1): (67, 24), ('M', 67, 14): (67, 26), ('M', 82, 31): (82, 11)}


def outside(oracle, stage):
    """From when he comes out until he is gone: which tick, who, what by our numbers, and where."""
    last, out = {}, []
    for i, t in enumerate(run(oracle, f'warp {stage} 600 33 14\nlog 1\n' + 'keys z 2\nkeys - 14\n' * 120)):
        for n in t['npcs'] if t['s'] == stage else []:
            group = {150: 'Q', 9: 'B', 12: 'B', 67: 'M', 82: 'M'}.get(n['type'])
            if group and last.get(group) != (n['type'], n['act']):
                last[group] = n['type'], n['act']
                if (group, n['type'], n['act']) in OUTSIDE:
                    out.append([i, *OUTSIDE[group, n['type'], n['act']], n['x'] >> 4, n['y'] >> 4])
    return out


def main(oracle, source, out, settled):
    stage = next(s['id'] for s in Game(source).stages if s['file'] == 'Gard')
    with ThreadPoolExecutor(3) as pool:
        fought = [r for one in pool.map(lambda seed: fight(oracle, stage, seed), range(12)) for r in one]
        hops = [r for one in pool.map(lambda seed: flower(oracle, stage, seed), range(8)) for r in one]
        broken = [b for b in pool.map(lambda seed: blocks(oracle, stage, seed), range(8)) if b]
    result = dict(rounds=fought, flowers=hops, blocks=broken, wakes=begins(oracle, stage, 0, 200), falls=begins(oracle, stage, 100, 500), dust=begins(oracle, stage, 140, 200), scene=scene(oracle, stage),
                  outside=outside(oracle, next(s['id'] for s in Game(source).stages if s['file'] == 'SandE')))
    Path(out).write_text(json.dumps(result, separators=(',', ':')) + '\n')
    print(len(fought), 'rounds', Counter(tuple(sorted({f[4] for f in r['frames']})) for r in fought), Counter(len(r['thrown']) for r in fought), 'thrown;', len(hops), 'hops',
          sorted({f[4] for r in hops for f in r['frames']}), broken, result['wakes'], result['falls'], result['dust'])
    sand.main(oracle, source, settled, EVENTS_C)


if __name__ == '__main__':
    main(*sys.argv[1:])
