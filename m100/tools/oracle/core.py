#!/usr/bin/env python3
"""Record the Core, for tests/core-a/core.cjs.

Usage: core.py CSE2_DIR/game_english GAME_DIR OUT.json [COMBAT.json]    see oracle.py and survey.py.
Places are in 1/32 of an original pixel, as ours, and times in our frames.
fights: with him in the hall, by chance: way, in each frame [the Core's act, x, y, the five small ones' x, y, act and picture, his x and y];
made: each [frame, kind, x and y from the Core's middle, its speed to the right and down in 1/32 of a pixel a tick]; quakes are not in it.
COMBAT.json, and only that if it is given: where the rooms' things come to rest, as nest.py has it.
water: the water's height, in 1/128 of a pixel, once a tick, from its first act on: 400 ticks of that, 1700 of act 20, 500 of act 30.
wades: him in the hall while it goes up and down over him: [his y in 1/32, his ym, whether he is wet, his air, the water's y in 1/32, his x] in each frame.
end: the same way from act 500 on, and 600 a hundred frames later.
"""
import json
import random
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent.parent), str(Path(__file__).resolve().parent)]
import combat                        # noqa: E402
from core import EVENTS_A            # noqa: E402
from grass import lower              # noqa: E402
from oracle import run               # noqa: E402
from sand import later               # noqa: E402
from survey import Game              # noqa: E402

WATER, ROPE = 191, 259
CORE, SMALL, MADE, FRAME = 1000, (1001, 1002, 1003, 1006, 1007), (178, 179, 218), 3.2


def frames(ticks):
    return [ticks[min(len(ticks) - 1, round(FRAME * i))] for i in range(int(len(ticks) / FRAME))]


def shown(t):
    p = {n['type']: n for n in t['npcs'] if n['type'] >= CORE}
    small = [[p[k]['x'] >> 4, p[k]['y'] >> 4, p[k]['act'], p[k]['w']] if k in p else None for k in SMALL]
    return [p[CORE]['act'], p[CORE]['x'] >> 4, p[CORE]['y'] >> 4, small, t['x'] >> 4, t['y'] >> 4]


def fight(oracle, stage, seed):
    chance = random.Random(seed)
    moves = ''.join(f"keys {chance.choice(['-', 'l', 'r', 'zl', 'zr', 'z'])} {chance.randrange(10, 60)}\n" for _ in range(95))
    ticks = run(oracle, f'warp {stage} 0 60 12\nkeys - 60\nlife 999\nclear\nboss 200 0\nlog 1\n{moves}')
    made = []
    for i, t in enumerate(ticks[1:], 1):
        core = next(n for n in t['npcs'] if n['type'] == CORE)
        old = [n for n in ticks[i - 1]['npcs'] if n['type'] in MADE]
        for n in t['npcs']:
            if n['type'] in MADE and not any(o['type'] == n['type'] and abs(n['x'] - o['x']) < 0x1000 and abs(n['y'] - o['y']) < 0x1000 for o in old):
                later = [o for o in ticks[min(i + 1, len(ticks) - 1)]['npcs'] if o['type'] == n['type'] and abs(n['x'] - o['x']) < 0x1000 and abs(n['y'] - o['y']) < 0x1000]
                made.append([round(i / FRAME, 1), n['type'], n['x'] - core['x'] >> 4, n['y'] - core['y'] >> 4,
                             *([later[0]['x'] - n['x'] >> 4, later[0]['y'] - n['y'] >> 4] if later else [None, None])])
    return dict(way=[shown(t) for t in frames(ticks)], made=made)


def main(oracle, source, out, solid=None):
    if solid:                           # as nest.py does
        game = Game(source)
        rooms = [s for s in game.stages if s['file'] in EVENTS_A]
        settled = {s['file']: combat.settled(oracle, game, s, (WATER, ROPE)) + [*lower(oracle, game, s), *later(oracle, game, s)] for s in rooms}
        Path(solid).write_text(json.dumps(dict(settled=settled), separators=(',', ':')) + '\n')
        return
    stage = next(s['id'] for s in Game(source).stages if s['file'] == 'Almond')
    with ThreadPoolExecutor(2) as pool:
        fights = list(pool.map(lambda seed: fight(oracle, stage, seed), range(2)))
    ticks = run(oracle, f'warp {stage} 0 60 12\nkeys - 60\nlife 999\nclear\nboss 200 0\nkeys r 300\nlog 1\nboss 500 0\nkeys - 320\nboss 600 0\nkeys - 200\n')
    wet = run(oracle, f'warp {stage} 0 9 10\nkeys - 60\nlife 999\nclear\nnpc {WATER} 60 18\nlog 1\nkeys - 400\ndo {WATER} 20 0 0\nkeys - 1700\ndo {WATER} 30 0 0\nkeys - 500\n')
    height = lambda t: next(n['y'] for n in t['npcs'] if n['type'] == WATER)
    water = [height(t) >> 2 for t in wet]
    wet = run(oracle, f'warp {stage} 0 60 12\nkeys - 60\nlife 999\nclear\nnpc {WATER} 60 22\ndo {WATER} 20 0 0\nlog 1\n' + 'keys - 40\nkeys z 30\nkeys r 20\nkeys lz 30\nkeys l 10\n' * 9)
    wades = [[t['y'] >> 4, t['ym'], t['flag'] >> 8 & 1, t['air'], height(t) >> 4, t['x'] >> 4] for t in frames(wet)]
    data = dict(water=water, wades=wades, fights=fights, end=[shown(t) for t in frames(ticks)])
    Path(out).write_text(json.dumps(data, separators=(',', ':')) + '\n')
    for f in fights:
        way = f['way']
        acts = [(i, w[0]) for i, w in enumerate(way) if not i or way[i - 1][0] != w[0]]
        print(len(way), 'frames, x', min(w[1] for w in way) / 512, max(w[1] for w in way) / 512, 'y', min(w[2] for w in way) / 512, max(w[2] for w in way) / 512, acts[:12])
        print('   ', {k: sum(m[1] == k for m in f['made']) for k in MADE}, 'he', min(w[4] for w in way) / 512, max(w[4] for w in way) / 512, min(w[5] for w in way) / 512, max(w[5] for w in way) / 512)


if __name__ == '__main__':
    main(*sys.argv[1:])
