#!/usr/bin/env python3
"""Record Balrog's fight in the Boulder Chamber, his missiles, and what moves in the scenes there, for tests/labyrinth-b/boulder.cjs.

Usage: boulder.py CSE2_DIR/game_english GAME_DIR OUT.json    see oracle.py and survey.py.
Places are in 1/32 of an original pixel, as ours, and times in our frames of 3.2 ticks, unless it says ticks.
rounds: from each time that he begins anew to the next, while the other runs and jumps about and does not die: whether it is one that ends
in a jump, in each frame both places, what he does and the way he looks (1 right), and in which frames a missile leaves him.
missiles: from where one is made, both places in each frame until it bursts, and the way it goes; the speed at the end in 1/32 of a pixel a tick.
scenes: from when he touches the rock, and from when Balrog has lost: in which tick, who, what he begins to do, and where.
"""
import json
import random
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from curly import FRAME, moves, rounds       # noqa: E402
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

BALROG, MISSILE, CURLY, ROCK, HE = 169, 170, 117, 168, 12
WAITS = 1


def fight(oracle, stage, seed):
    chance = random.Random(seed)
    x, his = chance.randrange(4, 17), chance.randrange(4, 17)
    logged = run(oracle, f'warp {stage} 0 {x} 13\nkeys - 1\nclear\nkeys - 60\nlife 999\nnpc {BALROG} {his} 13\nlog 1\n' + 'life 999\n'.join(moves(chance, 10) for _ in range(5)))
    fired, paths, now = [], {}, []
    for i, t in enumerate(logged):
        shots = [n for n in t['npcs'] if n['type'] == MISSILE]
        # One is told from another by how near it is to where that was.
        left = []
        for path in now:
            near = [n for n in shots if abs(n['x'] - path[-1][2]) < 0x1000 and abs(n['y'] - path[-1][3]) < 0x1000 and n['d'] == path[0][4]]
            if near:
                n = min(near, key=lambda n: abs(n['x'] - path[-1][2]) + abs(n['y'] - path[-1][3]))
                shots.remove(n)
                path.append([t['x'], t['y'], n['x'], n['y'], n['d']])
                left.append(path)
        for n in shots:
            paths[i] = [[t['x'], t['y'], n['x'], n['y'], n['d']]]
            left.append(paths[i])
            fired.append(i)
        now = left
    fights = [dict(leaps=max(f[4] == 4 for f in frames), frames=frames, fired=[round((i - a) / FRAME, 1) for i in fired if a <= i < b])
              for a, b, frames in rounds(logged, BALROG, WAITS)]
    flights = [dict(way=p[0][4] // 2, path=[[v >> 4 for v in p[min(len(p) - 1, round(FRAME * i))][:4]] for i in range(int(len(p) / FRAME) + 1)],
                    speed=(p[-1][2] - p[-2][2]) >> 4) for p in paths.values() if len(p) > 12]
    return fights, flights


def scene(oracle, script):
    """In which tick each of them begins what, and where it is then."""
    last, out, start = {}, [], None
    for i, t in enumerate(run(oracle, script)):
        for n in t['npcs']:
            if n['type'] in (HE, CURLY, ROCK) and last.get(n['type']) != n['act']:
                last[n['type']] = n['act']
                if n['type'] == HE and n['act'] in (1, 2):      # he only blinks
                    continue
                out.append([i, n['type'], n['act'], n['d'] // 2, n['x'] >> 4, n['y'] >> 4])
    return out


def main(oracle, source, out):
    stage = next(s['id'] for s in Game(source).stages if s['file'] == 'MazeS')
    with ThreadPoolExecutor(3) as pool:
        found = list(pool.map(lambda seed: fight(oracle, stage, seed), range(8)))
    chance = random.Random(5)
    fights, flights = ([r for one in found for r in one[i]] for i in (0, 1))
    flights = chance.sample(flights, min(40, len(flights)))
    nods = 'keys z 2\nkeys - 14\n'
    # She is there only if they met in the Camp, so she is put where she would be, and turned round.
    she = f'npc {CURLY} 11 14\nevent {CURLY} 300\ndo {CURLY} 0 0 0\n'
    result = dict(rounds=fights, missiles=flights, scenes=dict(
        push=scene(oracle, f'warp {stage} 300 9 13\n{nods * 60}warp {stage} 320 9 13\n{she}log 1\n{nods * 260}'),
        away=scene(oracle, f'warp {stage} 600 9 13\n{she}log 1\n{nods * 200}')))
    Path(out).write_text(json.dumps(result, separators=(',', ':')) + '\n')
    print(len(fights), 'rounds', sorted({f[4] for r in fights for f in r['frames']}), sum(r['leaps'] for r in fights), 'leaps,', sum(any(f[4] == 11 for f in r['frames']) for r in fights),
          'catches,', sorted({len(r['fired']) for r in fights}), 'missiles;', len(flights), 'flights', sorted({f['speed'] for f in flights}))
    for name, acts in result['scenes'].items():
        print(name, acts)


if __name__ == '__main__':
    main(*sys.argv[1:])
