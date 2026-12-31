#!/usr/bin/env python3
"""Record how the Undead Core, and Misery and Sue changed, fight, for tests/throne-c, and what settles in this part's room. See oracle.py and doctor.py.

Usage: undead.py CSE2_DIR/game_english GAME_DIR OUT_DIR
All three stand where the talk leaves them, and the fight begins as the script does it. Nobody shoots, but a run may take life from one of them at some moment ('has', 'boss').
Of each run is kept when each act of the three began, where they, two of the four small cores that fly about the Core, and the hero are every fourth tick, and of all that is
thrown when it came, where it was each fourth tick, and when it went. Places in original pixels.
"""
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent.parent), str(Path(__file__).resolve().parent)]
import combat                        # noqa: E402
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

MISERY, SUE, CORE, FACE = 283, 284, 1000, 1003
THROWN = {282: 6, 285: 22, 288: 10, 289: 9, 290: 12, 293: 12, 301: 6}           # and how far each goes in a tick at the most, in pixels
RUNS = {
    'core': [((9, 12), [('-', 2600)], 0), ((25, 12), [('-', 2600)], 0), ((17, 12), [('r', 60), ('l', 60)] * 18, 0),
             ((9, 12), [('-', 100), ('boss 211 640', 260), ('has 283 399', 700), ('has 284 499', 900)], 0),
             ((9, 12), [('has 283 399', 20), ('has 284 499', 700), ('boss 200 190', 1200), ('boss 500 1', 420)], 0)],
    'three': [((25, 12), [('z', 14), ('-', 50)] * 30, 0), ((15, 9), [('-', 300), ('has 283 970', 400), ('has 283 930', 600)], 0), ((15, 12), [('-', 300), ('has 284 940', 400), ('has 283 960', 600)], 0),
              ((13, 12), [('has 284 499', 900)], 0), ((13, 12), [('has 284 499', 900)], 32)],
}


def fight(oracle, stage, his, keys, equip):
    script = f"equip {equip}\nwarp {stage} 91 {his[0]} {his[1]}\nkeys - 1\nclear\nlife 9999\nkeys - 60\nboss 1 0\nnpc {MISERY} 30 13\nnpc {SUE} 23 13\nkeys - 60\ndo {MISERY} 10 0 0\ndo {SUE} 10 0 0\nboss 15 0\nkeys - 60\n"
    script += 'boss 20 0\nkeys - 50\ndo 283 20 0 0\ndo 284 20 0 0\nlog 1\n'
    ticks = run(oracle, script + ''.join((f'{what}\nkeys - {n}\n' if ' ' in what else f'keys {what} {n}\n') for what, n in keys))
    who = {MISERY: 'misery', SUE: 'sue', CORE: 'core', FACE: 'face', 1001: 'small', 1006: 'other'}
    ways, acts, came, about, him = {w: [] for w in who.values()}, {w: [] for w in who.values()}, [], [], []
    for i, t in enumerate(ticks):
        if not i % 4:
            him.append([t['x'] / 512, t['y'] / 512])
        for n in t['npcs']:
            name = who.get(n['type'])
            if not name:
                continue
            if not i % 4:
                ways[name].append([n['x'] / 512, n['y'] / 512])
            if not acts[name] or acts[name][-1][0] != n['act']:
                acts[name].append([n['act'], i])
        now = []
        for n in (n for n in t['npcs'] if n['type'] in THROWN):
            x, y = n['x'] / 512, n['y'] / 512
            near = [(abs(o['at'][0] - x) + abs(o['at'][1] - y), j) for j, o in enumerate(about) if o['type'] == n['type'] and o['d'] == n['d']]
            if near and min(near)[0] < THROWN[n['type']]:
                old = about.pop(min(near)[1])
            else:
                old = dict(type=n['type'], first=i, d=n['d'], way=[])
                came.append(old)
            old['at'] = x, y
            if not (i - old['first']) % 4:
                old['way'].append([x, y])
            old['ticks'] = i - old['first'] + 1
            now.append(old)
        about = now
    for one in came:
        one['end'] = one.pop('at')
    return dict(his=his, equip=equip, ticks=len(ticks), acts=acts, him=him, ways=ways, came=came)


def main(oracle, source, out):
    game = Game(source)
    ids = {s['file']: s for s in game.stages}
    clean = lambda v: round(v, 1) if isinstance(v, float) else [*map(clean, v)] if isinstance(v, (list, tuple)) else {k: clean(w) for k, w in v.items()} if isinstance(v, dict) else v
    for what in RUNS:
        with ThreadPoolExecutor(2) as pool:
            result = clean([*pool.map(lambda each: fight(oracle, ids['Ring3']['id'], *each), RUNS[what])])
        Path(out, what + '.json').write_text(json.dumps(result, separators=(',', ':')) + '\n')
        for r in result:
            for name in ('core', 'misery', 'sue'):
                print(what, r['his'], name, ' '.join(f'{a}@{i}' for a, i in r['acts'][name][:24]))
            print('   ', {k: sum(c['type'] == k for c in r['came']) for k in THROWN}, 'at once', max(sum(c['first'] <= i < c['first'] + c['ticks'] for c in r['came']) for i in range(0, r['ticks'], 4)))
    still = {s: combat.settled(oracle, game, ids[s], (MISERY, SUE, 257, 280, 281, 292)) for s in ('Ring3',)}
    Path(out, 'combat.json').write_text(json.dumps(dict(settled=still), separators=(',', ':')) + '\n')
    print(still)


if __name__ == '__main__':
    main(*sys.argv[1:])
