#!/usr/bin/env python3
"""Record Omega, for tests/sandzone-a/omega.cjs.

Usage: omega.py CSE2_DIR/game_english GAME_DIR OUT.json    see oracle.py and survey.py.
Places are in 1/32 of an original pixel, as ours, and times in our frames. shy and wild are runs of Omega as it
begins and of what it is when it has little life left: acts, each [act, when it begins, x, y]; way, in each frame
[x, y, act, the legs' y, their picture, his x]; balls, each [act, how long after that began, x and y from Omega's
middle, whether it can be shot]. falls: single balls, [whether it can be shot, where it is in every fifth
frame, after how many it is gone].
harms: what he lost in which act, and how far from its middle he was. ends: its end, in each frame place and act.
"""
import json
import random
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

BODY, LEG, BALL, FRAME = 1000, 1003, 48, 3.2


def one(t, kind):
    return next((n for n in t['npcs'] if n['type'] == kind), None)


def frames(ticks):
    return [ticks[min(len(ticks) - 1, round(FRAME * i))] for i in range(int(len(ticks) / FRAME))]


def follow(ticks):
    """The balls that begin in these ticks: when, the ball, and its places in each tick until it is gone."""
    live, done = [], []
    for i, t in enumerate(ticks):
        now = [n for n in t['npcs'] if n['type'] == BALL]
        still = []
        for ball in live:
            last = ball[2][-1]
            near = min(now, key=lambda n: abs(n['x'] - last[0]) + abs(n['y'] - last[1]), default=None)
            if near and abs(near['x'] - last[0]) <= 0x180 and abs(near['y'] - last[1]) <= 0x600 and near['d'] == ball[1]:
                now.remove(near)
                ball[2].append((near['x'], near['y']))
                still.append(ball)
            else:
                done.append(ball)
        live = still + [(i, n['d'], [(n['x'], n['y'])]) for n in now]
    return done


def fight(oracle, stage, seed, life):
    chance = random.Random(seed)
    moves = ''.join(f"keys {chance.choice(['-', 'l', 'r', 'zl', 'zr', 'z'])} {chance.randrange(10, 60)}\n" for _ in range(60))
    ticks = run(oracle, f'warp {stage} 0 {chance.choice([213, 226])} 12\nkeys - 60\nlife 999\nflag 1\nboss 20 {life}\nlog 1\n{moves}')
    ticks = [t for t in ticks if one(t, BODY)]
    again = [i for i, t in enumerate(ticks) if i > 5 and one(t, BODY)['act'] == 20]  # he has met Misery, and it begins anew
    ticks = ticks[:again[0]] if again else ticks
    acts, balls = [], []
    for i, t in enumerate(ticks):
        it = one(t, BODY)
        if not acts or acts[-1][0] != it['act']:
            acts.append([it['act'], i, it['x'] >> 4, it['y'] >> 4])
        before = [n for n in ticks[i - 1]['npcs'] if n['type'] == BALL] if i else []
        for n in t['npcs']:
            if n['type'] == BALL and not any(abs(n['x'] - o['x']) <= 0x180 and abs(n['y'] - o['y']) < 0x600 for o in before):
                balls.append([it['act'], round((i - acts[-1][1]) / FRAME, 1), (n['x'] - it['x']) >> 4, (n['y'] - it['y']) >> 4, n['d'] == 0])
    way = [[one(t, BODY)['x'] >> 4, one(t, BODY)['y'] >> 4, one(t, BODY)['act'], one(t, LEG)['y'] >> 4, one(t, LEG)['w'], t['x'] >> 4] for t in frames(ticks)]
    harms = [[one(t, BODY)['act'], ticks[i - 1]['life'] - t['life'], (t['x'] - one(t, BODY)['x']) >> 4, (t['y'] - one(t, BODY)['y']) >> 4, sum(n['type'] == BALL for n in t['npcs'])]
             for i, t in enumerate(ticks) if i and t['life'] < ticks[i - 1]['life']]
    falls = [[d == 0, [[x >> 4, y >> 4] for x, y in places[::16]], round(len(places) / FRAME)] for _, d, places in follow(ticks)]
    return dict(acts=[[a, round(i / FRAME, 1), x, y] for a, i, x, y in acts], way=way, balls=balls), harms, falls


def main(oracle, source, out):
    stage = next(s['id'] for s in Game(source).stages if s['file'] == 'Sand')
    with ThreadPoolExecutor(3) as pool:
        shy = list(pool.map(lambda seed: fight(oracle, stage, seed, 0), range(3)))
        wild = list(pool.map(lambda seed: fight(oracle, stage, seed, 200), range(10, 15)))
    ticks = run(oracle, f'warp {stage} 0 213 12\nkeys - 60\nlife 999\nboss 110 200\nkeys - 60\nboss 150 0\nlog 1\nkeys - 300\n')
    ends = [[one(t, BODY)[k] >> (4 if k in 'xy' else 0) for k in ('x', 'y', 'act')] for t in frames([t for t in ticks if one(t, BODY)])]
    falls = [f for s in shy + wild for f in s[2]]
    some = [f for f in falls if not f[0]][:6] + [f for f in falls if f[0]][:18]
    data = dict(shy=[s[0] for s in shy], wild=[s[0] for s in wild], harms=[h for s in shy + wild for h in s[1]], falls=some, ends=ends)
    Path(out).write_text(json.dumps(data, separators=(',', ':')) + '\n')
    print('shy', data['shy'][0]['acts'])
    print('wild', data['wild'][0]['acts'])
    print('balls', [len(r['balls']) for r in data['shy'] + data['wild']], data['shy'][0]['balls'][:25], data['wild'][0]['balls'][:8])
    print('falls', [(f[0], f[2]) for f in falls][:60])
    print(sorted({(h[0], h[1], h[4] > 0) for h in data['harms']}), len(ends))


if __name__ == '__main__':
    main(*sys.argv[1:])
