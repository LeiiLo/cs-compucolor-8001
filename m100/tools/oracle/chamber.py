#!/usr/bin/env python3
"""Record the press of the Execution Chamber and the Ravil of the hut, for tests/grasstown-b/rooms.cjs.

Usage: chamber.py CSE2_DIR/game_english GAME_DIR OUT.json    see oracle.py and survey.py.
Places are in 1/32 of an original pixel, as ours, and one of every frame of ours. ravil: runs in which he stands still, or walks
to and fro: where he is, where the Ravil is and its act, and what it cost him. press: how it falls, from its beginning in the air
to its rest; what is left of 200 life if he is below it; where he comes to stand on it; and how close to it he can walk, from
the left and from the right.
"""
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

PRESS, RAVIL, FRAME = 114, 115, 3.2


def one(t, kind):
    return next((n for n in t['npcs'] if n['type'] == kind), None)


def every_frame(ticks):
    return [ticks[int(i * FRAME)] for i in range(int((len(ticks) - 1) / FRAME) + 1)]


def main(oracle, source, out):
    room = {s['file']: s['id'] for s in Game(source).stages}

    def ravil(column, his, keys):
        ticks = run(oracle, f"warp {room['WeedB']} 0 {his} 9\nkeys - 1\nclear\nkeys - 40\nlife 999\nnpc {RAVIL} {column} 9\nlog 1\n{keys}")
        return [(t['x'] >> 4, t['y'] >> 4, one(t, RAVIL)['x'] >> 4, one(t, RAVIL)['y'] >> 4, one(t, RAVIL)['act'], 999 - t['life']) for t in every_frame(ticks)]

    # It falls in the hut, where there is more room above.
    def press(his, row, keys, where='WeedD'):
        return run(oracle, f"warp {room[where]} 0 {his} 9\nkeys - 1\nclear\nkeys - 40\nlife 200\nnpc {PRESS} 10 {row}\nlog 1\n{keys}")

    falls = every_frame(press(9, 6, 'keys - 100\n', 'WeedB'))
    under = press(10, 6, 'keys - 100\n', 'WeedB')
    lies = one(under[-1], PRESS)
    onto = press(9, 8, 'keys - 60\nkeys z 14\nkeys zr 18\nkeys - 60\n')
    sides = [press(his, 8, f'keys - 60\nkeys {way} 60\n')[-1]['x'] - lies['x'] >> 4 for his, way in ((9, 'r'), (11, 'l'))]
    found = dict(
        ravil=[ravil(12, 7, 'keys - 300\n'), ravil(7, 12, 'keys - 300\n'), ravil(10, 6, 'keys r 60\nkeys l 60\nkeys r 30\nkeys - 100\nkeys l 80\n')],
        press=dict(falls=[one(t, PRESS)['y'] >> 4 for t in falls], lies=lies['y'] >> 4, below=under[-1]['life'],
                   on=(onto[-1]['x'] - lies['x'] >> 4, onto[-1]['y'] - lies['y'] >> 4), sides=sides))
    Path(out).write_text(json.dumps(found, separators=(',', ':')) + '\n')
    print(found['press'], [(len(r), r[-1][5], sorted({f[4] for f in r})) for r in found['ravil']])


if __name__ == '__main__':
    main(*sys.argv[1:])
