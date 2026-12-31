#!/usr/bin/env python3
"""Record how the original's Blade strikes, for tests/sandzone-c/blade.cjs.

Usage: blade.py CSE2_DIR/game_english OUT.json    see oracle.py.
Flights: level, way (0 left, 1 up, 2 right, 3 down), he: his place; path: where the sword is, every tick.
Walls: level, and how far it comes against a wall so many tiles away from him; -1 if it goes through.
Again: level, the ticks at which a sword begins with a press every 4 ticks.
Harm: level, what one stroke to the right takes from a thing that stands so far (across, down) from him, in tiles. Of the
third, which strikes about at random, the mean of 24.
Places are 1/512 of a pixel.
"""
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from oracle import run               # noqa: E402

TILE, SWORD, STILL = 0x2000, 24, 152  # a sword's type is SWORD and the level; a thing that stays where it is
ROOM = 'warp 56 0 42 50'              # a room with 35 empty columns and rows from (25,34) on


def begin(level, place='', wait=0):
    # A dog wags its tail when the dice say so. After it has thrown them so often they fall another way.
    return f'arms 9 0\nlevel {level}\n{ROOM}\nclear\nnpc 130 45 50\nkeys - {2 + wait * 7}\nclear\n{place}'


def swords(logged):
    return [(i, s) for i, t in enumerate(logged) for s in t['shots'] if s['type'] > SWORD]


def main(oracle, out):
    def at(script):
        return run(oracle, script)

    def flight(one):
        level, way, (x, y) = one
        looks = 'lr'[way > 0]
        logged = at(begin(level, f"put {x} {y} 0 0\nkeys {looks} 1\nput {x} {y} 0 0\nlog 1\nkeys {['xl', 'xu', 'xr', 'xd'][way]} 1\nkeys - 90\n"))
        return dict(level=level, way=way, looks=looks, he=[logged[0]['x'], logged[0]['y']], path=[(s['x'], s['y']) for _, s in swords(logged)])

    def harm(one):
        level, across, down, wait = one
        x, y = 34 * TILE, 50 * TILE
        logged = at(begin(level, f'npc {STILL} {34 + across} {50 + down}\nhas {STILL} 1000\nput {x} {y} 0 0\nkeys r 1\nput {x} {y} 0 0\nlog 1\nkeys x 1\nkeys - 110\n', wait))
        life = [next(n['life'] for n in t['npcs'] if n['type'] == STILL) for t in logged]
        return life[0] - life[-1]

    with ThreadPoolExecutor(4) as pool:
        flights = list(pool.map(flight, [(level, way, (42 * TILE + 0x300 * i, 51 * TILE + 0x500 * i)) for level in (1, 2, 3) for way in range(4) for i in range(2)]))
        # On the floor of a room where nothing is, at its left wall.
        again = [[i for i, s in swords(at(f'arms 9 0\nlevel {level}\nwarp 14 0 4 7\nkeys - 60\nclear\nkeys r 2\nkeys - 20\nlog 1\n' + 'keys x 2\nkeys - 2\n' * 50)) if s['c'] == (1 if level < 3 else 2)] for level in (1, 2, 3)]
        places = [(across, 0) for across in range(-3, 13)] + [(across, down) for across in (2, 5) for down in (-3, -2, -1, 1, 2, 3)]
        asked = [(level, *place, wait) for level in (1, 2, 3) for place in places for wait in range(24 if level == 3 else 1)]
        took = {}
        for (level, across, down, _), much in zip(asked, pool.map(harm, asked)):
            took.setdefault((level, across, down), []).append(much)
    harmed = [dict(level=level, across=across, down=down, harm=round(sum(much) / len(much), 1), least=min(much), most=max(much)) for (level, across, down), much in took.items()]
    Path(out).write_text(json.dumps(dict(flights=flights, again=again, harm=harmed), separators=(',', ':')) + '\n')
    for one in flights:
        print(one['level'], one['way'], one['looks'], len(one['path']), 'ticks', [[p[k] - one['he'][k] for k in (0, 1)] for p in (one['path'][0], one['path'][1], one['path'][-1])])
    print('again', again)
    for level in (1, 2, 3):
        print(level, [(h['across'], h['down'], h['harm'], h['least'], h['most']) for h in harmed if h['level'] == level and h['most']])


if __name__ == '__main__':
    main(*sys.argv[1:])
