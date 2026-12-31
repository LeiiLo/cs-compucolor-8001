#!/usr/bin/env python3
"""Record how the original's Machine Gun shoots, for tests/sandzone-a/machine.cjs.

Usage: machine.py CSE2_DIR/game_english OUT.json    see oracle.py.
Flights: level, way (0 left, 1 up, 2 right, 3 down), looks, he: his place; path: where the shot is, every tick.
Held: the ticks at which a shot begins while Fire is held for so long; tapped: the same with a press every 4 ticks.
Loads: [ticks without Fire after the last shot, shots that he has then].
Harm: what one shot takes from a thing so many tiles off.
Lifts: level, keys, and his height every 16 ticks, which are 5 of our frames, with Fire held.
Places are 1/512 of a pixel.
"""
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from oracle import run               # noqa: E402

TILE, SHOT, STILL = 0x2000, 9, 152   # a shot's type is SHOT and the level; a thing with 40 life that stays where it is
ROOM = 'warp 56 0 42 50'             # a room with 35 empty columns and rows from (25,34) on


def begin(level, place=''):
    return f'arms 4 100\nlevel {level}\n{ROOM}\nkeys - 2\nclear\n{place}'


def begins(logged):
    """The ticks at which a shot begins."""
    return [i for i, t in enumerate(logged) for s in t['shots'] if s['c'] == 1]


def flight(oracle, one):
    level, way, looks, at = one
    x, y = at
    logged = run(oracle, begin(level, f"put {x} {y} 0 0\nkeys {looks} 1\nput {x} {y} 0 0\nlog 1\nkeys {['xl', 'xu', 'xr', 'xd'][way]} 1\nkeys - 30\n"))
    first = next(s for t in logged for s in t['shots'])
    path = [(s['x'], s['y']) for t in logged for s in t['shots'] if s['i'] == first['i']]
    return dict(level=level, way=way, looks=looks, he=[logged[0]['x'], logged[0]['y']], path=path)


def main(oracle, out):
    def at(script):
        return run(oracle, script)
    # On the floor of a room where nothing is, at its left wall, shooting to the right.
    stand = 'warp 14 0 4 7\nkeys - 60\n'
    with ThreadPoolExecutor(4) as pool:
        places = [(42 * TILE + 0x300 * i, 51 * TILE + 0x500 * i) for i in range(5)]
        flights = list(pool.map(lambda one: flight(oracle, one), [
            (level, way, 'lr'[way == 2 or way % 2 and i % 2], place) for level in (1, 2, 3) for way in range(4) for i, place in enumerate(places)]))
        held = begins(at(f'arms 4 100\n{stand}clear\nkeys r 2\nkeys - 20\nlog 1\nkeys x 100\n'))
        tapped = begins(at(f'arms 4 100\n{stand}clear\nkeys r 2\nkeys - 20\nlog 1\n' + 'keys x 2\nkeys - 2\n' * 25))
        loads = []
        for rest in (4, 25, 100, 400, 520):
            shot = begins(at(f'arms 4 100\n{stand}clear\nkeys r 2\nkeys - 20\nlog 1\nkeys x 640\nkeys - {rest}\nkeys x 640\n'))
            loads.append((rest, len([t for t in shot if t >= 640]), len([t for t in shot if t < 640])))

        def harm(one):
            level, along = one
            logged = at(begin(level, f'npc {STILL} {30 + along} 50\nkeys r 1\nput {30 * TILE} {50 * TILE} 0 0\nlog 1\nkeys x 1\nkeys - 40\n'))
            life = [next(n['life'] for n in t['npcs'] if n['type'] == STILL) for t in logged]
            return dict(level=level, along=along, harm=life[0] - life[-1], he=logged[0]['x'], thing=next(n['x'] for n in logged[0]['npcs'] if n['type'] == STILL))
        harmed = list(pool.map(harm, [(level, along) for level in (1, 2, 3) for along in (2, 4, 8, 9, 10, 11)]))
        lifts = []
        for level, keys, speed in [(1, 'xd', 0), (3, 'xd', 0), (3, 'xd', 0x500), (3, 'xu', 0), (3, 'xu', -0x500), (3, 'xl', 0), (3, 'dxz', 0)]:
            x, y = 42 * TILE, 40 * TILE
            logged = at(begin(level, f'put {x} {y} 0 0\nkeys - 1\nput {x} {y} 0 {speed}\nlog 1\nkeys {keys} 100\n'))
            lifts.append(dict(level=level, keys=keys, speed=speed, y=[t['y'] for t in logged]))
    Path(out).write_text(json.dumps(dict(flights=flights, held=held, tapped=tapped, loads=loads, harm=harmed, lifts=lifts), separators=(',', ':')) + '\n')
    print(len(flights), 'shots of', sorted({len(f['path']) for f in flights}), 'ticks; held', held[:6], 'tapped', tapped[:6], 'loads', loads)
    for one in harmed + [{**l, 'y': l['y'][::8]} for l in lifts]:
        print(one)


if __name__ == '__main__':
    main(*sys.argv[1:])
