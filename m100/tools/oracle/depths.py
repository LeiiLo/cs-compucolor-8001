#!/usr/bin/env python3
"""Record who lives in the last hall of the Sanctuary, and the Heavy Press, for tests/sanctuary-b. See oracle.py and hell.py.

Usage: depths.py CSE2_DIR/game_english OUT_DIR
Places are in original pixels, 16 to a tile, and times in ticks from when each is let go. Nothing else is about.
"""
import json
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent)]
from oracle import START, run               # noqa: E402

HALL, SWORD, ARCHER, ARROW, MESA, BLOCK, CURLY, DELEET, SPINNER, GENERATOR, LIGHTNING, ROLLER, PRESS, BUTE = 82, 310, 311, 312, 317, 319, 320, 322, 323, 324, 325, 330, 246, 309
# Where he stands, where it does, the way that it looks (0 left, 2 right), and what he presses.
SWORDS = [((6, 13), (15, 13), 0, '-'), ((9, 13), (15, 13), 0, '-'), ((16, 13), (6, 13), 2, '-'), ((12, 13), (15, 13), 0, '-')]
ARCHERS = [((9, 13), (16, 13), 0), ((20, 12), (14, 13), 2), ((14, 13), (7, 13), 2), ((15, 13), (9, 13), 0)]
MESAS = [((4, 13), (12, 13)), ((16, 13), (8, 13))]
BOMBS = [((10, 13), (12, 11)), ((8, 13), (12, 11)), ((14, 13), (12, 11))]
HOLES = [((10, 15), 11, (10, 9)), ((38, 0), 13, (44, 13)), ((10, 15), 11, (16, 13))]
ROLLERS = [(108, 12), (108, 14)]
PRESSES = [((135, 6), (135, 11), '-'), ((144, 5), (146, 13), 'l')]


def begins(his, equip=0):
    return f'equip {equip}\nwarp {HALL} 201 {his[0]} {his[1]}\nkeys - 1\nclear\nlife 9999\nkeys - 60\n'


def of(t, *kinds):
    return [n for n in t['npcs'] if n['type'] in kinds]


def place(n):
    return [n['x'] / 512, n['y'] / 512]


def harms(ticks):
    return [[i + 1, a['life'] - b['life']] for i, (a, b) in enumerate(zip(ticks, ticks[1:])) if b['life'] < a['life']]


def follow(ticks, kind, step=48):
    """Each thing of that kind: when it came, its way each second tick, how long it was there, and which way it looks."""
    about, came = [], []
    for i, t in enumerate(ticks):
        now = []
        for n in of(t, kind):
            x, y = place(n)
            near = [(abs(o['at'][0] - x) + abs(o['at'][1] - y), j) for j, o in enumerate(about)]
            if near and min(near)[0] < step:
                old = about.pop(min(near)[1])
            else:
                old = dict(first=i, d=n['d'], way=[])
                came.append(old)
            old['at'] = x, y
            if not (i - old['first']) % 2:
                old['way'].append([x, y])
            old['ticks'] = i - old['first'] + 1
            now.append(old)
        about = now
    for one in came:
        del one['at']
    return came


def acts(ticks, kind):
    out = []
    for i, t in enumerate(ticks):
        for n in of(t, kind)[:1]:
            if not out or out[-1][0] != n['act']:
                out.append([n['act'], i])
    return out


def sword(oracle, his, at, d, keys):
    ticks = run(oracle, begins(his) + f'npc {SWORD} {at[0]} {at[1]}\ndo {SWORD} 0 {d} 0\nlog 1\nkeys {keys} 500\n')
    return dict(his=his, at=at, d=d, him=place(ticks[0]), acts=acts(ticks, SWORD), way=[place(of(t, SWORD)[0]) for t in ticks[::2]], harms=harms(ticks))


def archer(oracle, his, at, d):
    ticks = run(oracle, begins(his) + f'npc {ARCHER} {at[0]} {at[1]}\ndo {ARCHER} 0 {d} 0\nlog 1\nkeys - 700\n')
    return dict(his=his, at=at, d=d, him=place(ticks[0]), acts=acts(ticks, ARCHER), arrows=follow(ticks, ARROW), harms=harms(ticks))


def mesa(oracle, his, at):
    ticks = run(oracle, begins(his) + f'npc {MESA} {at[0]} {at[1]}\nlog 1\nkeys - 500\n')
    return dict(his=his, at=at, him=place(ticks[0]), acts=acts(ticks, MESA), stands=place(of(ticks[60], MESA)[0]), blocks=follow(ticks, BLOCK), harms=harms(ticks))


def bomb(oracle, his, at):
    ticks = run(oracle, begins(his) + f'npc {DELEET} {at[0]} {at[1]}\nkeys - 5\nhas {DELEET} 900\nlog 1\nkeys - 400\n')
    return dict(his=his, at=at, him=place(ticks[0]), place=place(of(ticks[0], DELEET)[0]), life=of(run(oracle, begins(his) + f'npc {DELEET} {at[0]} {at[1]}\nlog 1\nkeys - 5\n')[-1], DELEET)[0]['life'],
                gone=next(i for i, t in enumerate(ticks) if not of(t, DELEET)), harms=harms(ticks))


def hole(oracle, at, act, his):
    ticks = run(oracle, begins(his) + f'npc {GENERATOR} {at[0]} {at[1]}\ndo {GENERATOR} 10 {act - 10} 0\nlog 1\nkeys - 700\n')
    return dict(his=his, at=at, act=act, him=place(ticks[0]), came=follow(ticks, SPINNER), butes=[one['first'] for one in follow(ticks, BUTE)])


def roller(oracle, at):
    ticks = run(oracle, begins((104, 13)) + f'npc {ROLLER} {at[0]} {at[1]}\nlog 1\nkeys - 700\n')
    return dict(at=at, way=[place(of(t, ROLLER)[0]) for t in ticks[::2]])


def press(oracle, at, his, keys):
    ticks = run(oracle, begins(his) + f'npc {PRESS} {at[0]} {at[1]}\nlog 1\nkeys {keys} 300\n')
    return dict(at=at, his=his, keys=keys, him=[place(t) for t in ticks[::2]], way=[place(of(t, PRESS)[0]) for t in ticks if of(t, PRESS)], harms=harms(ticks))


def curly(oracle):
    script = begins((8, 13)) + f'npc {CURLY} 8 13\nkeys - 60\nlog 1\nkeys - 20\nkeys r 30\nkeys - 20\nkeys u 20\nkeys l 10\nkeys zd 20\nkeys d 20\nkeys zu 20\n'
    return [[*place(t), *place(of(t, CURLY)[0]), of(t, CURLY)[0]['d']] for t in run(oracle, script)]


def boss(oracle):
    """When what he sends comes, how low his life has to be for each row, and how he falls."""
    here = f'equip 32\nwarp {HALL} 201 17 13\nkeys - 1\nclear\nlife 9999\nkeys - 60\n'
    ticks = run(oracle, here + 'boss 100 700\nlog 1\nkeys - 1300\n')
    sent = {name: [[one['first'], *one['way'][0]] for one in follow(ticks, kind)] for name, kind in (('spinners', SPINNER), ('lightning', LIGHTNING))}
    strikes = [one['ticks'] for one in follow(ticks, LIGHTNING) if one['first'] + one['ticks'] < len(ticks)]
    rows = {}
    for n in range(9, 1, -1):
        for life in (70 * n, 70 * n - 1):
            script = START + here + 'boss 100 700\nkeys - 5\n' + ''.join(f'boss 101 {70 * k - 1}\nkeys - 3\n' for k in range(9, n, -1)) + f'boss 101 {life}\nkeys - 3\n' + ''.join(f'attr {x} {y}\n' for y in range(1, 10) for x in (9, 10)) + 'end\n'
            out = subprocess.run(['./CSE2'], input=script, capture_output=True, text=True, cwd=oracle, timeout=60, check=True).stdout
            solid = {(int(x), int(y)) for x, y, a in re.findall(r'^attr (\d+) (\d+) (\d+)$', out, re.M) if int(a) & 0x40}
            rows[life] = [y for y in range(1, 10) if (9, y) in solid]
    ticks = run(oracle, here + 'boss 100 700\nkeys - 10\nboss 500 1\nlog 1\nkeys - 400\n')
    way = [next((n['y'] / 512 for n in t['npcs'] if n['type'] == 1000), None) for t in ticks]
    return dict(sent=sent, strikes=strikes, rows=rows, falls=way[::2], harms=harms(ticks))


def main(oracle, out):
    clean = lambda v: round(v, 1) if isinstance(v, float) else [*map(clean, v)] if isinstance(v, (list, tuple)) else {k: clean(w) for k, w in v.items()} if isinstance(v, dict) else v
    with ThreadPoolExecutor(3) as pool:
        jobs = {name: [pool.submit(what, oracle, *each) for each in runs] for name, what, runs in (
            ('sword', sword, SWORDS), ('archer', archer, ARCHERS), ('mesa', mesa, MESAS), ('bomb', bomb, BOMBS), ('hole', hole, HOLES), ('roller', roller, [(at,) for at in ROLLERS]), ('press', press, PRESSES),
            ('curly', curly, [()]), ('boss', boss, [()]))}
        result = clean({name: [job.result() for job in all] for name, all in jobs.items()})
    Path(out, 'depths.json').write_text(json.dumps(result, separators=(',', ':')) + '\n')
    for name, all in result.items():
        for r in all:
            print(name, json.dumps(r)[:420])


if __name__ == '__main__':
    main(*sys.argv[1:])
