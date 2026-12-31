#!/usr/bin/env python3
"""Record Igor and Sue in the Egg Corridor, for tests/corridor/igor.cjs.

Usage: igor.py CSE2_DIR/game_english GAME_DIR OUT.json    see oracle.py and survey.py.
Places are in 1/32 of an original pixel, as ours. rounds: from each time that Igor stands still to
the next, his fight with someone who runs and jumps about and does not die: how many walks he has
done, whether he has more than half of his life, how long the other is safe (frames), then in each
of our frames both places and Igor's act, and when he shot and hurt, in frames.
scene: event 500, each act of Sue and Igor with the place where it begins.
"""
import json
import random
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

SUE, STANDS, IGOR, SHOT = 42, 83, 88, 11
STRONG, WEAK = 300, 150
FIGHTS = 12
BESIDE = 200 * 0x2000                           # there is another of him, who waits for his fight
FRAME = 3.2                                      # ticks


def fight(oracle, stage, seed):
    chance = random.Random(seed)
    moves = ''.join(f"keys {chance.choice(['-', 'l', 'r', 'zl', 'zr', 'z'])} {chance.randrange(10, 60)}\n" for _ in range(40))
    life = STRONG if seed % 2 else WEAK
    logged = run(oracle, f'warp {stage} 0 {chance.randrange(278, 296)} 8\nkeys - 1\nclear\nkeys - 60\nlife 999\n'
                         f'npc {IGOR} {chance.randrange(280, 295)} 7\nhas {IGOR} {life}\nlog 1\n{moves}')
    seen = []
    for t in logged:
        him = next(n for n in t['npcs'] if n['type'] == IGOR)
        seen.append((t['x'] >> 4, t['y'] >> 4, him['x'] >> 4, him['y'] >> 4, him['act'], him['c'], sum(n['type'] == SHOT for n in t['npcs']), t['life'], t['shock']))
    starts = [i for i in range(1, len(seen)) if seen[i][4] == 1 and seen[i - 1][4] != 1]
    for a, b in zip(starts, starts[1:]):
        one = seen[a:b + 1]
        frames = [one[min(len(one) - 1, max(0, round(FRAME * i) - 1))][:5] for i in range(int((b - a) / FRAME) + 2)]
        yield dict(count=one[0][5], strong=life == STRONG, safe=round(one[0][8] / FRAME), frames=frames,
                   shots=[round(i / FRAME, 1) for i in range(1, len(one)) if one[i][6] > one[i - 1][6]],
                   hurt=[(round(i / FRAME, 1), one[i - 1][7] - one[i][7]) for i in range(1, len(one)) if one[i][7] < one[i - 1][7]])


def scene(oracle, stage):
    logged = run(oracle, f'arms 2 0\nwarp {stage} 0 97 6\nkeys - 60\nlog 1\nkeys r 60\n' + 'keys z 2\nkeys - 10\n' * 130)
    acts, last = [], {}
    for t in logged:
        for n in t['npcs']:
            if n['type'] in (SUE, STANDS) and n['x'] < BESIDE and t['script'] and (n['act'], n['d']) != last.get(n['type']):
                last[n['type']] = n['act'], n['d']
                acts.append([n['type'], n['act'], n['d'], n['x'] >> 4, n['y'] >> 4])
        if t['script'] == 0 and acts:
            break
    return dict(his=[logged[80]['x'] >> 4, logged[80]['y'] >> 4], acts=acts)


def main(oracle, source, out):
    stage = next(s['id'] for s in Game(source).stages if s['file'] == 'Eggs')
    with ThreadPoolExecutor(3) as pool:
        rounds = [r for one in pool.map(lambda seed: list(fight(oracle, stage, seed)), range(FIGHTS)) for r in one]
    result = dict(scene=scene(oracle, stage), rounds=rounds)
    Path(out).write_text(json.dumps(result, separators=(',', ':')) + '\n')
    kinds = {tuple(sorted({f[4] for f in r['frames']})) for r in rounds}
    print(len(rounds), 'rounds', sorted(kinds), sum(len(r['shots']) for r in rounds), 'shots', sum(len(r['hurt']) for r in rounds), 'hurts', len(result['scene']['acts']), 'acts')


if __name__ == '__main__':
    main(*sys.argv[1:])
