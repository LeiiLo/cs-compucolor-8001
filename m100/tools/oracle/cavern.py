#!/usr/bin/env python3
"""Record what lives in the Last Cave, for tests/lastcave-a/enemies.cjs: the critters, the presses in the ceiling, the fans, the drops and the bats.
With Priso2 after them that of the cave which he sees with the Booster v2.0, for tests/lastcave-b: there are no fans.

Usage: cavern.py CSE2_DIR/game_english GAME_DIR OUT.json [Priso2]    see oracle.py, survey.py and enemies.py.
"""
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent.parent), str(Path(__file__).resolve().parent)]
import enemies                       # noqa: E402
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

CRITTER, BAT, SENDS, DROP, DRIPS, PRESS, FAN = 241, 242, 243, 244, 245, 246, 97
TILE, PIXEL, LEFT, RIGHT, LIFE, EVERY = 0x2000, 0x200, 0, 2, 999, 4
# Where it is, where he is, his keys, and when it is hit.
CRITTERS = [((30, 54), (22, 54), [('-', 300)], ()), ((30, 54), (25, 54), [('-', 300)], ()), ((30, 54), (35, 53), [('-', 300)], ()), ((13, 54), (9, 52), [('-', 300)], (90,)),
            ((82, 54), (88, 54), [('-', 60), ('l', 60), ('-', 200)], ()), ((40, 8), (48, 8), [('-', 40), ('l', 70), ('-', 200)], ()), ((22, 8), (15, 8), [('-', 300)], (40, 160))]
# Him in the corridor below the presses: the one that is looked at, how many pixels he is beside it, in which row, and his keys.
UNDER = {
    **{f'stands {x} beside it': (50, x, 8, [('-', 150)]) for x in (-14, -12, -9, -8, -7, -4, 0, 4, 7, 8, 9, 12, 14)},
    'runs under one to the right': (46, -40, 8, [('r', 60), ('-', 60)]), 'runs under one to the left': (46, 40, 8, [('l', 60), ('-', 60)]),
    'runs under nine to the right': (17, -100, 8, [('r', 110), ('-', 60)]), 'runs under nine to the left': (17, 100, 8, [('l', 110), ('-', 60)]),
    'jumps up against it from beside': (50, 12, 8, [('-', 5)] + [('lz', 14), ('-', 30)] * 3),
    'runs against one that has come down': (50, -40, 8, [('-', 60), ('r', 60), ('l', 20), ('-', 10)]),
    'jumps onto one that has come down': (50, -40, 8, [('-', 60), ('rz', 24), ('r', 5), ('-', 40), ('z', 20), ('-', 40), ('r', 20), ('-', 40)]),
}
CRITTERS_B = [((15, 54), (22, 54), [('-', 300)], ()), ((48, 54), (55, 54), [('-', 300)], (90,)), ((13, 8), (18, 8), [('-', 300)], ()), ((62, 9), (55, 8), [('-', 60), ('r', 40), ('-', 200)], ()),
              ((23, 8), (30, 8), [('-', 300)], (40, 160)), ((91, 22), (96, 19), [('-', 300)], ()), ((67, 35), (71, 38), [('-', 300)], ())]
UNDER_B = {
    **{f'stands {x} beside it': (30, x, 8, [('-', 150)]) for x in (-12, -9, -7, 0, 7, 9, 12)},
    'runs under one to the right': (30, -40, 8, [('r', 60), ('-', 60)]), 'runs under one to the left': (27, 40, 8, [('l', 60), ('-', 60)]),
    'runs under nine to the right': (17, -100, 8, [('r', 110), ('-', 60)]), 'runs under nine to the left': (17, 100, 8, [('l', 110), ('-', 60)]),
}
# These come down before he is there.
ASKED = [name for name in UNDER if 'has come down' in name]
FANS = {**{f'{x} beside it, {up} above': (x, up, [('-', 160)]) for x in (-9, -7, 0, 7, 9) for up in (20, 60, 95, 110)}, 'goes over it': (-40, 96, [('r', 60)])}
# Where he stands over one that is off, in the cave as it is: he falls on it, and that starts it.
OFF = [(46, 23, 29), (54, 23, 29), (60, 16, 25), (66, 14, 21)]


def main(oracle, source, out, room='Priso1'):
    number = next(s['id'] for s in Game(source).stages if s['file'] == room)
    hidden = room == 'Priso2'

    presses_at = [e[:2] for e in Game(source).entities(room) if e[4] == PRESS]

    def critter(each):
        tile, his, keys, hits = each
        ticks = run(oracle, '\n'.join(enemies.commands(number, CRITTER, tile, LEFT, his, keys, hits)))
        its = [next(n for n in t['npcs'] if n['type'] == CRITTER) for t in ticks]
        path = [[t['x'] // 32, t['y'] // 32, i['x'] // 32, i['y'] // 32, i['act']] for t, i in list(zip(ticks, its))[::EVERY]]
        return dict(type=CRITTER, tile=tile, way=LEFT, hits=hits, path=path)

    def under(item):
        name, (column, beside, row, keys) = item
        x = column * TILE + beside * PIXEL
        ticks = run(oracle, f"warp {number} 0 9 {row}\nkeys - 1\nclear\nlife {LIFE}\nkeys - 40\n" + ''.join(f'npc {PRESS} {x} {y}\n' for x, y in presses_at) + f"keys - 2\n{f'do {PRESS} 5 0 0' if name in ASKED else 'keys - 1'}\nput {x} {row * TILE} 0 0\nlog 1\n"
                    + ''.join(f'keys {k} {n}\n' for k, n in keys) + 'keys - 1\n')
        presses = [sorted((n['x'], n['y'], n['act']) for n in t['npcs'] if n['type'] == PRESS) for t in ticks]
        return name, dict(column=column, start=[x, row * TILE], keys=keys, at=[[t['x'], t['y'], t['ym'], int(bool(t['flag'] & 0x38)), t['life']] for t in ticks],
                          presses=[[[t, *p[i][1:]] for t, p in enumerate(presses) if not t or p[i] != presses[t - 1][i]] for i in range(len(presses[0]))], columns=[p[0] / TILE for p in presses[0]],
                          hits=[i for i in range(1, len(ticks)) if ticks[i]['life'] < ticks[i - 1]['life']])

    def fan(item):
        name, (beside, up, keys) = item
        x, y = 46 * TILE + beside * PIXEL, 29 * TILE - up * PIXEL
        ticks = run(oracle, f"warp {number} 0 44 20\nkeys - 1\nclear\nlife {LIFE}\nkeys - 30\nnpc {FAN} 46 29\ndo {FAN} 2 2 0\nkeys - 2\nput {x} {y} 0 0\nlog 1\n" + ''.join(f'keys {k} {n}\n' for k, n in keys) + 'keys - 1\n')
        return name, dict(start=[x, y], keys=keys, at=[[t['x'], t['y'], t['ym']] for t in ticks])

    def starts(each):
        x, row, _ = each
        ticks = run(oracle, f"warp {number} 0 {x} {row}\nkeys - 1\nlife {LIFE}\nlog 1\nkeys - 120\n")
        return dict(x=x, row=row, fan=each[2], at=[t['y'] for t in ticks], starts=next(i for i, t in enumerate(ticks) if any(n['type'] == FAN and n['x'] == x * TILE and n['act'] == 2 for n in t['npcs'])))

    def drips(tile, wait, period):
        ticks = run(oracle, f"warp {number} 0 {tile[0]} {tile[1]}\nlife {LIFE}\nlog 1\nkeys - 500\n")
        old, began, ended, last = set(), [], [], {}
        for i, t in enumerate(ticks):
            now = {n['x']: n for n in t['npcs'] if n['type'] == DROP and abs(n['x'] - tile[0] * TILE) < 0x400 and abs(n['y'] / TILE - tile[1]) < 12}
            here = min(now.values(), key=lambda n: n['y'], default=None)
            if here and (not last or here['y'] < last['y']):
                began.append(i)
            if last and (not here or here['y'] < last['y']):
                ended.append([i, last['y']])
            last = here
        return dict(tile=tile, wait=wait, period=period, began=began, ended=ended)

    def bat(seed):
        ticks = run(oracle, f"warp {number} 0 {'16 39' if hidden else '40 33'}\nlife {LIFE}\nkeys - {30 + seed}\nclear\nnpc {BAT} 20 35\ndo {BAT} 0 {RIGHT if seed % 2 else LEFT} 0\nlog 1\nkeys - 400\n")
        return [[n['x'], n['y'], n['act']] for t in ticks for n in t['npcs'][:1] if n['type'] == BAT]

    def crowd(_):
        ticks = run(oracle, f"warp {number} 0 {'16 39' if hidden else '7 52'}\nkeys - 1\nlife {LIFE}\n" + f"keys - 1000\nlife {LIFE}\n" * 5 + "log 1\nkeys - 2000\n")
        return [[[n['x'] // PIXEL, n['y'] // PIXEL] for n in t['npcs'] if n['type'] == BAT] for t in ticks[::50]]

    sources = [e for e in Game(source).entities(room) if e[4] == DRIPS]
    with ThreadPoolExecutor(4) as pool:
        result = dict(critters=[*pool.map(critter, CRITTERS_B if hidden else CRITTERS)], under=dict(pool.map(under, (UNDER_B if hidden else UNDER).items())),
                      fans=dict(pool.map(fan, () if hidden else FANS.items())), started=[*pool.map(starts, () if hidden else OFF)],
                      drips=[*pool.map(lambda e: drips((e[0], e[1]), e[3], e[2]), sources)], bats=[*pool.map(bat, range(4))], crowd=[*pool.map(crowd, range(1))][0])
    for c in result['critters']:
        print('critter', c['tile'], [(i * EVERY, p[4]) for i, p in enumerate(c['path']) if not i or c['path'][i - 1][4] != p[4]], [p[2] / 256 for p in c['path'][::12]])
    for name, r in result['under'].items():
        i = r['columns'].index(r['column'])
        print(name, 'hit', r['hits'][:5], 'press', r['presses'][i][:3], '...', r['presses'][i][-1], 'he ends', r['at'][-1][0] / TILE, r['at'][-1][1] / TILE)
    print({p[-1][1] / TILE for r in result['under'].values() for p in r['presses'] if p and p[-1][2] == 20})
    for name, r in result['fans'].items():
        print('fan', name, [round((29 * TILE - a[1]) / PIXEL) for a in r['at'][::16]])
    for d in result['drips']:
        print('drips', d)
    for b in result['bats']:
        print('bat', b[0], b[60], b[-1], min(p[1] for p in b) / TILE, max(p[1] for p in b) / TILE)
    print('bats at once', [len(c) for c in result['crowd']])
    Path(out).write_text(json.dumps(result, separators=(',', ':')) + '\n')


if __name__ == '__main__':
    main(*sys.argv[1:])
