#!/usr/bin/env python3
"""Record the empty village's rooms, for tests/test_wall_a.py, or those of part B or C, for test_wall_b.py and test_wall_c.py, or those of the Plantation, the Last Cave or the Sanctuary.

Usage: wall.py CSE2_DIR/game_english GAME_DIR COMBAT.json [b|c|fields-a|fields-b|fields-c|lastcave-a|lastcave-b|sanctuary-a] see oracle.py and survey.py.
Where the rooms' things come to rest, as nest.py has it.
"""
import json
import sys
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent.parent), str(Path(__file__).resolve().parent)]
import combat                        # noqa: E402
from grass import lower              # noqa: E402
from lastcave import EVENTS_A as CAVE_A, EVENTS_B as CAVE_B     # noqa: E402
from outerwall import EVENTS_A, EVENTS_B, EVENTS_C     # noqa: E402
from plantation import EVENTS_A as FIELDS_A, EVENTS_B as FIELDS_B, EVENTS_C as FIELDS_C     # noqa: E402
from sanctuary import EVENTS_A as HELL_A                       # noqa: E402
from sand import later               # noqa: E402
from survey import Game              # noqa: E402

GOES_ABOUT = {'a': (60, 61, 64, 65, 69, 71, 74, 79, 80, 81, 278), 'b': (25, 114, 200, 203, 204, 205, 206, 208, 210), 'c': (46, 212, 213, 215, 217, 278, 347), 'fields-a': (72, 75, 220, 221, 222, 227, 228, 232, 235, 236, 274, 308), 'fields-b': (72, 75, 220, 221, 222, 232, 235, 274), 'fields-c': (72, 75, 220, 221, 222, 227, 228, 232, 235, 236, 274, 308, 313),
              'lastcave-a': (72, 231, 232, 241, 242, 243, 244, 245), 'lastcave-b': (46, 241, 242, 243, 244, 245, 276), 'sanctuary-a': (46, 253, 259, 294, 309, 320)}


def main(oracle, source, out, part='a'):
    game, events = Game(source), dict(a=EVENTS_A, b=EVENTS_B, c=EVENTS_C, **{'fields-a': FIELDS_A, 'fields-b': FIELDS_B, 'fields-c': FIELDS_C, 'lastcave-a': CAVE_A, 'lastcave-b': CAVE_B, 'sanctuary-a': HELL_A})[part]
    settled = {s['file']: combat.settled(oracle, game, s, GOES_ABOUT[part]) + [*lower(oracle, game, s), *later(oracle, game, s)] for s in game.stages if s['file'] in events}
    Path(out).write_text(json.dumps(dict(settled=settled), separators=(',', ':')) + '\n')


if __name__ == '__main__':
    main(*sys.argv[1:])
