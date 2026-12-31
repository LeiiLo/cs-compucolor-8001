#!/usr/bin/env python3
"""Record how Ma Pignon fights, for tests/fields-c/pignon.cjs. See oracle.py.

Usage: pignon.py CSE2_DIR/game_english GAME_DIR OUT.json
He is put where the script has him begin, with nobody shooting. Of each run is kept: every act with the tick when it began and how long it took,
how high and how far he went in it; and of what he shakes down when and where each came, when it reached the ground, and when it was gone.
Places in original pixels.
"""
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent.parent), str(Path(__file__).resolve().parent)]
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

PIGNON, ROCK, SMALL = 313, 314, 315
RUNS = [((x, 10), keys) for x, keys in ((6, [('-', 2400)]), (10, [('-', 2400)]), (14, [('-', 2400)]), (7, [('r', 40), ('l', 40)] * 30), (13, [('l', 25), ('-', 25), ('r', 25), ('-', 25)] * 24),
                                         (8, [('z', 12), ('-', 60)] * 33))]


def fight(oracle, stage, his, keys):
    script = f"arms 2 0\nwarp {stage} 0 {his[0]} {his[1]}\nkeys - 1\nclear\nlife 9999\nkeys - 60\nnpc {PIGNON} 12 9\ndo {PIGNON} 100 0 0\nlog 1\n"
    ticks = run(oracle, script + ''.join(f'keys {held} {count}\n' for held, count in keys))
    acts, falls, falling, hurt = [], [], [], []
    for i, t in enumerate(ticks):
        me = next(n for n in t['npcs'] if n['type'] == PIGNON)
        x, y = me['x'] / 512, me['y'] / 512
        if not acts or acts[-1]['act'] != me['act']:
            acts.append(dict(act=me['act'], first=i, ticks=0, x=[x, x], y=[y, y], he=t['x'] / 512))
        one = acts[-1]
        one['ticks'] += 1
        one['x'], one['y'] = [min(one['x'][0], x), max(one['x'][1], x)], [min(one['y'][0], y), max(one['y'][1], y)]
        now = []
        for n in (n for n in t['npcs'] if n['type'] in (ROCK, SMALL)):
            old = next((f for f in falling if f['type'] == n['type'] and abs(f['at'][0] - n['x'] / 512) < 6 and abs(f['at'][1] - n['y'] / 512) < 8), None)
            if old:
                falling.remove(old)
            else:
                old = dict(type=n['type'], first=i, column=n['x'] / 512 / 16, acts=[], top=999)
                falls.append(old)
            old['at'], old['last'] = [n['x'] / 512, n['y'] / 512], i
            if old['acts'][-1:] != [n['act']] and len(old['acts']) < 12:
                old['acts'].append(n['act'])
                old.setdefault('when', []).append(i - old['first'])
            if len(old['acts']) > 1:
                old['top'] = min(old['top'], n['y'] / 512)
            now.append(old)
        falling = now
        if i and t['life'] < ticks[i - 1]['life']:
            hurt.append([i, ticks[i - 1]['life'] - t['life'], me['act']])
    for f in falls:
        f.pop('at')
    return dict(his=his, ticks=len(ticks), acts=acts, falls=falls, hurt=hurt)


def main(oracle, source, out):
    stage = next(s['id'] for s in Game(source).stages if s['file'] == 'Mapi')
    with ThreadPoolExecutor(4) as pool:
        result = [*pool.map(lambda each: fight(oracle, stage, *each), RUNS)]
    clean = lambda v: round(v, 1) if isinstance(v, float) else [*map(clean, v)] if isinstance(v, (list, tuple)) else {k: clean(w) for k, w in v.items()} if isinstance(v, dict) else v
    Path(out).write_text(json.dumps(clean(result), separators=(',', ':')) + '\n')
    for r in clean(result):
        print(r['his'], r['ticks'], 'hurt', r['hurt'][:8], len(r['falls']), 'fall')
        print('  ', [(a['act'], a['ticks']) for a in r['acts'][:70]])


if __name__ == '__main__':
    main(*sys.argv[1:])
