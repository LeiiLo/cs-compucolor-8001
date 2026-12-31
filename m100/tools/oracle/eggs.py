#!/usr/bin/env python3
"""Record how the original's things move in chapter 2, for tests/corridor. As combat.py does for chapter 1.

Usage: eggs.py CSE2_DIR/game_english GAME_DIR OUT.json    see oracle.py and survey.py.
Settled: what the original moves, in pixels, from where the map's file puts it once it stands.
"""
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import combat                        # noqa: E402
from corridor import EVENTS          # noqa: E402
from survey import Game              # noqa: E402

BEHEMOTH, CRITTER, BEETLE, BASIL, FOLLOWER, BASU = 2, 5, 6, 7, 8, 58
IGOR = 83                                        # he stands half a tile lower: see ActIgor


def main(oracle, source, out):
    game = Game(source)
    rooms = [s for s in game.stages if s['file'] in EVENTS and s['file'] != 'Shelt']
    moving = BEHEMOTH, CRITTER, BEETLE, BASIL, FOLLOWER, BASU
    result = dict(settled={s['file']: combat.settled(oracle, game, s, moving) for s in rooms})
    Path(out).write_text(json.dumps(result, separators=(',', ':')) + '\n')
    print({k: len(v) for k, v in result.items()})


if __name__ == '__main__':
    main(*sys.argv[1:])
