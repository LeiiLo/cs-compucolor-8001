#!/usr/bin/env python3
"""Record the east of Grasstown for tests/grasstown-b/enemies.cjs: what the fans do to him, the Mannans and their waves,
and the frogs.

Usage: meadow.py CSE2_DIR/game_english GAME_DIR OUT.json    see oracle.py and survey.py.
Places are in 1/16 of an original pixel, one for every 4 ticks, but every tick for a wave.
"""
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from oracle import run               # noqa: E402
import enemies                       # noqa: E402
from survey import Game              # noqa: E402

MANNAN, WAVE, FROG, ENERGY, FANS = 35, 103, 104, 1, (96, 97, 98)
EVERY, TILE, LEFT, RIGHT, ALWAYS, POWER = 4, 0x2000, 0, 2, 0x1000, 481
KEYS = [('-', 160)], [('z', 160)], [('l', 80), ('-', 80)], [('r', 80), ('-', 80)], [('lz', 160)], [('rz', 160)]

HOPS = [((201, 18), (198, 16), (30, 130)), ((243, 18), (247, 15), (30, 90, 150)), ((238, 18), (235, 16), (30, 130)), ((194, 13), (191, 12), (30, 130)),
        ((199, 4), (202, 4), (30, 90, 150, 210)), ((197, 5), (194, 5), (30, 90, 150))]


def fans(oracle, stage, things):
    """Him put before each fan that has power, at rest, with keys held or not. All the others blow, too."""
    blows = [(kind, x, y) for x, y, flag, _, kind, bits in things if kind in FANS and flag == POWER and bits & ALWAYS and x > 122]
    put = ''.join(f'npc {kind} {x} {y}\ndo {kind} 2 2 0\n' for kind, x, y in blows)
    for kind, fx, fy in blows:
        for far in (1, 4):
            x, y = fx - far * (kind == 96) + far * (kind == 98), fy - far * (kind == 97)
            there = f'put {x * TILE} {y * TILE} 0 0\n'
            stands = run(oracle, f'warp {stage} 0 {x} {y}\nkeys - 1\nclear\nlife 999\n{there}log 1\nkeys - 1\n')[0]['flag'] & 0x38
            again = '' if stands else there                             # a put lets him stand on nothing
            for keys in KEYS:
                ticks = run(oracle, f'warp {stage} 0 {x} {y}\nkeys - 1\nclear\nlife 999\n{there}keys - 1\n{put}{again}log 1\n'
                            + ''.join(f'keys {k} {n}\n' for k, n in keys))
                yield dict(fan=[kind, fx, fy], at=[x, y], keys=keys, path=[[v['x'] // 32, v['y'] // 32] for v in ticks[EVERY - 1::EVERY]])


def waves(oracle, stage):
    """A Mannan that is hit now and then: when it threw, and the way of each wave from where the Mannan is."""
    for way in LEFT, RIGHT:
        x, y = 246, 15
        ticks = run(oracle, f'warp {stage} 0 {x - 5} {y}\nkeys - 1\nclear\nlife 999\nnpc {MANNAN} {x} {y}\ndo {MANNAN} 0 {way} 0\nlog 1\n'
                    + f'keys - 10\nhit {MANNAN} 16\nkeys - 100\nhit {MANNAN} 2\nkeys - 120\n')
        it = next(n for n in ticks[0]['npcs'] if n['type'] == MANNAN)
        thrown, before = [], []
        for i, t in enumerate(ticks):
            now = [n for n in t['npcs'] if n['type'] == WAVE]
            for n in now:
                old = [w for w in thrown if w['c'] == n['c'] - 1 and w['last'] == i - 1]
                if old:
                    old[0].update(c=n['c'], last=i)
                    old[0]['path'].append([(n['x'] - it['x']) // 32, (n['y'] - it['y']) // 32])
                else:
                    thrown.append(dict(c=n['c'], last=i, born=i, path=[[(n['x'] - it['x']) // 32, (n['y'] - it['y']) // 32]]))
        yield dict(way=way, waves=[dict(born=w['born'], path=w['path']) for w in thrown])


def fallen(oracle, stage):
    """How much life it must have lost to fall apart, and what is there then."""
    for left in 90, 89:
        ticks = run(oracle, f'warp {stage} 0 243 15\nkeys - 1\nclear\nlife 999\nnpc {MANNAN} 246 15\nkeys - 5\nhas {MANNAN} {left}\nlog 1\nkeys - 3\n')
        yield [left, sorted(n['type'] for n in ticks[-1]['npcs'] if n['type'] in (MANNAN, ENERGY, 87))]


def rate(oracle, stage):
    """Hops in 4,000 ticks of a frog on level ground, him near, 170 pixels off, or 5 tiles higher."""
    for his in (240, 16), (227, 16), (238, 12):
        ticks = run(oracle, f'warp {stage} 0 {his[0]} {his[1]}\nkeys - 1\nclear\nlife 9999\nnpc {FROG} 238 18\nlog 1\n'
                    + f'put {his[0] * TILE} {his[1] * TILE} 0 0\nkeys - 20\n' * 200)
        acts = [next(n['act'] for n in t['npcs'] if n['type'] == FROG) for t in ticks]
        yield [his, sum(a >= 10 > b for b, a in zip(acts, acts[1:]))]


def main(oracle, source, out):
    game = Game(source)
    stage = next(s['id'] for s in game.stages if s['file'] == 'Weed')
    enemies.main(oracle, source, out, 'Weed', [(FROG, tile, LEFT, his, [('-', 260)], hits) for tile, his, hits in HOPS])
    result = dict(frogs=json.loads(Path(out).read_text()), fans=list(fans(oracle, stage, game.entities('Weed'))), mannans=list(waves(oracle, stage)),
                  fallen=list(fallen(oracle, stage)), rate=list(rate(oracle, stage)))
    Path(out).write_text(json.dumps(result, separators=(',', ':')) + '\n')
    print(len(result['fans']), 'flights;', result['fallen'], result['rate'])
    for m in result['mannans']:
        print('Mannan', m['way'], [(w['born'], len(w['path']), w['path'][0], w['path'][-1]) for w in m['waves']])


if __name__ == '__main__':
    main(*sys.argv[1:])
