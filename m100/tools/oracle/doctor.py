#!/usr/bin/env python3
"""Record how the Doctor fights in both his shapes, for tests/throne-b, and what settles in this part's room. See oracle.py and misery.py.

Usage: doctor.py CSE2_DIR/game_english GAME_DIR OUT_DIR
He is put where he comes in and the fight begun as the script does it. Nobody shoots, but a run may take life from him at some moment ('hit'). Of each run is kept when each
act of his began, where he, the crystal and the hero are every fourth tick, and of the waves, balls and bats when they came and where they went. Places in original pixels.
"""
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent.parent), str(Path(__file__).resolve().parent)]
import combat                        # noqa: E402
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

DOCTOR, SWOLLEN, CRYSTAL = 263, 267, 257
HIS = {264: 24, 266: 5, 269: 6}                                      # and how far each goes in a tick at the most, in pixels
RUNS = {
    'doctor': [((24, 9), [('-', 2400)]), ((32, 9), [('-', 1600)]), ((8, 11), [('-', 1200)]), ((22, 9), [('r', 60), ('l', 60)] * 12), ((25, 9), [('z', 14), ('-', 50)] * 20),
               ((24, 9), [('-', 100), ('hit', 25), ('-', 70), ('hit', 80), ('-', 700)])],
    'swollen': [((24, 9), [('-', 2400)]), ((34, 9), [('-', 2000)]), ((8, 11), [('-', 1600)]), ((22, 9), [('r', 60), ('l', 60)] * 16), ((25, 9), [('z', 14), ('-', 50)] * 30),
                ((26, 9), [('-', 115), ('hit', 25), ('-', 400)]), ((24, 9), [('-', 400), ('end', 500), ('-', 200), ('end', 510), ('-', 420)])],
}


def fight(oracle, stage, what, his, keys):
    kind = SWOLLEN if what == 'swollen' else DOCTOR
    script = f"arms 2 0\nwarp {stage} 0 {his[0]} {his[1]}\nkeys - 1\nclear\nlife 9999\nkeys - 60\nnpc {DOCTOR} 28 9\nnpc {CRYSTAL} 27 8\nkeys - 1\ndo {DOCTOR} 2 0 0\n"
    if kind == SWOLLEN:
        script += f"keys - 80\ndo {DOCTOR} 500 0 0\nkeys - 40\nclear\nnpc {SWOLLEN} 28 7\nkeys - 100\ndo {SWOLLEN} 7 0 0\n"
    ticks = run(oracle, script + 'log 1\n' + ''.join({'hit': f'has {kind} {300 - n}\n', 'end': f'do {kind} {n} 0 0\n'}.get(held, f'keys {held} {n}\n') for held, n in keys))
    him, it, stone, acts, came, about, hurt = [], [], [], [], [], [], []
    for i, t in enumerate(ticks):
        me = next((n for n in t['npcs'] if n['type'] == kind), None)
        if not me:
            break
        if not i % 4:
            him.append([t['x'] / 512, t['y'] / 512])
            it.append([me['x'] / 512, me['y'] / 512])
            stone += [[n['x'] / 512, n['y'] / 512] for n in t['npcs'] if n['type'] == CRYSTAL]
        if not acts or acts[-1][0] != me['act']:
            acts.append([me['act'], i])
        now = []
        for n in (n for n in t['npcs'] if n['type'] in HIS):
            x, y = n['x'] / 512, n['y'] / 512
            near = [(abs(o['at'][0] - x) + abs(o['at'][1] - y), j) for j, o in enumerate(about) if o['type'] == n['type']]
            if near and min(near)[0] < HIS[n['type']]:
                old = about.pop(min(near)[1])
            else:
                old = dict(type=n['type'], first=i, way=[])
                came.append(old)
            old['at'] = x, y
            if not (i - old['first']) % 4:
                old['way'].append([x, y])
            old['ticks'] = i - old['first'] + 1
            now.append(old)
        about = now
    for one in came:
        one['end'] = one.pop('at')
    return dict(his=his, ticks=len(ticks), acts=acts, him=him, it=it, stone=stone, came=came)


def main(oracle, source, out):
    game = Game(source)
    ids = {s['file']: s for s in game.stages}
    clean = lambda v: round(v, 1) if isinstance(v, float) else [*map(clean, v)] if isinstance(v, (list, tuple)) else {k: clean(w) for k, w in v.items()} if isinstance(v, dict) else v
    for what in RUNS:
        with ThreadPoolExecutor(2) as pool:
            result = clean([*pool.map(lambda each: fight(oracle, ids['Ring2']['id'], what, *each), RUNS[what])])
        Path(out, what + '.json').write_text(json.dumps(result, separators=(',', ':')) + '\n')
        for r in result:
            print(r['his'], r['acts'][:40])
            print('   ', [(c['type'], c['first'], c['ticks']) for c in r['came']][:20])
    still = {s: combat.settled(oracle, game, ids[s], (DOCTOR, SWOLLEN, CRYSTAL, 239, 256, 292)) for s in ('Ring2',)}
    Path(out, 'combat.json').write_text(json.dumps(dict(settled=still), separators=(',', ':')) + '\n')
    print(still)


if __name__ == '__main__':
    main(*sys.argv[1:])
