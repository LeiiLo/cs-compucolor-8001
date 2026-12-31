#!/usr/bin/env python3
"""Record how rock falls on the Balcony, for tests/throne-d, and what settles in this part's rooms. See oracle.py and undead.py.

Usage: fall.py CSE2_DIR/game_english GAME_DIR OUT_DIR
He stands, or runs to the left and jumps, with the thing about that lets the blocks come. Of each block is kept when it came, whether it is small, how far from him that was, where it met the floor,
and of the first eight its height each fourth tick; of him his place each fourth tick and what he had lost by then. Places in original pixels.
"""
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent.parent), str(Path(__file__).resolve().parent)]
import combat                        # noqa: E402
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

BLOCK, LETS = 279, 294
STANDS, RUNS = [('-', 3000)], [('l', 30), ('lz', 20)] * 14
WAYS = [((79, 73), STANDS, 0), ((79, 73), STANDS, 32), ((30, 73), STANDS, 0), ((105, 60), STANDS, 0), ((78, 73), RUNS, 0), ((78, 73), RUNS, 32)]


def falls(oracle, stage, his, keys, equip):
    ticks = run(oracle, f'equip {equip}\nwarp {stage} 0 {his[0]} {his[1]}\nkeys - 1\nclear\nlife 9999\nkeys - 60\nnpc {LETS} 10 30\nlog 1\n' + ''.join(f'keys {what} {n}\n' for what, n in keys))
    came, about = [], []
    for i, t in enumerate(ticks):
        now = []
        for n in (n for n in t['npcs'] if n['type'] == BLOCK):
            x, y = n['x'] / 512, n['y'] / 512
            old = next((o for o in about if o['x'] == x and o['d'] == n['d'] and abs(o['y'] - y) < 40), None)
            if old:
                about.remove(old)
            else:
                old = dict(first=i, d=n['d'], x=x, dx=x - t['x'] / 512, dy=y - t['y'] / 512, floor=None, way=[])
                came.append(old)
            if n['act'] == 110 and old['floor'] is None:
                old['floor'], old['met'] = y, i - old['first']
            if not (i - old['first']) % 4:
                old['way'].append(y)
            old['y'], old['ticks'] = y, i - old['first'] + 1
            now.append(old)
        about = now
    for one in came[8:]:                 # their way is the same
        del one['way']
    for one in came:
        del one['y']
    return dict(his=his, equip=equip, ticks=len(ticks), him=[[t['x'] / 512, t['y'] / 512, t.get('life', 0)] for t in (ticks[::4] if 'l' in keys[0][0] else ticks[::200])], came=came)


def main(oracle, source, out):
    game = Game(source)
    ids = {s['file']: s for s in game.stages}
    clean = lambda v: round(v, 1) if isinstance(v, float) else [*map(clean, v)] if isinstance(v, (list, tuple)) else {k: clean(w) for k, w in v.items()} if isinstance(v, dict) else v
    with ThreadPoolExecutor(2) as pool:
        result = clean([*pool.map(lambda each: falls(oracle, ids['Blcny2']['id'], *each), WAYS)])
    Path(out).mkdir(exist_ok=True)
    Path(out, 'rock.json').write_text(json.dumps(result, separators=(',', ':')) + '\n')
    for r in result:
        gaps = [b['first'] - a['first'] for a, b in zip(r['came'], r['came'][1:])]
        print(r['his'], r['equip'], len(r['came']), 'blocks, every', min(gaps, default=0), max(gaps, default=0), 'small', sum(c['d'] == 2 for c in r['came']), 'across', min(c['dx'] for c in r['came']),
              max(c['dx'] for c in r['came']), 'above', {c['dy'] for c in r['came'][:5]}, 'him', r['him'][0], r['him'][-1])
    still = {s: combat.settled(oracle, game, ids[s], (254, 295, 296, 279, 294, 150, 212, 46)) for s in ('Blcny2', 'Prefa2', 'Ring1', 'Ring2', 'Ring3', 'Fall')}
    Path(out, 'combat.json').write_text(json.dumps(dict(settled=still), separators=(',', ':')) + '\n')
    print(still)


if __name__ == '__main__':
    main(*sys.argv[1:])
