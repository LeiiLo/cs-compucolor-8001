#!/usr/bin/env python3
"""Record how the creatures of the Sand Zone go about, for tests/sandzone-a/enemies.cjs. See enemies.py.

Usage: dunes.py CSE2_DIR/game_english GAME_DIR OUT.json
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import enemies                       # noqa: E402

POLISH, BABY, SANDCROC, BEETLE = 44, 45, 47, 56
LEFT, RIGHT = 0, 2
RUNS = [
    # It lies in wait at a wall until he is level with it: he stands on a ledge, falls by, or comes from the side.
    *((BEETLE, tile, way, his, keys, hits) for tile, way, his, keys, hits in (
        ((4, 21), LEFT, (12, 21), [('-', 480)], ()), ((4, 18), LEFT, (10, 18), [('-', 480)], (120,)),
        ((11, 22), RIGHT, (12, 21), [('-', 30), ('l', 40), ('-', 410)], ()), ((14, 25), RIGHT, (10, 24), [('z', 40), ('-', 100), ('l', 40), ('-', 300)], ()), ((7, 31), LEFT, (12, 27), [('-', 60), ('l', 40), ('-', 380)], ()),
        ((13, 28), RIGHT, (12, 27), [('-', 60), ('l', 30), ('-', 390)], (150,)), ((16, 16), RIGHT, (10, 18), [('-', 20), ('z', 40), ('-', 280)], ()))),
    *((POLISH, tile, way, his, [('-', 640)], hits) for tile, way, his, hits in (
        ((70, 8), LEFT, (72, 4), ()), ((79, 10), LEFT, (74, 13), ()), ((88, 11), RIGHT, (83, 13), (200,)), ((97, 8), LEFT, (101, 13), ()),
        ((96, 9), RIGHT, (101, 13), ()), ((106, 7), LEFT, (101, 13), (100, 300)), ((144, 10), LEFT, (149, 12), ()), ((157, 11), LEFT, (158, 12), ()),
        ((175, 6), LEFT, (176, 12), ()), ((179, 9), LEFT, (176, 12), (50,)))),
    *((BABY, tile, LEFT, his, [('-', 480)], hits) for tile, his, hits in (
        ((79, 10), (74, 13), ()), ((88, 11), (83, 13), (100,)), ((144, 10), (149, 12), ()), ((106, 7), (101, 13), ()))),
    # Only who stands on the ground is bitten.
    *((SANDCROC, tile, LEFT, his, keys, hits) for tile, his, keys, hits in (
        ((78, 14), (80, 14), [('-', 480)], (100,)), ((87, 14), (89, 14), [('-', 640)], (60, 300)), ((96, 14), (98, 13), [('l', 60), ('-', 420)], (200,)),
        ((105, 14), (103, 12), [('r', 40), ('-', 100), ('l', 60), ('-', 280)], ()), ((143, 14), (145, 14), [('-', 480)], (120, 124)),
        ((198, 8), (199, 7), [('-', 480)], (90,)))),
]

if __name__ == '__main__':
    enemies.main(*sys.argv[1:4], 'Sand', RUNS)
