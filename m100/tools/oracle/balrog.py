#!/usr/bin/env python3
"""Record Balrog in the Power Room, for tests/grasstown-b/balrog.cjs.

Usage: balrog.py CSE2_DIR/game_english GAME_DIR OUT.json    see oracle.py and survey.py.
Places are in 1/32 of an original pixel, as ours, and times in our frames. rounds: from each time that he
stands still to the next, his fight with someone who runs and jumps about and does not die: whether he has
more than 60 life, how long the other is safe, in each frame both places and his act, when he shot, and when and how much he hurt. arrives: his way down when the scene has him come. flies: his end in it.
"""
import json
import random
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

ARRIVES, SHOT, SCENE, FIGHTS = 9, 11, 12, 36
STRONG, WEAK = 240, 60
SEEDS, FRAME = 12, 3.2


def places(t, him):
    return t['x'] >> 4, t['y'] >> 4, him['x'] >> 4, him['y'] >> 4, him['act']


def one(t, kind):
    return next((n for n in t['npcs'] if n['type'] == kind), None)


def fight(oracle, stage, seed):
    chance = random.Random(seed)
    moves = ''.join(f"keys {chance.choice(['-', 'l', 'r', 'zl', 'zr', 'z'])} {chance.randrange(10, 60)}\n" for _ in range(45))
    life = STRONG if seed % 3 else WEAK
    logged = run(oracle, f'warp {stage} 0 {chance.randrange(5, 17)} 7\nkeys - 1\nclear\nkeys - 60\nlife 999\n'
                         f'npc {FIGHTS} {chance.randrange(6, 16)} 6\nhas {FIGHTS} {life}\nlog 1\n{moves}')
    seen = [(*places(t, one(t, FIGHTS)), [n for n in t['npcs'] if n['type'] == SHOT], t['life'], t['shock']) for t in logged]
    starts = [i for i in range(1, len(seen)) if seen[i][4] == 1 and seen[i - 1][4] != 1]
    for a, b in zip(starts, starts[1:]):
        part = seen[a:b + 1]
        # They count from 1 on.
        shots = [round(i / FRAME, 1) for i in range(1, len(part)) if any(n['c'] == 1 for n in part[i][5])]
        yield dict(strong=life == STRONG, safe=round(part[0][7] / FRAME), frames=[part[min(len(part) - 1, max(0, round(FRAME * i) - 1))][:5] for i in range(int((b - a) / FRAME) + 2)],
                   shots=shots, hurt=[(round(i / FRAME, 1), part[i - 1][6] - part[i][6]) for i in range(1, len(part)) if part[i][6] < part[i - 1][6]])


def scene(oracle, stage):
    """He comes down from where the room has him wait, and at the end flies off."""
    down = run(oracle, f'warp {stage} 0 6 7\nkeys - 1\nclear\nkeys - 60\nnpc {ARRIVES} 13 1\nlog 1\nkeys - 150\n')
    off = run(oracle, f'warp {stage} 0 6 7\nkeys - 1\nclear\nkeys - 60\nnpc {SCENE} 13 6\nkeys - 60\ndo {SCENE} 20 4 0\nlog 1\nkeys - 260\n')
    for ticks, kind in (down, ARRIVES), (off, SCENE):
        yield [places(t, one(t, kind))[2:] for t in ticks[2::16] if one(t, kind)], round(sum(bool(one(t, kind)) for t in ticks) / FRAME)


def main(oracle, source, out):
    stage = next(s['id'] for s in Game(source).stages if s['file'] == 'Malco')
    with ThreadPoolExecutor(3) as pool:
        rounds = [r for part in pool.map(lambda seed: list(fight(oracle, stage, seed)), range(SEEDS)) for r in part]
    arrives, flies = scene(oracle, stage)
    Path(out).write_text(json.dumps(dict(rounds=rounds, arrives=arrives, flies=flies), separators=(',', ':')) + '\n')
    print(len(rounds), 'rounds', [sum(r['strong'] == s for r in rounds) for s in (True, False)], sum(len(r['shots']) for r in rounds), 'shots',
          sorted(h for r in rounds for _, h in r['hurt']), sorted({len(r['frames']) for r in rounds}))
    print(arrives, flies)


if __name__ == '__main__':
    main(*sys.argv[1:])
