#!/usr/bin/env python3
"""Record how the original moves the player, for tests/player.cjs.

Usage: movement.py CSE2_DIR/game_english GAME_DIR OUT.json [2|3|4|5|6|7|8|9|10|11|12|13|14|15|16|17|18|19|20|21|22|25]   the chapter; see oracle.py and survey.py.
Random keys from random places in every room, with everything else removed. Where chapter 2
crosses from one part of the corridor to the next, he is sent across, too. From chapter 5, part B
(10) on, he has the Booster in two runs of three. In chapter 6 (12) the water stays where it is after two ticks: see WATER.
In its second part (13) he has the Air Tank, and the Artery, where he swims, is river.py's.
In chapters 7 and 8 (14 to 17) he has the Booster v0.8, the v2.0 or none, and presses his jump key with every arrow. In 18 he has none: Momorin has it.
Kept: the keys of each run, and the player's state after every eighth tick.
"""
import json
import random
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import core                          # noqa: E402
import corridor                      # noqa: E402
import grasstown                     # noqa: E402
import labyrinth                     # noqa: E402
import opening                       # noqa: E402
import outerwall                     # noqa: E402
import lastcave                      # noqa: E402
import plantation                    # noqa: E402
import sandzone                      # noqa: E402
import throne                        # noqa: E402
from oracle import run               # noqa: E402
from survey import Game              # noqa: E402

TILE = 0x2000
TICKS, KEEP, RUNS, EDGES = 320, 8, 5, 90
HOLDS = ['r', 'l', 'rz', 'lz', 'z', '-', 'u', 'd', 'lr', 'ru', 'ld']
WEIGHTS = [6, 6, 6, 6, 2, 2, 1, 1, 1, 1, 1]
ALL_WAYS = [*HOLDS, 'uz', 'dz', 'luz', 'rdz', 'lrz'], [2, 2, 5, 5, 3, 2, 1, 1, 1, 1, 1, 3, 3, 1, 1, 1]        # with the Booster v2.0
SEEN = 0xf013f                       # the flags our version has
WANTED = {'1': SEEN, '2': 0xf, '3': 0xf013f, '4': 0xf003f, '5': 0xf013f, '6': 0xf, '7': 0xf, '8': 0xf, '9': 0xf013f, '10': 0xf000f, '11': 0xf010f, '12': 0x10f, '13': 0xe0109, '14': 0xf013f, '15': 0xf, '16': 0xf, '17': 0xf013f, '18': 0xf003f, '19': 0xf013f, '20': 0xf010f, '21': 0xf000f, '22': 0xf000f, '25': 0xf000f}      # what must come up: chapter 2 has no water, and slopes only inside the eggs. Nor have the east of Grasstown and the Sand Zone
OPEN = 0, 1, 0x40, 0x60, 0xa0, 0xa1, 0xa2, 0xa3
TANK = 16
CAVES = lastcave.A, lastcave.B
AT_LAST = outerwall.A, outerwall.B, outerwall.C, plantation.A, plantation.C, *CAVES, throne.A, throne.D          # with the Air Tank and any of the Boosters
WATER = 191                          # the thing whose height is that of the water
KNOWN = {'Shelt', 'Mimi', 'MiBox', 'Pens1', 'Comu'}                    # rooms of chapter 1 that chapter 3 has, too


def rooms(game, chapter):
    """The stages in which he moves in this chapter for the first time."""
    if chapter is grasstown.C:                                         # all of Grasstown in other pieces, and at last inside the Shelter
        return [s for s in game.stages if s['file'] in ('Weed', 'Shelt')]
    if chapter is sandzone.A:
        return [s for s in game.stages if s['file'] in ('Sand', 'Curly', 'CurlyS')]
    if chapter is sandzone.B:
        return [s for s in game.stages if s['file'] in ('Sand', 'Jenka1', 'Dark')]
    if chapter is sandzone.C:
        return [s for s in game.stages if s['file'] in ('Sand', 'Gard', 'Jenka2')]
    if chapter is core.B:
        return [s for s in game.stages if s['file'] in ('River', 'Pixel')]
    if chapter is labyrinth.C:                                         # the shop is part A's
        return [s for s in game.stages if s['file'] == 'MazeM']
    known = KNOWN if chapter is grasstown.A else {'Shelt'}
    return [s for s in game.stages if s['file'] in chapter.EVENTS and s['file'] not in known]


def last_column(game, chapter, stage):
    """How many columns of it he can walk in. If the room goes on on the next tape, he is never at the last."""
    width = getattr(chapter, 'CUT', {}).get(stage, game.map(stage))[0] if chapter in (labyrinth.A, labyrinth.B, labyrinth.C, core.A, core.B) else game.map(stage)[0]
    last = chapter.PARTS[stage][-1][1] if stage in chapter.PARTS else width
    return last if last == width else last - 2


def first_column(chapter, stage):
    """The first where he can be. On the tape before this one the room began further left."""
    return chapter.FROM.get(stage, 0) + 5 if chapter is labyrinth.B and stage in chapter.FROM else getattr(chapter, 'WALLED', {}).get(stage, 0)


def near_rock(game, chapter, stage, x, y):
    """Is it beside what is rock in our room, and not in the original's? The bars of a jail are a thing there, and none are about here."""
    if any(kind == 222 and abs(i - x) < 2 and j - 2 <= y < j + 2 for i, j, flag, event, kind, bits in game.entities(stage)):
        return True
    if not hasattr(chapter, 'ROCK'):
        return False
    (w, h, tiles), tileset = game.map(stage), next(s['tileset'] for s in game.stages if s['file'] == stage)
    table = game.read(f"data/stage/{tileset}.pxa")
    return any(opening.is_beyond(chapter, stage, i, j) and i < w and j < h and table[tiles[j * w + i]] != 0x41
               for i in (x - 1, x, x + 1) for j in (y - 1, y, y + 1))


def best(chapter):
    """The best that he can have on."""
    return 0 if chapter is plantation.B else V2 + tank(chapter)


def tank(chapter):
    """Has he the Air Tank on?"""
    return TANK if chapter in (core.B, *AT_LAST) else 0


FLYING = labyrinth.B, labyrinth.C, core.A, core.B, *AT_LAST
V2 = 32


def booster(chapter, number):
    """What he has on in this run."""
    if chapter in AT_LAST:
        return (0, 1, V2, V2, V2, V2)[number % 6]
    return int(chapter in FLYING and number % 3 > 0)


def script(stage, x, y, start, keys, flies=0):
    return (f"warp {stage['id']} 0 {x} {y}\n{f'equip {flies}' + chr(10) if flies else ''}keys - 2\nclear\nput {' '.join(map(str, start))}\nlog 1\n"
            + ''.join(f'keys {k} {n}\n' for k, n in keys) + 'keys - 1\n')


def plan(game, chapter, chance):
    """(stage, start, keys, commands for the oracle) of every run."""
    for stage in rooms(game, chapter):
        w, h, tiles = game.map(stage['file'])
        if stage['file'] in (chapter.CUT if chapter in (labyrinth.C, core.A, core.B) else ()):
            h = chapter.CUT[stage['file']][1]
        end, begin = last_column(game, chapter, stage['file']), first_column(chapter, stage['file'])
        table = game.read(f"data/stage/{stage['tileset']}.pxa")
        clear = next(filter(None, ([(x, y) for y in range(1, h - 1) for x in range(begin + 3 if begin else 1, end - 1)
                 if all(table[tiles[(y + j) * w + x + i]] in OPEN for j in (-1, 0, 1) for i in (-1, 0, 1)[r:3 - r])
                 and not near_rock(game, chapter, stage['file'], x, y)]
                 for r in (0, 1))))              # the inside of an egg is not as wide
        for number in range(RUNS * (1 + (end - begin) * h // 1500) * (3 if chapter in FLYING else 1)):
            x, y = chance.choice(clear)
            start = [x * TILE + chance.randrange(-3000, 3000), y * TILE + chance.randrange(-3000, 3000),
                     chance.randrange(-812, 813), chance.randrange(-1535, 1536)]
            keys = []
            while sum(n for _, n in keys) < TICKS:
                keys.append((chance.choices(*(ALL_WAYS if chapter in AT_LAST else (HOLDS, WEIGHTS)))[0], chance.choice([1, 2, 5, 12, 30, 60])))
            yield (stage['file'], (begin, end, h), start, keys, script(stage, x, y, start, keys, booster(chapter, number) + tank(chapter)))


def crossings(game, chapter, chance):
    """From 4 to 8 tiles before each crossing to beyond it, and some turn back there."""
    for stage in (s for s in game.stages if s['file'] in chapter.PARTS and s['file'] not in getattr(chapter, 'LEVELS', {})):
        w, h, tiles = game.map(stage['file'])
        table = game.read(f"data/stage/{stage['tileset']}.pxa")
        parts = chapter.PARTS[stage['file']]
        for (_, end), (begin, _) in zip(parts, parts[1:]):
            for way in 'rl' * 5:
                ahead = 1 if way == 'r' else -1
                near = [(x, y) for y in range(1, h - 1) for x in (((begin + end) // 2 - ahead * d) for d in range(4, 9))
                        if all(table[tiles[(y + j) * w + x + i]] in OPEN for j in (-1, 0, 1) for i in (-1, 0, 1))
                        and not near_rock(game, chapter, stage['file'], x, y)]
                if chapter is core.B:                                  # nobody gets there against a current
                    near = [(x, y) for x, y in near if table[tiles[y * w + x]] != (0xa0 if way == 'r' else 0xa2)]
                if not near:                                           # over the ruins there is less room
                    near = [(x, y) for y in range(1, h - 1) for x in (((begin + end) // 2 - ahead * d) for d in range(4, 9))
                            if all(table[tiles[(y + j) * w + x]] in OPEN for j in (-1, 0, 1))]
                x, y = chance.choice(near)
                start = [x * TILE, y * TILE, ahead * chance.randrange(0, 813), 0]
                keys = [(k, chance.choice([5, 12, 30])) for _ in range(6) for k in (way, way + 'z')]
                if chance.random() < 0.6:
                    keys += [(k, chance.choice([5, 12, 30])) for _ in range(4) for k in ('lr'[way == 'l'], 'lr'[way == 'l'] + 'z')]
                yield (stage['file'], (first_column(chapter, stage['file']), w, h), start, keys, script(stage, x, y, start, keys, tank(chapter)))


def up_and_down(game, chapter, chance):
    """The Outer Wall is in pieces one above the other. From rows before each crossing to beyond it, down as he falls and up with the Booster."""
    for stage in (s for s in game.stages if s['file'] in getattr(chapter, 'LEVELS', {}) and not hasattr(chapter, 'HOMES')):
        w, h, tiles = game.map(stage['file'])
        table = game.read(f"data/stage/{stage['tileset']}.pxa")
        pieces = chapter.LEVELS[stage['file']]
        for (_, end, *_), (top, *_) in zip(pieces, pieces[1:]):
            for down in [True, False] * 6:
                middle = (top + end) // 2
                near = [(x, y) for y in (middle + (-d if down else d) for d in range(4, 9)) for x in range(3, w - 3)
                        if all(table[tiles[(y + j) * w + x + i]] in OPEN for j in (-1, 0, 1) for i in (-1, 0, 1))]
                near = [p for p in near if p[0] <= min(x for x, _ in near) + 14]        # close to the wall
                x, y = chance.choice(near)
                start = [x * TILE, y * TILE, 0, 0]
                keys = ([(k, chance.choice([5, 12, 30])) for _ in range(4) for k in chance.sample(['-', 'l', 'r', 'rz'], 4)] if down else
                        [(k, n) for _ in range(4) for k, n in (('u', 2), (chance.choice(['uz', 'luz', 'ruz']), 50), ('-', chance.choice([5, 30])))])
                yield (stage['file'], (0, w, h), start, keys, script(stage, x, y, start, keys, best(chapter)))


def from_home(game, chapter, chance):
    """The Plantation is in pieces beside and above one another. From near the end of each of their homes, everywhere and with everything."""
    for source, homes in getattr(chapter, 'HOMES', {}).items():
        stage = next(s for s in game.stages if s['file'] == source)
        w, h, tiles = game.map(source)
        table = game.read(f"data/stage/{stage['tileset']}.pxa")
        for x0, x1, y0, y1 in homes:
            sides = [('l', lambda x, y: x - x0, x0), ('r', lambda x, y: x1 - x, x1 < w), ('u', lambda x, y: y - y0, y0), ('d', lambda x, y: y1 - y, y1 < (h if chapter in (throne.A, throne.D) else 110))]
            for way, off, there in sides:
                near = [(x, y) for y in range(max(y0, 1), y1) for x in range(max(x0, 1), min(x1, w - 1)) if off(x, y) < 6
                        and all(table[tiles[(y + j) * w + x + i]] in OPEN for j in (-1, 0, 1) for i in (-1, 0, 1)) and not near_rock(game, chapter, source, x, y)]
                if chapter in CAVES and there and way in 'lr':        # the corridor along the top is two tiles high
                    near += [(x, y) for y in range(max(y0, 1), min(y1, 12)) for x in range(max(x0, 1), min(x1, w - 1)) if off(x, y) < 10
                             and all(table[tiles[(y + j) * w + x + i]] in OPEN for j in (0, 1) for i in (-1, 0, 1))] * 9
                if not there or not near:
                    continue
                for number in range(20):
                    x, y = chance.choice([p for p in near if number % 3 or p[1] < y0 + 3] or near)       # in its corners three meet
                    start = [x * TILE, y * TILE, 0, 0]
                    ahead = {'l': ['l', 'lz', 'luz'], 'r': ['r', 'rz', 'ruz'], 'u': ['uz', 'luz', 'ruz'], 'd': ['-', 'l', 'r']}[way]
                    back = {'l': ['r', 'rz'], 'r': ['l', 'lz'], 'u': ['-', 'l'], 'd': ['uz', 'ruz']}[way]
                    keys = [(k, chance.choice([5, 12, 30, 50])) for _ in range(3) for k in chance.sample(ahead, 3)] + [(k, chance.choice([5, 30, 50])) for _ in range(3) for k in back] * (number % 2)
                    if number % 3 == 0 and way in 'lr':
                        keys = [(way, 2), (way + 'z', 50), *keys]
                    yield (source, (0, w, h), start, keys, script(stage, x, y, start, keys, best(chapter)))


def through_the_cave(game, chapter, chance):
    """The narrow ways of the Last Cave from one piece to the next, there and back."""
    if chapter not in CAVES:
        return
    room = 'Priso1' if chapter is lastcave.A else 'Priso2'
    stage = next(s for s in game.stages if s['file'] == room)
    for x, y, keys in ((47, 28, ['r', 'rz', 'ruz']), (53, 28, ['l', 'lz', 'luz']), (54, 39, ['lz', 'luz']), (46, 39, ['rz', 'ruz']), (43, 54, ['rz', 'ruz']), (54, 54, ['lz', 'luz']), (94, 21, ['uz', 'luz', 'ruz']), (94, 48, ['uz', 'uz', 'luz']), (90, 49, ['uz', 'uz', 'ruz'])) if chapter is lastcave.B else (
            (46, 38, ['r', 'rz']), (54, 38, ['l', 'lz']), (46, 45, ['-', 'l', 'r']), (46, 50, ['uz', 'luz', 'ruz']), (61, 34, ['uz', 'uz', 'luz', 'ruz'])):
        for _ in range(8):
            start = [x * TILE, y * TILE, 0, 0]
            held = [(k, chance.choice([5, 12, 30, 50])) for _ in range(4) for k in chance.sample(keys, len(keys))]
            yield (room, (0, 100, 60), start, held, script(stage, x, y, start, held, best(chapter)))


def star_blocks(game, chapter):
    """One run each: onto a star block, against its side, and against it from below."""
    open_tile = (0, 1, 0x40)
    todo = {(0, -1): [('-', 20), ('r', 40), ('-', 20)], (-1, 0): [('r', 40), ('rz', 40)],
            (1, 0): [('l', 40), ('lz', 40)], (0, 1): [('-', 40), ('z', 40)]}
    for stage in rooms(game, chapter):
        w, h, tiles = game.map(stage['file'])
        table = game.read(f"data/stage/{stage['tileset']}.pxa")
        for at in range(len(tiles)):
            if table[tiles[at]] != 0x43:
                continue
            for (dx, dy), keys in list(todo.items()):
                x, y = at % w + dx, at // w + dy
                if first_column(chapter, stage['file']) <= at % w and not near_rock(game, chapter, stage['file'], x, y) and 0 < x < w - 1 and 0 < y < h - 1 and table[tiles[y * w + x]] in open_tile:
                    del todo[dx, dy]
                    start = [x * TILE, y * TILE, 0, 0]
                    yield (stage['file'], (0, w, h), start, keys, script(stage, x, y, start, keys, tank(chapter)))


def state(s):
    return [s['x'], s['y'], s['xm'], s['ym'], s['flag'] & SEEN, s['air']]


def edges(game, chapter, chance, done):
    """(stage, places, commands): one tick each from places just at the edges of every kind of tile."""
    across = [e + n for e in (-0x1a00, -0x1400, -0xa00, 0, 0xa00, 0x1400, 0x1a00) for n in (-1, 0, 1)]
    down = [e + n for e in (-0x1c00, -0x1800, -0x1000, -0xa00, 0, 0x1000, 0x1800, 0x1a00, 0x2000) for n in (-1, 0, 1)]
    for stage in rooms(game, chapter):
        w, h, tiles = game.map(stage['file'])
        table = game.read(f"data/stage/{stage['tileset']}.pxa")
        kinds = {}
        for y in range(3, min(h, getattr(chapter, 'CUT', {}).get(stage['file'], (0, h))[1]) - 3):
            for x in range(3, last_column(game, chapter, stage['file']) - 3):
                if near_rock(game, chapter, stage['file'], x, y):
                    continue
                kinds.setdefault(table[tiles[y * w + x]], []).append((x, y))
        places = []
        for kind in sorted(set(kinds) - done - {0, 1, 0x40} - ({0x42} if hasattr(chapter, 'ROCK') and chapter is not outerwall.B else set())):    # there it is a thing of ours that hurts
            done.add(kind)
            for _ in range(EDGES):
                x, y = chance.choice(kinds[kind])
                # A speed of -80 down is none after the tick's fall, so he is judged just where he is put.
                places.append([x * TILE + chance.choice(across), y * TILE + chance.choice(down),
                               chance.choice([0, 0, 0x300, -0x300]), chance.choice([-80, -80, -80, 0x300]), chance.choice('-lr')])
        if places:
            yield (stage['file'], places, f"warp {stage['id']} 0 {w // 2} {h // 2}\nkeys - 2\nclear\nlog 1\n"
                   + ''.join(f"put {x} {y} {xm} {ym}\nkeys {k} 1\n" for x, y, xm, ym, k in places))


def main(oracle, source, out, number='1'):
    game, chapter = Game(source), {'1': opening, '2': corridor, '3': grasstown.A, '4': grasstown.B, '5': grasstown.C, '6': sandzone.A, '7': sandzone.B, '8': sandzone.C, '9': labyrinth.A, '10': labyrinth.B, '11': labyrinth.C, '12': core.A, '13': core.B, '14': outerwall.A, '15': outerwall.B, '16': outerwall.C, '17': plantation.A, '18': plantation.B, '19': plantation.C, '20': lastcave.A, '21': lastcave.B, '22': throne.A, '25': throne.D}[number]
    wanted = WANTED[number]
    plans = [*plan(game, chapter, random.Random(1)), *star_blocks(game, chapter), *crossings(game, chapter, random.Random(5 if number == '8' else 3)),
             *up_and_down(game, chapter, random.Random(3)), *from_home(game, chapter, random.Random(3)),
             *through_the_cave(game, chapter, random.Random(3))]
    with ThreadPoolExecutor() as pool:
        # The Last Cave is full of spikes, which hurt him in ours as well.
        much = (lambda commands: commands.replace('clear\n', 'clear\nlife 999\n')) if chapter in CAVES else str
        results = list(pool.map(lambda p: run(oracle, much(p[4])), plans))
    runs, seen = [], 0
    for (stage, (first, w, h), start, keys, commands), logged in zip(plans, results):
        if not all((first and first * TILE + 0x3000) <= s['x'] < w * TILE and 0 <= s['y'] < h * TILE for s in logged):
            continue                     # began in the open air round a building, and fell off the map
        if len({(s['x'], s['y'], s['xm'], s['ym']) for s in logged}) == 1 and logged[0]['ym'] == start[3] and (start[2] or chapter is outerwall.B):
            continue                     # an event began where he was sent to, or he died there: he stands in the air
        if hasattr(chapter, 'ROCK') and (any(near_rock(game, chapter, stage, round(s['x'] / TILE), round(s['y'] / TILE)) for s in logged)
                                         or len({s['life'] for s in logged}) > 1 and chapter not in CAVES):
            continue                     # there is rock in ours, or it was hurt by a tile, and ours has a thing there
        if any(abs(b['x'] - a['x']) + abs(b['y'] - a['y']) > TILE for a, b in zip(logged, logged[1:])):
            continue                     # it was its end, and the game began anew
        states = [start + [0, 1000]] + [state(s) for s in logged]
        for s in states:
            seen |= s[4]
        hurt = [n for n, (a, b) in enumerate(zip([dict(life=999), *logged], logged), 1) if b['life'] < a['life']] if chapter in CAVES else []
        runs.append(dict(stage=stage, keys=keys, states=states[::KEEP], **({'hurt': hurt} if hurt else {}), **({'flies': 1} if any(f'\nequip {n}\n' in commands for n in (1, TANK + 1)) else {'flies': 2} if f'\nequip {TANK + V2}\n' in commands else {})))
    assert seen & wanted == wanted, f'never seen: {wanted & ~seen:x}'
    # What the chapters before have judged need not be judged again.
    before = {'1': (), '2': opening.EVENTS, '3': {**opening.EVENTS, **corridor.EVENTS},
              '4': {**opening.EVENTS, **corridor.EVENTS, **grasstown.A.EVENTS},
              '5': {**opening.EVENTS, **corridor.EVENTS, **grasstown.A.EVENTS, **grasstown.B.EVENTS},
              '6': {**opening.EVENTS, **corridor.EVENTS, **grasstown.A.EVENTS, **grasstown.B.EVENTS, **grasstown.C.EVENTS},
              '7': {**opening.EVENTS, **corridor.EVENTS, **grasstown.A.EVENTS, **grasstown.B.EVENTS, **grasstown.C.EVENTS, **sandzone.A.EVENTS},
              '8': {**opening.EVENTS, **corridor.EVENTS, **grasstown.A.EVENTS, **grasstown.B.EVENTS, **grasstown.C.EVENTS, **sandzone.A.EVENTS, **sandzone.B.EVENTS},
              '9': {**opening.EVENTS, **corridor.EVENTS, **grasstown.A.EVENTS, **grasstown.B.EVENTS, **grasstown.C.EVENTS, **sandzone.A.EVENTS, **sandzone.B.EVENTS, **sandzone.C.EVENTS},
              '10': {**opening.EVENTS, **corridor.EVENTS, **grasstown.A.EVENTS, **grasstown.B.EVENTS, **grasstown.C.EVENTS, **sandzone.A.EVENTS, **sandzone.B.EVENTS, **sandzone.C.EVENTS, **labyrinth.A.EVENTS}}
    before['11'] = {**before['10'], **labyrinth.B.EVENTS}
    before['12'] = {**before['11'], **labyrinth.C.EVENTS}
    before['13'] = {**before['12'], **core.A.EVENTS}
    before['14'] = {**before['13'], **core.B.EVENTS}
    before['15'] = {**before['14'], **outerwall.A.EVENTS}
    before['16'] = {**before['15'], **outerwall.B.EVENTS}
    before['17'] = {**before['16'], **outerwall.C.EVENTS}
    before['18'] = {**before['17'], **plantation.A.EVENTS}
    before['19'] = {**before['18'], **plantation.B.EVENTS}
    before['20'] = {**before['19'], **plantation.C.EVENTS}
    before['21'] = {**before['20'], **lastcave.A.EVENTS}
    before['22'] = {**before['21'], **lastcave.B.EVENTS}
    before['25'] = {**before['22'], **throne.A.EVENTS}
    before = before[number]
    done = {game.read(f"data/stage/{s['tileset']}.pxa")[t] for s in game.stages if s['file'] in before
            for t in game.map(s['file'])[2]}
    judged = []
    for stage, places, commands in edges(game, chapter, random.Random(2), done):
        logged = run(oracle, commands)
        assert len(logged) == len(places)
        judged.append(dict(stage=stage, places=places, states=[state(s) for s in logged]))
    water = {}
    if chapter is core.A:
        for s in rooms(game, chapter):
            w, h, _ = game.map(s['file'])
            last = run(oracle, f"warp {s['id']} 0 {w // 2} {h // 2}\nkeys - 1\nlog 1\nkeys - 1\n")[-1]
            water[s['file']] = next(n['y'] for n in last['npcs'] if n['type'] == WATER)
    Path(out).write_text(json.dumps(dict(**({'water': water} if water else {}), keep=KEEP, runs=runs, edges=judged), separators=(',', ':')) + '\n')
    print(len(runs), 'runs,', sum(n for r in runs for _, n in r['keys']), 'ticks,',
          sum(len(e['places']) for e in judged), 'places at an edge')


if __name__ == '__main__':
    main(*sys.argv[1:])
