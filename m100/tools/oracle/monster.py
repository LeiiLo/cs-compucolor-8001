#!/usr/bin/env python3
"""Record Monster X, for tests/labyrinth-b/monster.cjs.

Usage: monster.py CSE2_DIR/game_english GAME_DIR OUT.json    see oracle.py and survey.py.
Places are in 1/32 of an original pixel, as ours, and times in our frames.
fights: with him between the two walls, by chance: way, in each frame [Monster X's x, his act, the four treads' x (upper left, upper right,
lower left, lower right) and acts, how far a door is open, his x and y]; shots, each [frame, x and y from Monster X's middle].
harms: what he lost, and where he was from the tread or shot that did it: [life, act of the nearest tread, x, y from its middle].
"""
import json
import random
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent), str(Path(__file__).resolve().parent.parent)]
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

MIDDLE, DOOR, TREADS, SHOT, FISH, WALL, FRAME = 1000, 1002, (1009, 1010, 1011, 1012), 156, 158, 13, 3.2
WALLS = ''.join(f'npc {WALL} {x} {y}\n' for x in (130, 174) for y in range(10, 16))


def parts(t):
    return {n['type']: n for n in t['npcs'] if n['type'] >= MIDDLE}


def frames(ticks):
    return [ticks[min(len(ticks) - 1, round(FRAME * i))] for i in range(int(len(ticks) / FRAME))]


def fight(oracle, stage, seed):
    chance = random.Random(seed)
    moves = ''.join(f"keys {chance.choice(['-', 'l', 'r', 'zl', 'zr', 'z'])} {chance.randrange(10, 60)}\n" for _ in range(70))
    ticks = run(oracle, f'warp {stage} 0 150 14\nkeys - 60\nlife 999\nclear\n{WALLS}boss 1 0\nkeys - 5\nboss 10 0\nlog 1\n{moves}')
    way, harms, shots = [], [], []
    for t in frames(ticks):
        p = parts(t)
        way.append([p[MIDDLE]['x'] >> 4, p[MIDDLE]['act'], [p[k]['x'] >> 4 for k in TREADS], [p[k]['act'] for k in TREADS],
                    (p[DOOR]['x'] - p[MIDDLE]['x'] >> 4) - 24 * 32, t['x'] >> 4, t['y'] >> 4])
    for i, t in enumerate(ticks):
        p = parts(t)
        if i and t['life'] < ticks[i - 1]['life']:
            near = min((p[k] for k in TREADS), key=lambda n: abs(n['x'] - t['x']) + abs(n['y'] - t['y']))
            harms.append([ticks[i - 1]['life'] - t['life'], near['act'], (t['x'] - near['x']) >> 4, (t['y'] - near['y']) >> 4])
        if i:
            old = [n for n in ticks[i - 1]['npcs'] if n['type'] == SHOT]
            shots += [[round(i / FRAME, 1), (n['x'] - p[MIDDLE]['x']) >> 4, (n['y'] - p[MIDDLE]['y']) >> 4] for n in t['npcs']
                      if n['type'] == SHOT and not any(abs(n['x'] - o['x']) < 0x800 and abs(n['y'] - o['y']) < 0x800 for o in old)]
    return dict(way=way, shots=shots), harms


def main(oracle, source, out):
    stage = next(s['id'] for s in Game(source).stages if s['file'] == 'MazeW')
    with ThreadPoolExecutor(2) as pool:
        all = list(pool.map(lambda seed: fight(oracle, stage, seed), range(4)))
    data = dict(fights=[f for f, _ in all], harms=[h for _, hs in all for h in hs])
    Path(out).write_text(json.dumps(data, separators=(',', ':')) + '\n')
    for f, _ in all:
        acts = [(i, w[1]) for i, w in enumerate(f['way']) if not i or f['way'][i - 1][1] != w[1]]
        print(len(f['way']), 'frames, x', min(w[0] for w in f['way']) / 512, max(w[0] for w in f['way']) / 512, acts[:16], len(f['shots']), 'shots')
    print(sorted({(h[0], h[1]) for h in data['harms']}), len(data['harms']))


if __name__ == '__main__':
    main(*sys.argv[1:])
