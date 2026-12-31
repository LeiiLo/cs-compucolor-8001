#!/usr/bin/env python3
"""Record how the original's things move in the Sand Zone, for tests/sandzone-a. As grass.py does for chapter 3.

Usage: sand.py CSE2_DIR/game_english GAME_DIR OUT.json    see oracle.py and survey.py.
Settled: what the original moves, in pixels, from where the map's file puts it once it stands.
"""
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import combat                        # noqa: E402
from grass import lower              # noqa: E402
from sandzone import EVENTS_A        # noqa: E402
from survey import Game              # noqa: E402

POLISH, BABY, SANDCROC, BEETLE, SKULLHEAD, SKULLSTEP, CARRIED, CROW = 44, 45, 47, 56, 49, 54, 51, 57
ARMADILLO, SKELETON = 134, 135
CURLY = 117


def later(oracle, game, stage):
    """The same as lower for those that a flag brings, which are put there by hand, one after another."""
    for x, y, flag, _, kind, bits in game.entities(stage['file']):
        if kind == 0 and bits & 0x1000 and bits & 0x0800:
            log = combat.run(oracle, f"warp {stage['id']} 0 3 3\nkeys - 1\nclear\nnpc 0 {x} {y}\ndo 0 0 2 0\nkeys - 2\nlog 1\nkeys - 1\n")
            thing = next(n for n in log[0]['npcs'] if n['type'] == 0)
            yield [0, x, y, thing['x'] // 512 - 16 * x, thing['y'] // 512 - 16 * y]


def main(oracle, source, out, events=EVENTS_A):
    game = Game(source)
    rooms = [s for s in game.stages if s['file'] in events]
    moving = POLISH, BABY, SANDCROC, BEETLE, SKULLHEAD, SKULLSTEP, CARRIED, CROW, ARMADILLO, SKELETON
    result = dict(settled={s['file']: combat.settled(oracle, game, s, moving) + [*lower(oracle, game, s), *later(oracle, game, s)] for s in rooms})
    Path(out).write_text(json.dumps(result, separators=(',', ':')) + '\n')
    print(result)


if __name__ == '__main__':
    main(*sys.argv[1:])
