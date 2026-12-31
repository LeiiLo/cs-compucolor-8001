#!/usr/bin/env python3
"""Record how the enemies of the Egg Corridor go about, for tests/corridor/enemies.cjs.

Usage: enemies.py CSE2_DIR/game_english GAME_DIR OUT.json    see oracle.py and survey.py.
Each run has one enemy, and him going where keys take him. Kept after every 4 ticks: his place
and the enemy's, in 1/16 of an original pixel, and the enemy's act. Beside them: when it was hit,
its shots (the tick and where from), and when it hurt him and how much.
"""
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

BEHEMOTH, CRITTER, BEETLE, BASIL, FOLLOWER, BASU, BASUSHOT = 2, 5, 6, 7, 8, 58, 84
EVERY, SHOCK, LIFE = 4, 16, 9999
LEFT, RIGHT = 0, 2

# (type, its tile, the way it faces, his tile, keys and for how many ticks, the ticks of hits)
RUNS = [
    *((CRITTER, tile, LEFT, his, [('-', 480)], hits) for tile, his, hits in (
        ((37, 6), (33, 6), ()), ((37, 6), (30, 6), (120,)), ((46, 7), (48, 6), ()), ((90, 7), (94, 6), (200,)),
        ((92, 7), (90, 6), ()), ((172, 12), (175, 12), ()), ((217, 7), (212, 6), (40, 300)))),
    (CRITTER, (92, 7), LEFT, (98, 6), [('l', 200), ('-', 200)], ()),
    *((BEHEMOTH, tile, way, his, [('-', 640)], hits) for tile, way, his, hits in (
        ((11, 7), RIGHT, (15, 6), ()), ((94, 6), LEFT, (98, 6), (100,)), ((76, 8), LEFT, (72, 5), (100, 130)),
        ((28, 7), RIGHT, (33, 6), (60, 92)), ((253, 7), LEFT, (250, 6), (30, 60, 300)))),
    *((BEETLE, tile, way, his, [('-', 640)], hits) for tile, way, his, hits in (
        ((139, 8), RIGHT, (139, 6), ()), ((152, 11), LEFT, (150, 6), (40,)), ((190, 7), LEFT, (190, 6), ()),
        ((205, 11), LEFT, (205, 6), ()), ((239, 5), LEFT, (243, 6), (30, 50)))),
    *((FOLLOWER, tile, way, (tile[0] + off, 6), keys, hits) for tile, way, off, keys, hits in (
        ((44, 3), LEFT, -4, [('r', 60), ('-', 420)], ()), ((133, 5), RIGHT, -4, [('r', 160), ('-', 100), ('l', 220)], ()),
        ((141, 4), LEFT, 4, [('l', 80), ('-', 400)], (150, 170)), ((225, 5), RIGHT, 3, [('l', 60), ('-', 420)], ()))),
    *((BASU, tile, way, (tile[0] + off, 6), keys, hits) for tile, way, off, keys, hits in (
        ((243, 3), LEFT, 2, [('l', 40), ('-', 760)], ()), ((226, 4), RIGHT, -2, [('r', 40), ('-', 760)], (200,)),
        ((209, 2), LEFT, 2, [('l', 40), ('-', 760)], ()))),
    (BASIL, (291, 14), LEFT, (60, 6), [('r', 240), ('-', 200), ('l', 200), ('-', 200)], ()),
    (BASIL, (291, 14), RIGHT, (140, 6), [('-', 640)], ()),
    (BASIL, (291, 14), LEFT, (10, 5), [('-', 320)], ()),
    (BASIL, (291, 14), LEFT, (293, 9), [('-', 320)], ()),
]


def commands(stage, kind, tile, way, his, keys, hits, also=None):
    yield f"arms 2 0\nwarp {stage} 0 {his[0]} {his[1]}\nkeys - 1\nclear\nlife {LIFE}\nkeys - 60\nnpc {kind} {tile[0]} {tile[1]}\ndo {kind} 0 {way} 0\nlog 1"
    when, hits, also = 0, list(hits), dict(also or {})           # also: what else is told to happen at a tick
    for held, ticks in keys:
        while ticks:
            if hits and hits[0] == when:
                yield f'hit {kind} {SHOCK}'
                hits.pop(0)
            if when in also:
                yield also.pop(when)
            step = min([ticks, *(h - when for h in [*hits[:1], *also])])
            yield f'keys {held} {step}'
            when, ticks = when + step, ticks - step
    yield 'keys - 1\n'


def main(oracle, source, out, room='Eggs', runs=RUNS):
    stage = next(s['id'] for s in Game(source).stages if s['file'] == room)
    result = []
    for kind, tile, way, his, keys, hits, *also in runs:
        ticks = run(oracle, '\n'.join(commands(stage, kind, tile, way, his, keys, hits, *also)))
        path, fired, before = [], [], 0
        for i, t in enumerate(ticks):
            it = next(n for n in t['npcs'] if n['type'] == kind)
            if i % EVERY == 0:
                path.append([t['x'] // 32, t['y'] // 32, it['x'] // 32, it['y'] // 32, it['act']])
            now = [n for n in t['npcs'] if n['type'] == BASUSHOT]
            if len(now) > before:
                fired.append([i, now[-1]['x'] // 32, now[-1]['y'] // 32])
            before = len(now)
        hurt = [i for i, (a, b) in enumerate(zip(ticks, ticks[1:]), 1) if b['life'] < a['life']]
        harm = [ticks[i - 1]['life'] - ticks[i]['life'] for i in hurt]
        result.append(dict(type=kind, tile=tile, way=way, hits=hits, path=path, shots=fired, hurt=[*zip(hurt, harm)], **({'also': [*also[0]]} if also else {})))
        print(kind, tile, way, 'acts', sorted({p[4] for p in path}), 'from', path[0][2:4], 'to', path[-1][2:4], 'hurt', result[-1]['hurt'], 'shots', fired)
    Path(out).write_text(json.dumps(result, separators=(',', ':')) + '\n')


if __name__ == '__main__':
    main(*sys.argv[1:])
