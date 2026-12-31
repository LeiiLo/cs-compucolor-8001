#!/usr/bin/env python3
"""Record how the Red Demon fights, for tests/lastcave-b/demon.cjs. See oracle.py.

Usage: demon.py CSE2_DIR/game_english GAME_DIR OUT.json
He is put in its hall and it is woken as the script does it, with nobody shooting. Of each run is kept, tick by tick: where he is, where the Demon is, its act and
picture, and every shot: when it came, where, how fast, and how many ticks it flew. Places in the original's units, 512 to a pixel.
"""
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent.parent), str(Path(__file__).resolve().parent)]
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

DEMON, SHOT = 276, 277
# Where he stands, what he does, and whether it is killed after so many ticks.
RUNS = [((72, 10), [('-', 700)], None), ((82, 10), [('-', 700)], None), ((75, 10), [('r', 60), ('l', 60)] * 6, None), ((80, 10), [('z', 14), ('-', 50)] * 11, None),
        ((72, 10), [('-', 400)], 105), ((82, 10), [('-', 400)], 30)]


def fight(oracle, stage, his, keys, dies):
    script = f"arms 2 0\nwarp {stage} 0 {his[0]} {his[1]}\nkeys - 1\nlife 9999\nkeys - 60\ndo {DEMON} 10 0 0\nlog 1\n"
    lines, left = [], dies
    for held, count in keys:
        if left is not None and left <= count:
            lines += [f'keys {held} {left}', f'do {DEMON} 50 0 0', f'keys {held} {count - left}']
            left = None
        else:
            lines.append(f'keys {held} {count}')
            left = left if left is None else left - count
    ticks = run(oracle, script + '\n'.join(line for line in lines if not line.endswith(' 0') or line.startswith('do')) + '\n')
    him, it, shots, flying = [], [], [], []
    for i, t in enumerate(ticks):
        me = next(n for n in t['npcs'] if n['type'] == DEMON)
        him.append([t['x'], t['y']])
        it.append([me['x'], me['y'], me['act']])
        now = []
        for n in (n for n in t['npcs'] if n['type'] == SHOT):
            old = next((s for s in flying if abs(s['at'][0] - n['x']) < 2200 and abs(s['at'][1] - n['y']) < 2200), None)
            if old:
                flying.remove(old)
                old.setdefault('v', [n['x'] - old['at'][0], n['y'] - old['at'][1]])          # 4 pixels a tick, and they come 10 ticks apart
            else:
                old = dict(first=i, start=[n['x'], n['y']])
                shots.append(old)
            old['at'], old['ticks'] = [n['x'], n['y']], i - old['first'] + 1
            now.append(old)
        flying = now
    for s in shots:
        s['end'] = s.pop('at')
    return dict(his=his, dies=dies, him=him, it=it, shots=shots)


def main(oracle, source, out):
    stage = next(s['id'] for s in Game(source).stages if s['file'] == 'Priso2')
    with ThreadPoolExecutor(4) as pool:
        result = [*pool.map(lambda each: fight(oracle, stage, *each), RUNS)]
    Path(out).write_text(json.dumps(result, separators=(',', ':')) + '\n')
    for r in result:
        acts = [a for i, (_, _, a) in enumerate(r['it']) if not i or r['it'][i - 1][2] != a]
        print(r['his'], len(r['it']), 'acts', acts[:14], 'x', min(x for x, _, _ in r['it']) / 8192, max(x for x, _, _ in r['it']) / 8192, 'highest', min(y for _, y, _ in r['it']) / 8192, 'shots', [(s['first'], s['ticks']) for s in r['shots']][:9])


if __name__ == '__main__':
    main(*sys.argv[1:])
