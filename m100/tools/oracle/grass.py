#!/usr/bin/env python3
"""Record how the original's things move in the three parts of chapter 3, for tests/grasstown, tests/grasstown-b and
tests/grasstown-c. As eggs.py does for chapter 2.

Usage: grass.py CSE2_DIR/game_english GAME_DIR OUT.json [B|C]    see oracle.py and survey.py.
Settled: what the original moves, in pixels, from where the map's file puts it once it stands.
"""
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import combat                        # noqa: E402
from grasstown import EVENTS_A, EVENTS_B, EVENTS_C # noqa: E402
from survey import Game              # noqa: E402

POWER_CRITTER, BAT, HANGING_BAT, FLYING_CRITTER, QUEEN, JELLY, FROG = 24, 26, 31, 28, 94, 95, 104
SMOKES = 219                                     # makes smoke that would be counted


def lower(oracle, game, stage):
    """The things that nobody sees and that look right, and how far below their place in the file they stand."""
    log = combat.run(oracle, f"warp {stage['id']} 0 3 3\nkeys - 1\nlog 1\nkeys - 1\n")
    there = {(n['x'] // 512, n['y'] // 512) for n in log[0]['npcs'] if n['type'] == 0}
    for x, y, flag, _, kind, bits in game.entities(stage['file']):
        if kind == 0 and bits & 0x1000 and not bits & 0x0800:                               # none that appears later
            yield next([0, x, y, 0, down] for down in (0, 16) if (16 * x, 16 * y + down) in there)


def main(oracle, source, out, part='A'):
    game = Game(source)
    rooms = [s for s in game.stages if s['file'] in dict(A=EVENTS_A, B=EVENTS_B, C=EVENTS_C)[part]]
    moving = POWER_CRITTER, BAT, HANGING_BAT, FLYING_CRITTER, QUEEN, JELLY, FROG, SMOKES
    result = dict(settled={s['file']: combat.settled(oracle, game, s, moving) + (list(lower(oracle, game, s)) if part == 'C' else []) for s in rooms})
    Path(out).write_text(json.dumps(result, separators=(',', ':')) + '\n')
    print({k: len(v) for k, v in result.items()})


if __name__ == '__main__':
    main(*sys.argv[1:])
