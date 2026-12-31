#!/usr/bin/env python3
"""Record the Sisters, for tests/wall-b/sisters.cjs.

Usage: sisters.py CSE2_DIR/game_english GAME_DIR OUT.json    see oracle.py and survey.py.
Places are in 1/32 of an original pixel, as ours, and times in our frames.
fights: with him in the room, by chance: way, in each frame [the act, for each of the two her body's x, y and side,
and her head's act, picture and whether it can be shot; his x and y]; fires: each [frame, which of the two, x and y from her body's middle, its speed to the right and down in 1/512 of a pixel a tick].
end: the same way from act 1000 on.
"""
import json
import random
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent.parent), str(Path(__file__).resolve().parent)]
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

BOSS, FLAME, FRAME = 1000, 202, 3.2
BODIES, HEADS = (3, 5), (2, 4)


def frames(ticks):
    return [ticks[min(len(ticks) - 1, round(FRAME * i))] for i in range(int(len(ticks) / FRAME))]


def parts(t):
    return {n['type'] - BOSS: n for n in t['npcs'] if n['type'] >= BOSS}


def shown(t):
    p = parts(t)
    if 0 not in p:
        return None
    return [p[0]['act'], *[[p[b]['x'] >> 4, p[b]['y'] >> 4, p[b]['d'] // 2, p[h]['act'], p[h]['w'], p[h]['c']] for b, h in zip(BODIES, HEADS)], t['x'] >> 4, t['y'] >> 4]


def fight(oracle, stage, seed, ticks=6000):
    chance = random.Random(seed)
    moves = ''.join(f"keys {chance.choice(['-', 'l', 'r', 'zl', 'zr', 'z'])} {chance.randrange(10, 60)}\n" for _ in range(ticks // 35))
    logged = run(oracle, f'warp {stage} 0 12 8\nkeys - 60\nlife 999\nclear\nlog 1\nkeys - 10\nboss 20 0\n{moves}')
    fires = []
    for i, t in enumerate(logged[1:], 1):
        old = [n for n in logged[i - 1]['npcs'] if n['type'] == FLAME]
        p = parts(t)
        for n in t['npcs']:
            if n['type'] == FLAME and not any(abs(n['x'] - o['x']) < 0x500 and abs(n['y'] - o['y']) < 0x500 for o in old):
                later = [o for o in logged[min(i + 1, len(logged) - 1)]['npcs'] if o['type'] == FLAME and abs(n['x'] - o['x']) < 0x500 and abs(n['y'] - o['y']) < 0x500]
                near = min(range(2), key=lambda k: abs(p[HEADS[k]]['x'] - n['x']) + abs(p[HEADS[k]]['y'] - n['y']))
                fires.append([round(i / FRAME, 1), near, n['x'] - p[BODIES[near]]['x'] >> 4, n['y'] - p[BODIES[near]]['y'] >> 4,
                              *([later[0]['x'] - n['x'], later[0]['y'] - n['y']] if later else [None, None])])
    return dict(way=[shown(t) for t in frames(logged)], fires=fires)


def main(oracle, source, out):
    stage = next(s['id'] for s in Game(source).stages if s['file'] == 'EggR2')
    with ThreadPoolExecutor(2) as pool:
        fights = list(pool.map(lambda seed: fight(oracle, stage, seed), range(2)))
    ticks = run(oracle, f'warp {stage} 0 12 8\nkeys - 60\nlife 999\nclear\nboss 20 0\nkeys - 700\nlog 1\nboss 1000 0\nkeys - 420\n')
    data = dict(fights=fights, end=[shown(t) for t in frames(ticks)])
    Path(out).write_text(json.dumps(data, separators=(',', ':')) + '\n')
    for way in (*[f['way'] for f in fights], data['end']):
        acts = [(i, w and w[0]) for i, w in enumerate(way) if not i or (way[i - 1] and way[i - 1][0]) != (w and w[0])]
        heads = [(i, w[1][3]) for i, w in enumerate(way) if w and (not i or way[i - 1][2][3] != w[1][3])]
        print(len(way), 'frames', acts[:12], heads[:16])


if __name__ == '__main__':
    main(*sys.argv[1:])
