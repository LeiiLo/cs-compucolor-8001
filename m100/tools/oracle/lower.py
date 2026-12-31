#!/usr/bin/env python3
"""Record how the creatures of the Sand Zone's lower half go about, for tests/sandzone-b/enemies.cjs. See enemies.py.

Usage: lower.py CSE2_DIR/game_english GAME_DIR ENEMIES.json [COMBAT.json]
The second is what sand.py writes, for part B's rooms.
'also' has the ticks at which something else was told to happen: the crow lost its skull.
What enemies.py calls shots are the bones that Skullheads and Skeletons throw.
"""
import sys
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent), str(Path(__file__).resolve().parent.parent)]
import enemies                       # noqa: E402
import sand                          # noqa: E402
from sandzone import EVENTS_B        # noqa: E402

SKULLHEAD, BONE, CARRIED, SKULLSTEP, CROW, ARMADILLO, SKELETON, SHYDOG = 49, 50, 51, 54, 57, 134, 135, 126
LEFT, RIGHT = 0, 2
RUNS = [
    # It hops from wall to wall, and faster once it has been thrown off by its crow.
    *((SKULLHEAD, tile, way, his, [('-', 480)], hits) for tile, way, his, hits in (
        ((48, 18), LEFT, (53, 18), ()), ((52, 21), LEFT, (49, 23), (100,)), ((49, 27), RIGHT, (54, 27), (60, 200)), ((51, 27), LEFT, (48, 27), ()))),
    # A crow that carries one: it comes down on him and up again, and the skull throws bones.
    *((CARRIED, tile, LEFT, his, keys, hits) for tile, his, keys, hits in (
        ((64, 41), (62, 46), [('-', 640)], ()), ((73, 40), (78, 46), [('-', 200), ('l', 120), ('-', 320)], (300,)), ((77, 39), (71, 44), [('-', 640)], (90, 260)),
        ((84, 38), (90, 47), [('l', 60), ('-', 580)], ()), ((87, 44), (82, 47), [('-', 640)], (150,)))),
    # Once its skull is gone it comes for him. The skull is made to hop off, which it does as if somebody had killed the crow.
    *((CARRIED, tile, LEFT, his, keys, hits, {free: f'do {SKULLHEAD} 3 0 0'}) for tile, his, keys, hits, free in (
        ((64, 41), (62, 46), [('-', 640)], (), 40), ((73, 40), (78, 46), [('-', 200), ('l', 120), ('-', 320)], (300,), 100), ((84, 38), (90, 47), [('l', 60), ('-', 580)], (200, 240), 80))),
    # It rolls up and down the walls on its two feet.
    *((SKULLSTEP, tile, way, his, [('-', 480)], hits) for tile, way, his, hits in (
        ((113, 47), LEFT, (105, 46), ()), ((133, 40), LEFT, (139, 38), (120,)), ((135, 40), RIGHT, (139, 38), ()), ((141, 30), RIGHT, (147, 29), (80, 200)), ((153, 31), LEFT, (148, 35), ()))),
    # It circles until it is hit, and then it comes for him.
    *((CROW, tile, LEFT, his, keys, hits) for tile, his, keys, hits in (
        ((174, 36), (178, 39), [('-', 480)], ()), ((175, 38), (178, 39), [('-', 640)], (100,)), ((185, 37), (182, 47), [('-', 200), ('l', 60), ('-', 380)], (60,)),
        ((192, 37), (196, 45), [('-', 640)], (40, 300)))),
    *((ARMADILLO, tile, way, his, [('-', 480)], hits) for tile, way, his, hits in (
        ((110, 47), LEFT, (100, 46), ()), ((108, 47), RIGHT, (112, 46), (100,)), ((73, 47), LEFT, (78, 46), ()), ((103, 47), LEFT, (60, 38), ()))),
    # It leaps at him, or away from him when it is hit, and throws a bone from the highest point.
    *((SKELETON, tile, LEFT, his, keys, hits) for tile, his, keys, hits in (
        ((123, 46), (130, 46), [('-', 480)], ()), ((123, 46), (117, 43), [('-', 480)], (100, 140)), ((142, 35), (138, 35), [('-', 640)], (200,)), ((142, 35), (137, 36), [('r', 40), ('-', 440)], ()))),
    # A dog that is shy runs away as soon as he is within 32 pixels, and never stops again.
    *((SHYDOG, (119, 47), LEFT, his, keys, ()) for his, keys in (((114, 46), [('-', 40), ('r', 80), ('-', 160)]), ((122, 46), [('l', 100), ('-', 100)]), ((115, 46), [('-', 160)]))),
]

if __name__ == '__main__':
    enemies.BASUSHOT = BONE
    enemies.main(*sys.argv[1:4], 'Sand', RUNS)
    if sys.argv[4:]:
        sand.main(*sys.argv[1:3], sys.argv[4], EVENTS_B)
