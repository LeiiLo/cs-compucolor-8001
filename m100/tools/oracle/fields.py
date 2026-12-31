#!/usr/bin/env python3
"""Record how the creatures of the Plantation go about, for tests/fields-a/enemies.cjs. See enemies.py.

Usage: fields.py CSE2_DIR/game_english GAME_DIR OUT.json
Beside the way of each, in 1/16 of an original pixel after every 4 ticks: what it throws or spits, from the tick when that is first there to the
last one, and the first and the last place and the one after the first tick; and the ways of the eight bats around a Red Demon's lamp.
"""
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent.parent), str(Path(__file__).resolve().parent)]
import enemies                       # noqa: E402
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

GUARD, LAMP, BAT, MIDORIN, FISH, SPIT, KNIFE, DROLL, STUMPY, LEFT, RIGHT = 228, 232, 233, 235, 236, 237, 273, 274, 308, 0, 2
EVERY = 4
RUNS = [
    *((DROLL, (68, 58), LEFT, his, keys, hits) for his, keys, hits in (
        ((63, 58), [('-', 400)], (100,)), ((71, 58), [('-', 700)], (60, 300, 500)), ((63, 58), [('-', 20), ('r', 60), ('-', 400)], (120, 260)))),
    (DROLL, (66, 77), LEFT, (59, 76), [('-', 400)], (80, 250)),
    *((FISH, tile, LEFT, his, [('-', 900)], ()) for tile, his in (((15, 105), (20, 104)), ((9, 105), (20, 104)), ((38, 105), (33, 104)), ((44, 105), (49, 104)))),
    *((LAMP, tile, way, his, keys, ()) for tile, way, his, keys in (
        ((27, 52), LEFT, (70, 58), [('-', 1400)]), ((89, 78), RIGHT, (89, 83), [('-', 1400)]), ((89, 78), LEFT, (104, 83), [('-', 800)]))),
    *((STUMPY, tile, LEFT, his, [('-', 700)], ()) for tile, his in (((15, 53), (20, 58)), ((28, 54), (22, 58)), ((26, 98), (20, 104)), ((66, 53), (62, 58)), ((67, 97), (62, 101)))),
    *((MIDORIN, tile, LEFT, his, [('-', 1500)], ()) for tile, his in (((36, 78), (41, 77)), ((19, 74), (15, 71)), ((6, 67), (5, 67)))),
    (MIDORIN, (33, 80), LEFT, (36, 78), [('-', 300)], ()),
]
ASKED = [(GUARD, (68, 58), LEFT, (63, 58), [('-', 200)], (), {60: f'do {GUARD} 10 0 0'}), (GUARD, (68, 58), RIGHT, (72, 58), [('-', 200)], (), {60: f'do {GUARD} 10 2 0'})]


def creature(oracle, stage, kind, tile, way, his, keys, hits, also=None):
    ticks = run(oracle, '\n'.join(enemies.commands(stage, kind, tile, way, his, keys, hits, also)))
    path, thrown, flying, bats = [], [], [], [[] for _ in range(8)]
    for i, t in enumerate(ticks):
        it = next(n for n in t['npcs'] if n['type'] == kind)
        if i % EVERY == 0:
            path.append([t['x'] // 32, t['y'] // 32, it['x'] // 32, it['y'] // 32, it['act']])
        for way_of, bat in zip(bats, [n for n in t['npcs'] if n['type'] == BAT]):
            if i % EVERY == 0:
                way_of.append([bat['x'] // 32, bat['y'] // 32, bat['act']])
        left = []
        for one in (n for n in t['npcs'] if n['type'] in (SPIT, KNIFE)):
            far = lambda f: abs(f['last'][0] - one['x']) + abs(f['last'][1] - one['y'])
            old = min((f for f in flying if far(f) < 0x1200), key=far, default=None)       # they are 20 pixels apart, and make 5 at most in a tick
            if old:
                flying.remove(old)
                old.setdefault('xm', one['x'] - old['last'][0])
                old.setdefault('ym', one['y'] - old['last'][1])
            else:
                old = dict(type=one['type'], first=i, at=[one['x'], one['y']])
                thrown.append(old)
            old['end'], old['last'] = i, [one['x'], one['y']]
            left.append(old)
        flying = left
    hurt = [i for i, (a, b) in enumerate(zip(ticks, ticks[1:]), 1) if b['life'] < a['life']]
    result = dict(type=kind, tile=tile, way=way, hits=hits, path=path, hurt=[(i, ticks[i - 1]['life'] - ticks[i]['life']) for i in hurt], thrown=thrown)
    if kind == LAMP:
        result['bats'] = bats
    if also:
        result['asked'] = [*also]
    acts = [(i * EVERY, p[4]) for i, p in enumerate(path) if not i or path[i - 1][4] != p[4]]
    print(kind, tile, way, 'acts', acts[:16], 'x', min(p[2] for p in path) / 256, max(p[2] for p in path) / 256, 'y', min(p[3] for p in path) / 256, max(p[3] for p in path) / 256,
          'he', path[0][0] / 256, path[0][1] / 256, path[-1][0] / 256, path[-1][1] / 256, 'hurt', result['hurt'][:6], len(thrown), thrown[:3])
    return result


def main(oracle, source, out):
    stage = next(s['id'] for s in Game(source).stages if s['file'] == 'Cent')
    with ThreadPoolExecutor(4) as pool:
        result = [*pool.map(lambda each: creature(oracle, stage, *each), RUNS + ASKED)]
    Path(out).write_text(json.dumps(result, separators=(',', ':')) + '\n')


if __name__ == '__main__':
    main(*sys.argv[1:])
