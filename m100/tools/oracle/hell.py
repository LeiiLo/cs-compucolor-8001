#!/usr/bin/env python3
"""Record how Butes fly and fall, and where rock comes down in the hall of the Sanctuary, for tests/sanctuary-a. See oracle.py and fall.py.

Usage: hell.py CSE2_DIR/game_english OUT_DIR
Of a Bute is kept where it is each fourth tick from when it is awake on, and when he loses life by it; of one that is killed each second tick of its fall; of sleeping ones how far he
was when they woke; and of each block when it came, how far from him, at which column, and whether it is small. Places in original pixels, his too.
"""
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent)]
from oracle import run               # noqa: E402

HALL, BUTE, FALLEN, LETS, BLOCK = 81, 309, 316, 294, 279
HIS = (40, 13)
FLIES = [(48, 9), (34, 5), (44, 13), (40, 4), (30, 12), (52, 12), (38, 10), (47, 2)]
DIES = [(48, 9, 100), (34, 5, 60), (44, 11, 20)]
WAKES = [(62, 9, 0, 'r'), (18, 9, 2, 'l'), (62, 9, 2, 'r')]
ROCK = [((40, 13), 0), ((40, 13), 32), ((15, 13), 32), ((146, 10), 32)]


def begins(his, equip=0):
    return f'equip {equip}\nwarp {HALL} 0 {his[0]} {his[1]}\nkeys - 1\nclear\nlife 9999\nkeys - 60\n'


def flies(oracle, at):
    ticks = run(oracle, begins(HIS) + f'npc {BUTE} {at[0]} {at[1]}\ndo {BUTE} 10 0 0\nlog 1\nkeys - 480\n')
    way = [next([n['x'] / 512, n['y'] / 512] for n in t['npcs'] if n['type'] == BUTE) for t in ticks]
    return dict(at=at, him=[ticks[0]['x'] / 512, ticks[0]['y'] / 512], way=way[::4], hurts=[i for i, (a, b) in enumerate(zip(ticks, ticks[1:])) if b['life'] < a['life']], harm=max(a['life'] - b['life'] for a, b in zip(ticks, ticks[1:])))


def dies(oracle, x, y, after):
    ticks = run(oracle, begins(HIS) + f'npc {BUTE} {x} {y}\ndo {BUTE} 10 0 0\nkeys - {after}\nlog 1\nkeys - 1\nhas {BUTE} 996\nkeys - 200\n')
    before = next(n for n in ticks[0]['npcs'] if n['type'] == BUTE)
    way = [n for t in ticks for n in t['npcs'] if n['type'] == FALLEN]
    return dict(at=[before['x'] / 512, before['y'] / 512], him=[ticks[0]['x'] / 512, ticks[0]['y'] / 512], d=before['d'], way=[[n['x'] / 512, n['y'] / 512] for n in way[::2]], ticks=len(way))


def wakes(oracle, x, y, d, key):
    ticks = run(oracle, begins(HIS) + f'npc {BUTE} {x} {y}\ndo {BUTE} 0 {d} 0\nlog 1\nkeys {key} 200\n')
    for t in ticks:
        n = next(n for n in t['npcs'] if n['type'] == BUTE)
        if n['act'] > 1:
            return dict(at=[x, y], d=d, key=key, far=abs(t['x'] - n['x']) / 512)
    return dict(at=[x, y], d=d, key=key, far=None)


def rock(oracle, his, equip):
    ticks, about, came = run(oracle, begins(his, equip) + f'npc {LETS} 4 4\nlog 1\nkeys - 3000\n'), [], []
    for i, t in enumerate(ticks):
        now = []
        for n in (n for n in t['npcs'] if n['type'] == BLOCK):
            old = next((o for o in about if o['x'] == n['x'] / 512 and o['d'] == n['d'] and abs(o['y'] - n['y'] / 512) < 40), None)
            if old:
                about.remove(old)
            else:
                old = dict(first=i, d=n['d'], x=n['x'] / 512, dx=(n['x'] - t['x']) / 512, dy=(n['y'] - t['y']) / 512)
                came.append(old)
            old['y'] = n['y'] / 512
            now.append(old)
        about = now
    for one in came:
        del one['y']
    return dict(his=his, equip=equip, ticks=len(ticks), came=came)


def main(oracle, out):
    clean = lambda v: round(v, 1) if isinstance(v, float) else [*map(clean, v)] if isinstance(v, (list, tuple)) else {k: clean(w) for k, w in v.items()} if isinstance(v, dict) else v
    with ThreadPoolExecutor(3) as pool:
        jobs = {'flies': [pool.submit(flies, oracle, at) for at in FLIES], 'dies': [pool.submit(dies, oracle, *at) for at in DIES],
                'wakes': [pool.submit(wakes, oracle, *at) for at in WAKES], 'rock': [pool.submit(rock, oracle, *at) for at in ROCK]}
        result = clean({name: [job.result() for job in all] for name, all in jobs.items()})
    Path(out, 'hell.json').write_text(json.dumps(result, separators=(',', ':')) + '\n')
    for r in result['flies']:
        print(r['at'], r['him'], r['way'][:3], 'hurts', r['hurts'], r['harm'])
    for r in result['dies']:
        print(r['at'], r['d'], r['way'][:3], r['way'][-1], r['ticks'])
    print(result['wakes'])
    for r in result['rock']:
        gaps = [b['first'] - a['first'] for a, b in zip(r['came'], r['came'][1:])]
        print(r['his'], r['equip'], len(r['came']), 'every', min(gaps), max(gaps), 'dx', min(c['dx'] for c in r['came']), max(c['dx'] for c in r['came']), 'x', min(c['x'] for c in r['came']) / 16, max(c['x'] for c in r['came']) / 16, 'above', {c['dy'] for c in r['came']})


if __name__ == '__main__':
    main(*sys.argv[1:])
