#!/usr/bin/env python3
"""Record Ballos as a man, and what he throws, for tests/sanctuary-c. See oracle.py.

Usage: ballos.py CSE2_DIR/game_english OUT_DIR
Places are in original pixels, 16 to a tile, and times in ticks from when he is let go. Who fights him is held where he is: he would be thrown about.
"""
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent)]
from depths import follow, of, place        # noqa: E402
from oracle import run                      # noqa: E402

ROOM, BALLOS, BONE, SHOCK, MARK, STRIKE = 87, 340, 331, 332, 333, 146
WHO = {'low': ((15, 19), 3300), 'high': ((29, 12), 1000), 'near': ((26, 17), 1000)}


def begins(his):
    return f'warp {ROOM} 201 {his[0]} {his[1]}\nkeys - 1\nclear\nlife 9999\nput {his[0] * 8192} {his[1] * 8192} 0 0\nnpc {BALLOS} 28 19\nkeys - 2\n'


def acts(ticks):
    out = []
    for i, t in enumerate(ticks):
        for n in of(t, BALLOS)[:1]:
            if not out or out[-1][0] != n['act']:
                out.append([n['act'], i])
    return out


def came(ticks, kind):
    """When and where each came. A new one begins in its first act where it was sent."""
    out, before = [], []
    for i, t in enumerate(ticks):
        now = [place(n) for n in of(t, kind)]
        out += [[i, *at] for at in now if len(now) > len(before) and not any(abs(at[0] - b[0]) + abs(at[1] - b[1]) < 9 for b in before)]
        before = now
    return out


def fight(oracle, his, ticks):
    held = f'put {his[0] * 8192} {his[1] * 8192} 0 0\nkeys - 1\n'
    seen = run(oracle, begins(his) + f'do {BALLOS} 10 0 0\nlog 1\n' + held * ticks)
    return dict(his=his, him=place(seen[0]), acts=acts(seen), way=[place(of(t, BALLOS)[0]) for t in seen[::2]], shocks=came(seen, SHOCK), marks=came(seen, MARK), strikes=came(seen, STRIKE))


def beaten(oracle):
    seen = run(oracle, begins((15, 19)) + f'do {BALLOS} 300 0 0\nkeys - 120\ndo {BALLOS} 1000 0 0\nlog 1\nkeys - 500\n')
    return dict(acts=acts(seen), way=[place(of(t, BALLOS)[0]) for t in seen[::2] if of(t, BALLOS)])


def main(oracle, folder):
    with ThreadPoolExecutor(4) as pool:
        fights = {name: pool.submit(fight, oracle, *args) for name, args in WHO.items()}
        ends = pool.submit(beaten, oracle)
        found = dict(fights={name: one.result() for name, one in fights.items()}, beaten=ends.result())
    Path(folder, 'ballos.json').write_text(json.dumps(found, separators=(',', ':')) + '\n')


if __name__ == '__main__':
    main(*sys.argv[1:])
