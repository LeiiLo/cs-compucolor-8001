#!/usr/bin/env python3
"""Repeat the tests behind the rules in docs/STATUS.md, in the original's logic.

Usage: findings.py CSE2_DIR/game_english    build it as oracle.py describes.
The original's random numbers repeat exactly each run, so odds are counted over
many kills in one run.
"""
import sys
from concurrent.futures import ThreadPoolExecutor
from oracle import run


def drowns(game, stage, x, y):
    """Ticks in the water until the drowning script starts."""
    t = run(game, f'warp {stage} 0 {x} {y}\nlog 1\nkeys - 1100\n')
    return next((i for i, v in enumerate(t) if v['script']), None)


def drops(game, kind, shots):
    """(deaths, experience, hearts) from 60 enemies shot one after another."""
    one = f'npc {kind} 7 7\n' + 'keys x 2\nkeys - 8\n' * shots
    t = run(game, 'arms 2 0\nwarp 14 0 4 7\nkeys - 60\nkeys r 1\nkeys - 5\nlog 1\n' + one * 60 + 'keys - 5\n')
    count = [{k: sum(n['type'] == k for n in v['npcs']) for k in (kind, 1, 87)} for v in t]
    pairs = list(zip(count, count[1:]))
    return (sum(max(0, a[kind] - b[kind]) for a, b in pairs),
            *(sum(max(0, b[k] - a[k]) for a, b in pairs) for k in (1, 87)))


def touched(game, event):
    """Life lost with a critter on top of the player for 120 ticks of an event."""
    t = run(game, f'warp 14 0 10 7\nkeys - 60\nwarp 14 {event} 10 7\nkeys - 3\nnpc 64 10 7\nlog 1\nkeys - 120\n')
    return t[0]['life'] - t[-1]['life']


def main(game):
    with ThreadPoolExecutor() as pool:
        pool_water, farm = pool.submit(drowns, game, 15, 12, 15), pool.submit(drowns, game, 17, 34, 11)
        critter, pignon = pool.submit(drops, game, 64, 4), pool.submit(drops, game, 69, 4)
        free, message, scene = (pool.submit(touched, game, e) for e in (0, 103, 400))
    print('drowns after', pool_water.result(), 'ticks in the Reservoir,', farm.result(), 'in the farm pond')
    print('deaths, experience, hearts: critter', critter.result(), 'pignon', pignon.result())
    print('life lost to a touch: playing', free.result(), 'message', message.result(), 'moving scene', scene.result())
    assert pool_water.result() == farm.result() == 1000
    assert critter.result()[0] == pignon.result()[0] == 60 and pignon.result()[1:] == (0, 0)
    assert critter.result()[1] > 40 and critter.result()[2] > 5
    assert free.result() == 1 and message.result() == scene.result() == 0


if __name__ == '__main__':
    main(sys.argv[1])
