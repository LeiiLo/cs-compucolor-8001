#!/usr/bin/env python3
"""Record how the original's shots and enemies move, for tests/combat.cjs.

Usage: combat.py CSE2_DIR/game_english GAME_DIR OUT.json    see oracle.py and survey.py.
Shots: where each begins, its way, and how many ticks it lasts.
Enemies: his place and theirs every 16 ticks, which are 5 of our frames.
Settled: what the original moves, in pixels, from where the map's file puts it once it stands.
Acts: the same for what scripts make people do, and for one walk or hop of a mushroom.
Balrog: his place, Balrog's and what Balrog is at, for every frame of ours, a round for each
time that Balrog begins anew. Places are 32 to a pixel here.
Bubble: when Misery's bubble has Toroko, and how high it is after that.
"""
import json
import random
import re
import sys
from concurrent.futures import ThreadPoolExecutor
from itertools import takewhile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from opening import EVENTS           # noqa: E402
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

TILE, SHOTS, TICKS, KEEP = 0x2000, 60, 640, 16
OPEN = (0, 1, 0x40, 0x60)
CRITTER, BAT = 64, 65
TOROKO, KING, PIGNON, FISH, JACK, KEEPER, GIANT = 60, 61, 69, 71, 74, 80, 81
BALROG, ARRIVES, FIGHTS, ATTACKS, BUBBLE, MISERY = 12, 19, 68, 63, 66, 67
WALK, HOP = (3, 0), (1, 16)                      # a mushroom's act, and how long ago it was hit

# (type, stage, its tile, act or None for the one it begins with, way, hit, his tile, ticks)
ACTS = [
    *((TOROKO, stage, tile, 6, way, 0, (20, 31), 112) for stage, tile in (('Mimi', (14, 34)), ('Pool', (30, 12))) for way in (0, 2)),
    *((KING, 'Mimi', (12, 34), 6, way, 0, (20, 31), 96) for way in (0, 2)),
    *((JACK, 'Mimi', (56, 32), 8, way, 0, (52, 31), 240) for way in (0,)),
    *((kind, 'Cemet', tile, act, way, hit, (him, 7), 48) for kind in (PIGNON, GIANT) for act, hit in (WALK, HOP) for way in (0, 2)
      for tile, him in (((15, 14), 10), ((21, 6), 25), ((36, 9), 30), ((22, 13), 20), ((8, 14), 12))),
    (FISH, 'Pool', (9, 15), 0, 0, 0, (12, 14), 640),
    (ARRIVES, 'Barr', (5, 8), None, 0, 0, (12, 9), 96), (BALROG, 'Barr', (9, 6), 20, 0, 0, (12, 9), 192),
    (BALROG, 'Barr', (7, 8), 10, 0, 0, (12, 9), 48),
    *((TOROKO, 'Barr', (9, 9), 8, way, 0, (12, 9), 48) for way in (0, 2)),
    *((ATTACKS, 'Barr', (7, 10), 1, way, 0, (12, 9), 160) for way in (0, 2)),
    *((ATTACKS, 'Barr', (9, 10), 3, way, 16, (12, 9), 48) for way in (0, 2)),
    (MISERY, 'Barr', (7, 6), None, 0, 0, (12, 9), 160), (MISERY, 'Barr', (7, 6), 13, 0, 0, (12, 9), 48),
    (MISERY, 'Barr', (7, 9), 20, 0, 0, (12, 9), 48),
]
# The gravekeeper's tile, his, and where he goes and when.
KEEPER_MEETS = [((24, 14), his, None) for his in ((15, 15), (18, 15), (21, 14), (23, 14), (28, 13), (27, 13), (10, 10), (31, 12))] + [
    ((24, 14), (20, 14), then) for then in ((29, 12, 200), (25, 13, 125), (12, 14, 130), (22, 11, 122))]


def shots(game, chance):
    """(stage, commands for the oracle): shots from random places in the open, each after the last is gone."""
    for stage in (s for s in game.stages if s['file'] in EVENTS and s['file'] != 'Shelt'):
        w, h, tiles = game.map(stage['file'])
        table = game.read(f"data/stage/{stage['tileset']}.pxa")
        clear = [(x, y) for y in range(2, h - 2) for x in range(2, w - 2)
                 if all(table[tiles[(y + j) * w + x]] in OPEN for j in (-1, 0, 1))]
        commands = f"arms 2 0\nwarp {stage['id']} 0 {w // 2} {h // 2}\nkeys - 2\nclear\nlog 1\n"
        for _ in range(SHOTS):
            x, y = (at * TILE + chance.randrange(-0x700, 0x700) for at in chance.choice(clear))
            commands += f"put {x} {y} 0 0\nkeys {chance.choice('lr')} 1\nput {x} {y} 0 0\nkeys {chance.choice(['x', 'x', 'xu'])} 1\nkeys - 12\n"
        yield stage['file'], commands


def downward(game, chance):
    """The same for shots down, which he can only do in the air."""
    for stage, commands in shots(game, chance):
        yield stage, re.sub(r'keys xu? 1', 'keys xd 1', commands)


def flights(logged):
    """[x, y, way, ticks, x and y at the end] of each shot, from the tick it appears."""
    found, now = [], None
    for t in logged:
        shot = t['shots'][0] if t['shots'] else None
        if shot and (now is None or shot['c'] <= now[3]):
            now = [shot['x'], shot['y'], shot['d'], 0, 0, 0]
            found.append(now)
        if shot:
            now[3:] = shot['c'], shot['x'], shot['y']
        else:
            now = None
    return found


def enemies(game, chance):
    """(type, stage, tile, his tile, commands): one enemy, and him standing somewhere near."""
    for kind, stage, count in (CRITTER, 'Cave', 14), (CRITTER, 'Cemet', 4), (BAT, 'Cave', 6):
        number = next(s['id'] for s in game.stages if s['file'] == stage)
        w, h, tiles = game.map(stage)
        table = game.read(f"data/stage/{next(s['tileset'] for s in game.stages if s['file'] == stage)}.pxa")
        at = lambda x, y: table[tiles[y * w + x]]                          # noqa: E731
        floor = [(x, y) for y in range(2, h - 2) for x in range(6, w - 6)
                 if at(x, y) in OPEN and at(x, y - 1) in OPEN and at(x, y + 1) == 0x41]
        placed = [(x, y) for x, y, flag, event, k, bits in game.entities(stage) if k == kind and not flag]
        for i in range(count):
            if kind == BAT:
                x, y = placed[i]
                near = [p for p in floor if abs(p[0] - x) <= 12 and abs(p[1] - y) <= 10] or floor
            else:
                x, y = (placed + [chance.choice(floor) for _ in range(count)])[i]
                near = [p for p in floor if 2 <= abs(p[0] - x) <= (3 if i % 3 else 9) and abs(p[1] - y) <= 2]
            if not near:
                continue
            hx, hy = chance.choice(near)
            yield (kind, stage, (x, y), f"warp {number} 0 {hx} {hy}\nkeys - 60\nclear\nnpc {kind} {x} {y}\nlog 1\nkeys - {TICKS + 1}\n")


def every(logged, kind):
    """His place, and the place and act of the one of this type, at every tick."""
    return [[t['x'], t['y'], *next((n['x'], n['y'], n['act']) for n in t['npcs'] if n['type'] == kind)] for t in logged]


def settled(oracle, game, stage, moving=(CRITTER, BAT, PIGNON, FISH, KEEPER, GIANT, 278)):
    """[type, x, y, and how far it moves] for each thing that does not go about by itself."""
    placed = [e for e in game.entities(stage['file']) if e[4] not in (0, 46, *moving)]
    logged = run(oracle, f"warp {stage['id']} 0 3 3\nkeys - 1\nclear\n" + ''.join(f'npc {e[4]} {e[0]} {e[1]}\n' for e in placed)
                 + 'keys - 60\nlog 1\nkeys - 1\n')
    now = [n for n in logged[0]['npcs'] if n['type'] != 73 and n['type'] < 1000]  # but not the sprinkler's drops, nor a boss and its parts
    assert [n['type'] for n in now] == [e[4] for e in placed]
    moved = [[kind, x, y, n['x'] // 512 - 16 * x, n['y'] // 512 - 16 * y] for (x, y, _, _, kind, _), n in zip(placed, now)]
    return [m for m in moved if any(m[3:])]


def meet(oracle, number, his, commands):
    """Log what the commands do once he stands on that tile, alone."""
    return run(oracle, f'warp {number} 0 {his[0]} {his[1]}\nkeys - 1\nclear\nkeys - 60\n{commands}')


def act_out(oracle, numbers, one):
    kind, stage, (x, y), act, way, hit, his, ticks = one
    begin = '' if act is None else f"keys - {60 if kind == ATTACKS and hit else 1}\ndo {kind} {act} {way} {hit}\n"
    logged = meet(oracle, numbers[stage], his, f'npc {kind} {x} {y}\n{begin}log 1\nkeys - {ticks + 1}\n')
    return dict(type=kind, stage=stage, tile=(x, y), act=act, way=way, hit=hit, states=every(logged, kind)[::KEEP])


def keeper(oracle, numbers, one):
    (x, y), his, then = one
    moves = f"keys - {then[2]}\nput {then[0] * TILE} {then[1] * TILE} 0 0\nkeys - {TICKS - then[2]}\n" if then else f'keys - {TICKS}\n'
    logged = meet(oracle, numbers['Cemet'], his, f'npc {KEEPER} {x} {y}\nlog 1\n{moves}keys - 1\n')
    assert logged[0]['life'] == 3
    struck = next((i for i, t in enumerate(logged) if t['life'] < 3), None)
    states = every(logged[:struck], KEEPER)
    turns = [(i + 1, b[4]) for i, (a, b) in enumerate(zip(states, states[1:])) if a[4] != b[4]]
    return dict(tile=(x, y), states=states[::KEEP], turns=turns, struck=struck)


def fight(oracle, number, seed):
    """Rounds against someone who runs and jumps about and does not die."""
    chance = random.Random(seed)
    moves = ''.join(f"keys {chance.choice(['-', 'l', 'r', 'zl', 'zr', 'z'])} {chance.randrange(10, 60)}\n" for _ in range(40))
    logged = meet(oracle, number, (chance.randrange(5, 15), 9), f'life 99\nnpc {FIGHTS} {chance.randrange(5, 15)} 8\nlog 1\n{moves}')
    seen = [(t['x'] >> 4, t['y'] >> 4, *next((n['x'] >> 4, n['y'] >> 4, n['act'], n['c']) for n in t['npcs'] if n['type'] == FIGHTS)) for t in logged]
    starts = [i for i in range(1, len(seen)) if seen[i][4] == 1 and seen[i - 1][4] != 1]
    for a, b in zip(starts, starts[1:]):
        frames = [seen[min(b, a - 1 + round(3.2 * i))] for i in range(int((b - a) / 3.2) + 2)]
        yield dict(count=frames[0][5], frames=[f[:5] for f in frames])


def bubble(oracle, number, x):
    """Ticks from when Misery lifts her hand to when Toroko is caught, and how far up the two are 16 ticks apart."""
    logged = meet(oracle, number, (13, 9), f'npc {TOROKO} {x} 9\nevent {TOROKO} 1000\nnpc {MISERY} 7 9\nkeys - 1\ndo {MISERY} 15 2 0\nlog 1\nkeys - 140\n')
    path = [next(((n['x'], n['y'], n['act']) for n in t['npcs'] if n['type'] == BUBBLE), None) for t in logged]
    caught = next(i for i, p in enumerate(path) if p and p[2] == 2)
    return dict(x=x, caught=caught, up=[(path[caught][1] - p[1]) // 512 for p in path[caught::16] if p])


def main(oracle, source, out):
    game = Game(source)
    numbers = {s['file']: s['id'] for s in game.stages}
    fired, met = [*shots(game, random.Random(1)), *downward(game, random.Random(2))], list(enemies(game, random.Random(3)))
    with ThreadPoolExecutor(3) as pool:
        found = list(pool.map(lambda p: flights(run(oracle, p[1])), fired))
        paths = list(pool.map(lambda p: run(oracle, p[3]), met))
        acts = list(pool.map(lambda one: act_out(oracle, numbers, one), ACTS))
        keepers = list(pool.map(lambda one: keeper(oracle, numbers, one), KEEPER_MEETS))
        rooms = [s for s in game.stages if s['file'] in EVENTS and s['file'] != 'Shelt']
        rounds = [r for one in pool.map(lambda seed: list(fight(oracle, numbers['Barr'], seed)), range(8)) for r in one]
        bubbles = list(pool.map(lambda x: bubble(oracle, numbers['Barr'], x), (5, 9, 13)))
        moved = dict(zip((s['file'] for s in rooms), pool.map(lambda s: settled(oracle, game, s), rooms)))
    result = dict(settled=moved, acts=acts, keeper=keepers, balrog=rounds, bubble=bubbles, shots=[dict(stage=stage, flights=f) for (stage, _), f in zip(fired, found)], enemies=[])
    for (kind, stage, tile, _), logged in zip(met, paths):
        # Until he dies, if he does: then everything stands still.
        logged = list(takewhile(lambda t: t['life'] > 0, logged))
        states = [[t['x'], t['y'], *next((n['x'], n['y'], n['act']) for n in t['npcs'] if n['type'] == kind)] for t in logged]
        result['enemies'].append(dict(type=kind, stage=stage, tile=tile, states=states[::KEEP],
                                      low=max(s[3] for s in states), high=min(s[3] for s in states),
                                      jumps=[i for i, (a, b) in enumerate(zip(states, states[1:])) if a[4] == 2 and b[4] == 3]))
    Path(out).write_text(json.dumps(result, separators=(',', ':')) + '\n')
    print(sum(map(len, found)), 'shots,', len(met), 'enemies')


if __name__ == '__main__':
    main(*sys.argv[1:])
