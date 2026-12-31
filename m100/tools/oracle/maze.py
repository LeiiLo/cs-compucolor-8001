#!/usr/bin/env python3
"""Record how the original's things stand in the Labyrinth, for tests/labyrinth-a. As sand.py does for chapter 4.

Usage: maze.py CSE2_DIR/game_english GAME_DIR OUT.json [BLOCKS.json [ENEMIES.json]]    see oracle.py and survey.py.
Blocks: for each run the room, the block, where he begins, the keys, and every fourth tick his place, speed, life and what he touches, and the
block's place and act. Places are 512 to a tile, as in the program.
Settled: what the original moves, in pixels, from where the map's file puts it once it stands.
"""
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import combat                        # noqa: E402
import enemies                       # noqa: E402
from grass import lower              # noqa: E402
from labyrinth import EVENTS_A       # noqa: E402
from sand import later               # noqa: E402
from survey import Game              # noqa: E402

CRITTER, SPARK, BLOCK, GAUDI, BEATEN, FLYING, SHOT, UPRIGHT, PUU = 147, 148, 149, 153, 154, 155, 156, 157, 160

LEFT, RIGHT, UP, DOWN = 0, 2, 0, 2
KEEP = 4
# (room, kind, its tile, way, his tile, keys): alone with him beside its way, on it, before it, under it, and he runs and jumps at it.
RUNS = [
    # He rides to the wall and back, and stands still, walks on it, or jumps on it.
    *(('MazeI', BLOCK, (2, 21), RIGHT, (3, 19.9), keys) for keys in ([('-', 700)], [('-', 60), ('r', 6), ('-', 60), ('l', 8), ('-', 300)], [('-', 40), ('z', 20), ('-', 60), ('z', 12), ('-', 200)],
                                                                   [('-', 100), ('r', 60), ('-', 150)], [('-', 100), ('l', 60), ('-', 150)])),
    # It comes from the right: it shoves him to the wall and kills him there; he meets it, jumps over it, or lands on its edge.
    *(('MazeH', BLOCK, (10, 9), LEFT, his, keys) for his, keys in (((5, 10), [('-', 300)]), ((3, 10), [('-', 200)]), ((4, 10), [('r', 60), ('-', 200)]), ((4, 10), [('r', 20), ('rz', 40), ('-', 300)]),
                                                                  ((5, 10), [('rz', 30), ('r', 10), ('-', 300)]), ((6, 10), [('l', 60), ('-', 100)]))),
    # Up the shaft with him on it, to the ceiling, and he goes off it; with him beside it; under it as it comes down.
    *(('MazeW', UPRIGHT, (102, 15), UP, his, keys) for his, keys in (((102.5, 13.9), [('-', 500)]), ((102.5, 13.9), [('-', 100), ('r', 10), ('-', 200)]), ((102.5, 13.9), [('-', 100), ('l', 40), ('-', 200)]), ((102.5, 13.9), [('-', 60), ('z', 20), ('-', 200)]))),
    *(('MazeW', UPRIGHT, (95, 5), DOWN, his, keys) for his, keys in (((95.1, 3.9), [('-', 700)]), ((95.1, 3.9), [('-', 100), ('l', 12), ('-', 200)]), ((95.5, 15), [('-', 400)]), ((95.5, 12), [('-', 400)]))),
]
# See enemies.py. Creatures of the hall: the tile, the way it faces, his tile, his keys, and the ticks at which it is hit.
CREATURES = [
    # It looks up when he comes near, and hops, flies and shoots when he comes nearer or when it is hit.
    *((CRITTER, tile, way, his, keys, hits) for tile, way, his, keys, hits in (
        ((15, 16), LEFT, (20, 14), [('-', 300)], ()), ((10, 16), RIGHT, (12, 15), [('-', 640)], ()), ((20, 15), LEFT, (18, 14), [('-', 640)], ()),
        ((24, 14), LEFT, (29, 13), [('-', 640)], (40, 400)), ((71, 16), LEFT, (76, 15), [('-', 100), ('l', 20), ('-', 500)], ()), ((24, 14), RIGHT, (22, 14), [('-', 60), ('l', 60), ('-', 400)], ()))),
    *((GAUDI, tile, way, his, [('-', 1600)], ()) for tile, way, his in (
        ((37, 9), LEFT, (39, 8)), ((43, 12), RIGHT, (41, 10)), ((53, 13), LEFT, (57, 9)), ((77, 16), RIGHT, (74, 15)), ((83, 11), LEFT, (86, 14)))),
    *((BEATEN, tile, way, (39, 8), [('-', 50)], ()) for tile, way in (((37, 9), LEFT), ((37, 6), RIGHT))),
    *((FLYING, tile, LEFT, his, [('-', 960)], ()) for tile, his in (
        ((44, 8), (39, 8)), ((52, 10), (57, 9)), ((67, 12), (70, 15)), ((78, 12), (74, 15)), ((74, 5), (72, 9)))),
]


def blocks(oracle, game):
    for room, kind, tile, way, his, keys in RUNS:
        stage = next(s['id'] for s in game.stages if s['file'] == room)
        x, y = (int(at * 0x2000) for at in his)
        ticks = combat.run(oracle, f"warp {stage} 0 {int(his[0])} {int(his[1])}\nkeys - 2\nclear\nlife 40\nput {x} {y} 0 0\nnpc {kind} {tile[0]} {tile[1]}\ndo {kind} 0 {way} 0\nlog 1\n"
                           + ''.join(f'keys {k} {n}\n' for k, n in keys))
        path = []
        for t in ticks[::KEEP]:
            it = next(n for n in t['npcs'] if n['type'] == kind)
            path.append([t['x'] // 16, t['y'] // 16, t['xm'], t['ym'], t['life'], t['flag'] & 0xf, it['x'] // 16, it['y'] // 16, it['act']])
        print(room, kind, tile, his, keys, 'life', path[-1][4], 'him', [round(v / 512, 1) for v in path[-1][:2]], 'it', [round(v / 512, 1) for v in path[-1][6:8]], path[-1][8])
        yield dict(room=room, type=kind, tile=tile, way=way, his=[x // 16, y // 16], keys=keys, path=path)


def main(oracle, source, out, solid=None, creatures=None, events=EVENTS_A):
    game = Game(source)
    rooms = [s for s in game.stages if s['file'] in events]
    moving = CRITTER, BLOCK, GAUDI, FLYING, UPRIGHT, PUU
    result = dict(settled={s['file']: combat.settled(oracle, game, s, moving) + [*lower(oracle, game, s), *later(oracle, game, s)] for s in rooms})
    Path(out).write_text(json.dumps(result, separators=(',', ':')) + '\n')
    if solid:
        Path(solid).write_text(json.dumps(dict(keep=KEEP, runs=[*blocks(oracle, game)]), separators=(',', ':')) + '\n')
    if creatures:
        result = []
        for thrown, kinds in ((SPARK, {CRITTER}), (SHOT, {GAUDI, BEATEN, FLYING})):
            enemies.BASUSHOT = thrown
            enemies.main(oracle, source, creatures, 'MazeW', [run for run in CREATURES if run[0] in kinds])
            result += json.loads(Path(creatures).read_text())
        Path(creatures).write_text(json.dumps(result, separators=(',', ':')) + '\n')


if __name__ == '__main__':
    main(*sys.argv[1:])
