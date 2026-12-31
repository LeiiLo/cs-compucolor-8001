#!/usr/bin/env python3
"""Record how the rocket in the Plantation's shaft carries him, and what the presses do to him, for tests/lastcave-a/ride.cjs.

Usage: ride.py CSE2_DIR/game_english GAME_DIR OUT.json    see oracle.py and survey.py.
Each run begins when the rocket does, at the bottom, with him where START says. Kept after every 16 ticks: his place and speed down, whether he
stands, his life, the rocket's height, and what it does.
"""
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

ROCKET, PRESS, EVERY, PIXEL, TILE = 231, 238, 16, 0x200, 0x2000
START, LIFE = (74, 77), 999
UP, ALL = 430, 1000
# Name: how many pixels he is beside the rocket's middle, then keys and for how many ticks.
RUNS = {
    **{f'stands {x} beside its middle': (x, [('-', ALL)]) for x in range(-16, 17, 2)},
    'jumps all the way': (0, [('-', 40)] + [('z', 20), ('-', 20)] * 9 + [('-', 600)]),
    'gets off at the top to the right': (0, [('-', 440), ('rz', 60), ('-', 500)]),
    'gets off at the top to the left': (0, [('-', 440), ('lz', 60), ('-', 500)]),
    'walks to and fro on it': (0, [('-', 100)] + [('l', 6), ('-', 24), ('r', 12), ('-', 24), ('l', 6), ('-', 28)] * 3 + [('-', 560)]),
    'walks off it': (0, [('-', 120), ('r', 34), ('-', 800)]),
    'stays behind': (-100, [('-', ALL)]),
    'is under it when it comes down': (-100, [('-', 700), ('r', 59), ('-', 300)]),
    'jumps against it when it comes down': (-100, [('-', 700), ('r', 59), ('-', 60)] + [('z', 6), ('-', 26)] * 6),
    'runs into its side': (-40, [('r', 30), ('-', 100), ('r', 200)]),
    'runs below it when it has gone': (-80, [('-', 100), ('r', 200)]),
}


def main(oracle, source, out):
    stage = next(s for s in Game(source).stages if s['file'] == 'Cent')
    result = {}
    x0, y0 = START
    def one(item):
        name, (beside, keys) = item
        x = x0 * TILE + beside * PIXEL
        on = abs(beside) <= 16
        ticks = run(oracle, f"warp {stage['id']} 0 {x0} {y0 - 1}\nkeys - 2\nnpc {ROCKET} {x0} {y0}\nkeys - 20\nput {x} {(y0 - 1 if on else y0) * TILE} 0 0\n"
                    f"keys - 30\nlife {LIFE}\ndo {ROCKET} 10 0 0\nlog 1\nkeys - 2\n" + ''.join(f'keys {k} {n}\n' for k, n in keys))
        del ticks[:2]                   # after these it flies
        first = ticks[0]
        kept = []
        for t in ticks[EVERY - 1::EVERY]:
            rocket = next(n for n in t['npcs'] if n['type'] == ROCKET)
            kept.append([t['x'], t['y'], t['ym'], int(bool(t['flag'] & 0x38)), t['life'], rocket['y'], rocket['act']])
        # When he was hit, and when a press beside him began.
        hits = [i for i in range(1, len(ticks)) if ticks[i]['life'] < ticks[i - 1]['life']]
        result[name] = dict(start=[x, first['y']], keys=keys, at=kept, hits=hits)
        print(f"{name}: hit {hits}, ends at {ticks[-1]['x'] / TILE:.2f},{ticks[-1]['y'] / TILE:.2f}, the rocket at {kept[-1][5] / TILE:.2f} does {kept[-1][6]}")
    with ThreadPoolExecutor(4) as pool:
        list(pool.map(one, RUNS.items()))
    result = {name: result[name] for name in RUNS}
    Path(out).write_text(json.dumps(result, separators=(',', ':')) + '\n')


if __name__ == '__main__':
    main(*sys.argv[1:])
