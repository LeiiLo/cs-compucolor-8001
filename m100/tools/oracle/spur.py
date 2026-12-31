#!/usr/bin/env python3
"""Record how the original's Spur loads and shoots, for tests/wall-a/spur.cjs.

Usage: spur.py CSE2_DIR/game_english OUT.json    see oracle.py.
Loads: for each [ticks that Fire is held, with the Turbocharge], the level and what it holds after every tick, and one tick after he lets go.
Shots: for each number of ticks that Fire is held, the kinds of shot that came out: 6 for a press, 37 to 39 for letting go. A shot's kind here is
2 for that of the Polar Star, 13 for the beam, 14 for its trail.
Flights: level, way (0 left, 1 up, 2 right, 3 down), he: his place; path: where the head is, every tick; trail: of how many pieces, every tick.
Harm: level, what one beam to the right takes from a thing that stands so far (across, down) from him, in tiles. Rows: what it takes from
each of several, which stand so far to his right.
Again: the ticks at which a beam begins, when he loads again at once.
Places are 1/512 of a pixel.
"""
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from oracle import run               # noqa: E402

TILE, STAR, BEAM, TRAIL, STILL, TURBO = 0x2000, range(4, 7), range(37, 40), range(40, 43), 152, 8
LIFE = 1000
ROOM = 'warp 56 0 42 50'             # a room with 35 empty columns and rows from (25,34) on
STAND = 'warp 14 0 4 7\nkeys - 60\n'  # on the floor of a room where nothing is, at its left wall
FULL = {1: 25, 2: 55, 3: 200}         # so many ticks load it for a beam of that level


def begin(place='', equip=0):
    return f'arms 13 0\nequip {equip}\n{ROOM}\nkeys - 2\nclear\n{place}'


def of(tick, kinds):
    return [s for s in tick['shots'] if s['type'] in kinds]


def main(oracle, out):
    def at(script):
        return run(oracle, script)

    def load(one):
        held, turbo = one
        logged = at(f'arms 13 0\nequip {TURBO * turbo}\n{STAND}clear\nkeys r 2\nkeys - 20\nlog 1\nkeys x {held}\nkeys - 1\n')
        return dict(held=held, turbo=turbo, has=[(t['level'], t['exp']) for t in logged])

    def shot(held):
        logged = at(f'arms 13 0\n{STAND}clear\nkeys r 2\nkeys - 20\nlog 1\nkeys x {held}\nkeys - 60\n')
        begins = []
        for i, t in enumerate(logged):
            begins += [(i, s['type']) for s in t['shots'] if s['c'] == 1 and s['type'] not in TRAIL]
        return dict(held=held, begins=begins)

    def flight(one):
        level, way, looks, (x, y) = one
        up = ['x', 'xu', 'x', 'xd'][way]
        logged = at(begin(f"put {x} {y} 0 0\nkeys {looks} 1\nkeys {up} {FULL[level]}\nput {x} {y} 0 0\nlog 1\nkeys {up[1:] or '-'} 1\nkeys - 70\n"))
        beam = [(t['x'], t['y'], *[(s['x'], s['y']) for s in of(t, BEAM)]) for t in logged]
        return dict(level=level, way=way, looks=looks, kind=next(s['type'] for t in logged for s in of(t, BEAM)) - 36, he=[logged[0]['x'], logged[0]['y']],
                    path=[b[2] for b in beam if len(b) > 2], trail=[len(of(t, TRAIL)) for t in logged])

    def struck(level, things):
        """The life of things at (across, down) from him after one beam to the right. All have as much before it."""
        x, y = 34 * TILE, 50 * TILE
        placed = ''.join(f'npc {STILL} {34 + across} {50 + down}\n' for across, down in things) + f'has {STILL} {LIFE}\n'
        logged = at(begin(f'put {x} {y} 0 0\nkeys r 1\nkeys x {FULL[level]}\n{placed}put {x} {y} 0 0\nlog 1\nkeys - 60\n'))
        return [LIFE - n['life'] for n in logged[-1]['npcs'] if n['type'] == STILL]

    with ThreadPoolExecutor(4) as pool:
        loads = list(pool.map(load, [(held, turbo) for turbo in (0, 1) for held in (3, 19, 20, 21, 60, 170)]))
        shots = list(pool.map(shot, (1, 5, 19, 20, 21, 48, 49, 50, 51, 52, 140, 148, 149, 150, 151, 152, 170)))
        places = [(42 * TILE + 0x300 * i, 51 * TILE + 0x500 * i) for i in range(2)]
        flights = list(pool.map(flight, [(level, way, 'lr'[way == 2 or way % 2 and i], place) for level in (1, 2, 3) for way in range(4) for i, place in enumerate(places)]))
        spots = [(across, 0) for across in range(-2, 20)] + [(across, down) for across in (2, 5) for down in (-2, -1, 1, 2)]
        asked = [(level, *spot) for level in (1, 2, 3) for spot in spots]
        harmed = [dict(level=level, across=across, down=down, harm=took[0]) for (level, across, down), took in
                  zip(asked, pool.map(lambda a: struck(a[0], [a[1:]]), asked))]
        rows = [dict(level=level, at=at_, harm=struck(level, [(x, 0) for x in at_])) for level in (1, 2, 3) for at_ in ((2, 5), (2, 5, 8, 11), (3, 3, 6))]
        again = {}
        for level in (1, 2, 3):
            logged = at(f'arms 13 0\n{STAND}clear\nkeys r 2\nkeys - 20\nlog 1\n' + f'keys x {FULL[level]}\nkeys - 1\n' * 5)
            again[level] = [i for i, t in enumerate(logged) for s in of(t, BEAM) if s['c'] == 1]
    Path(out).write_text(json.dumps(dict(loads=loads, shots=shots, flights=flights, harm=harmed, rows=rows, again=again), separators=(',', ':')) + '\n')
    for one in loads:
        print(one['held'], one['turbo'], one['has'][:3], one['has'][-3:])
    print(shots)
    for f in flights:
        print(f['level'], f['kind'], f['way'], f['looks'], len(f['path']), [[p[k] - f['he'][k] for k in (0, 1)] for p in (f['path'][0], f['path'][1], f['path'][-1])], max(f['trail']), len([t for t in f['trail'] if t]))
    for level in (1, 2, 3):
        print(level, [(h['across'], h['down'], h['harm']) for h in harmed if h['level'] == level])
    print(rows)
    print(again)


if __name__ == '__main__':
    main(*sys.argv[1:])
