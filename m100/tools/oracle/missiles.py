#!/usr/bin/env python3
"""Record how the original's missiles fly and burst, for tests/corridor/missiles.cjs.

Usage: missiles.py CSE2_DIR/game_english GAME_DIR OUT.json    see oracle.py and survey.py.
Flights: level, way (0 left, 1 up, 2 right, 3 down), his place, and for each missile where it is
every 16 ticks, which are 5 of our frames, how many ticks it flies, and where it bursts if it does.
Harm: what one shot takes from a thing that stands still. Places are 1/512 of a pixel.
"""
import json
import random
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

TILE, SHOTS, KEEP = 0x2000, 14, 16
OPEN = (0, 1, 0x40, 0x60)
MISSILE, BLAST = 12, 15              # and the level
LASTS = {1: 50, 2: 70, 3: 90}        # ticks
STILL = 152                          # a thing with 40 life that stays where it is, 10 pixels by 16


def flights(oracle, game, level):
    chance = random.Random(level)
    for name in 'Eggs', 'EggR', 'Cthu', 'Egg1':
        stage = next(s for s in game.stages if s['file'] == name)
        w, h, tiles = game.map(name)
        table = game.read(f"data/stage/{stage['tileset']}.pxa")
        clear = [(x, y) for y in range(2, h - 2) for x in range(2, min(w, 120) - 2)
                 if all(table[tiles[(y + j) * w + x + i]] in OPEN for i in (0, 1) for j in (0, 1))]
        for i in range(SHOTS):
            way = i % 4
            x, y = (at * TILE + chance.randrange(-0x700, 0x700) for at in chance.choice(clear))
            logged = run(oracle, f"arms 5 10\nlevel {level}\nwarp {stage['id']} 0 {w // 2} {h // 2}\nkeys - 2\nclear\nput {x} {y} 0 0\n"
                         f"keys {'lr'[way == 2]} 1\nput {x} {y} 0 0\nlog 1\nkeys {['xl', 'xu', 'xr', 'xd'][way]} 1\nkeys - 110\n")
            his = [logged[0]['x'], logged[0]['y']]
            missiles, blasts = {}, set()
            for t in logged:
                fresh = [s for s in t['shots'] if s['type'] == BLAST + level and (s['i'], s['x'], s['y']) not in blasts]
                blasts = {(s['i'], s['x'], s['y']) for s in t['shots'] if s['type'] == BLAST + level}
                now = {s['i']: s for s in t['shots'] if s['type'] == MISSILE + level}
                for i, s in now.items():
                    m = missiles.setdefault(i, dict(path=[], ticks=0, burst=None))
                    m['ticks'], m['at'] = s['c'], (s['x'], s['y'])
                    if (s['c'] - 1) % KEEP == 0:
                        m['path'].append(m['at'])
                for s in fresh:                      # each belongs to the nearest that has just gone, if it ever flew
                    m = min((m for i, m in missiles.items() if i not in now and not m['burst'] and m['ticks'] < LASTS[level]),
                            key=lambda m: abs(m['at'][0] - s['x']) + abs(m['at'][1] - s['y']),
                            default=None) or missiles.setdefault(-1 - s['i'], dict(path=[], ticks=0))
                    m['burst'] = s['x'], s['y']
            missiles = [{k: m[k] for k in ('path', 'ticks', 'burst')} for m in missiles.values()]
            # Only a star block makes an end without a burst.
            assert name == 'Cthu' or all((m['burst'] is None) == (m['ticks'] == LASTS[level]) for m in missiles), (name, way, his, missiles)
            yield dict(stage=name, level=level, way=way, his=his, missiles=missiles)


def harm(oracle, game, one):
    """What a shot to the right takes from a thing so many tiles off that has a wall behind it."""
    level, along, down = one
    stage = next(s for s in game.stages if s['file'] == 'EggR')
    x, y = 18 - along, 12 - down
    logged = run(oracle, f"arms 5 10\nlevel {level}\nwarp {stage['id']} 0 14 12\nkeys - 2\nclear\nnpc {STILL} {x} {y}\nkeys - 60\nput {13 * TILE} {12 * TILE} 0 0\n"
                 "log 1\nkeys xr 1\nkeys - 110\n")
    life = [next(n['life'] for n in t['npcs'] if n['type'] == STILL) for t in logged]
    times = [i for i, (a, b) in enumerate(zip(life, life[1:])) if a != b]
    return dict(level=level, tile=[x, y], harm=life[0] - life[-1], ticks=times[-1] - times[0] + 1 if times else 0)


def main(oracle, source, out):
    game = Game(source)
    with ThreadPoolExecutor(4) as pool:
        harmed = pool.map(lambda one: harm(oracle, game, one), [(level, along, down) for level in (1, 2, 3) for down in range(3) for along in range(4)])
        flown = [f for one in pool.map(lambda level: list(flights(oracle, game, level)), (1, 2, 3)) for f in one]
        harmed = list(harmed)
    Path(out).write_text(json.dumps(dict(flights=flown, harm=harmed), separators=(',', ':')) + '\n')
    print(len(flown), 'shots')
    for one in harmed:
        print(one)


if __name__ == '__main__':
    main(*sys.argv[1:])
