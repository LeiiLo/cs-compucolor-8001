#!/usr/bin/env python3
"""Record how the dragon of the Outer Wall flies, for tests/wall-c/story.cjs, and how its creatures go about, for enemies.cjs. See enemies.py.

Usage: cliff.py CSE2_DIR/game_english GAME_DIR OUT.json
The dragon's place after every 16 ticks, in 1/16 of an original pixel, as the first ending has it. Of a Night Spirit also what it spits:
the tick, the place, and how fast after one tick, and of some of that the whole way.
"""
import json
import sys
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent.parent), str(Path(__file__).resolve().parent)]
import enemies                       # noqa: E402
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

DRAGON, TILE, EVERY = 212, (23, 167), 16
FLIGHT = [(10, 200), (20, 250), (10, 1600)]                      # the act and for how many ticks

SPIRIT, EYE, CROC, HOPPY, LEFT, RIGHT = 213, 214, 215, 347, 0, 2
RUNS = [
    *((SPIRIT, tile, way, his, keys, hits) for tile, way, his, keys, hits in (
        ((32, 125), LEFT, (27, 125), [('-', 900)], ()), ((32, 125), RIGHT, (27, 125), [('-', 900)], (120, 200)),
        ((36, 167), LEFT, (30, 167), [('-', 300), ('l', 40), ('-', 500)], ()), ((32, 121), LEFT, (27, 125), [('-', 200)], ()))),
    *((CROC, (23, 95), LEFT, his, keys, hits) for his, keys, hits in (
        ((23, 95), [('-', 400)], (100,)), ((21, 95), [('-', 20), ('r', 30), ('-', 400)], (200,)), ((23, 95), [('-', 12), ('l', 20), ('-', 300)], (150,)),
        ((21, 95), [('-', 200)], ()))),
    *((HOPPY, tile, LEFT, (25, 113), [('-', 400)], hits) for tile, hits in (((24, 110), ()), ((25, 112), (50,)), ((26, 114), ()), ((28, 116), ()))),
    (HOPPY, (27, 120), LEFT, (25, 113), [('-', 200)], ()), (HOPPY, (22, 104), LEFT, (25, 113), [('-', 200)], ()),
]


def creature(oracle, stage, kind, tile, way, his, keys, hits):
    ticks = run(oracle, '\n'.join(enemies.commands(stage, kind, tile, way, his, keys, hits)))
    path, eyes, flying = [], [], []
    for i, t in enumerate(ticks):
        it = next(n for n in t['npcs'] if n['type'] == kind)
        if i % 4 == 0:
            path.append([t['x'] // 32, t['y'] // 32, it['x'] // 32, it['y'] // 32, it['act']])
        now, left = [n for n in t['npcs'] if n['type'] == EYE], []
        for eye in now:                                              # 25 less fast to the right in each tick, and as fast down
            old = next((f for f in flying if abs(f['y'] + f.get('ym', eye['y'] - f['y']) - eye['y']) < 2 and abs(eye['x'] - f['x'] - f.get('xm', eye['x'] - f['x']) + 25) < 27), None)
            if old:
                flying.remove(old)
                if 'xm' not in old:
                    eyes[old['n']] += [eye['x'] - old['x'], eye['y'] - old['y']]
                left.append(dict(x=eye['x'], y=eye['y'], xm=eye['x'] - old['x'], ym=eye['y'] - old['y'], n=old['n']))
                eyes[old['n']][2] = i
            else:
                eyes.append([i, it['x'] // 32, i, it['y'] // 32])
                left.append(dict(x=eye['x'], y=eye['y'], n=len(eyes) - 1))
        flying = left
    hurt = [i for i, (a, b) in enumerate(zip(ticks, ticks[1:]), 1) if b['life'] < a['life']]
    result = dict(type=kind, tile=tile, way=way, hits=hits, path=path, hurt=[(i, ticks[i - 1]['life'] - ticks[i]['life']) for i in hurt], eyes=eyes)
    acts = [(i * 4, p[4]) for i, p in enumerate(path) if not i or path[i - 1][4] != p[4]]
    print(kind, tile, way, 'acts', acts[:14], 'x', min(p[2] for p in path) / 256, max(p[2] for p in path) / 256, 'y', min(p[3] for p in path) / 256, max(p[3] for p in path) / 256, 'hurt', result['hurt'], len(eyes), eyes[:6])
    return result


def dragon(oracle, stage):
    begin = f'arms 2 0\nwarp {stage} 0 25 167\nkeys - 1\nclear\nlife 9999\nkeys - 60\nnpc {DRAGON} {TILE[0]} {TILE[1]}\ndo {DRAGON} 0 2 0\nkeys - 2\nlog 1\n'
    ticks = run(oracle, begin + ''.join(f'do {DRAGON} {act} 2 0\nkeys - {ticks}\n' for act, ticks in FLIGHT))
    path = [next(n for n in t['npcs'] if n['type'] == DRAGON) for t in ticks]
    return dict(acts=FLIGHT, every=EVERY, path=[[n['x'] // 32, n['y'] // 32] for n in path[::EVERY]])


def main(oracle, source, out):
    stage = next(s['id'] for s in Game(source).stages if s['file'] == 'Oside')
    result = dict(dragon=dragon(oracle, stage), creatures=[creature(oracle, stage, *each) for each in RUNS])
    Path(out).write_text(json.dumps(result, separators=(',', ':')) + '\n')


if __name__ == '__main__':
    main(*sys.argv[1:])
