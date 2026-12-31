#!/usr/bin/env python3
"""Record the original's Nemesis for tests/wall-c/nemesis.cjs.

Usage: nemesis.py CSE2_DIR/game_english OUT.json    see oracle.py.
Flights: level, way (0 left, 1 up, 2 right, 3 down), he: his place; path: where the shot is, every tick. Walls: the same to the left,
where he stands so many tiles from one.
Again: level, how many he shoots in 200 ticks with a press every 4.
Harm: level, what a shot to the right takes from a thing that is so far (across, down) from him, in tiles.
Places are 1/512 of a pixel.
"""
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from oracle import run               # noqa: E402

TILE, STILL = 0x2000, 152
ROOM = 'warp 56 0 42 50'             # a room with 35 empty columns and rows from (25,34) on
STAND = 'warp 14 0 4 7\nkeys - 60\nclear\n'      # on the floor, at the left wall


def main(oracle, out):
    def flight(one):
        level, way = one
        put = f'put {42 * TILE} {51 * TILE} 0 0\n'
        logged = run(oracle, f"arms 12 0\nlevel {level}\n{ROOM}\nkeys - 2\nclear\n{put}keys {'lr'[way > 0]} 1\n{put}log 1\nkeys {['xl', 'xu', 'xr', 'xd'][way]} 1\nkeys - 40\n")
        return dict(level=level, way=way, he=[logged[0]['x'], logged[0]['y']], path=[(s['x'], s['y']) for t in logged for s in t['shots']])

    def wall(one):
        level, far = one
        logged = run(oracle, f'arms 12 0\nlevel {level}\n{STAND}put {far * TILE} {7 * TILE} 0 0\nkeys l 1\nput {far * TILE} {7 * TILE} 0 0\nlog 1\nkeys xl 1\nkeys - 40\n')
        return dict(level=level, far=far, he=[logged[0]['x'], logged[0]['y']], path=[(s['x'], s['y']) for t in logged for s in t['shots']])

    def harm(one):
        level, across, down = one
        x, y = 34 * TILE, 50 * TILE
        logged = run(oracle, f'arms 12 0\nlevel {level}\n{ROOM}\nkeys - 2\nclear\nnpc {STILL} {34 + across} {50 + down}\nhas {STILL} 1000\nput {x} {y} 0 0\nkeys r 1\nput {x} {y} 0 0\nlog 1\nkeys x 1\nkeys - 50\n')
        life = [next(n['life'] for n in t['npcs'] if n['type'] == STILL) for t in logged]
        return dict(level=level, across=across, down=down, harm=life[0] - life[-1])

    with ThreadPoolExecutor(4) as pool:
        flights = list(pool.map(flight, [(level, way) for level in (1, 2, 3) for way in range(4)]))
        walls = list(pool.map(wall, [(level, far) for level in (1, 2, 3) for far in (4, 5, 7)]))
        again = [len([s for t in run(oracle, f'arms 12 0\nlevel {level}\n{STAND}keys r 2\nkeys - 20\nlog 1\n' + 'keys x 2\nkeys - 2\n' * 50) for s in t['shots'] if s['c'] == 1]) for level in (1, 2, 3)]
        harmed = list(pool.map(harm, [(level, across, down) for level in (1, 2, 3) for across in range(0, 14) for down in (-1, 0, 1)]))
    Path(out).write_text(json.dumps(dict(flights=flights, walls=walls, again=again, harm=harmed), separators=(',', ':')) + '\n')
    for one in [*flights, *walls]:
        print(one['level'], one.get('way', one.get('far')), len(one['path']), 'ticks', [[(p[k] - one['he'][k]) / 512 for k in (0, 1)] for p in [*one['path'][:3], one['path'][-1]]])
    print('again', again)
    for level in (1, 2, 3):
        print(level, [(h['across'], h['down'], h['harm']) for h in harmed if h['level'] == level and h['harm']])


if __name__ == '__main__':
    main(*sys.argv[1:])
