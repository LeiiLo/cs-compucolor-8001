#!/usr/bin/env python3
"""Record how the creatures of Grasstown go about, for tests/grasstown/enemies.cjs. See enemies.py.

Usage: weeds.py CSE2_DIR/game_english GAME_DIR OUT.json
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import enemies                       # noqa: E402

POWER, BAT, FLYING, HANGING, QUEEN, JELLY = 24, 26, 28, 31, 94, 95
LEFT, RIGHT = 0, 2
RUNS = [
    *((FLYING, tile, way, his, [('-', 480)], hits) for tile, way, his, hits in (
        ((39, 10), LEFT, (35, 10), ()), ((49, 13), LEFT, (54, 12), (60, 250)), ((65, 12), RIGHT, (70, 14), (20,)),
        ((88, 15), LEFT, (84, 16), ()), ((30, 13), LEFT, (23, 13), (300,)))),
    (FLYING, (91, 14), LEFT, (98, 13), [('l', 100), ('-', 380)], ()),
    *((POWER, tile, way, his, [('-', 480)], hits) for tile, way, his, hits in (
        ((41, 10), LEFT, (37, 10), ()), ((59, 12), LEFT, (54, 13), (90,)), ((66, 13), RIGHT, (71, 14), ()),
        ((68, 14), RIGHT, (61, 12), (30, 200)))),
    *((QUEEN, (54, 2), LEFT, his, [('-', 640)], hits) for his, hits in (
        ((55, 7), (30,)), ((53, 7), (30, 200, 240, 400)), ((55, 7), (10, 30, 50, 70, 90)))),
    *((HANGING, tile, LEFT, his, keys, hits) for tile, his, keys, hits in (
        ((118, 12), (120, 17), [('l', 60), ('-', 400)], ()), ((120, 14), (118, 17), [('r', 34), ('l', 50), ('-', 400)], (300,)),
        ((119, 12), (120, 17), [('-', 80), ('l', 16), ('-', 400)], (40, 160)))),
    *((BAT, tile, LEFT, his, [('-', 960)], hits) for tile, his, hits in (
        ((53, 11), (47, 12), ()), ((82, 15), (87, 15), (200,)), ((96, 10), (96, 13), ()), ((135, 10), (135, 12), ()),
        ((97, 12), (92, 14), ()))),
    *((JELLY, tile, way, his, [('-', 960)], hits) for tile, way, his, hits in (
        ((51, 6), LEFT, (47, 12), ()), ((53, 7), RIGHT, (47, 12), ()), ((58, 8), RIGHT, (52, 12), (200, 230)),
        ((63, 10), LEFT, (57, 12), ()), ((67, 12), RIGHT, (72, 14), ()), ((111, 15), RIGHT, (107, 14), ()))),
]

if __name__ == '__main__':
    enemies.main(*sys.argv[1:4], 'Weed', RUNS)
