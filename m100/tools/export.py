#!/usr/bin/env python3
"""Turn the original game's data into assembly tables for a chapter: 1 is the opening, 2 the Egg Corridor,
3 and 4 the first two parts of Grasstown.

    export.py GAME_DIR OUT_DIR [--chapter 1] [--limit BYTES]

Writes OUT_DIR/area.inc, tiles.inc with the scenery's pictures, from chapter 2 on title.inc with the title's, and area.json with
the original's numbers for each of ours, for the tests. They hold Cave Story's
data: never commit them.
SALVADOR names the ZX0 compressor (default ../tools/salvador).
"""
import argparse
import json
import os
import re
import struct
import subprocess
import sys
import tempfile
from collections import Counter
from itertools import product
from pathlib import Path
from types import SimpleNamespace
from art import APPEARS, BIG, FURNITURE, MASKED, PATTERNS, PLAYER, SOLID, STAR, STOREHOUSE, THINGS, Room, alike_in, picture_bytes, stands, title
import core
import corridor
import grasstown
import labyrinth
import monster
import opening
import outerwall
import lastcave
import sanctuary
import throne
import plantation
import sandzone
from opening import RUNS_EVENT, asks_first, check, commands, is_beyond, is_left_out, piece, rock, script, what_runs, whence, write_letters
from survey import DROPPED, Game, parse_events

HIDES = 0x4000
INTERACTS = 0x2000
FACES_RIGHT = 0x1000
SHORT = 0x80                                     # ours, with the row, from part 3C on: of most things there is no more to say than which way they look
BUSY = 0x80                                      # in KindTable: does something every frame, or shots hit it
SHOOTABLE = 0x20                                 # in npc.tbl, as are the next four
STOPS_SHOTS, SOLID_SOFT, SOLID_HARD, REAR_IS_SAFE = 0x04, 0x01, 0x40, 0x80
ARMOUR, SAFE_BEHIND = 0x08, 0x10                 # ours for two of them, in KindTable from chapter 2 on
VOICE = 0x06                                     # ours, in KindTable
LIFT = 25
SHELTER = 18                                     # it has no map: only text
CHAPTERS = {1: opening, 2: corridor, 3: grasstown.A, 4: grasstown.B, 5: grasstown.C, 6: sandzone.A, 7: sandzone.B, 8: sandzone.C, 9: labyrinth.A, 10: labyrinth.B, 11: labyrinth.C, 12: core.A, 13: core.B, 14: outerwall.A, 15: outerwall.B, 16: outerwall.C, 17: plantation.A, 18: plantation.B, 19: plantation.C, 20: lastcave.A, 21: lastcave.B, 22: throne.A, 23: throne.B, 24: throne.C, 25: throne.D, 26: sanctuary.A, 27: sanctuary.B, 28: sanctuary.C, 29: sanctuary.D, 30: sanctuary.E}
NOT_SHOWN = {359}                                # drops of water
MOVED_DOWN = {21: 1, 41: -1, 91: 1, 92: 1, 100: 1, 229: -1, 230: -1, 234: 1}            # tiles, by the first step of their routines
FALLS = {60, 61, 74, 79}                         # people, who come to stand on the ground below them
EGG = 175                                        # falls, too, but some hang from the roof
SPARKLE = 70                                     # the locket's is pushed up a quarter of a tile by a slope: it reaches as far
WIDE = 27                                        # a death trap: two tiles, so it is between them and reaches 16 pixels
HURTS = {27, 211}                                   # furniture that needs an entity all the same
ROUTINES = {86: 'ActHeart', 87: 'ActHeart', 1: 'ActEnergy', 4: 'ActSmoke', 32: 'ActBlink', 46: 'ActTrigger', 59: 'ActDoor', 64: 'ActCritter', 65: 'ActBat',
            60: 'ActKnocked', 61: 'ActKnocked', 69: 'ActMushroom', 70: 'ActBlink', 71: 'ActFish', 74: 'ActJack', 79: 'ActMahin',
            80: 'ActKeeper', 81: 'ActMushroom', 278: 'ActMushroom',
            12: 'ActBalrog', 18: 'ActOpens', 19: 'ActArrives', 63: 'ActAttacks', 66: 'ActBubble', 67: 'ActMisery', 68: 'ActFights'}
KEEPER = 80                                      # its knife does the harm, and shots stop at it always
ATTACKS = 63                                     # Toroko: shots always stop at her, too
SAME = {12: 68, 19: 68, 88: 83, 89: 83}          # Balrog and Igor, by the type that has the pictures
LOWER = 1                                        # and further down, in chapter 3's second part
SUNSTONE = 124
LEAF = 138                                       # of the Labyrinth's big door: half a tile from its place towards the other
BLOCKS = 149, 157                                 # of two by two tiles, that go to and fro there
DOUBLED = 0x40                                   # in BigPictures: a left half, in chapter 4
FORWARD = 0x80                                   # in BigPictures: reaches further up and, in chapter 1, forward
BEHEMOTH, IGOR = 2, 83                           # they reach further up than down, too
BIKE = 192                                       # as high up as down, though it is twice as high with somebody on it
SHIELD = 13                                      # its tile is solid from when it is there
EMPTY = bytes(8), 0                              # picture and attribute
FRAMES = 5 / 16                                  # ours to one of the original's 50 a second

# Commands and their argument bytes. Codes from 32 are letters, from DIGRAM pairs.
COMMANDS = {name: (code, size) for code, (name, size) in enumerate([
    ('END', 0), ('CLR', 0), ('NOD', 0), ('CLO', 0), ('KEY', 0), ('PRI', 0), ('FAO', 0), ('FAI', 0),
    ('MNA', 0), ('NL', 0), ('HMC', 0), ('SMC', 0), ('WAI', 1), ('FLJ', 2), ('FL+', 1), ('FL-', 1),
    ('EVE', 1), ('YNJ', 1), ('TRA', 4), ('CNP', 2), ('ANP', 2), ('DNP', 1), ('CMP', 3), ('MOV', 2),
    ('SOU', 1), ('QUA', 1), ('MYD', 1), ('MYB', 1), ('FON', 1), ('DO', 1), ('SAY', 1)])}
# Rare commands without arguments share one code.
DO = ['ML+', 'LI+', 'AM+', 'FOM', 'BSL', 'SVP', 'INI', 'LDP', 'ESC', 'CHAPTER']
LATER_DO = ['MM0', 'DNA', 'AE+']                 # from chapter 2 on, where some take an argument:
ARGUMENT = {'ML+': [0], 'AM+': [1], 'DNA': [0], 'NCJ': [0, 1], 'MNP': [0, 1, 2]}     # these of the original's
LATEST_DO = ['NCJ', 'MNP', 'NXT']               # and from chapter 3 on; NXT is ours: the next tape
RIVER_DO = ['WAS']                               # in the Waterway: wait until he stands
CAVE_DO = ['ZAM']                                # in the Last Cave: all weapons as they were at first
SAND_DO = ['TAM']                                # and in chapter 4: the Polar Star for the Machine Gun
ENDS = {'END', 'EVE', 'TRA', 'INI', 'LDP', 'ESC'}
ENTRY = 34051                                   # of a program that goes on from the tape before without its title, see ComesOn in game/main.asm
# The last tape of a chapter asks for the first of the next, see game/tape.inc. Part 9A ends its chapter for who has no Booster v2.0.
GOES_ON = {1: 'CAVE2', 2: 'CAVE3A', 5: 'CAVE4A', 8: 'CAVE5A', 11: 'CAVE6A', 13: 'CAVE7A', 16: 'CAVE8A', 19: 'CAVE9A', 20: 'CAV10A', 21: 'CAV10A', 25: 'CAV11A'}
DIGRAM = ord('z') + 1
IGNORED = DROPPED | {'EQ+', 'EQ-', 'FLA', 'SAT', 'UNI'}         # text is as fast as it can be here
BEFORE = {2: 4, 3: 7, 4: 13, 5: 13, 6: 13, 7: 12, 8: 12, 9: 12, 10: 12, 11: 12, 12: 12, 13: 12, 14: 12, 15: 12, 16: 12, 17: 12, 18: 12, 19: 12, 20: 12, 21: 12, 22: 12, 23: 12, 24: 12, 25: 12, 26: 12, 27: 12, 28: 12, 29: 12, 30: 12}                         # bytes of flags in the record that a chapter begins from
GONE = 248                                       # no flag, but asked for like one: is what is heard only once over? See TalkGone in main.asm
MIDDLE = 153                                     # an event of the Shack, 12 tiles from the left
NAMES_ENTITY = ('CNP', 'ANP', 'DNP', 'FON', 'BSL', 'MNP')


def who_names(faces):
    """Those names one after another, each with a 0 after it, and where each begins."""
    begins, names = {}, bytearray()
    for face in faces:
        if face not in begins:
            begins[face] = len(names)
            names += (face and face + ':').encode('ascii') + b'\0'
    return begins, names


GIVEN = {'IT': 'item', 'SK': 'skip', 'PS': 'slot'}


def flags_of(game, chapter, scripts=None):
    """Flags that can be set by the end of the chapter: by a script, or because a thing that carries
    one is shot or removed by a script. Those of the chapter before come first and keep their numbers.
    The parts of a chapter in parts all have the same."""
    if hasattr(chapter, 'KEPT'):                 # from chapter 4 on there is a list of its own
        return [0, *chapter.KEPT, *chapter.FLAGS]
    if hasattr(chapter, 'FLAGS'):
        return flags_of(game, chapter.BEFORE) + chapter.FLAGS
    scripts = scripts or {stage: script(game, stage) for stage in chapter.EVENTS}
    used = {stage: [c for n in numbers for c in commands(chapter, scripts, stage, n)] for stage, numbers in chapter.EVENTS.items()}
    found = {args[0] for stage in used for name, args in used[stage] if name == 'FL+'}
    for stage in used:
        if stage not in ('Head', 'Shelt'):
            removed = {args[0] for name, args in used[stage] if name == 'DNP'}
            found |= {flag for _, _, flag, event, kind, bits in game.entities(stage)
                      if flag and bits & HIDES and flag not in getattr(chapter, 'ALWAYS', ()) and (game.type_bits[kind] & SHOOTABLE or event in removed)}
    before = flags_of(game, CHAPTERS[chapter.CHAPTER - 1]) if chapter.CHAPTER > 1 else [0]
    # The skip flag comes last: a new game must not clear it.
    own = [*sorted(found), *(f'item{i}' for i in chapter.ITEMS), *(['slot1', 'skip5'] if chapter.CHAPTER == 1 else [])]
    return before + [flag for flag in own if flag not in before]


LCDSIZE = 768                                       # bytes of LCDShadow
MOSTINSTRIP = 832                                   # bytes of Frame, see map.inc
CHUNK = 30, 28                                      # tiles of a chunk of the map across and down, from chapter 8 on. As many as fit in Frame with its spare columns
CHUNKS = 4                                          # pointers to chunks for each row of them


def zx0(data):
    tool = os.environ.get('SALVADOR') or Path(__file__).resolve().parent / '../../tools/salvador'
    with tempfile.TemporaryDirectory() as folder:
        source, target = Path(folder, 'in'), Path(folder, 'out')
        source.write_bytes(bytes(data))
        subprocess.run([tool, source, target], check=True, capture_output=True)
        return target.read_bytes()


class Level:
    """One of a room's pieces that are one above the other, or beside one another, too. It counts its columns as the whole room does."""
    def __init__(self, whole, top, rows, columns):
        self.whole, self.top, self.w, self.h, self.columns = whole, top, whole.w, rows - top, columns

    def cell(self, x, y, tile=None):
        return self.whole.cell(x, y + self.top, tile)


class Area:
    def __init__(self, game, chapter):
        self.game, self.chapter, self.blocks = game, chapter, {}
        write_letters(game, chapter)
        self.scripts = {stage: script(game, stage) for stage in chapter.EVENTS}
        problems = check(game, self.scripts, chapter)
        if problems:
            sys.exit('\n'.join(problems))
        # A room that is too wide is several stages, which hold some of its columns each.
        self.cut = getattr(chapter, 'CUT', {})
        self.stages = [dict(s, file=s['file'] + (str(i + 1) if i else ''), source=s['file'], first=first, last=last,
                            rows=getattr(chapter, 'ROWS', {}).get(s['file'], {i: self.cut.get(s['file'], (0, None))[1]})[i],
                            top=getattr(chapter, 'TOP', {}).get(s['file'], 0), low=getattr(chapter, 'LOWS', {}).get(s['file'], {i: 0})[i])
                       for s in sorted(game.stages, key=lambda s: s['file'] == getattr(chapter, 'LAST_ROOM', None)) if s['file'] in chapter.EVENTS and (s['id'] != SHELTER or chapter.CHAPTER == 5)
                       for i, (first, last) in enumerate(chapter.PARTS.get(s['file'], [(getattr(chapter, 'FROM', {}).get(s['file'], 0), self.cut.get(s['file'], game.map(s['file']))[0])]))]
        self.levels = getattr(chapter, 'LEVELS', {})                # a room in pieces one above the other: rows and columns of each
        for s in self.stages:
            if s['source'] in self.levels:
                piece = [one for one in self.stages if one['source'] == s['source']].index(s)
                s['top'], s['rows'], *s['columns'] = self.levels[s['source']][piece]
                if chapter.CHAPTER > 16:         # and in which columns and rows he is there: up to
                    s['home'] = chapter.HOMES[s['source']][piece]
        self.stage_names = [s['file'] for s in self.stages]
        self.source = {s['file']: s['source'] for s in self.stages} | {'Head': 'Head', 'Shelt': 'Shelt'}
        self.without = getattr(chapter, 'WITHOUT', set())          # commands that this program does not know
        self.do = [name for name in [*DO, *(LATER_DO if chapter.CHAPTER > 1 else ()), *(LATEST_DO if chapter.CHAPTER > 2 else ()), *(SAND_DO if chapter.CHAPTER > 5 else ()),
                                 *(RIVER_DO if chapter.CHAPTER > 12 else ()), *(CAVE_DO if chapter.CHAPTER in (21, 26, 27) else ())]
                   if name not in self.without]
        if chapter.CHAPTER in GOES_ON:                                 # what asks for the tape of the next chapter: a page, for which chapter 2 has no room, and the tape
            self.do += ['TAPE'] if chapter.CHAPTER == 2 else ['PUT', 'TAPE']
        self.voices = getattr(chapter, 'VOICES', {})
        self.same = getattr(chapter, 'SAME', SAME)
        self.teleporter = max(chapter.PROGRAM_TEXT['StageSelect'])       # what it says, and by that where it leads
        self.who_at, self.who_names = who_names([*chapter.FACES.values(), *self.voices.values()])
        self.flags = flags_of(game, chapter, self.scripts)
        # What waits for a flag that only a later part of the chapter sets has no place in this one.
        self.can_be_set = set(self.flags)
        if hasattr(chapter, 'FLAGS'):
            whole = SimpleNamespace(CHAPTER=1, EVENTS=chapter.EVENTS, ITEMS=[], NOT_YET=chapter.NOT_YET, INSTEAD=chapter.INSTEAD, OWN=getattr(chapter, 'OWN', {}),
                                    PIECES=getattr(chapter, 'PIECES', {}), ALWAYS=chapter.ALWAYS if chapter.CHAPTER > 13 else ())
            given = {GIVEN[name[:2]] + str(args[0]) for stage in chapter.EVENTS for n in chapter.EVENTS[stage]
                     for name, args in commands(chapter, self.scripts, stage, n) if name in ('IT+', 'SK+', 'PS+')}
            before = [0, *chapter.KEPT] if hasattr(chapter, 'KEPT') else flags_of(game, chapter.BEFORE)
            self.can_be_set = {*before, *getattr(chapter, 'EARLIER', ()), *flags_of(game, whole, self.scripts), *given, *chapter.HAS_FLAGS, *getattr(chapter, 'SETS', ())}         # SETS: what the program sets by itself
            if hasattr(chapter, 'KEPT'):         # set here, but nobody asks for them any more
                self.can_be_set -= chapter.NEVER_ASKED | {'slot1', 'skip5'}
            assert self.can_be_set <= set(self.flags), self.can_be_set - set(self.flags)
            self.can_be_set -= chapter.GONE
        self.find_entities()
        self.find_events()
        self.find_tiles()

    def numbers(self, stage):
        return self.chapter.EVENTS.get(self.source[stage], [])

    def commands(self, stage):
        for n in self.numbers(stage):
            yield from commands(self.chapter, self.scripts, self.source[stage], n)

    def find_entities(self):
        self.entities, self.first_thing, self.listed_at = {}, {}, {}
        kinds = {(kind, False) for kind in {0} | self.chapter.MADE}      # (type, is it drawn into the map)
        for s in self.stages:
            stage, source = s['file'], s['source']
            named = {args[0] for name, args in self.commands(stage) if name in NAMES_ENTITY and args[0]}
            wanted = set(named)
            kept, before, passed, last = [], 0, 0, None
            width, _, tiles = self.game.map(source)
            table = self.game.read(f"data/stage/{s['tileset']}.pxa")
            # Those of a room in parts are numbered through, so that each part's follow one another.
            placed = self.game.entities(source) + getattr(self.chapter, 'ADDED', {}).get(source, [])
            moved = getattr(self.chapter, 'MOVED', {}).get(source, {})         # who comes along with him has to be on the piece where he begins
            placed = [(*moved.get(tuple(one[:2]), one[:2]), *one[2:]) for one in placed]
            if source in self.levels:
                placed = sorted(placed, key=lambda e: e[1])
                if self.chapter.CHAPTER > 16:             # there by the first piece that has it, then by the last. Between those of a piece there may be some that it has not
                    pieces = [one for one in self.stages if one['source'] == source]
                    has = lambda e: [i for i, one in enumerate(pieces) if self.is_on(one, *e[:2])] or [99]
                    placed = sorted(placed, key=lambda e: (has(e)[0], has(e)[-1], e[1]))
            elif source in self.chapter.PARTS:
                high = min(getattr(self.chapter, 'ROWS', {}).get(source, [0]))       # what only the high parts have comes first
                if source in getattr(self.chapter, 'LOWS', {}):          # there by the first piece that has it, then by the last
                    pieces = [one for one in self.stages if one['source'] == source]
                    has = lambda e: [i for i, one in enumerate(pieces) if one['first'] <= e[0] < one['last'] and one['low'] <= e[1] < one['rows']] or [99]
                    placed = sorted(placed, key=lambda e: (has(e)[0], has(e)[-1], e[0]))
                else:
                    placed = sorted(placed, key=lambda e: (e[1] < high, e[0]))
            crowds, at = Counter(), []
            for x, y, flag, event, kind, bits in placed:
                if (source, flag) in getattr(self.chapter, 'CROWDS', {}):    # of so many that come with a flag we have one
                    crowds[flag] += 1
                    if crowds[flag] % self.chapter.CROWDS[source, flag] != 2:
                        continue
                until = bits & APPEARS and flag in getattr(self.chapter, 'UNTIL', {})
                if until:                                                               # there from the beginning, until another flag is set
                    flag, bits = self.chapter.UNTIL[flag], bits & ~APPEARS | HIDES
                if kind in getattr(self.chapter, 'HEARS', ()):           # in the original its program sees to that
                    bits |= INTERACTS
                runs = bits & RUNS_EVENT and event in self.numbers(stage) + self.numbers('Head')
                # Type 0 is a door drawn in the map, or a placeholder that a script may
                # turn into something.
                if not (kind or runs or event in wanted) or {(stage, event, kind), (source, event, kind)} & self.chapter.UNREACHABLE or is_beyond(self.chapter, source, x, y):
                    continue
                if (source, x, y) in getattr(self.chapter, 'BURIED', ()):
                    continue
                if kind in getattr(self.chapter, 'ON_HIM', ()) or bits & HIDES and flag in getattr(self.chapter, 'ALWAYS', ()):
                    continue
                if bits & APPEARS and self.chapter.CHAPTER > 4 and flag in self.chapter.ALWAYS:
                    flag, bits = 0, bits & ~APPEARS
                if bits & APPEARS and flag not in self.can_be_set or kind in NOT_SHOWN | self.chapter.EVERYWHERE:
                    continue
                if kind in getattr(self.chapter, 'WIPED', ()):           # drawn, and what wipes it away comes with the flag that hides it
                    bits = bits & ~HIDES | (APPEARS if bits & HIDES else 0)
                drawn = not until and kind not in getattr(self.chapter, 'WIPED', ()) and stands(kind, bits, getattr(self.chapter, 'MOVES', ()))
                assert not drawn or flag not in self.can_be_set - {0} or not bits & (HIDES | APPEARS), (stage, kind, flag, 'this can go away')
                if drawn and not runs and event not in wanted and kind not in HURTS:
                    continue
                if bits & RUNS_EVENT and not runs and event not in wanted:
                    event = 0
                if bits & RUNS_EVENT and not runs and self.chapter.CHAPTER > 5:      # a script only calls it by that number
                    bits &= ~RUNS_EVENT
                assert not bits & 255
                if kind != 21 or bits & FACES_RIGHT:
                    y += MOVED_DOWN.get(kind, 0)
                if not kind and bits & FACES_RIGHT and self.chapter.CHAPTER > 4:         # the other chapters are to stay as they were sent
                    y += 1
                while (kind in FALLS or kind == EGG and not bits & FACES_RIGHT) and table[tiles[(y + 1) * width + x]] & 0xdf not in range(SOLID, 0x58):
                    y += 1
                moved = getattr(self.chapter, 'OUT_OF_ROCK', {})
                across, down = moved.get((source, x, y), moved.get((source, x, y, event), (0, 0)))
                x, y = x + across, y + down
                if self.is_on(s, x, y) if self.chapter.CHAPTER > 16 else s['first'] <= x < s['last'] and s['low'] <= y < (s['rows'] or 999) and (source not in self.levels or s['top'] <= y):
                    assert not kept or last == passed - 1 or self.chapter.CHAPTER > 16, (stage, x, y, 'its things do not follow one another')
                    kept.append((x - s['first'], y - s['top'], (kind, drawn), event, flag, bits))
                    kinds.add((kind, drawn))
                    at.append(passed)
                    last = passed
                before += not kept
                passed += 1
                named.discard(event)
            assert not named, (stage, named)
            self.entities[stage] = kept
            self.first_thing[stage], self.listed_at[stage] = before, at
            kinds |= {(args[1], False) for name, args in self.commands(stage) if name == 'CNP'}
        shown = {kind for kind, drawn in kinds if not drawn}
        self.pictures = {kind: THINGS[kind][:getattr(self.chapter, 'POSES', {}).get(kind)] for kind in sorted(THINGS) if kind in shown}
        self.pictures |= {kind: STOREHOUSE[kind] for kind in STOREHOUSE if kind in self.pictures and self.chapter.CHAPTER == 8}
        self.pictures |= getattr(self.chapter, 'POSED', {})
        self.big = {kind: BIG[kind] for kind in sorted(BIG) if kind in {self.same.get(kind, kind) for kind in shown}}
        # Types that look and behave the same share a number.
        self.records, self.kinds = [], {}
        for kind in sorted(kinds):
            record = self.record(*kind)
            if record not in self.records:
                self.records.append(record)
            self.kinds[kind] = self.records.index(record)
        self.sounds = sorted({args[0] for stage in [*self.stage_names, 'Head', 'Shelt'] for name, args in self.commands(stage) if name == 'SOU'} | ({20} if hasattr(self.chapter, 'DRINKS') else set()))

    @staticmethod
    def is_on(piece, x, y):
        """Does this piece have the place? It is one of the whole room."""
        first, last = piece.get('columns', (piece['first'], piece['last']))
        return first <= x < last and piece['top'] <= y < (piece['rows'] or 999)

    def numbers_of(self, kind):
        """A type's numbers from npc.tbl. The parts of a boss are no types in the original: the chapter has theirs."""
        if kind in getattr(self.chapter, 'INVENTED', {}):
            return SimpleNamespace(**self.chapter.INVENTED[kind])
        t, n = self.game.read('data/npc.tbl'), len(self.game.type_bits)
        experience, damage = (struct.unpack_from('<i', t, at * n + 4 * kind)[0] for at in (8, 12))
        up = getattr(self.chapter, 'RAISED', {}).get(kind, 0)            # so many of its pixels is our middle of it higher
        box, view = ([front, top - up, back, bottom + up] for front, top, back, bottom in (t[at * n + 4 * kind:][:4] for at in (16, 20)))
        return SimpleNamespace(exp=experience, damage=damage, box=box, view=view, hit=t[5 * n + kind], dies=t[6 * n + kind],
                               bits=self.game.type_bits[kind], life=self.game.type_life[kind])

    def record(self, kind, drawn):
        """A type's routine, first picture and numbers, as KindTable in area.inc holds them."""
        is_like = self.numbers_of(kind)
        experience, damage, (front, top, back, bottom) = is_like.exp, is_like.damage, is_like.box
        if kind == WIDE:
            front = (front + back) // 2
        picture = 0
        if kind in self.pictures and not drawn:
            picture = 1 + sum(len(pictures) for number, pictures in self.pictures.items() if number < kind)
        if kind in self.chapter.LOOKS_LIKE:
            other, skipped = self.chapter.LOOKS_LIKE[kind]
            picture = self.record(other, drawn)[1] + skipped
        shown = self.same.get(kind, kind)
        if shown in self.big:
            picture = self.big_pictures()[0] + sum(len(pictures) for number, pictures in self.big.items() if number < shown)
        routine, flags = {**ROUTINES, **self.chapter.ROUTINES}.get(kind, 'ActNothing'), is_like.bits & 255
        if kind in (KEEPER, ATTACKS):
            flags |= SHOOTABLE
        if kind in getattr(self.chapter, 'TARGETS', ()):          # its routine makes it that in the original
            flags = flags & ~STOPS_SHOTS | SHOOTABLE
        if kind == KEEPER:
            damage = 0
        if kind == SPARKLE:
            top += 4
        if self.chapter.CHAPTER > 1:
            flags = (flags & (SHOOTABLE | SOLID_SOFT | SOLID_HARD) | (ARMOUR if flags & STOPS_SHOTS else 0)
                     | (SAFE_BEHIND if flags & REAR_IS_SAFE else 0))
        assert flags < BUSY
        # What it sounds like when it is hit: 70 to 72, small to big, and 50 to 52 when it dies.
        # Only the mushroom mixes them, and small is what one hears last.
        voice = max(0, min(2, is_like.hit - 70, is_like.dies - 50)) if flags & SHOOTABLE else 0
        flags = flags & ~VOICE | voice << 1
        if routine != 'ActNothing' or flags & SHOOTABLE or self.chapter.CHAPTER > 1 and flags & ARMOUR:
            flags |= BUSY
        return (routine, picture, front, top, bottom, flags,
                min(255, self.chapter.LIVES.get(kind, is_like.life)), self.chapter.HARM.get(kind, damage), getattr(self.chapter, 'WORTH', {}).get(kind, experience))

    def find_events(self):
        """Our numbers for events. The head's come first and are the same in every stage."""
        self.events = {'Head': sorted(self.numbers('Head')) + ['arrive'] + (['alone'] if self.chapter.NO_RECORD else []) + (
            ['next'] if 'NXT' in self.do and self.chapter.CHAPTER < 30 else []) + (['drink'] if hasattr(self.chapter, 'DRINKS') else [])}
        self.scripted = {}
        for stage in self.stage_names:
            source = self.source[stage]
            scripts = [n for n in sorted(self.numbers(stage)) if not 90 <= n <= 99 or (source, n) in self.chapter.ARRIVALS]
            if any(name == 'SLP' for name, _ in self.commands(stage)):
                scripts.append('depart')
            if stage in getattr(self.chapter, 'ONCE', {}):
                scripts.append('rest')
            self.scripted[stage] = len(scripts)
            others = {e[3] for part in self.stage_names if self.source[part] == source
                      for e in self.entities[part] if e[5] & RUNS_EVENT or e[3] >= 100}
            self.events[stage] = scripts + sorted(others - set(scripts) - set(self.events['Head']))

    def event(self, stage, number):
        if isinstance(number, tuple):                              # of another room
            return self.event(*number)
        if number in self.events['Head']:
            return self.events['Head'].index(number)
        if number not in ('depart', 'rest') and 90 <= number <= 99 and (self.source[stage], number) not in self.chapter.ARRIVALS:
            return self.event(stage, 'arrive')
        return len(self.events['Head']) + self.events[stage].index(number)

    def merge(self, most):
        """So many different tiles, and no more: of any two that do the same the one is drawn as the other where that changes the fewest dots in all rooms."""
        count = Counter(room.cell(x, y) for room in self.rooms.values() for y in range(room.h) for x in range(*getattr(room, 'columns', (0, room.w))))
        for name, room in self.rooms.items():
            count.update(room.cell(*item[2]) for n in self.numbers(name) for item in self.raw_event(self.source[name], n) if item[:2] == ('cmd', 'CMP'))
        others = lambda a, b: sum(bin(p ^ q).count('1') for p, q in zip(a[0], b[0])) * count[a]
        self.merged = {}
        while len({EMPTY, *count}) > most:
            dots, one, other = min((others(a, b), a, b) for a in count for b in count if a != b and EMPTY not in (a, b) and a[1] == b[1])
            self.merged |= {tile: other for tile, now in self.merged.items() if now == one} | {one: other}
            count[other] += count.pop(one)
        for room in {id(one): one for one in (getattr(room, 'whole', room) for room in self.rooms.values())}.values():
            room.cell = lambda *args, cell=room.cell: self.merged.get(tile := cell(*args), tile)

    def find_tiles(self):
        """Number every different pair of picture and attribute from 1. 0 is off the map."""
        self.rooms = {s['file']: Room(self.game, dict(s, file=s['source']), s['first'], s['last'], s['rows'],
                                      getattr(self.chapter, 'WALLED', {}).get(s['source'], 0), getattr(self.chapter, 'MOVES', ()),
                                      rock(self.chapter, s['source']), s['top'], drained=getattr(self.chapter, 'DRAINED', False), hurting=getattr(self.chapter, 'HURTING', False),
                                      alike=alike_in(self.game, self.chapter, s['source']),
                                      always=self.chapter.ALWAYS if self.chapter.CHAPTER > 18 else ()) for s in self.stages if s['source'] not in self.levels}
        for source in self.levels:               # nothing has an edge where a piece ends
            whole = Room(self.game, next(s for s in self.stages if s['source'] == source) | {'file': source}, moves=getattr(self.chapter, 'MOVES', ()),
                         added=[one for one in getattr(self.chapter, 'ADDED', {}).get(source, []) if one[4] in getattr(self.chapter, 'WIPED', ())],
                         **dict(filled=rock(self.chapter, source), always=self.chapter.ALWAYS, hurting=self.chapter.HURTING, drained=getattr(self.chapter, 'DRAINED', False)) if self.chapter.CHAPTER > 16 else {})
            self.rooms |= {s['file']: Level(whole, s['top'], s['rows'], s['columns']) for s in self.stages if s['source'] == source}
        self.rooms = {name: self.rooms[name] for name in self.stage_names}
        if hasattr(self.chapter, 'MOST_TILES'):
            self.merge(self.chapter.MOST_TILES)
        self.low = {s['file']: s['low'] for s in self.stages}
        used, self.changing, self.turned = {EMPTY}, {}, {}
        for name, room in self.rooms.items():
            cells = {(x, y): room.cell(x, y) for y in range(self.low[name], room.h) for x in range(*getattr(room, 'columns', (0, room.w)))}
            changes = [item[2] for n in self.numbers(name) for item in self.raw_event(self.source[name], n) if item[:2] == ('cmd', 'CMP')]
            changes += getattr(self.chapter, 'CHANGED', {}).get(name, [])                # by the program
            if hasattr(self.chapter, 'OPENED'):                                    # in columns of this part
                first = next(one['first'] for one in self.stages if one['file'] == name)
                changes = [(x - first, y, tile) for x, y, tile in changes if 0 <= x - first < room.w and y < room.h]
            used |= set(cells.values()) | {room.cell(*args) for args in changes}
            used |= {room.cell(0, 0, cell[3]) for cell in getattr(self.chapter, 'TILES', {}).values()}
            # A star block that is shot leaves an empty tile.
            self.changing[name] = {at for at, (_, kind) in cells.items() if kind == STAR} | {(x, y) for x, y, _ in changes}
            self.turned[name] = [(x, y, room.cell(x, y, tile)) for x, y, tile in changes]
        # What differs between two rooms with one map can change, too.
        self.twins = []
        for name, other in getattr(self.chapter, 'TWINS', {}).items():
            room, first = self.rooms[name], self.rooms[other]
            assert (room.w, room.h) == (first.w, first.h) and not self.changing[name] and not self.changing[other]
            found = [(x, y) for y in range(room.h) for x in range(room.w) if room.cell(x, y) != first.cell(x, y)]
            self.changing[other] = set(found)
            self.twins += [(name, other, x, y) for x, y in found]
        # A shield is a tile, too. A script may turn a thing that is nothing yet into one.
        self.shield = picture_bytes(PATTERNS['shield']), SOLID
        for name in self.rooms:
            shields = {args[0] for command, args in self.commands(name) if command == 'CNP' and args[1] == SHIELD}
            down = range(getattr(self.chapter, 'WALLROWS', 1))   # the thing at its top stands for all of a wall
            found = {(x, y + d) for x, y, (kind, _), event, *_ in self.entities[name] if kind == SHIELD or event in shields for d in down}
            self.changing[name] |= found
            self.turned[name] += [(x, y, self.shield) for x, y in sorted(found)]
        used |= {self.shield} if self.chapter.CHAPTER in (2, 10, 21) else set()
        self.tiles = sorted(used, key=lambda tile: (tile != EMPTY, tile[1], tile[0]))
        assert len(self.tiles) < 96                  # the most PaintMap can reach
        self.tile_number = {tile: i for i, tile in enumerate(self.tiles, 1)}

    def map(self, stage):
        """Width, height, blocks, and a ZX0 stream: the block numbers row by row, then every
        block's top left tile, top right, bottom left, bottom right. A block with a tile
        that can change is used once only, so that changing it changes one place."""
        room = self.rooms[stage['file']]

        def tile(x, y):
            return self.tile_number[room.cell(min(x, room.w - 1), min(y, room.h - 1))]
        own = {(x // 2, y // 2) for x, y in self.changing[stage['file']]}
        cells = [(tile(x, y), tile(x + 1, y), tile(x, y + 1), tile(x + 1, y + 1),
                  (x // 2, y // 2) if (x // 2, y // 2) in own else (-1, -1))
                 for y in range(self.low[stage['file']], room.h, 2) for x in range(*getattr(room, 'columns', (0, room.w)), 2)]
        blocks = sorted(set(cells))
        assert len(blocks) <= 256
        self.blocks[stage['file']] = blocks
        number = {block: i for i, block in enumerate(blocks)}
        data = [number[c] for c in cells] + [block[corner] for corner in range(4) for block in blocks]
        return room.w, room.h, len(blocks), zx0(data), len(cells)

    def bands(self, source):
        """The same from part 7C on: bands, which the pieces of a room share where they overlap. Each is how many blocks it is high, at which it
        begins from the left, how many it has in a row but for one, and a ZX0 stream, the four tiles of every block, row by row. What is to the
        left of its first one looks like that, and what is to the right of its last one like that. Gives them by the row where they begin."""
        pieces = [(self.rooms[s['file']], s['top']) for s in self.stages if s['source'] == source]
        ends, found = sorted({row for room, top in pieces for row in (top, top + (room.h + 1 & ~1))}), {}
        for begin, end in zip(ends, ends[1:]):
            here = [(room, top) for room, top in pieces if top <= begin and end <= top + (room.h + 1 & ~1)]
            columns = [getattr(room, 'columns', (0, room.w + 1 & ~1)) for room, _ in here]
            left, right = min(c[0] for c in columns) // 2, max(c[1] for c in columns) // 2
            room, top = here[0]
            block = lambda x, y: tuple(self.tile_number[room.cell(min(2 * x + dx, room.w - 1), min(y - top + dy, room.h - 1))] for dy in (0, 1) for dx in (0, 1))
            rows = [[block(x, y) for x in range(left, right)] for y in range(begin, end, 2)]
            while rows:
                high = len(rows)
                while True:
                    first = min(next((x for x, one in enumerate(row) if one != row[0]), len(row)) for row in rows[:high]) - 1
                    last = max(next((x for x in range(len(row) - 1, -1, -1) if row[x] != row[-1]), -1) for row in rows[:high]) + 1
                    first, last = max(0, min(first, last)), min(last, right - left - 1)
                    if 4 * high * (last - first + 1) <= MOSTINSTRIP:
                        break
                    high -= 1
                assert first + left >= max(c[0] for c in columns) // 2 and last + left < min(c[1] for c in columns) // 2, (source, begin, end, first + left, last + left, columns)
                found[begin] = [high, first + left, last - first, *zx0([tile for row in rows[:high] for one in row[first:last + 1] for tile in one])]
                rows, begin = rows[high:], begin + 2 * high
        for room, _ in pieces:
            every = [tuple(self.tile_number[room.cell(min(x + dx, room.w - 1), min(y + dy, room.h - 1))] for dy in (0, 1) for dx in (0, 1))
                     for y in range(0, room.h, 2) for x in range(*getattr(room, 'columns', (0, room.w)), 2)]
            self.numbers_well(every, source, True, True, True)
        return found

    def chunks(self, source):
        """The same from chapter 8 on, whose rooms' pieces are beside one another, too: chunks, all of them as large but for those of a room that is not
        as wide. The last of a row goes on as the room's last column. Each is a ZX0 stream, the four tiles of every block, row by row. Gives them by rows of chunks, and of each piece the
        first chunk that it needs, and how many blocks to the left of it and above are not on it."""
        pieces = [s for s in self.stages if s['source'] == source]
        whole = self.rooms[pieces[0]['file']]
        whole, top = (whole.whole, min(s['top'] for s in pieces)) if source in self.levels else (whole, 0)
        wide, high = CHUNK
        block = lambda x, y: tuple(self.tile_number.get(whole.cell(min(x + dx, whole.w - 1), min(y + dy, whole.h - 1)), 0) for dy in (0, 1) for dx in (0, 1))
        rows = [[zx0([tile for y in range(down, down + high, 2) for x in range(across, across + wide if whole.w > wide else whole.w, 2) for tile in block(x, y)])
                 for across in range(0, whole.w, wide)] for down in range(top, max(s['rows'] or whole.h for s in pieces), high)]
        if len(rows) > 1 and len(rows[0]) < CHUNKS and self.chapter.CHAPTER > 25:       # a shaft: nobody asks for what is beside it
            rows = [row + [b''] * (CHUNKS - len(row)) for row in rows]
        assert len(rows) == 1 or len(rows[0]) == CHUNKS, source
        begins = {}
        for s in pieces:
            room, left, down = self.rooms[s['file']], s.get('columns', (0,))[0], s['top'] - top
            assert not (left | down) & 1
            every = [block(x, y) for y in range(s['top'], s['top'] + room.h, 2) for x in range(*getattr(room, 'columns', (0, room.w)), 2)]
            assert all(all(one) for one in every), s['file']
            self.numbers_well(every, s['file'], True, True, True)
            begins[s['file']] = down // high * CHUNKS + left // wide, left % wide // 2, down % high // 2
        return rows, begins

    def strips(self, source):
        """The same from part B on, where the program numbers the blocks: strips, which the parts of a room share where they
        overlap and are as high. Each is its width in blocks and a ZX0 stream, the four tiles of every block, column by column.
        Gives them by their height, the highest first, and the column where they begin. A block with a tile that can change must look like no other.
        If some parts are without their upper rows, every strip is as high as the room, and each part takes from it what it has."""
        found, whole = {}, None
        if source in getattr(self.chapter, 'LOWS', {}):
            whole = Room(self.game, next(s for s in self.game.stages if s['file'] == source), 0, *self.cut[source], 0, (), rock(self.chapter, source),
                         hurting=getattr(self.chapter, 'HURTING', False), alike=alike_in(self.game, self.chapter, source))
        for stage in (s for s in self.stages if s['source'] == source):
            room, first, last = self.rooms[stage['file']], stage['first'], stage['last']
            columns = [[tuple(self.tile_number[room.cell(min(x + dx, room.w - 1), min(y + dy, room.h - 1))] for dy in (0, 1) for dx in (0, 1))
                        for y in range(stage['low'], room.h, 2)] for x in range(0, room.w, 2)]
            every = [block for column in columns for block in column]
            if self.chapter.CHAPTER < 6:             # from chapter 4 on SetTile gives a block that changes a number of its own
                assert all(every.count(columns[x // 2][y // 2]) == 1 for x, y in self.changing[stage['file']]), stage['file']
            self.numbers_well(every, stage['file'], self.chapter.CHAPTER > 4, self.chapter.CHAPTER > 6, self.chapter.CHAPTER > 12)
            if whole:
                assert not first % 2 and not last % 2
                columns = [[tuple(self.tile_number.get(whole.cell(x + dx, y + dy), 0) for dy in (0, 1) for dx in (0, 1)) for y in range(0, whole.h, 2)]
                           for x in range(first, last, 2)]
                assert [block for column in columns for block in column[stage['low'] // 2:room.h // 2]] == every, stage['file']
                room = whole
            cuts = [c for c in getattr(self.chapter, 'STRIPS', {}).get(source, []) if first < c < last]
            for begin, end in zip([first, *cuts], [*cuts, last]):
                strip = [tile for column in columns[(begin - first) // 2:(end - first + 1) // 2] for block in column for tile in block]
                assert len(strip) <= MOSTINSTRIP and found.get((-room.h, begin), strip) == strip, (source, begin, len(strip))
                found[-room.h, begin] = strip
        return {begin: [len(strip) // 4 // ((1 - begin[0]) // 2), *zx0(strip)] for begin, strip in sorted(found.items())}

    def may_be(self, name):
        """All blocks that this room can have. From chapter 4 on also those that come of it when some of a block's star tiles are shot, or an event
        changes some, since there the blocks of all others that look the same stay as they are."""
        if self.chapter.CHAPTER < 6:
            return {block[:4] for block in self.blocks[name]}
        empty, stars = self.tile_number[EMPTY], {i for tile, i in self.tile_number.items() if tile[1] == STAR}
        turned = {}
        for x, y, tile in self.turned[name]:
            turned.setdefault((x // 2, y // 2, x % 2 + 2 * (y % 2)), set()).add(self.tile_number[tile])
        return {block for *tiles, at in self.blocks[name]
                for block in product(*({tile, *([empty] if tile in stars else ()), *turned.get((*at, corner), ())} for corner, tile in enumerate(tiles)))}

    def comes_of(self, name):
        """How many blocks more the program can make of this room's, from chapter 11's part B on: STEPS has groups of changes that can come in any order, of
        each only one, and that is a list of tiles that become others one after the other: column and row in the whole room, and tile."""
        room = self.rooms[name]
        first = next(one['first'] for one in self.stages if one['file'] == name)
        known, more = self.may_be(name), 0
        for group in getattr(self.chapter, 'STEPS', {}).get(self.source[name], []):
            most = 0
            for steps in group:
                now, made = {}, set()
                for x, y, tile in steps:
                    x -= first
                    if not 0 <= x < room.w or not y < room.h:
                        continue
                    now[x, y] = self.tile_number[room.cell(x, y, tile)]
                    left, up = x & ~1, y & ~1
                    made.add(tuple(now.get((min(left + dx, room.w - 1), min(up + dy, room.h - 1)), self.tile_number[room.cell(min(left + dx, room.w - 1), min(up + dy, room.h - 1))])
                                   for dy in (0, 1) for dx in (0, 1)))
                most = max(most, len(made - known))
            more += most
        return more

    @staticmethod
    def numbers_well(every, name, three, tall=False, four=False):
        """Do as LoadStage does: it looks for each block from the sum of its tiles on, and compares two, three or all of them."""
        def turned(x, times=1):
            return (x << times | x >> 8 - times) & 255
        compared, places, blocks = slice(1 - four, 4 if three else 3), {}, []
        for block in every:
            a, b, c, d = block
            if tall:                             # another sum for the part whose strips are as high as the zone
                at = turned((turned(a) ^ b) - c & 255) + d & 255
            else:
                at = turned(turned(a, 1 if three else 2) + b & 255) - c & 255
                at = (at if three else turned(at)) ^ d
            while at in places and blocks[places[at]][compared] != block[compared]:
                at = at + 1 & 255
            if at not in places:
                places[at] = len(blocks)
                blocks.append(block)
            assert blocks[places[at]] == block, f'{name}: {block} is taken for another. LoadStage needs another sum'

    def raw_event(self, stage, number):
        if (stage, number) in getattr(self.chapter, 'OWN', {}):
            own = self.chapter.OWN[stage, number]
            return own if isinstance(own, list) else [
                ('cmd', 'PRI', []), ('cmd', 'MSG', []), ('text', own), ('cmd', 'NOD', []), ('cmd', 'END', [])]
        if number == 'drink':                                      # as the original's list of items does it
            event = next(e[1] for e in parse_events(self.game.script('data/ArmsItem.tsc'), keep_breaks=True) if e[0] == self.chapter.DRINKS)
            # There everything stands still, as in every list of the original's.
            instead = {('cmd', 'WAI'): ('cmd', 'NOD', []), ('cmd', 'KEY'): ('cmd', 'PRI', [])}
            return [instead.get(item[:2], item) for item in event if item[:2] != ('cmd', 'FRE')]
        never = self.chapter.NOT_YET.get((stage, number), ())
        source, found = whence(self.chapter, stage, number)
        path = 'data/Head.tsc' if source == 'Head' else f'data/stage/{source}.tsc'
        event = next(e[1] for e in parse_events(self.game.script(path), keep_breaks=True) if e[0] == found)
        event = asks_first(event, getattr(self.chapter, 'ASKS', {}).get((stage, number)))
        event = [item for item in event if not is_left_out(self.chapter, source, item, never)]
        if (stage, number) in getattr(self.chapter, 'BY_WORDS', ()):      # letter after letter: a word at a time does as well
            event = by_words(event)
        if ('cmd', 'NUM', [0]) in event:         # the number that the last command had
            at = event.index(('cmd', 'NUM', [0]))
            more = next(item[2][1] for item in event if item[:2] == ('cmd', 'AM+'))
            event = [*event[:at - 1], ('text', f'{event[at - 1][1]}{more}{event[at + 1][1]}'), *event[at + 2:]]
        for i, item in enumerate(event):
            if item[:2] == ('cmd', 'FLJ') and item[2][0] in getattr(self.chapter, 'ALWAYS', ()):
                event = [*event[:i], ('cmd', 'EVE', item[2][1:])]
                break
        # The original gives a tile the picture before its own. Whoever does so for the second time finds that one there already.
        event = what_runs(self.chapter, piece(self.chapter, stage, number, event))
        times = getattr(self.chapter, 'TILES_BACK', {}).get((stage, number))
        if times:
            width, _, tiles = self.game.map(source)
            event = [('cmd', 'CMP', [*item[2], tiles[item[2][1] * width + item[2][0]] - times]) if item[:2] == ('cmd', 'SMP') else item for item in event]
        for command, more, *earlier in getattr(self.chapter, 'VIEW', {}).get((stage, number), ()):
            at = found_at(event, command) - sum(earlier)  # by so many (-1: after it), and a new line is one, too. None: that one goes
            event = [*event[:at], *([more] if more else []), *event[at + (not more):]]
        if (stage, number) in getattr(self.chapter, 'SAYS_MORE', {}):
            at = event.index(('cmd', 'END', []))
            event = [*event[:at], ('cmd', 'CLR', []), ('text', self.chapter.SAYS_MORE[stage, number]), ('cmd', 'NOD', []), *event[at:]]
        # Our view is 12 tiles of the Shack's 20. From Balrog's first knock until the fight
        # begins, or he goes home, it rests on the middle of the room: then all of them are in it.
        if (stage, number) == ('Barr', 1000):
            at = event.index(('cmd', 'MYD', [0])) + 1
            event = [*event[:at], ('cmd', 'FON', [MIDDLE]), *event[at:]]
        if (stage, number) in (('Barr', 1000), ('Barr', 1001)):
            at = event.index(('cmd', 'END', []))
            event = [*event[:at], ('cmd', 'FOM', []), *event[at:]]
        return event

    def extra_text(self, name, number):
        events = {e[0]: e[1] for e in parse_events(self.game.script(f'data/{name}.tsc'))}
        return letters(' '.join(i[1] for i in events[number] if i[0] == 'text'))

    def compile(self, stage, number, within=None, named=None):
        """A list of codes, and of tuples for commands with arguments. For the Shelter's events,
        which have no room, within is the room before and named who has the word there."""
        if number == 'arrive':
            return simple('MNA FAI END')
        if number == 'alone':
            return simple('KEY CLR') + letters(self.chapter.NO_RECORD) + simple('NOD CLO') + [with_arguments('EVE', self.event(*self.chapter.STARTS))]
        if number == 'next':
            return [with_arguments('DO', self.do.index('CHAPTER')), *simple('CLR'), *letters(getattr(self.chapter, 'NEXT_TAPE', self.chapter.THE_END)), *simple('NOD'),
                    with_arguments('DO', self.do.index('NXT'))]
        if number == 'rest':                                       # of the first one in ONCE, see build
            return simple('END')
        if number == 'depart':
            return simple('CLR') + self.extra_text('StageSelect', self.teleporter) + simple('NOD') + [
                with_arguments('EVE', self.event(stage, self.teleporter % 1000 + 6000))]
        out, here = [], within or stage
        shown = paused = broken = machine = False          # text on this line, then a wait, then a new line
        # Whose face it is, and the name in the panel: those of the event before. After TRA there is no face.
        speaker = '' if named else getattr(self.chapter, 'STILL_SPEAKS', {}).get((stage, number))

        def add(name, *arguments):
            if name == 'CLR' and out and out[-1] == COMMANDS['CLR'][0]:
                return
            assert name not in self.without, name
            out.append(with_arguments(name, *arguments) if arguments else COMMANDS[name][0])

        for item in self.raw_event(stage, number):
            if item[0] == 'text':
                words = item[1].strip().replace('~', '')         # for which there is no code
                broken |= '\n' in item[1][:item[1].find(words) if words else None]
                if words:
                    if speaker is not None and speaker != named:     # the page begins with SAY instead of CLR
                        page = max((i for i, code in enumerate(out) if code == COMMANDS['CLR'][0]), default=len(out))
                        assert not any(isinstance(code, int) and code >= 32 for code in out[page:] or out), (stage, number)
                        out[page:page + 1] = [with_arguments('SAY', self.who_at[speaker])]
                        named = speaker
                    # Keep a new line that appears after a pause. The others only fit the
                    # old box, and the text is laid out again for the panel.
                    if shown and paused and broken:
                        add('NL')
                    if self.chapter.CHAPTER > 18 and shown and not (paused or broken) and item[1][0] == ' ':       # a picture came between two words of a line
                        out += letters(' ')
                    # On a screen each statement has a line of its own.
                    for i, line in enumerate(re.split(r'\n(?=[A-Z])', words) if machine else [words]):
                        if i:
                            add('NL')
                        out += letters(' '.join(line.split()))
                    shown, paused, broken = True, False, False
                continue
            name, args = item[1], item[2]
            if name == 'BOA':                            # the frog is a thing like any other here
                name, args = 'ANP', [self.chapter.BOSS, self.chapter.BOSS_ACTS[args[0]], 5]
            if name == 'MYD' and args[0] > 255:          # the original keeps a byte of it, and finds nobody
                continue
            if name == 'FAC':
                speaker = self.chapter.FACES[args[0]]
            if stage in self.voices and name in ('MSG', 'CLR', 'TUR'):       # what the machine says comes after TUR
                speaker = '' if name == 'TUR' else self.voices[stage]
            if name in ('MSG', 'TUR'):
                machine = name == 'TUR' and self.chapter.CHAPTER > 1
            if name == 'CLO':
                named = ''
            if name in IGNORED or name in ('AE+', 'BSL') and name not in self.do or within and name in ('FAI', 'FAO', 'HMC', 'SMC'):
                continue
            if name in ('IT+', 'IT-', 'ITJ', 'SK+', 'SKJ', 'PS+'):
                word = {'IT': 'item', 'SK': 'skip', 'PS': 'slot'}[name[:2]]
                name, args = {'+': 'FL+', '-': 'FL-', 'J': 'FLJ'}[name[2]], [f'{word}{args[0]}', *args[1:]]
            if name in ('MSG', 'MS2', 'MS3'):
                name = 'CLR'
            if name in ('CLR', 'NOD', 'CLO'):
                shown = False
            paused |= name == 'WAI'
            if name in ('FL+', 'FL-'):
                if args[0] in self.can_be_set:
                    add(name, self.flags.index(args[0]))
            elif name == 'FLJ':
                if args[0] in self.can_be_set or args[0] == 'gone':
                    add(name, GONE if args[0] == 'gone' else self.flags.index(args[0]), self.event(here, args[1]))
            elif name in ('EVE', 'YNJ', 'DNP', 'FON'):
                add(name, self.event(here, args[0]))
            elif name in ('WAI', 'QUA'):
                add(name, max(1, round(args[0] * FRAMES)))
            elif name == 'CNP':
                add(name, self.event(here, args[0]), with_facing(self.kinds[args[1], False], args[2]))
            elif name == 'ANP':
                act = getattr(self.chapter, 'ACTS', {}).get((stage, *args[:2]), args[1])
                if args[2] in (1, 3) and self.chapter.CHAPTER > 11:          # up and down are acts of their own here
                    act, args = act + args[2], [*args[:2], 0]
                add(name, self.event(here, args[0]), with_facing(act, args[2]))
            elif name == 'CMP':
                add(name, args[0], args[1], self.tile_number[self.rooms[here].cell(*args)])
            elif name == 'MYB' and args[0] > 4:                       # away from somebody
                add(name, 0x80 | self.event(here, args[0]))
            elif name == 'SOU':
                add(name, self.sounds.index(args[0]))
            elif name == 'SLP':
                if f'slot{self.teleporter % 1000}' in getattr(self.chapter, 'ALWAYS', ()):
                    return out + [with_arguments('EVE', self.event(here, 'depart'))]
                add('FLJ', self.flags.index(f'slot{self.teleporter % 1000}'), self.event(here, 'depart'))
                return out + simple('CLR') + self.extra_text('StageSelect', 1000) + simple('NOD END')
            elif name == 'TRA' and args[0] == SHELTER and self.chapter.CHAPTER != 5:
                return out + self.compile('Shelt', args[1], within=here, named=named)
            elif name in ('TRA', 'END') and (stage, number) == self.chapter.EXIT:
                add('DO', self.do.index('CHAPTER'))
                page = [with_arguments('SAY', self.who_at[''])] if named else simple('CLR')
                return out + page + letters(self.chapter.THE_END) + simple('NOD') + [with_arguments('DO', self.do.index('PUT' if 'PUT' in self.do else 'TAPE'))]
            elif name == 'TRA':
                # Of a divided room the part whose seams are the furthest away.
                def room(s):
                    if 'home' in s:
                        x0, x1, y0, y1 = s['home']
                        return x0 <= args[2] < x1 and y0 <= args[3] < y1
                    if s['source'] in self.levels:
                        return min(args[3] - s['top'] if s['top'] else 999, s['rows'] - 1 - args[3] if s is not parts[-1] else 999)
                    return min(args[2] - s['first'] if s['first'] else 999, s['last'] - 1 - args[2] if s['last'] < width else 999)
                parts = [s for s in self.stages if s['id'] == args[0]]
                assert parts, (stage, number, args, 'that room is not here')
                width = parts[-1]['last']
                target = max(parts, key=room)
                x, y = getattr(self.chapter, 'SEEN_FROM', {}).get(target['file'], args[2:4])
                add(name, self.stages.index(target), self.event(target['file'], args[1]), x - target['first'], y - (target['top'] if target['source'] in self.levels else 0))
            elif name in self.do:
                add('DO', self.do.index(name))
                if self.chapter.CHAPTER > 1 and name in ARGUMENT:
                    values = [args[i] for i in ARGUMENT[name]]
                    if name in ('DNA', 'NCJ'):
                        values[0] = self.kinds[values[0], False]
                    if name in ('NCJ', 'MNP'):
                        i = name == 'NCJ'
                        values[i] = self.event(here, values[i])
                        # Where the Professor looks the next command says.
                        assert name == 'NCJ' or args[3] == 0 or self.chapter.CHAPTER > 13
                    out.append(tuple(values))
            else:
                size = COMMANDS[name][1]
                add(name, *args[:size])
            if name in ENDS:
                return out
        raise ValueError(f'{stage} {number} has no end')


    def big_pictures(self):
        """Number of the first big picture, three bytes for each, and the columns they point into in
        fours. A picture is two rows of bytes: its upper eight lines and its lower four, or eight.
        The columns of those that are too wide to be kept are apart: they are packed until they are needed."""
        records, all_columns, all_halves = [], ([], []), ({}, {})
        self.heads = []                          # and of those that are 24 lines high the uppermost eight
        for kind, pictures in self.big.items():
            columns, halves = (each[kind in getattr(self.chapter, 'PACKED', set())] for each in (all_columns, all_halves))
            for seen, rows in enumerate(pictures, 1):
                width, both = len(rows[0]), kind in getattr(self.chapter, 'DOUBLED', set())
                if both:                         # the right half is the left one the other way round
                    assert all(row == row[::-1] for row in rows), kind
                    width //= 2
                    rows = [row[:width] for row in rows]
                halved = [rows[-16:-8], rows[-8:]] if len(rows) == 24 else [rows[:8], rows[8:]]
                assert len(rows) in (12, 16, 24) and width % 4 == 0 and {len(row) for row in rows} == {width}
                for half in [rows[:8]] * (len(rows) == 24) + halved:
                    half = tuple(sum((row[x] == '#') << y for y, row in enumerate(half)) for x in range(width))
                    if half not in halves:
                        halves[half] = len(columns) // 4
                        columns += half
                    (self.heads if len(rows) == 24 and len(self.heads) < seen else records).append(halves[half])
                above = 8 if kind in (KEEPER, BEHEMOTH, IGOR) else min(8, self.numbers_of(kind).view[1] // 2) if self.chapter.CHAPTER > 3 and kind not in (BIKE, LIFT) else 6
                records.append(width | (DOUBLED if both else 0) | {8: FORWARD, 6: 0, 4: LOWER}[above])
        return 1 + sum(map(len, self.pictures.values())), records, *all_columns


def letters(text):
    codes = list(text.encode('ascii'))
    assert all(32 <= c < DIGRAM for c in codes), text
    return codes


def simple(names):
    return [COMMANDS[name][0] for name in names.split()]


def with_arguments(name, *arguments):
    code, size = COMMANDS[name]
    assert size == len(arguments) and all(0 <= a < 256 for a in arguments), (name, arguments)
    return (code, *arguments)


def with_facing(value, facing):
    assert value < 64 and facing in (0, 2, 4, 5), (value, facing)
    return value | (facing + 1) // 2 << 6        # to the left, to the right, towards him, or as before


def by_words(event):
    """Texts of one letter with waits between them, as texts of one word."""
    out = []
    for item in event:
        if item[0] == 'text' and len(item[1]) == 1 and len(out) > 1 and out[-1][:2] == ('cmd', 'WAI') and out[-2][0] == 'text' and out[-2][1][-1] not in ' \n':
            out[-2:] = [('text', out[-2][1] + item[1]), out[-1]]
        elif item[:2] == ('cmd', 'WAI') and len(out) > 1 and out[-1][:2] == ('cmd', 'WAI') and out[-2][0] == 'text':
            out[-1] = ('cmd', 'WAI', [out[-1][2][0] + item[2][0]])
        else:
            out.append(item)
    return out


def pair_up(scripts):
    """Give the commonest pairs of codes, over and over, a code of their own."""
    pairs = []
    while DIGRAM + len(pairs) < 256:
        counts = Counter()
        for codes in scripts:
            i = 0
            while i < len(codes) - 1:
                pair = codes[i], codes[i + 1]
                if isinstance(pair[0], int) and isinstance(pair[1], int):
                    counts[pair] += 1
                    # In a run of one code, only every other pair can be replaced.
                    if pair[0] == pair[1] and codes[i + 2:i + 3] == [pair[0]]:
                        i += 1
                i += 1
        best, count = max(counts.items(), key=lambda kv: (kv[1], kv[0]))
        if count < 3:
            break
        code = DIGRAM + len(pairs)
        pairs.append(best)
        for codes in scripts:
            out, i = [], 0
            while i < len(codes):
                if tuple(codes[i:i + 2]) == best:
                    out.append(code)
                    i += 2
                else:
                    out.append(codes[i])
                    i += 1
            codes[:] = out
    return pairs


def depth(pairs):
    levels = {}
    for i, pair in enumerate(pairs):
        levels[DIGRAM + i] = 1 + max(levels.get(code, 0) for code in pair)
    return max(levels.values(), default=0)


def flat(codes):
    return [b for c in codes for b in (c if isinstance(c, tuple) else (c,))]


def build(game, chapter, limit):
    area = Area(game, chapter)
    lines = ["; Made by tools/export.py from Cave Story's own data. Never commit this file."]
    totals = Counter()

    def label(name):
        lines.append(f'{name}:')

    def data(values, part=None, stage=None):
        values = list(values)
        for i in range(0, len(values), 16):
            lines.append('        .db     ' + ','.join(str(v) for v in values[i:i + 16]))
        totals[part, stage] += len(values)

    def pointers(names, part=None, stage=None):
        lines.extend(f'        .dw     {name}' for name in names)
        totals[part, stage] += 2 * len(names)

    def equate(name, value):
        lines.append(f'{name} .eq {value}')

    def tape(place=None):
        if place:
            code = [(Path(__file__).parent / '../game' / name).read_text() for name in ('tape.inc', 'ontape.inc')]
            lines.extend(code[0].replace('        .in     game/ontape.inc\n', code[1]).rstrip().split('\n'))
        if chapter.CHAPTER != 2:
            label('TapeText')
            data(flat(last_page), None if place else 'script', None if place else 'all')
        label('TapeLine')
        line = f'CLOADM"{GOES_ON[chapter.CHAPTER]}":CALL{ENTRY}\r'
        data(line.encode('ascii'), None if place else 'script', None if place else 'all')
        equate('TAPELONG', len(line))
        if place:
            lines.append(f'        .bs     COREBODY+{len(place)}-*,0')
            totals['sprites', 'all'] += len(place)

    # Compile everything that holds text first, since all of it shares the pairs.
    texts = {}
    for i, n in enumerate(area.events['Head']):
        texts[f'EH{i}'] = 'Head', area.compile('Head', n)
    for s, stage in enumerate(area.stage_names):
        if stage != area.source[stage]:
            continue                            # one more part of the room before
        for i, n in enumerate(area.events[stage][:area.scripted[stage]]):
            texts[f'E{s}N{i}'] = stage, area.compile(stage, n)
        texts[f'NAME{s}'] = stage, letters(area.stages[s]['name']) + simple('END')
    if chapter.CHAPTER > 2:
        # Numbers in brackets stay as they are: a 0 that is part of a pair could not be looked for.
        def name(n):
            text = area.extra_text('ArmsItem', chapter.ITEMS[n])
            gone = [*letters(getattr(chapter, 'SHORT', {}).get(n, ''))]
            for i in range(len(text)) if gone else ():
                if [*text[i:i + len(gone)]] == gone:
                    return [*text[:i], *text[i + len(gone):]]
            return text
        listed = [((area.flags.index(f'item{n}'),), *name(n), *letters(chapter.MAP_KEY + ',' if n == 2 else ','), (0,))
                  for n in chapter.LISTED]
        texts['ItemList'] = 'Head', [*(code for one in listed for code in one), (0,)]
    for i, n in enumerate(chapter.LISTED if chapter.CHAPTER < 3 else ()):
        texts[f'ITEM{i}'] = 'Head', area.extra_text('ArmsItem', chapter.ITEMS[n]) + simple('END')
    for name, text in getattr(chapter, 'TEXTS', {}).items():
        texts[name] = 'all', letters(text) + simple('END')
    if hasattr(chapter, 'CREDITS'):                      # the names that go by, each row with an end of its own
        rows = chapter.CREDITS_OF(game.script(f'data/{chapter.CREDITS}.tsc'))
        texts['CreditText'] = 'credits', [code for row in rows for code in [*letters(row), (COMMANDS['NL'][0],)]] + simple('END')          # and no row shares a code with the next
    pairs = pair_up([codes for _, codes in texts.values()])
    # The page for the next chapter's tape is coded by the pairs that all else has, so that nothing else is coded in another way than without it.
    last_page = []
    if chapter.CHAPTER in GOES_ON:
        play = {2: 'Play and', 5: 'Play, then'}.get(chapter.CHAPTER, 'its Play key, then')          # these two have to be short
        last_page = [*simple('CLR'), *letters(f'Next comes the tape {GOES_ON[chapter.CHAPTER]}. Press Z.'), *simple('NOD'), with_arguments('DO', area.do.index('TAPE'))]
        for n, pair in enumerate(pairs):
            for i in range(len(last_page) - 1, 0, -1):
                if tuple(last_page[i - 1:i + 1]) == pair:
                    last_page[i - 1:i + 1] = [DIGRAM + n]
    if chapter.CHAPTER == 2:                            # which has no room for one more: there it takes the place of the page that ends the chapter
        stage, number = chapter.EXIT
        _, codes = texts[f'E{area.stage_names.index(stage)}N{area.events[stage].index(number)}']
        begin = codes.index(with_arguments('DO', area.do.index('CHAPTER'))) + 2      # it is a page of its own already, on which nobody speaks
        spare = len(flat(codes[begin:])) - len(flat(last_page[1:]))
        assert spare >= 0, spare
        codes[begin:] = [*last_page[1:], *[0] * spare]

    # What is heard only once is not in the program, but in two places that only later rooms need: what the LCD shows, and cells of the largest
    # map. The first event of these fills one place, and goes on in the other, before which the rest are. See Entry in main.asm.
    once, both = {}, ([], [])
    for stage, numbers in getattr(chapter, 'ONCE', {}).items():
        name = {n: f'E{area.stage_names.index(stage)}N{area.events[stage].index(n)}' for n in (*numbers, 'rest')}
        first, rest = texts[name[numbers[0]]][1], texts[name['rest']][1]
        cut = max(i for i in range(1, len(first)) if isinstance(first[i - 1], tuple) and len(flat(first[:i])) + 2 <= LCDSIZE)
        first[cut:], rest[:] = [with_arguments('EVE', area.event(stage, 'rest'))], first[cut:]
        once = {name[numbers[0]]: 'TalkFile+LCDShadow', **{name[n]: 'TalkRest+MapCells+TALKCELLS' for n in ('rest', *numbers[1:])}}

    for name, (code, _) in COMMANDS.items():
        equate('OP' + name.replace('+', 'ON').replace('-', 'OFF'), code)
    for i, name in enumerate(area.do):
        equate('DO' + name.replace('+', 'ON'), i)
    for i, flag in enumerate(area.flags):
        if flag:
            equate(f'FLAG{flag}'.upper(), i)
    equate('FLAGCOUNT', len(area.flags))
    for (kind, drawn), i in area.kinds.items():
        if not drawn or kind in HURTS and (kind, False) not in area.kinds:
            equate(f'KIND{kind}', i)
    equate('KINDSIZE', 10)
    equate('ASKSTAPE', int(chapter.CHAPTER in GOES_ON))
    equate('TAPEHERE', int(chapter.CHAPTER in GOES_ON and chapter.CHAPTER not in (5, 13)))
    for i, name in enumerate(area.stage_names):
        equate(f'STAGE{name}'.upper(), i)
    for name, event in (('EVENTDEAD', 40), *([] if area.without & {'water', 'air'} else [('EVENTDROWNED', 41)]), ('EVENTARRIVE', 'arrive')):
        equate(name, area.event('Head', event))
    if hasattr(chapter, 'DRINKS'):
        equate('EVENTDRINK', area.event('Head', 'drink'))
    if 42 in chapter.EVENTS['Head']:
        equate('EVENTFALLS', area.event('Head', 42))                       # off the wall
    if chapter.CHAPTER == 25:
        equate('EVENTLEAP', area.event('Blcny2', 400))
    equate('EVENTNEWGAME', area.event(*chapter.STARTS))
    flags_before = flags_of(game, {6: grasstown.C, 9: sandzone.C, 12: labyrinth.C, 14: core.B, 17: outerwall.C, 26: throne.D}[chapter.CHAPTER]) if chapter.CHAPTER in (6, 9, 12, 14, 17, 26) else area.flags
    if chapter.NO_RECORD:
        equate('EVENTALONE', area.event('Head', 'alone'))
        label('NoRecord')
        first = [flags_before.index(flag) for flag in chapter.HAS_FLAGS]
        data([*chapter.HAS, *(sum(1 << i % 8 for i in first if i // 8 == byte) for byte in range(BEFORE[chapter.CHAPTER])),
              *([0] * {2: 0, 3: 5}.get(chapter.CHAPTER, 7) if chapter.CHAPTER < 9 else [*[0] * 5, 1, *[0] * (4 if chapter.CHAPTER < 27 else 6)])], 'tables', 'all')            # no missiles, and no Fireball yet
    if chapter.CHAPTER in (6, 9, 12, 14, 17, 26):       # where the last chapter's record has the flags that we keep, in our order
        label('KeptFlags')
        data([flags_before.index(flag) for flag in chapter.KEPT], 'tables', 'all')
        equate('KEPTCOUNT', len(chapter.KEPT))
    equate('HEADCOUNT', len(area.events['Head']))
    equate('DIGRAMS', DIGRAM)
    equate('DIGRAMDEPTH', depth(pairs))
    equate('STAGESIZE', 11 if chapter.CHAPTER < 4 else 13 if chapter.CHAPTER < 16 else 14 if chapter.CHAPTER < 17 else 16)

    maps = {s['file']: area.map(s) for s in area.stages}
    most = max(m[4] for m in maps.values())
    if once:                                        # after the cells of the rooms that he is in until then
        equate('TALKCELLS', max(maps[stage][4] for stage in chapter.BEFORE_THAT))
    if chapter.CHAPTER == 6:                        # Omega is kept turned after the cells of its room
        cells = maps['Sand4'][4]
        equate('OMEGACELLS', cells)
        equate('DOUBLEWIDTH', 20)
        most = max(most, cells + 4 * (2 * (20 + 2) + 3))
    equate('MAPCELLSUSED', most)
    if chapter.CHAPTER > 3:                         # they are numbered from 1
        spare = 1 + (chapter.CHAPTER > 5)           # SetTile tries what comes of a change with one more
        maps = {name: (w, h, len(area.may_be(name)) + area.comes_of(name) + spare, b'', cells) for name, (w, h, _, _, cells) in maps.items()}
        equate('MOSTINSTRIP', MOSTINSTRIP)
    equate('BIGGEST', max(record & 0x3e for record in area.big_pictures()[1][2::3]))          # columns that are kept of the widest
    wiped = getattr(chapter, 'WIPED', {})            # what is drawn, and how many blocks more it takes to wipe it away
    equate('MOSTBLOCKS', max(m[2] + sum(wiped.get(kind[0], 0) for _, _, kind, *_ in area.entities[name]) if wiped else m[2] for name, m in maps.items()))
    equate('MOSTROWS', max(m[1] + 1 for m in maps.values()) // 2)
    if hasattr(chapter, 'LOWS'):                    # all strips are this high
        equate('ALLROWS', *{area.cut[source][1] for source in chapter.LOWS})
    if chapter.CHAPTER > 2:
        # What only some rooms need lies where the map of the largest is. See the end of main.asm.
        shot = {kind for kind, bits in enumerate(game.type_bits) if bits & SHOOTABLE}
        turns = {s: {args[1] for name, args in area.commands(s) if name == 'CNP'} for s in area.stage_names}
        kinds = {s: {kind for _, _, (kind, _), *_ in area.entities[s]} | turns[s] for s in area.stage_names}
        big = {s for s in kinds if any(area.same.get(kind, kind) in area.big for kind in kinds[s])}
        equate('TARGETBLOCKS', max([maps[s][2] for s in kinds if kinds[s] & shot], default=0))
        if chapter.CHAPTER > 13:
            equate('TARGETCELLS', max((maps[s][4] for s in kinds if kinds[s] & shot), default=1))
        equate('BIGCELLS', max([maps[s][4] for s in big], default=0))
        equate('BIGUNPACKED', min([maps[s][4] + 4 * maps[s][2] for s in big], default=4 * 256))
    equate('TILEEMPTY', area.tile_number[EMPTY])
    if chapter.CHAPTER == 13:                       # the rock that runs by him in the Artery
        for name, y in ('ABOVE', 0), ('BELOW', 15):
            equate(f'TILEROCK{name}', area.tile_number[area.rooms['Stream'].cell(12, y)])
    # What a shutter of the game makes of the tiles behind it, as a cell of a room or one that is changed: see game/base.inc.
    for name, (stage, *cell) in getattr(area.chapter, 'SHUTTERS', {}).items():
        equate(f'TILE{name}', area.tile_number[area.rooms[stage].cell(*cell)])
    for name, (stage, *cell) in getattr(area.chapter, 'TILES', {}).items():
        equate(f'TILE{name}', area.tile_number[area.rooms[stage].cell(*cell)])
    if chapter.CHAPTER > 5:
        star, = [i for tile, i in area.tile_number.items() if tile[1] == STAR] or [255]         # part 5B has none
        equate('TILESTAR', star)
    if chapter.CHAPTER in (2, 10, 21):
        equate('TILESHIELD', area.tile_number[area.shield])
    equate('MOSTENTITIES', max(map(len, area.entities.values())))

    if not chapter.PARTS and chapter.CHAPTER > 1:   # then all of a room's things are there at once
        equate('THINGSPLACED', max(map(len, area.entities.values())))
        assert max(map(len, area.entities.values())) < 42, 'there are more things than slots'
    if not chapter.PARTS and chapter.CHAPTER > 16:  # and no room is in pieces, but the program looks
        equate('STAGESEAMS', 0)
        equate('SEAMPARTS', 0)
        label('Seams')
    for source, parts in chapter.PARTS.items():
        # Halfway along what two parts share is a column that is as far as possible from the end of either.
        stages = [s for s in area.stages if s['source'] == source]
        if len(stages) == 1:                    # only a piece of its room is there
            continue
        equate('STAGESEAMS', area.stage_names.index(source))
        equate('SEAMPARTS', len(parts))
        before = area.first_thing[stages[0]['file']]              # in columns that this part does not have
        equate('THINGSPLACED', max(max(area.listed_at[s['file']], default=-1) for s in stages) + 1 - before)
        label('Seams')
        if chapter.CHAPTER > 16:                 # the columns and rows in which he is there: the first, and how many
            for s in stages:
                x0, x1, y0, y1 = s['home']
                data([x0, x1 - x0, y0, y1 - y0], 'tables', s['file'])
            continue
        if source in area.levels:
            parts = [rows[:2] for rows in area.levels[source]]
        for (first, last), stage, left, right in zip(parts, stages, [None, *parts], [*parts[1:], None]):
            data([area.first_thing[stage['file']] - before, (left[1] - first) // 2 - 1 if left else 0, (right[0] + last) // 2 - first + (not hasattr(chapter, 'LOWS')) if right else 255,
                  first - left[0] if left else 0, right[0] - first if right else 0], 'tables', stage['file'])

    # Two rooms may look the same.
    for name, other, x, y in area.twins:
        maps[name] = maps[other]
    map_of = [next(i for i, other in enumerate(area.stage_names) if maps[other] == maps[stage]) for stage in area.stage_names]
    if chapter.CHAPTER > 3:
        map_of = [*range(len(area.stage_names))]
    own_map = set(map_of)
    place = {s['file']: s for s in area.stages}
    begins_at = lambda stage: place[stage]['first'] - place[area.source[stage]]['first']
    level = lambda stage: place[stage]['top'] if area.source[stage] in area.levels else 0
    chunks = {stage: area.chunks(stage) for stage in area.stage_names if stage == area.source[stage]} if chapter.CHAPTER > 16 else {}
    chunks_at = {}                                  # a room begins with so many pointers before its own
    for stage, (rows, _) in chunks.items():
        chunks_at[stage] = sum(len(row) for other in chunks_at for row in chunks[other][0])
    listed_in = lambda source: max(max(area.listed_at[s['file']], default=-1) for s in area.stages if s['source'] == source) + 1      # all of a room, on whichever piece
    label('StageTable')
    for s, stage in enumerate(area.stage_names):
        w, h, blocks, *_ = maps[stage]
        columns = getattr(area.rooms[stage], 'columns', (0, w))
        hall = area.source[stage] == getattr(chapter, 'HALL', None)     # each of its pieces counts its columns from its own first: the room has more than places can tell apart
        if hall:
            columns, away = (0, columns[1] - columns[0]), columns[0]
            w = columns[1]
        data([w, h, columns[0] // 2 if chapter.CHAPTER > 15 else blocks & 255 if chapter.CHAPTER < 4 else area.low[stage] | (area.source[stage] in getattr(chapter, 'LOWS', {}))], 'tables', stage)     # its first row, and 1 if the strips have ALLROWS
        if chapter.CHAPTER > 3:                         # how many things, and what makes half tiles from the left of this part of their columns
            data([listed_in(area.source[stage]) if chapter.CHAPTER > 16 else len(area.entities[stage]), -away & 255 if hall else -2 * begins_at(stage) - level(stage) & 255], 'tables', stage)
        first = area.stage_names.index(area.source[stage])
        if chunks:
            begins = chunks[area.source[stage]][1][stage]
        pointers([f'Chunks+{2 * (chunks_at[area.source[stage]] + begins[0])}' if chunks else f'MAP{map_of[s]}', f'THINGS{first if chunks else s}', f'EVENTS{first}', f'NAME{first}'], 'tables', stage)
        if chapter.CHAPTER > 15:
            data([(columns[1] - columns[0] + 1) // 2, *(begins[1:] if chunks else ())], 'tables', stage)
    if chunks:
        for name, value in zip(('CHUNKWIDE', 'CHUNKHIGH', 'CHUNKSINROW'), (CHUNK[0] // 2, CHUNK[1] // 2, CHUNKS)):
            equate(name, value)
        label('Chunks')
        for stage, (rows, _) in chunks.items():
            pointers([f'MAP{stage}{i}' for i in range(sum(map(len, rows)))], 'maps', stage)
    if chapter.CHAPTER > 1:
        equate('TWINCOUNT', len(area.twins))
        label('TwinTiles')
        for name, other, x, y in area.twins:
            data([area.stage_names.index(name), x, y, area.tile_number[area.rooms[name].cell(x, y)]], 'tables', name)
    if getattr(chapter, 'OPENED', False):               # what an event changes for good, for each part that has it: stage, column, row, tile
        label('Opened')
        for name in area.stage_names:
            for x, y, tile in dict.fromkeys(area.turned[name]):
                data([area.stage_names.index(name), x, y, area.tile_number[tile]], 'tables', name)
        label('OPENEDEND')
    label('HeadEvents')
    pointers([f'EH{i}' for i in range(len(area.events['Head']))], 'script', 'Head')
    if chapter.CHAPTER < 3:
        label('ItemNames')
        pointers([f'ITEM{i}' for i in range(len(chapter.LISTED))], 'script', 'Head')
    label('WhoNames')
    data(area.who_names, 'script', 'Head')
    label('DigramTable')
    data([code for pair in pairs for code in pair], 'pairs', 'all')
    label('TileAttributes')
    data([0] + [kind for _, kind in area.tiles], 'tiles', 'all')
    if chapter.CHAPTER == 26:                           # what flies in the hall: in each column the last row down to which there is only air from AIRTOP on, one less if that is something
        whole, top = area.rooms['Hell2'].whole, 3
        equate('AIRTOP', top)
        label('AirTo')
        data([next((y for y in range(top, whole.h) if whole.cell(x, y)[1]), whole.h) - 1 for x in range(whole.w)], 'tables', 'all')
    for s, stage in enumerate(area.stage_names):
        if chapter.CHAPTER > 16:
            for i, one in enumerate(one for row in (chunks[stage][0] if stage in chunks else ()) for one in row):
                label(f'MAP{stage}{i}')
                data(one, 'maps', stage)
        elif chapter.CHAPTER > 15:
            if stage == area.source[stage]:
                begins = {level(one['file']): i for i, one in enumerate(area.stages) if one['source'] == stage}
                for begin, band in area.bands(stage).items():
                    if begin in begins:
                        label(f'MAP{begins[begin]}')
                    data(band, 'maps', stage)
        elif chapter.CHAPTER > 3 and stage == area.source[stage]:
            begins = {(-(area.cut[stage][1] if stage in getattr(chapter, 'LOWS', {}) else area.rooms[one['file']].h), one['first']): i
                      for i, one in enumerate(area.stages) if one['source'] == stage}
            for begin, strip in area.strips(stage).items():
                if begin in begins:
                    label(f'MAP{begins[begin]}')
                data(strip, 'maps', stage)
        elif chapter.CHAPTER < 4 and s in own_map:
            label(f'MAP{s}')
            data(maps[stage][3], 'maps', stage)
        if chapter.CHAPTER > 3:                         # the parts of a room share one list, of half tiles from the left of the first
            if stage != area.source[stage]:
                continue
            listed, part_begins = {}, {}
            for part in (one['file'] for one in area.stages if one['source'] == stage):
                number = area.first_thing[part] - area.first_thing[stage]
                part_begins.setdefault(number, []).append(area.stage_names.index(part))
                for i, (x, y, *rest) in zip(area.listed_at[part] if chapter.CHAPTER > 16 else range(number, 999), area.entities[part]):
                    thing = x + begins_at(part), y + level(part), *rest
                    assert listed.setdefault(i, thing) == thing
            listed = [listed[i] for i in range(len(listed))]
        else:
            label(f'THINGS{s}')
            data([len(area.entities[stage])], 'entities', stage)
            listed, part_begins = area.entities[stage], {}
        called = {args[0] for name, args in area.commands(stage) if name in NAMES_ENTITY and chapter.CHAPTER > 14}       # nothing before calls one that matters
        for i, (x, y, kind, event, flag, bits) in enumerate(listed):
            for part in part_begins.get(i, ()):
                label(f'THINGS{part}')
            assert x < 128 or chapter.CHAPTER > 3
            if kind[0] == 152 and chapter.CHAPTER > 11 and bits & FACES_RIGHT:
                y += 1                                             # as its first act does. Parts 3B to 5C are finished without that
            half = kind[0] in (WIDE, SUNSTONE, LEAF, *BLOCKS)
            # Things that run no event use the number as a setting, such as a direction.
            number = event if event < 100 and not bits & RUNS_EVENT and event not in called else area.event(stage, event)
            if kind[0] == 245:                                          # when it begins to drip, and how often
                assert event % 5 == 0 and event < 160 and not bits & ~FACES_RIGHT
                number, flag = 0x80 | chapter.DRIPS.index(flag) << 5 | event // 5, 0
            if kind[0] == 253:                                          # how much energy it holds
                assert not event and flag < 100
                number, flag = flag | (0x80 if chapter.CHAPTER > 25 else 0), 0          # so that nothing that is told to an event's things reaches it
            assert not bits & RUNS_EVENT or number < len(area.events['Head']) + area.scripted[stage], (stage, x, y, event, 'has no script')
            waits = area.flags.index(flag if flag in area.can_be_set else 0)
            if chapter.CHAPTER > 15:                                   # its row comes first, since one room is higher than it is wide
                assert not half and x < 128 or hasattr(chapter, 'HALL')
                short = not (number or waits or bits >> 8)
                if hasattr(chapter, 'HALL'):                           # its column, as it has more columns than a byte with SHORT has room for. A trap is half a tile further: the program does that
                    assert y < 128
                    data([x, y | SHORT * short, area.kinds[kind], *([] if short else [number, waits, bits >> 8])], 'entities', stage)
                    continue
                data([y, x | SHORT * short, area.kinds[kind], *([] if short else [number, waits, bits >> 8])], 'entities', stage)
                continue
            if chapter.CHAPTER > 4 and not (number or waits or bits & ~(FACES_RIGHT | 255)):
                right = 0x20 if chapter.CHAPTER == 5 else 0x40
                assert y < right, (stage, x, y)
                data([2 * x & 255 | half, y | SHORT | (right if bits & FACES_RIGHT else 0), area.kinds[kind]], 'entities', stage)
                continue
            data([2 * x + half & 255 if chapter.CHAPTER > 3 else x | half << 7, y, area.kinds[kind], number, waits, bits >> 8], 'entities', stage)
        if stage == area.source[stage]:
            label(f'EVENTS{s}')
            pointers([name + ('-' + once[name] if name in once else '') for name in (f'E{s}N{i}' for i in range(area.scripted[stage]))], 'script', stage)
    there = {}
    for name, (stage, codes) in texts.items():
        codes = flat(codes)
        if name in once:
            both['Rest' in once[name]].append((name, codes))
            continue
        if chapter.CHAPTER > 2 and tuple(codes) in there:
            equate(name, there[tuple(codes)])
            continue
        there[tuple(codes)] = name
        label(name)
        data(codes, 'script', stage)

    pictures = ['; Made by tools/export.py. The picture of tile n is at the load address plus 8n.',
                *('        .db     ' + ','.join(map(str, picture)) for picture, _ in area.tiles)]
    totals['tiles', 'all'] += 8 * len(area.tiles)
    label('KindTable')
    for routine, *numbers in area.records:
        pointers([routine], 'tables', 'all')
        data(numbers, 'tables', 'all')
    label('ThingPictures')
    for pictures_of in area.pictures.values():
        for rows in pictures_of:
            data(picture_bytes(rows), 'sprites', 'all')
    first, records, columns, packed = area.big_pictures()
    equate('BIGPICTURE', first)
    if chapter.CHAPTER == 20:                   # the lower half of a press that shuts to a side: it has none
        at = 3 * (area.record(238, False)[1] - first)
        equate('NOLOWER', records[at + 1])
        assert not any(columns[4 * records[at + 1]:4 * records[at + 1] + 12])
    if 130 in area.pictures and 274 in area.flags:
        equate('PUPPY', area.record(130, False)[1])
        equate('CARRIEDBIT', 1 << area.flags.index(274) % 8)
    if 1100 in area.big:
        for part in (1100, 1101, 1102):             # Omega's first ones, and the last kinds are those of its parts
            equate(f'PICTURE{part}', area.record(part, False)[1])
        equate('PICTURE124', area.record(SUNSTONE, False)[1])
        equate('HOLELEFT', 8 * (49 - chapter.PARTS['Sand'][1][0]))        # what the Sunstones lie over, in the part where they move
    if chapter.CHAPTER == 29:                   # a plate's lower half, and what else has nothing there
        blank, = {n for at in range(0, len(records), 3) for n in records[at:at + 2] if not any(columns[4 * n:4 * n + (records[at + 2] & 0x7e)])}
        equate('BLANKHALF', blank)
    if area.heads:
        equate('TALLPICTURE', area.record(267 if 267 in area.big else 342, False)[1])        # the swollen Doctor, or Ballos' eyes
        label('TallHeads')
        data(area.heads, 'sprites', 'all')
    label('BigPictures')
    data(records, 'sprites', 'all')
    label('BigColumns')
    data(columns, 'sprites', 'all')
    if packed:                                  # they go where the map of their room leaves the cells of the largest
        room, = (s for s in area.stage_names if chapter.PACKED & {kind for _, _, (kind, _), *_ in area.entities[s]})
        equate('PACKEDFROM', maps[room][4])
        equate('PACKEDSIZE', len(packed))
        label('PackedColumns')
        data(zx0(packed), 'sprites', 'all')
    if hasattr(chapter, 'MONSTER'):
        for name, columns in (chapter.MONSTER if isinstance(chapter.MONSTER, dict) else monster.PARTS).items():
            label(name)
            if chapter.CHAPTER == 13 and name == 'COREBODY':        # nobody sees it there, but all behind it is to stay where it is
                tape(columns)
            else:
                data(columns, 'sprites', 'all')
    if chapter.CHAPTER in GOES_ON and chapter.CHAPTER not in (5, 13):
        tape()
    at = len(lines)
    if chapter.CHAPTER == 5:                            # in the file behind the program, see MovesTape in main.asm
        tape()
    label('TitlePicture')                       # unpacked to Frame, with its spare columns
    rows = title(game, chapter.CHAPTER != 24)           # 10C has hardly room for one
    data(zx0([sum(row[x] << y for y, row in enumerate(rows[page:page + 8])) if x < 96 else 0
              for page in range(0, 64, 8) for x in range(104)]), 'sprites', 'all')
    for place, listed in zip(('TalkFile', 'TalkRest'), both if once else ()):
        label(place)
        for name, codes in listed:
            label(name)
            data(codes, 'once', 'all')
    if once:
        label('TalkEnd')
        room = most - max(maps[stage][4] for stage in chapter.BEFORE_THAT)
        size = sum(len(codes) for _, codes in both[1])
        print(f"heard only once: {totals['once', 'all']} bytes, {room - size} more would fit")
        assert size <= room
    files = {'tiles.inc': pictures}
    if chapter.CHAPTER > 1:                     # after the program, see main.asm
        files['title.inc'] = [lines[0], *lines[at:]]
        del lines[at:]
    label('PlayerPictures')
    for rows in [*PLAYER.values(), *(MASKED.values() if 'item24' in area.flags else ())]:
        data(picture_bytes(rows), 'sprites', 'all')
    files['area.inc'] = lines

    parts = ['maps', 'entities', 'script', 'tables', 'pairs', 'tiles', 'sprites']
    print(f'{"":8}' + ''.join(f'{part:>10}' for part in parts))
    for stage in [*area.stage_names, 'Head', 'all']:
        print(f'{stage:8}' + ''.join(f'{totals[part, stage] or "":>10}' for part in parts))
    sums = [sum(v for (p, _), v in totals.items() if p == part) for part in parts]
    print(f'{"total":8}' + ''.join(f'{v:>10}' for v in sums))
    print(f'{sum(sums)} bytes, limit {limit}')
    names = dict(stages=area.stage_names, kinds={kind: i for (kind, drawn), i in area.kinds.items() if not drawn}, flags=area.flags,
                 sounds=area.sounds, events=area.events, scripted=area.scripted, do=area.do,
                 who={at: name for name, at in area.who_at.items()}, commands=[(name, size) for name, (_, size) in COMMANDS.items()])
    if getattr(area, 'merged', None):                          # for tests: which tile is drawn as which other
        names['merged'] = [[one[0].hex(), one[1], other[0].hex()] for one, other in area.merged.items()]
    return {name: '\n'.join(text) + '\n' for name, text in files.items()}, names, sum(sums)


def found_at(event, command):
    if command in event:
        return event.index(command)
    plain = lambda text: ' '.join(text.lower().split())
    for at, item in enumerate(event):
        if item[0] == command[0] and (plain(item[1]).startswith(plain(command[1])) if command[0] == 'text' else item[1] == command[1]):
            return at
    raise ValueError(f'the script has no {command}')


def main():
    parser = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    parser.add_argument('game')
    parser.add_argument('out', type=Path)
    parser.add_argument('--chapter', type=int, choices=CHAPTERS, default=1)
    parser.add_argument('--limit', type=int, default=10_800)
    options = parser.parse_args()
    files, names, size = build(Game(options.game), CHAPTERS[options.chapter], options.limit)
    if size > options.limit:
        sys.exit(f'{size} bytes of game data, over the limit of {options.limit}')
    for name, text in files.items():
        (options.out / name).write_text(text)
    (options.out / 'area.json').write_text(json.dumps(names, indent=1))


if __name__ == '__main__':
    main()
