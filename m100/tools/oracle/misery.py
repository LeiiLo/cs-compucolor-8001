#!/usr/bin/env python3
"""Record how Misery fights and how a guard goes about, for tests/throne-a, and what settles in this part's rooms. See oracle.py.

Usage: misery.py CSE2_DIR/game_english GAME_DIR OUT_DIR
She is put where she sits and the fight begun as the script does it, with nobody shooting. Of each run is kept when each act of hers began, where he and she are
every fourth tick, and of all that comes from her when it came, and where it went, every fourth tick, too. Places in original pixels.
"""
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent.parent), str(Path(__file__).resolve().parent)]
import combat                        # noqa: E402
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

MISERY, GUARD = 247, 268
HERS = {248: 12, 249: 8, 250: 8, 251: 20, 252: 12, 279: 20}          # and how far each goes in a tick at the most, in pixels
RUNS = {
    # Where he stands, what he does, and the life she has.
    'misery': [((25, 9), [('-', 1500)], 500), ((30, 9), [('-', 1500)], 500), ((10, 11), [('-', 1500)], 500), ((36, 9), [('-', 1500)], 500), ((22, 9), [('r', 60), ('l', 60)] * 12, 500),
               ((26, 9), [('z', 14), ('-', 50)] * 23, 500), ((25, 9), [('-', 1500)], 300), ((30, 9), [('-', 1500)], 150), ((22, 9), [('r', 60), ('l', 60)] * 12, 150)],
    'guard': [((90, 68), [('-', 900)], None), ((104, 68), [('-', 900)], None), ((94, 68), [('r', 30), ('-', 60), ('l', 30), ('-', 60)] * 5, None), ((100, 68), [('z', 14), ('-', 50)] * 14, None)],
}


def fight(oracle, stage, what, his, keys, life):
    kind, at, begins = (MISERY, (28, 6), f'do {MISERY} 20 0 0\nkeys - 60\nhas {MISERY} {life}\ndo {MISERY} 100 0 0\n') if what == 'misery' else (GUARD, (98, 67), '')
    hers = HERS if what == 'misery' else {11: 12}
    script = f"arms 2 0\nwarp {stage} 0 {his[0]} {his[1]}\nkeys - 1\nclear\nlife 9999\nkeys - 60\nnpc {kind} {at[0]} {at[1]}\nkeys - 1\n{begins}log 1\n"
    ticks = run(oracle, script + ''.join(f'keys {held} {count}\n' for held, count in keys))
    him, it, acts, came, about = [], [], [], [], []
    for i, t in enumerate(ticks):
        me = next(n for n in t['npcs'] if n['type'] == kind)
        if not i % 4:
            him.append([t['x'] / 512, t['y'] / 512])
            it.append([me['x'] / 512, me['y'] / 512])
        if not acts or acts[-1][0] != me['act']:
            acts.append([me['act'], i])
        now = []
        for n in (n for n in t['npcs'] if n['type'] in hers):
            x, y = n['x'] / 512, n['y'] / 512
            near = [(abs(o['at'][0] - x) + abs(o['at'][1] - y), j) for j, o in enumerate(about) if o['type'] == n['type']]
            if near and min(near)[0] < hers[n['type']]:
                old = about.pop(min(near)[1])
            else:
                old = dict(type=n['type'], first=i, way=[], acts=[])
                came.append(old)
            old['at'] = x, y
            if not (i - old['first']) % 4:
                old['way'].append([x, y])
            if not old['acts'] or old['acts'][-1][0] != n['act']:
                old['acts'].append([n['act'], i - old['first']])
            old['ticks'] = i - old['first'] + 1
            now.append(old)
        about = now
    for one in came:
        one['end'] = one.pop('at')
    return dict(his=his, life=life, ticks=len(ticks), acts=acts, him=him, it=it, came=came)


def main(oracle, source, out):
    game = Game(source)
    ids = {s['file']: s for s in game.stages}
    clean = lambda v: round(v, 1) if isinstance(v, float) else [*map(clean, v)] if isinstance(v, (list, tuple)) else {k: clean(w) for k, w in v.items()} if isinstance(v, dict) else v
    for what, stage in ('misery', 'Ring1'), ('guard', 'Blcny1'):
        with ThreadPoolExecutor(4) as pool:
            result = clean([*pool.map(lambda each: fight(oracle, ids[stage]['id'], what, *each), RUNS[what])])
        Path(out, what + '.json').write_text(json.dumps(result, separators=(',', ':')) + '\n')
        for r in result:
            print(r['his'], r['life'], r['acts'][:24])
            print('   ', [(c['type'], c['first'], c['ticks']) for c in r['came']][:20])
    still = {s: combat.settled(oracle, game, ids[s], (MISERY, GUARD, 253, 115, 86, 87, 29, 292, 254)) for s in ('Blcny1', 'Prefa1', 'Ring1')}
    Path(out, 'combat.json').write_text(json.dumps(dict(settled=still), separators=(',', ':')) + '\n')
    print(still)


if __name__ == '__main__':
    main(*sys.argv[1:])
