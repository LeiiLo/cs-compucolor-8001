#!/usr/bin/env python3
"""Record how the creatures of the ruined Egg Corridor go about, for tests/wall-b/enemies.cjs. See enemies.py.

Usage: ruins.py CSE2_DIR/game_english GAME_DIR OUT.json
A shot is kept with the tick in which it is there first, its place then, and its place four ticks later.
"""
import json
import sys
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent.parent), str(Path(__file__).resolve().parent)]
import enemies                       # noqa: E402
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

DRAGON, FLAME, CRITTER, SPIKE, BIGSPIKE, BOMB, FIGURE, BASU, BASUSHOT, BEETLE = 200, 202, 203, 204, 205, 206, 207, 208, 209, 210
LEFT, RIGHT = 0, 2
EVERY, LATER = 4, 4
FALLS = {400: f'has {DRAGON} 949'}
RUNS = [
    *((CRITTER, tile, LEFT, his, keys, hits) for tile, his, keys, hits in (
        ((55, 12), (53, 12), [('-', 480)], ()), ((67, 12), (69, 12), [('-', 480)], (120,)), ((61, 11), (62, 12), [('-', 480)], ()), ((67, 12), (65, 12), [('-', 480)], (200,)),
        ((67, 12), (70, 12), [('-', 60), ('l', 20), ('-', 400)], ()), ((73, 14), (76, 14), [('-', 480)], ()))),
    *((BEETLE, tile, way, his, keys, hits) for tile, way, his, keys, hits in (
        ((52, 9), LEFT, (54, 12), [('l', 40), ('-', 430)], ()), ((55, 3), RIGHT, (53, 12), [('r', 50), ('-', 430)], (250, 270)),
        ((69, 5), RIGHT, (66, 12), [('r', 70), ('-', 150), ('l', 60), ('-', 200)], ()), ((174, 10), LEFT, (176, 12), [('l', 40), ('-', 440)], (300,)))),
    *((BASU, tile, way, his, keys, hits) for tile, way, his, keys, hits in (
        ((58, 7), LEFT, (60, 12), [('l', 40), ('-', 760)], ()), ((61, 4), RIGHT, (59, 12), [('r', 40), ('-', 760)], (200,)),
        ((67, 8), RIGHT, (65, 12), [('r', 60), ('-', 740)], ()))),
    *((DRAGON, tile, way, his, keys, (), also) for tile, way, his, keys, also in (
        ((85, 12), LEFT, (76, 14), [('-', 60), ('zr', 60), ('-', 700)], {}), ((85, 12), LEFT, (81, 12), [('-', 640)], FALLS), ((150, 12), RIGHT, (154, 12), [('-', 640)], {}),
        ((243, 7), RIGHT, (249, 12), [('-', 640)], FALLS), ((85, 12), RIGHT, (90, 12), [('-', 100), ('z', 30), ('-', 510)], {}))),
    # What falls, with him under it, beside it, and on his way there; and the bomb with him 81 pixels away, nearer, and hit from afar.
    *((kind, tile, LEFT, his, keys, ()) for kind, tile, his, keys in (
        (SPIKE, (90, 1), (90, 12), [('-', 160)]), (SPIKE, (90, 1), (92, 12), [('l', 60), ('-', 160)]), (SPIKE, (126, 1), (125, 12), [('-', 160)]),
        (BIGSPIKE, (110, 1), (106, 12), [('r', 60), ('-', 160)]), (BIGSPIKE, (110, 1), (110, 12), [('-', 40), ('r', 10), ('-', 190)]), (BIGSPIKE, (133, 1), (133, 12), [('-', 200)]))),
    *((BOMB, (165, 7), LEFT, his, keys, hits) for his, keys, hits in (
        ((172, 12), [('-', 60), ('zl', 60), ('-', 400)], ()), ((165, 12), [('-', 400)], ()), ((173, 12), [('l', 20), ('-', 480)], (100,)))),
]


def main(oracle, source, out):
    stage = next(s['id'] for s in Game(source).stages if s['file'] == 'Eggs2')
    result = []
    for kind, tile, way, his, keys, hits, *also in RUNS:
        ticks = run(oracle, '\n'.join(enemies.commands(stage, kind, tile, way, his, keys, hits, *also)))
        find = {BASU: BASUSHOT, DRAGON: FLAME, BOMB: FIGURE}.get(kind)
        path, fired, before = [], [], []
        far = lambda n, at: abs(n['x'] - at['x']) + abs(n['y'] - at['y'])
        for i, t in enumerate(ticks):
            it = next((n for n in t['npcs'] if n['type'] == kind), None)
            if not it:                                    # it fell, or burst
                break
            if i % EVERY == 0:
                path.append([t['x'] // 32, t['y'] // 32, it['x'] // 32, it['y'] // 32, it['act']])
            now = [n for n in t['npcs'] if n['type'] == find]
            for shot in now:
                if any(far(shot, b) < 5 * 0x200 for b in before):        # that one flew 3 pixels
                    continue
                fired.append([i, shot['x'] // 32, shot['y'] // 32])
                for t in ticks[i + 1:i + 1 + LATER]:
                    shot = min((n for n in t['npcs'] if n['type'] == find), key=lambda n: far(n, shot), default=shot)
                fired[-1] += [shot['x'] // 32, shot['y'] // 32]
            before = now
        harm = [[i, a['life'] - b['life']] for i, (a, b) in enumerate(zip(ticks, ticks[1:]), 1) if b['life'] < a['life']] if kind in (SPIKE, BIGSPIKE, BOMB) else []
        result.append(dict(harm=harm, ends=i, type=kind, tile=tile, way=way, hits=hits, path=path, shots=fired, falls=sorted(also[0]) if also else []))
        print(kind, tile, way, 'acts', sorted({p[4] for p in path}), 'he from', [v / 256 for v in path[0][:2]], 'to', [v / 256 for v in path[-1][:2]], 'it to', [v / 256 for v in path[-1][2:4]], 'shots', [f[0] for f in fired], 'ends', i, 'harm', harm)
    Path(out).write_text(json.dumps(result, separators=(',', ':')) + '\n')


if __name__ == '__main__':
    main(*sys.argv[1:4])
