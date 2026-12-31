#!/usr/bin/env python3
"""Record how the original's fireballs fly and bounce, for tests/grasstown/fire.cjs.

Usage: fire.py CSE2_DIR/game_english GAME_DIR OUT.json    see oracle.py and survey.py.
Flights: room, level, way (0 left, 1 up, 2 right, 3 down), he: his place and his speed across, path: where the ball is
every 16 ticks, which are 5 of our frames, and every tick for the first of each kind, ticks: how long it flies.
Harm: what one takes from a thing that stands in its way. Nets: how far a star and a missile get beyond one.
Places are 1/512 of a pixel.
"""
import json
import random
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

TILE, KEEP, LASTS = 0x2000, 16, 100
SHOTS = {'Weed': 72, 'Santa': 8, 'Chako': 8, 'Mimi': 12}
EAST = 124                          # of Grasstown the first tape has a little more than this
OPEN = (0, 1, 0x40, 0x60)
BALL = 6                             # and the level
STILL = 152                          # a thing with 40 life that stays where it is, 10 pixels by 16


def ball(logged, level):
    """The path of the one ball, a place a tick."""
    return [(s['x'], s['y']) for t in logged for s in t['shots'][:1] if s['type'] == BALL + level]


def flights(oracle, game, level):
    chance = random.Random(level)
    for name, shots in SHOTS.items():
        stage = next(s for s in game.stages if s['file'] == name)
        w, h, tiles = game.map(name)
        table = game.read(f"data/stage/{stage['tileset']}.pxa")
        clear = [(x, y) for y in range(2, h - 2) for x in range(2, min(w, EAST) - 2)
                 if all(table[tiles[(y + j) * w + x + i]] in OPEN for i in (0, 1) for j in (0, 1))]
        for i in range(shots):
            way = i % 4
            x, y = (at * TILE + chance.randrange(-0x700, 0x700) for at in chance.choice(clear))
            speed = chance.choice([-0x300, -0x120, 0, 0x120, 0x300]) if way % 2 else 0
            looks = 'lr'[way == 2 or way % 2 and chance.random() < 0.5]
            logged = run(oracle, f"arms 3 0\nlevel {level}\nwarp {stage['id']} 0 {w // 2} {h // 2}\nkeys - 2\nclear\nput {x} {y} 0 0\n"
                         f"keys {looks} 1\nput {x} {y} {speed} 0\nlog 1\nkeys {['xl', 'xu', 'xr', 'xd'][way]} 1\nkeys - 110\n")
            path = ball(logged, level)
            if path:
                yield dict(stage=name, level=level, way=way, looks=looks, he=[logged[0][k] for k in ('x', 'y', 'xm')], path=path[::KEEP], ticks=len(path))


def harm(oracle, game, one):
    """What a ball to the right takes from a thing so many tiles off, and whether it goes on."""
    level, along = one
    logged = run(oracle, f"arms 3 0\nlevel {level}\nwarp 6 0 24 14\nkeys - 2\nclear\nnpc {STILL} {24 + along} 14\nkeys - 60\nput {24 * TILE} {14 * TILE} 0 0\n"
                 "log 1\nkeys xr 1\nkeys - 110\n")
    life = [next(n['life'] for n in t['npcs'] if n['type'] == STILL) for t in logged]
    return dict(level=level, along=along, harm=life[0] - life[-1], ticks=len(ball(logged, level)))


def past_net(oracle, arms):
    """How far right of the net at column 21 a shot gets, in tiles."""
    logged = run(oracle, f"arms {arms}\nwarp 6 0 18 12\nkeys - 60\nclear\nkeys r 2\nkeys - 20\nlog 1\nkeys xr 1\nkeys - 60\n")
    return max(s['x'] for t in logged for s in t['shots']) / TILE - 21


def main(oracle, source, out):
    game = Game(source)
    with ThreadPoolExecutor(4) as pool:
        harmed = pool.map(lambda one: harm(oracle, game, one), [(level, along) for level in (1, 2, 3) for along in (1, 2, 4)])
        flown = [f for one in pool.map(lambda level: list(flights(oracle, game, level)), (1, 2, 3)) for f in one]
        harmed = list(harmed)
    nets = dict(star=past_net(oracle, '2 0'), missile=past_net(oracle, '5 10'), ball=past_net(oracle, '3 0'))
    Path(out).write_text(json.dumps(dict(flights=flown, harm=harmed, nets=nets), separators=(',', ':')) + '\n')
    print(len(flown), 'balls,', sum(f['ticks'] < LASTS for f in flown), 'gone sooner,', nets)
    for one in harmed:
        print(one)


if __name__ == '__main__':
    main(*sys.argv[1:])
