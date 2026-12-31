#!/usr/bin/env python3
"""Record Ballos as a ball, with his ring of eyes and the platforms, and over the spikes, for tests/sanctuary-d. See oracle.py.

Usage: orb.py CSE2_DIR/game_english OUT_DIR
Places are in original pixels, 16 to a tile, and times in ticks. Who fights him is held where he is.
"""
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent)]
from depths import of, place                # noqa: E402
from oracle import run                      # noqa: E402

ROOM, BALL, EYE, SHOCK, MARK, PLATE, SPIKE, ARCHER, SWOOPER = 87, 1000, 342, 332, 333, 346, 348, 350, 353


def held(his):
    return f'life 9999\nput {his[0] * 8192} {his[1] * 8192} 0 0\nkeys - 1\n'


def follow(ticks):
    """His acts and when each began, his way, and what came."""
    acts, way, came, before = [], [], {str(k): [] for k in (SHOCK, MARK, ARCHER, SWOOPER, SPIKE)}, {}
    for i, t in enumerate(ticks):
        for n in of(t, BALL)[:1]:
            if not acts or acts[-1][0] != n['act']:
                acts.append([n['act'], i, *place(n)])
            if i % 4 == 0:
                way.append([round(v, 2) for v in place(n)])
        for kind in came:
            now = [place(n) for n in of(t, int(kind))]
            came[kind] += [[i, *at] for at in now if not any(abs(at[0] - b[0]) + abs(at[1] - b[1]) < 9 for b in before.get(kind, []))]
            before[kind] = now
    return dict(acts=acts, way=way, came=came)


def ring(ticks, kind, first, step):
    """Where each of these is, from him, each so many ticks."""
    out = []
    for i, t in list(enumerate(ticks))[first::step]:
        him = place(of(t, BALL)[0])
        out.append([i, [[round(x - him[0], 1), round(y - him[1], 1)] for x, y in (place(n) for n in of(t, kind))]])
    return out


def main(oracle, folder):
    begins = f'warp {ROOM} 201 18 19\nkeys - 1\nclear\nlife 9999\nkeys - 5\n'
    scripts = {
        'first': begins + 'boss 100 800\nlog 1\n' + 'keys - 90\nboss 200 800\n' * 0 + held((26, 19)) * 200,
        'hops': begins + 'boss 100 800\n' + held((26, 19)) * 260 + 'boss 200 800\nlog 1\n' + held((26, 19)) * 900,
        'sinks': begins + 'boss 100 800\n' + held((26, 19)) * 260 + 'boss 220 800\nlog 1\n' + held((10, 19)) * 120,
        'round': begins + 'boss 100 800\n' + held((26, 19)) * 260 + 'boss 300 1200\nlog 1\n' + held((10, 19)) * 100 + 'boss 311 1200\n' + held((10, 19)) * 1500,
        'plates': begins + 'boss 100 800\n' + held((26, 19)) * 260 + 'boss 300 1200\n' + held((10, 19)) * 100 + 'boss 311 700\n' + held((10, 19)) * 100 + 'boss 400 700\nlog 1\n' + held((10, 5)) * 1900,
        'beaten': begins + 'boss 100 800\n' + held((26, 19)) * 260 + 'boss 1000 1\nlog 1\n' + held((10, 19)) * 260,
    }
    with ThreadPoolExecutor(4) as pool:
        ticks = dict(zip(scripts, pool.map(lambda s: run(oracle, s), scripts.values())))
    found = {name: follow(t) for name, t in ticks.items()}
    found['round']['eyes'] = ring(ticks['round'], EYE, 20, 40)
    found['plates']['plates'] = ring(ticks['plates'], PLATE, 60, 40)
    Path(folder, 'orb.json').write_text(json.dumps(found, separators=(',', ':')) + '\n')


if __name__ == '__main__':
    main(*sys.argv[1:])
