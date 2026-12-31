#!/usr/bin/env python3
"""Record Ironhead and the Main Artery, for tests/core-b/iron.cjs and swim.cjs.

Usage: river.py CSE2_DIR/game_english GAME_DIR OUT.json [COMBAT.json]    see oracle.py and survey.py.
Places are in 1/32 of an original pixel, as ours, and times in our frames.
COMBAT.json, and only that if it is given: where the rooms' things come to rest, as nest.py has it.
fights: him swimming by chance: way, in each frame [Ironhead's act, x, y, its way, his x and y];
made: each fish, shot and block: [the tick it came in, kind, its places [x, y] in each tick, or only the first and the last, how many ticks it was seen].
end: Ironhead from act 1000 on, once a tick [x, y].
swims: for each pair of keys, once a frame [his x, y, xm, ym]: 30 ticks with them from rest in the middle, 20 without any.
"""
import json
import random
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent.parent), str(Path(__file__).resolve().parent)]
import combat                        # noqa: E402
from core import EVENTS_B            # noqa: E402
from grass import lower              # noqa: E402
from oracle import run               # noqa: E402
from sand import later               # noqa: E402
from survey import Game              # noqa: E402

IRON, FISH, BEAM, BLOCK, FRAME = 1000, 197, 198, 271, 3.2


def fight(oracle, stage, seed):
    chance = random.Random(seed)
    moves = ''.join(f"keys {chance.choice(['-', 'l', 'r', 'u', 'd', 'lu', 'ru', 'ld', 'rd'])} {chance.randrange(5, 40)}\n" for _ in range(90))
    ticks = run(oracle, f'warp {stage} 92 30 8\nkeys - 2\nlife 999\nlog 1\n{moves}')
    way, made, last = [], [], {}
    iron = lambda t: next(n for n in t['npcs'] if n['type'] == IRON)
    for i in range(int(len(ticks) / FRAME)):
        t = ticks[round(FRAME * i)]
        b = iron(t)
        way.append([b['act'], b['x'] >> 4, b['y'] >> 4, b['d'], t['x'] >> 4, t['y'] >> 4])
    # Follow each of the small ones: the nearest of its kind in the next tick. At 14 tiles there is rock, and nobody sees them there.
    alive = []
    for i, t in enumerate(ticks):
        now = {k: [(n['x'], n['y']) for n in t['npcs'] if n['type'] == k and n['x'] > 0x1d000] for k in (FISH, BEAM, BLOCK)}
        left = []
        for one in alive:
            near = [p for p in now[one['kind']] if abs(p[0] - one['at'][0]) < 0x1800 and abs(p[1] - one['at'][1]) < 0x800]
            if near:
                p = min(near, key=lambda p: abs(p[0] - one['at'][0]) + abs(p[1] - one['at'][1]))
                now[one['kind']].remove(p)
                one['at'] = p
                one['way'].append([p[0] >> 4, p[1] >> 4])
                left.append(one)
            else:
                made.append(one)
        for kind, new in now.items():
            left += [dict(kind=kind, tick=i, at=p, way=[[p[0] >> 4, p[1] >> 4]]) for p in new]
        alive = left
    made = [[m['tick'], m['kind'], m['way'] if n % 9 == 0 else [m['way'][0], m['way'][-1]], len(m['way'])] for n, m in enumerate(made) if m['tick']]
    return dict(way=way, made=made)


def main(oracle, source, out, solid=None):
    if solid:                           # as nest.py does
        game = Game(source)
        rooms = [s for s in game.stages if s['file'] in EVENTS_B]
        moving = 28, 31, 95, 196, 219, 259, 271, 272
        settled = {s['file']: (combat.settled(oracle, game, s, moving) if s['file'] != 'Stream' else []) + [*lower(oracle, game, s), *later(oracle, game, s)] for s in rooms}
        Path(solid).write_text(json.dumps(dict(settled=settled), separators=(',', ':')) + '\n')
        return
    stage = next(s['id'] for s in Game(source).stages if s['file'] == 'Stream')
    with ThreadPoolExecutor(3) as pool:
        fights = list(pool.map(lambda seed: fight(oracle, stage, seed), range(3)))
    ticks = run(oracle, f'warp {stage} 92 30 8\nkeys - 2\nlife 999\nkeys - 200\nlog 1\nboss 1000 0\nkeys - 200\n')
    end = [[n['x'] >> 4, n['y'] >> 4] for t in ticks for n in t['npcs'] if n['type'] == IRON]
    swims = {}
    for keys in ('l', 'r', 'u', 'd', 'lu', 'ru', 'ld', 'rd', 'lr', 'ud', '-'):
        ticks = run(oracle, f'warp {stage} 92 30 8\nkeys - 100\nclear\nboss 0 0\nput {34 * 0x2000} {8 * 0x2000} 0 0\nlog 1\nkeys {keys} 30\nkeys - 20\n')
        swims[keys] = [[t['x'] >> 4, t['y'] >> 4, t['xm'], t['ym']] for t in ticks]
    data = dict(fights=fights, end=end, swims=swims)
    Path(out).write_text(json.dumps(data, separators=(',', ':')) + '\n')
    for f in fights:
        way = f['way']
        acts = [(i, w[0], w[3]) for i, w in enumerate(way) if not i or way[i - 1][0] != w[0]]
        print(len(way), 'frames, x', min(w[1] for w in way) / 512, max(w[1] for w in way) / 512, 'y', min(w[2] for w in way) / 512, max(w[2] for w in way) / 512, acts[:12])
        for k in (FISH, BEAM, BLOCK):
            ones = [m for m in f['made'] if m[1] == k]
            print('   ', k, len(ones), 'last', min((m[3] for m in ones), default=0), max((m[3] for m in ones), default=0), [[c / 512 for c in m[2][0] + m[2][-1]] for m in ones[:3]])
        print('    he', min(w[4] for w in way) / 512, max(w[4] for w in way) / 512, min(w[5] for w in way) / 512, max(w[5] for w in way) / 512)
    print('end', end[0], end[-1], {k: v[-21] for k, v in swims.items()})


if __name__ == '__main__':
    main(*sys.argv[1:])
