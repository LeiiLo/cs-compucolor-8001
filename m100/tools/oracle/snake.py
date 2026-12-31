#!/usr/bin/env python3
"""Record the original's Snake, and what the Turbocharge and the Arms Barrier do, for tests/labyrinth-a/snake.cjs.

Usage: snake.py CSE2_DIR/game_english OUT.json    see oracle.py.
Flights: level, way (0 left, 1 up, 2 right, 3 down), second: whether it is the second that he shoots, wall: whether he stands before
one, he: his place; path: where the shot is, every tick.
Again: level, the ticks at which one begins with a press every 4 ticks.
Harm: level, what a shot to the right takes from a thing that is so far (across, down) from him, in tiles.
Loads: with the Turbocharge, how long he rests after 640 ticks of the Machine Gun, how many shots he has then.
Hurt: whether he wears the Arms Barrier, his level and energy before a Critter harms him, his life; and after it.
Places are 1/512 of a pixel.
"""
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from oracle import run               # noqa: E402

TILE, STILL = 0x2000, 152            # a thing that stays where it is
ROOM = 'warp 56 0 42 50'             # a room with 35 empty columns and rows from (25,34) on
STAND = 'warp 14 0 4 7\nkeys - 60\nclear\n'      # on the floor, at the left wall
TURBO, BARRIER = 8, 4


def begin(level, place=''):
    return f'arms 1 0\nlevel {level}\n{ROOM}\nkeys - 2\nclear\n{place}'


def begins(logged):
    return [i for i, t in enumerate(logged) for s in t['shots'] if s['c'] == 1]


def main(oracle, out):
    def flight(one):
        level, way, second, wall = one
        shoot = ['xl', 'xu', 'xr', 'xd'][way]
        if wall:
            script = f'arms 1 0\nlevel {level}\n{STAND}keys l 30\nlog 1\nkeys xl 1\nkeys - 60\n'
        else:
            put = f'put {42 * TILE} {51 * TILE} 0 0\n'
            script = begin(level, ('keys x 1\nkeys - 60\n' if second else '') + f"{put}keys {'lr'[way > 0]} 1\n{put}log 1\nkeys {shoot} 1\nkeys - 40\n")
        logged = run(oracle, script)
        return dict(level=level, way=way, second=second, wall=wall, he=[logged[0]['x'], logged[0]['y']], path=[(s['x'], s['y']) for t in logged for s in t['shots']])

    def harm(one):
        level, across, down = one
        x, y = 34 * TILE, 50 * TILE
        logged = run(oracle, begin(level, f'npc {STILL} {34 + across} {50 + down}\nhas {STILL} 1000\nput {x} {y} 0 0\nkeys r 1\nput {x} {y} 0 0\nlog 1\nkeys x 1\nkeys - 50\n'))
        life = [next(n['life'] for n in t['npcs'] if n['type'] == STILL) for t in logged]
        return dict(level=level, across=across, down=down, harm=life[0] - life[-1])

    def loads(rest):
        shot = begins(run(oracle, f'arms 4 100\nequip {TURBO}\n{STAND}keys r 2\nkeys - 20\nlog 1\nkeys x 640\nkeys - {rest}\nkeys x 640\n'))
        return rest, len([t for t in shot if t >= 640])

    def hurt(one):
        wears, level = one
        logged = run(oracle, f'arms 1 0\nlevel {level}\nlife 50\nequip {BARRIER * wears}\n{STAND}log 1\nkeys - 2\nnpc 64 4 7\nkeys - 60\n')
        return dict(wears=wears, before=[logged[0][k] for k in ('level', 'exp', 'life')], after=[logged[-1][k] for k in ('level', 'exp', 'life')])

    with ThreadPoolExecutor(4) as pool:
        flights = list(pool.map(flight, [(level, way, second, False) for level in (1, 2, 3) for way in range(4) for second in (False, True)] + [(level, 0, False, True) for level in (1, 2, 3)]))
        again = [begins(run(oracle, f'arms 1 0\nlevel {level}\n{STAND}keys r 2\nkeys - 20\nlog 1\n' + 'keys x 2\nkeys - 2\n' * 50)) for level in (1, 2, 3)]
        harmed = list(pool.map(harm, [(level, across, down) for level in (1, 2, 3) for across in range(-1, 11) for down in (-2, -1, 0, 1, 2)]))
        loaded = list(pool.map(loads, (4, 25, 100, 150, 220)))
        hurts = list(pool.map(hurt, [(wears, level) for wears in (False, True) for level in (1, 2, 3)]))
    Path(out).write_text(json.dumps(dict(flights=flights, again=again, harm=harmed, loads=loaded, hurt=hurts), separators=(',', ':')) + '\n')
    for one in flights:
        print(one['level'], one['way'], one['second'], one['wall'], len(one['path']), 'ticks', [[(p[k] - one['he'][k]) / 512 for k in (0, 1)] for p in [*one['path'][:4], one['path'][-1]]])
    print('again', [a[:12] for a in again], 'loads', loaded, 'hurt', hurts)
    for level in (1, 2, 3):
        print(level, [(h['across'], h['down'], h['harm']) for h in harmed if h['level'] == level and h['harm']])


if __name__ == '__main__':
    main(*sys.argv[1:])
