#!/usr/bin/env python3
"""Record Puu Black, his bubbles and his end, for tests/labyrinth-a/puu.cjs.

Usage: puu.py CSE2_DIR/game_english GAME_DIR OUT.json    see oracle.py and survey.py.
Places are in 1/32 of an original pixel, as ours, and times in our frames of 3.2 ticks.
rounds: while he runs and jumps about and hits it all the time: acts, each [act, when it begins, x, y, his x]; bubbles, how many there are
in every frame. low: the same for him who never hits it, which goes on waiting.
harms: [act, what he lost, how far from its middle he was across and down, whether he stood on the floor].
orbits: a bubble by itself, about the ghost at at, in each frame its place. leaves: the same once the ghost is gone up.
ends: once it is beaten, acts, bubbles and its place in each frame.
"""
import json
import random
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent), str(Path(__file__).resolve().parent.parent)]
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

GHOST, BUBBLE, BODY, FRAME = 160, 161, 162, 3.2


def one(t, kind):
    return next((n for n in t['npcs'] if n['type'] == kind), None)


def frames(ticks):
    return [ticks[min(len(ticks) - 1, round(FRAME * i))] for i in range(int(len(ticks) / FRAME))]


def acts(ticks, kind):
    out = []
    for i, t in enumerate(ticks):
        it = one(t, kind)
        if it and (not out or out[-1][0] != it['act']):
            out.append([it['act'], round(i / FRAME, 1), it['x'] >> 4, it['y'] >> 4, t['x'] >> 4])
    return out


def count(ticks):
    return [sum(n['type'] == BUBBLE for n in t['npcs']) for t in frames(ticks)]


def begin(stage, column, ghost, life=999):
    return f'warp {stage} 0 {column} 9\nkeys - 1\nclear\nkeys - 60\nlife {life}\nnpc {GHOST} {ghost} 4\n'


def fight(oracle, stage, seed, hits):
    chance = random.Random(seed)
    script = begin(stage, chance.randrange(5, 15), chance.randrange(6, 13)) + 'log 1\n'
    for _ in range(150):
        script += f"keys {chance.choice(['-', 'l', 'r', 'zl', 'zr', 'z'])} 10\n" + (f'hit {GHOST} 16\n' if hits else '')
    ticks = run(oracle, script)
    harms = [[one(t, GHOST)['act'], ticks[i - 1]['life'] - t['life'], (t['x'] - one(t, GHOST)['x']) >> 4, (t['y'] - one(t, GHOST)['y']) >> 4, ticks[i - 1]['flag'] >> 3 & 1]
             for i, t in enumerate(ticks) if i and t['life'] < ticks[i - 1]['life']]
    return dict(acts=acts(ticks, GHOST), bubbles=count(ticks)), harms


def bubble(oracle, stage, seed, act):
    chance = random.Random(50 + seed)
    ghost, at = chance.randrange(7, 13), (chance.randrange(6, 14), chance.randrange(5, 9))
    ticks = run(oracle, begin(stage, 5, ghost) + f'keys - 90\ndo {GHOST} {act} 0 0\nkeys - 2\nnpc {BUBBLE} {at[0]} {at[1]}\nlog 1\nkeys - 200\n')
    ticks = [t for t in ticks if one(t, BUBBLE)]
    it = one(ticks[0], GHOST)
    return dict(ghost=[it['x'] >> 4, it['y'] >> 4], him=ticks[0]['x'] >> 4, way=[[one(t, BUBBLE)['x'] >> 4, one(t, BUBBLE)['y'] >> 4] for t in frames(ticks)])


def end(oracle, stage, seed):
    ticks = run(oracle, begin(stage, 5 + seed, 9) + f'keys - 60\nclear\nnpc {BODY} 9 8\nlog 1\nkeys - 480\n')
    return dict(acts=acts(ticks, BODY), bubbles=count(ticks), way=[one(t, BODY)['y'] >> 4 for t in frames(ticks) if one(t, BODY)])


def main(oracle, source, out):
    stage = next(s['id'] for s in Game(source).stages if s['file'] == 'MazeD')
    with ThreadPoolExecutor(3) as pool:
        fights = list(pool.map(lambda seed: fight(oracle, stage, seed, True), range(6)))
        calm = fight(oracle, stage, 9, False)
        orbits = list(pool.map(lambda seed: bubble(oracle, stage, seed, 4), range(6)))
        leaves = list(pool.map(lambda seed: bubble(oracle, stage, seed, 6), range(6)))
        ends = list(pool.map(lambda seed: end(oracle, stage, seed), range(2)))
    data = dict(rounds=[f for f, _ in fights], low=calm[0], harms=sorted(h for _, hs in [*fights, calm] for h in hs), orbits=orbits, leaves=leaves, ends=ends)
    Path(out).write_text(json.dumps(data, separators=(',', ':')))


if __name__ == '__main__':
    main(*sys.argv[1:])
