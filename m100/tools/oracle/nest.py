#!/usr/bin/env python3
"""Record how the original's creatures of the monsters' nest go about, and Curly at his side, for tests/labyrinth-c.

Usage: nest.py CSE2_DIR/game_english GAME_DIR OUT_DIR    see oracle.py and survey.py.
combat.json: what the original moves, in pixels, from where the map's file puts it once it stands, as maze.py does.
friend.json: for each run, once for each frame of ours (3.2 ticks), his place and hers in 1/32 of an original pixel, her act, how long it still
lasts, and the way she looks (1 right); and her shots: the frame, where each begins, and its way.
enemies.json: see enemies.py. fuzz.json: one that is shot with its five around it: their places, frame by frame.
"""
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import combat                        # noqa: E402
import enemies                       # noqa: E402
from grass import lower              # noqa: E402
from labyrinth import EVENTS_C       # noqa: E402
from oracle import run               # noqa: E402
from sand import later               # noqa: E402
from survey import Game              # noqa: E402

CRITTER, GAUDI, WHIRR, FLAMES, ARMOURED, BLADES, EGG, NEST, BUYOBUYO, FRIEND, FUZZ, BALL = 147, 153, 171, 172, 173, 174, 175, 176, 177, 180, 187, 188
MACHINEGUN, POLARSTAR = 12, 6
LEFT, RIGHT = 0, 2
FRAME = 3.2

# (his tile, his keys, what else is there)
FOLLOWS = [
    ((45, 10), [('-', 200)], ''), ((45, 10), [('r', 120), ('-', 300)], ''), ((60, 10), [('l', 140), ('-', 300)], ''),
    ((42, 10), [('r', 60), ('-', 60), ('l', 90), ('-', 100), ('r', 120), ('-', 200)], ''), ((45, 10), [('-', 30), ('rz', 40), ('-', 100), ('lz', 40), ('-', 200)], ''),
    # Over the steps of the first hall: she jumps at each wall.
    ((8, 10), [('rz', 30), ('r', 10), ('rz', 30), ('r', 30), ('rz', 40), ('r', 30), ('-', 400)], ''), ((17, 9), [('lz', 40), ('l', 10), ('lz', 40), ('l', 20), ('lz', 40), ('-', 400)], ''),
    # He falls down the shaft, and she comes after him.
    ((122, 10), [('r', 90), ('-', 100), ('l', 80), ('-', 500)], ''),
]
# The same with somebody who shoots, so that she does, too: above her, and on her level.
AIMS = [((45, 10), [('-', 500)], f'npc {WHIRR} 38 7\n'), ((45, 10), [('-', 500)], f'npc {WHIRR} 50 9\n'), ((40, 10), [('r', 60), ('-', 600)], f'npc {ARMOURED} 52 9\n'),
        ((44, 10), [('-', 700)], f'npc {NEST} 47 10\n'), ((62, 10), [('l', 30), ('-', 600)], f'npc {WHIRR} 60 4\n')]
# See enemies.py: the creature's tile, the way it faces, his tile, his keys, and the ticks at which it is hit.
CREATURES = [
    *((WHIRR, tile, way, his, [('-', 640)], ()) for tile, way, his in (((21, 6), LEFT, (18, 5)), ((84, 5), RIGHT, (88, 9)), ((70, 3), LEFT, (64, 3)))),
    *((ARMOURED, tile, way, his, keys, ()) for tile, way, his, keys in (
        ((44, 10), LEFT, (38, 10), [('-', 960)]), ((68, 10), RIGHT, (64, 9), [('-', 960)]), ((101, 6), LEFT, (96, 9), [('-', 960)]), ((30, 10), LEFT, (40, 10), [('l', 40), ('-', 800)]))),
    *((EGG, tile, way, his, [('-', 60)], ()) for tile, way, his in (((43, 10), LEFT, (40, 10)), ((12, 2), RIGHT, (12, 9)))),
    *((NEST, tile, way, his, [('-', 800)], ()) for tile, way, his in (((91, 32), LEFT, (88, 30)), ((74, 32), LEFT, (78, 31)), ((97, 25), RIGHT, (94, 30)))),
    *((FUZZ, tile, way, his, [('-', 400)], ()) for tile, way, his in (((38, 51), LEFT, (32, 53)), ((63, 52), RIGHT, (68, 53)))),
]
THROWN = {WHIRR: FLAMES, ARMOURED: BLADES, EGG: 0, NEST: BUYOBUYO, FUZZ: BALL}


def frames(ticks):
    return [ticks[t] for t in (round(FRAME * i) for i in range(int((len(ticks) - 1) / FRAME) + 1))]


def friend(oracle, stage, his, keys, others, guns=''):
    ticks = run(oracle, f"arms 2 0\n{guns}warp {stage} 0 {his[0]} {his[1]}\nkeys - 1\nclear\nlife 999\nkeys - 60\nnpc {FRIEND} {his[0]} {his[1]}\ndo {FRIEND} 20 0 0\n{others}log 1\n"
                + ''.join(f'keys {k} {n}\n' for k, n in keys) + 'keys - 1\n')
    she = [next(n for n in t['npcs'] if n['type'] == FRIEND) for t in ticks]
    path = [[t['x'] >> 4, t['y'] >> 4, n['x'] >> 4, n['y'] >> 4, n['act'], n['w'], n['d'] // 2] for t, n in frames([*zip(ticks, she)])]
    shots, before = [], set()
    for i, t in enumerate(ticks):
        now = {s['i']: s for s in t['shots'] if s['type'] in (MACHINEGUN, POLARSTAR)}
        shots += [[round(i / FRAME, 1), s['x'] >> 4, s['y'] >> 4, s['d']] for n, s in now.items() if n not in before]
        before = set(now)
    return dict(his=his, keys=keys, path=path, shots=shots)


def fuzz(oracle, stage):
    ticks = run(oracle, f"arms 2 0\nwarp {stage} 0 38 53\nkeys - 1\nclear\nlife 999\nkeys - 60\nkeys r 2\nkeys - 30\nnpc {FUZZ} 43 53\nlog 1\nkeys - 80\nhas {FUZZ} 1\n"
                + 'keys x 2\nkeys - 4\n' * 30 + 'keys - 200\n')
    return [[[t['x'] >> 4, t['y'] >> 4], [[n['x'] >> 4, n['y'] >> 4] for n in t['npcs'] if n['type'] == FUZZ], [[n['x'] >> 4, n['y'] >> 4, n['act']] for n in t['npcs'] if n['type'] == BALL]]
            for t in frames(ticks)]


def main(oracle, source, out):
    game, out = Game(source), Path(out)
    rooms = [s for s in game.stages if s['file'] in EVENTS_C]
    stage = next(s['id'] for s in rooms if s['file'] == 'MazeM')
    moving = CRITTER, GAUDI, WHIRR, ARMOURED, FUZZ, FRIEND
    save = lambda name, what: (out / name).write_text(json.dumps(what, separators=(',', ':')) + '\n')
    save('combat.json', dict(settled={s['file']: combat.settled(oracle, game, s, moving) + [*lower(oracle, game, s), *later(oracle, game, s)] for s in rooms}))
    found = [friend(oracle, stage, *one) for one in FOLLOWS]
    for one in found:
        print(one['his'], one['keys'], 'acts', sorted({p[4] for p in one['path']}), 'he', [round(v / 512, 1) for v in one['path'][-1][:2]], 'she', [round(v / 512, 1) for v in one['path'][-1][2:4]])
    aims = [friend(oracle, stage, *one) for one in AIMS]
    for one in aims:
        print(one['his'], len(one['shots']), 'shots', one['shots'][:3])
    save('friend.json', dict(follows=found, aims=aims))
    result = []
    for kind, thrown in THROWN.items():
        enemies.BASUSHOT = thrown
        enemies.main(oracle, source, out / 'enemies.json', 'MazeM', [r for r in CREATURES if r[0] == kind])
        result += json.loads((out / 'enemies.json').read_text())
    save('enemies.json', result)
    save('fuzz.json', fuzz(oracle, stage))


if __name__ == '__main__':
    main(*sys.argv[1:])
