#!/usr/bin/env python3
"""Record how the lift of the Observation Room carries him, for tests/corridor/lift.cjs.

Usage: lift.py CSE2_DIR/game_english GAME_DIR OUT.json    see oracle.py and survey.py.
Each run begins when the lift does, at the bottom. Kept after every 16 ticks: his place and
speed down, whether he stands, and the lift's height.
"""
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

LIFT, EVERY = 25, 16
WAIT, RISE = 150, 64
# Name: the tile where he begins, then keys and for how many ticks.
RUNS = {
    'rides all the way': ((2.5, 12), [('-', 900)]),
    'steps on and rides': ((7, 12), [('l', 80), ('-', 400)]),
    'walks off on the next floor': ((2.5, 12), [('-', 240), ('r', 80)]),
    'walks off at the top': ((2.5, 12), [('-', 464), ('r', 80)]),
    'jumps as it rises': ((2.5, 12), [('-', 160), ('z', 16), ('-', 32), ('z', 32), ('-', 96), ('z', 16), ('-', 200)]),
    'jumps as it sinks': ((2.5, 12), [('-', 592), ('z', 16), ('-', 32), ('z', 32), ('-', 128)]),
    'jumps against it from below': ((2.5, 14), [('-', 800)] + [('z', 8), ('-', 24)] * 8),
    'waits at the edge while it passes': ((3.7, 8), [('-', 480)]),
    'runs through below it': ((7, 12), [('-', 240), ('l', 80), ('-', 80), ('rz', 80)]),
}


def main(oracle, source, out):
    stage = next(s for s in Game(source).stages if s['file'] == 'EggR')
    result = {}
    for name, ((x, y), keys) in RUNS.items():
        ticks = run(oracle, f"warp {stage['id']} 0 {int(x)} {y}\nkeys - 2\nclear\nnpc {LIFT} 2 13\nput {int(x * 0x2000)} {y * 0x2000} 0 0\nlog 1\n"
                    + ''.join(f'keys {k} {n}\n' for k, n in keys))
        kept = []
        for t in ticks[EVERY - 1::EVERY]:
            lift = next(n for n in t['npcs'] if n['type'] == LIFT)
            kept.append([t['x'], t['y'], t['ym'], int(bool(t['flag'] & 0x38)), lift['y']])
        result[name] = dict(start=[int(x * 0x2000), y * 0x2000], keys=keys, at=kept)
    heights = {k[4] // 0x2000 for r in result.values() for k in r['at']}
    assert {5, 9, 13} <= heights, heights
    Path(out).write_text(json.dumps(result, separators=(',', ':')) + '\n')
    print({k: (v['at'][0], v['at'][-1]) for k, v in result.items()})


if __name__ == '__main__':
    main(*sys.argv[1:])
