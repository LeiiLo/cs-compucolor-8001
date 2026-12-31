#!/usr/bin/env python3
"""Record Curly's fight and her Colons, for tests/sandzone-a/curly.cjs.

Usage: curly.py CSE2_DIR/game_english GAME_DIR OUT.json    see oracle.py and survey.py.
Places are in 1/32 of an original pixel, as ours, and times in our frames of 3.2 ticks.
curly: from each time that she stands still to the next, while he runs and jumps about and does not die: in each frame both places,
what she does (as numbered there) and the way she looks (1 right), and when a shot leaves her, from where and which way.
colons: the same for one of them. felled: one that is hit while it runs or jumps. bubble: how long she is in it, in ticks.
hits: what a shot does to him.
"""
import json
import random
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

CURLY, COLON, SHOT = 118, 122, 123
FRAME = 3.2                                      # ticks
WAITS, COLONWAITS = 11, 11
FLOOR = 9


def moves(chance, count):
    return ''.join(f"keys {chance.choice(['-', 'l', 'r', 'zl', 'zr', 'z'])} {chance.randrange(10, 60)}\n" for _ in range(count))


def begin(stage, chance, kind, column):
    return (f'warp {stage} 0 {chance.randrange(4, 17)} {FLOOR}\nkeys - 1\nclear\nkeys - 60\nlife 999\n'
            f'npc {kind} {column} {FLOOR}\nkeys - 30\ndo {kind} 10 0 0\nlog 1\n')


def rounds(logged, kind, begins):
    seen = [(t['x'] >> 4, t['y'] >> 4, it['x'] >> 4, it['y'] >> 4, it['act'], it['d'] // 2)
            for t in logged for it in [next(n for n in t['npcs'] if n['type'] == kind)]]
    starts = [i for i in range(1, len(seen)) if seen[i][4] == begins and seen[i - 1][4] != begins]
    for a, b in zip(starts, starts[1:]):
        one = seen[a:b + 1]
        yield a, b, [one[min(len(one) - 1, max(0, round(FRAME * i)))] for i in range(int((b - a) / FRAME) + 2)]


def fight(oracle, stage, seed):
    chance = random.Random(seed)
    logged = run(oracle, begin(stage, chance, CURLY, chance.randrange(4, 17)) + moves(chance, 40))
    fired, before = [], set()
    for i, t in enumerate(logged):
        shots = [n for n in t['npcs'] if n['type'] == SHOT]
        if len(shots) > len(before):
            fired.append((i, shots[-1]['x'] >> 4, shots[-1]['y'] >> 4))
        before = shots
    return [dict(frames=frames, shots=[[round((i - a) / FRAME, 1), x, y] for i, x, y in fired if a <= i < b])
            for a, b, frames in rounds(logged, CURLY, WAITS)]


def colon(oracle, stage, seed):
    chance = random.Random(100 + seed)
    logged = run(oracle, begin(stage, chance, COLON, chance.randrange(4, 17)) + moves(chance, 30))
    return [dict(frames=frames) for _, _, frames in rounds(logged, COLON, COLONWAITS)]


def felled(oracle, stage, seed):
    chance = random.Random(200 + seed)
    logged = run(oracle, begin(stage, chance, COLON, chance.randrange(4, 17)) + f'keys - {chance.randrange(60, 140)}\nhas {COLON} 990\nkeys - 520\n')
    it = [next(n for n in t['npcs'] if n['type'] == COLON) for t in logged]
    falls = next(i for i, n in enumerate(it) if n['act'] == 20)
    lies = next(i for i, n in enumerate(it) if n['act'] == 21)
    rises = next(i for i, n in enumerate(it) if i > lies and n['act'] != 21)
    path = [(it[i]['x'] >> 4, it[i]['y'] >> 4) for i in (falls - 1, *(min(lies, round(falls + FRAME * j)) for j in range(int((lies - falls) / FRAME) + 2)))]
    return dict(act=it[falls - 1]['act'], path=path, lies=rises - lies)


def bubble(oracle, stage):
    logged = run(oracle, f'arms 5 99\nwarp {stage} 0 5 {FLOOR}\nkeys - 1\nclear\nkeys r 4\nkeys - 60\nlife 999\nnpc {CURLY} 15 {FLOOR}\nkeys - 30\ndo {CURLY} 10 0 0\nlog 1\nkeys - 20\nkeys x 2\nkeys - 120\n')
    acts = [next(n for n in t['npcs'] if n['type'] == CURLY)['act'] for t in logged]
    flies = [bool(t['shots']) for t in logged]
    return dict(shot=flies.index(True), begins=acts.index(30), ends=len(acts) - acts[::-1].index(30), gone=len(flies) - flies[::-1].index(True))


def main(oracle, source, out):
    stage = next(s['id'] for s in Game(source).stages if s['file'] == 'Curly')
    with ThreadPoolExecutor(3) as pool:
        curly = [r for one in pool.map(lambda seed: fight(oracle, stage, seed), range(10)) for r in one]
        colons = [r for one in pool.map(lambda seed: colon(oracle, stage, seed), range(6)) for r in one]
        down = list(pool.map(lambda seed: felled(oracle, stage, seed), range(12)))
    result = dict(curly=curly, colons=colons, felled=down, bubble=bubble(oracle, stage))
    Path(out).write_text(json.dumps(result, separators=(',', ':')) + '\n')
    print(len(curly), 'rounds', sorted({f[4] for r in curly for f in r['frames']}), sorted({len(r['shots']) for r in curly}), 'shots;', len(colons), 'of Colons',
          sorted({f[4] for r in colons for f in r['frames']}), [(d['act'], d['lies'], len(d['path'])) for d in down], result['bubble'])


if __name__ == '__main__':
    main(*sys.argv[1:])
