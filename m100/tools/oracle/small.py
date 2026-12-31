#!/usr/bin/env python3
"""Record what a small core does with him in Black Space, for tests/throne-c/ride.cjs.

Usage: small.py CSE2_DIR/game_english GAME_DIR OUT.json    see oracle.py and survey.py.
Each run begins with one small core about to fly to the left, and him where RUNS says, in pixels from it. Kept after every 4 ticks: his place, whether he stands, his life, and the core's place and act.
"""
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

SMALL, EVERY, PIXEL, LIFE = 282, 4, 0x200, 999
# Name: where the core begins, in pixels, where he does, and the keys.
RUNS = {
    'stands on it': ((400, 136), (400, 116), [('-', 420)]),
    'stands on its right edge': ((400, 136), (414, 116), [('-', 300)]),
    'jumps on it': ((400, 136), (400, 116), [('-', 40)] + [('z', 20), ('-', 28)] * 5),
    'walks on it': ((400, 136), (400, 116), [('-', 40), ('r', 8), ('-', 30), ('l', 12), ('-', 30), ('r', 60), ('-', 40)]),
    'is met on the floor': ((400, 200), (300, 216), [('-', 420)]),
    'is met on the floor and runs against it': ((400, 200), (300, 216), [('-', 60), ('r', 60), ('-', 280)]),
    'has it over him': ((400, 184), (300, 216), [('-', 240)]),
    'has a higher one over him': ((400, 170), (300, 216), [('-', 240)]),
    'jumps against it from below': ((400, 150), (300, 216), [('-', 60)] + [('z', 14), ('-', 16)] * 5),
    'is met in the air': ((400, 150), (300, 216), [('-', 60), ('z', 30), ('-', 100)]),
}


def main(oracle, source, out):
    stage = next(s for s in Game(source).stages if s['file'] == 'Ring3')

    def one(item):
        name, ((cx, cy), (x, y), keys) = item
        ticks = run(oracle, f"warp {stage['id']} 91 8 12\nkeys - 1\nclear\nkeys - 60\nnpc {SMALL} {cx // 16} {cy // 16}\nput {x * PIXEL} {(y - 8) * PIXEL} 0 0\nlife {LIFE}\nlog 1\n" + ''.join(f'keys {k} {n}\n' for k, n in keys))
        kept = []
        for t in ticks[EVERY - 1::EVERY]:
            it = next((n for n in t['npcs'] if n['type'] == SMALL), None)
            kept.append([round(t['x'] / PIXEL, 1), round(t['y'] / PIXEL, 1), t['flag'], t['life']] + ([round(it['x'] / PIXEL, 1), round(it['y'] / PIXEL, 1), it['act'], it.get('ym', 0)] if it else []))
        return name, dict(keys=keys, at=kept)
    with ThreadPoolExecutor(4) as pool:
        result = dict(pool.map(one, RUNS.items()))
    Path(out).write_text(json.dumps(result, separators=(',', ':')) + '\n')
    for name, r in result.items():
        print(name, min(k[3] for k in r['at']), r['at'][0], *(k for k in r['at'][9::10]), sep='\n   ')


if __name__ == '__main__':
    main(*sys.argv[1:])
