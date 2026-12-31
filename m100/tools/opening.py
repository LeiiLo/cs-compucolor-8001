"""Which original events the opening keeps, checked and measured. Chapter 2's are in corridor.py.

    python3 tools/opening.py GAME_DIR [2|3]

Fails if a kept event or a reachable object leads to an event that is neither
kept nor listed in LATER. Prints the sizes used in docs/OPENING-SCOPE.md.
Holds event numbers only, no game text.
"""
import sys
from collections import Counter
from importlib import import_module
from survey import DROPPED, WIDE, Game, parse_events

CHAPTER = 1
NO_RECORD = None                                 # it is the first
EVENTS = {
    'Start': [91, 93, 100, 200],
    'Cave': [90, 91, 94, 101, 102, 103, 104, 110, 400],
    'Pole': [92, 95, 100, 200, 201, 300, 310],
    'Mimi': [90, 92, 94, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110,
             111, 112, 200, 201, 301, 302, 305, 306, 308, 311, 314, 500, 501,
             502, 503, 504, 505],
    'Pool': [90, 100, 101, 200, 300, 400, 401],
    'Cemet': [92, 100, 200, 300],
    'Plant': [92, 100, 200, 220, 400],
    'Comu': [94, 100, 200, 201, 210, 300],
    'MiBox': [94, 100],
    'Barr': [94, 100, 101, 102, 103, 290, 291, 400, 1000, 1001],
    'Pens1': [94, 102, 200, 210, 500, 6001],
    'Shelt': [500, 501, 502],
    'Head': [0, 16, 17, 19, 40, 41, 48, 49],
}

# Text the original's program asks for itself, so no script leads to it: item
# names for the pause screen, and the teleporter's refusal and destination.
# The program also starts Start 200 for a new game, Head 40 on death and Head 41
# on drowning. Objects' extra behaviour in npc.tbl starts no other events.
PROGRAM_TEXT = {'ArmsItem': [5001, 5002, 5004], 'StageSelect': [1000, 1001]}

ITEMS = {1: 5001, 2: 5002, 4: 5004}              # item numbers and their names' events
LISTED = [*ITEMS]
STARTS = 'Start', 200                            # what a new game begins with
EXIT = 'Pens1', 6001                             # the event whose TRA ends the chapter
THE_END = 'End of chapter 1. The next one is on the tape CAVE2.'
# There is no room for the portraits. The panel names who has one, by its number in Face.pbm.
FACES = {0: '', 5: 'Balrog', 14: 'Balrog', 6: 'Toroko', 8: 'Toroko', 7: 'King', 9: 'Jack', 15: 'Misery', 16: 'Misery'}
ARRIVALS, PARTS, NOT_YET, INSTEAD, ROUTINES = set(), {}, {}, {}, {}     # see corridor.py
EVERYWHERE, LOOKS_LIKE, LIVES, HARM = set(), {}, {}, {}
UNREACHABLE = {('Plant', 300, 70)}               # Beast Fang under the pond floor
MADE = {1, 4, 66, 87}                            # energy, smoke, a bubble and hearts, which the program makes

# Reachable only after a flag, item or door the opening never gives.
LATER = {
    ('Head', 18): 'needs missiles, flag 201',
    ('Comu', 301): 'needs Jellyfish Juice', ('Cemet', 201): 'needs flag 1371',
    ('Cemet', 110): 'door to stage 83, out of reach without the Booster',
    ('Plant', 300): 'Beast Fang, sealed under the pond floor in the original too',
    ('Mimi', 95): 'flag 341', ('Mimi', 97): 'flag 341', ('Mimi', 99): 'flag 341',
    ('Pens1', 95): 'flag 341', ('Pool', 95): 'flag 341', ('Plant', 97): 'flag 341',
    ('Comu', 99): 'flag 341', ('Mimi', 312): 'flag 120', ('Mimi', 313): 'flag 156',
    ('Pens1', 103): 'flag 155', ('Pens1', 201): 'flag 154', ('Pens1', 202): 'flag 325',
    ('Pens1', 203): 'flag 157', ('Pens1', 204): 'flag 158', ('Pens1', 205): 'flag 159',
    ('Pens1', 650): 'in the rock, where nobody comes', ('Pens1', 6011): 'flag 159', ('Plant', 221): 'flag 1020', ('Comu', 220): 'flag 444',
}
RUNS_EVENT = 0x0100 | 0x0200 | 0x2000   # touch, death, interact
APPEARS = 0x0800
HIDES = 0x4000
INLINE = {'NOD': '\x01', 'CLR': '\x02'}


def script(game, stage):
    path = 'data/Head.tsc' if stage == 'Head' else f'data/stage/{stage}.tsc'
    # Of two events with one number the original finds the first.
    return {event[0]: event for event in reversed(parse_events(game.script(path)))}


def write_letters(game, chapter):
    """What he reads in his list in the original, and as an event here: some of its pages, and what comes after them."""
    for key, (number, wanted, then) in getattr(chapter, 'LETTERS', {}).items():
        event = next(e[1] for e in parse_events(game.script('data/ArmsItem.tsc'), keep_breaks=True) if e[0] == number)
        event = event[event.index(('cmd', 'TUR', [])) + 1:]
        pages = [[]]
        for item in event:
            if item[0] == 'text':
                pages[-1].append(item)
            elif item[1] == 'CLR':
                pages.append([])
        chapter.OWN[key] = [('cmd', 'KEY', []), *(one for i in wanted for one in (('cmd', 'CLR', []), *pages[i], ('cmd', 'NOD', []))), *then]


def commands(chapter, scripts, stage, number):
    """An event as this chapter has it: [(name, arguments)]."""
    if (stage, number) in getattr(chapter, 'OWN', {}):
        own = chapter.OWN[stage, number]
        return [i[1:] for i in own if i[0] == 'cmd'] if isinstance(own, list) else [('PRI', []), ('MSG', []), ('NOD', []), ('END', [])]
    never = chapter.NOT_YET.get((stage, number), ())
    asks = getattr(chapter, 'ASKS', {}).get((stage, number))
    stage, found = whence(chapter, stage, number)
    out = []
    for item in what_runs(chapter, piece(chapter, stage, number, asks_first(scripts[stage][found][1], asks))):
        if item[0] == 'cmd' and item[1] == 'FLJ' and item[2][0] in getattr(chapter, 'ALWAYS', ()):
            return [*out, ('EVE', item[2][1:])]
        if item[0] == 'cmd' and not is_left_out(chapter, stage, item, never):
            out.append((item[1], item[2]))
    if chapter.CHAPTER > 13:                     # and without what VIEW takes away
        for command, more, *_ in chapter.VIEW.get((stage, number), ()):
            if not more:
                out.remove(command[1:])
            elif more[1] == 'CNP':               # what that makes has to be known
                out.append(more[1:])
    return out


def whence(chapter, stage, number):
    """The room and the number of the original's event that this one is made of."""
    if (stage, number) in getattr(chapter, 'PIECES', {}):
        return stage, chapter.PIECES[stage, number][0]
    return chapter.INSTEAD.get((stage, number), (stage, number))


def piece(chapter, stage, number, event):
    """What PIECES wants of an event: from behind one command, or from an item by its number, up to another and with that, and then these."""
    if (stage, number) not in getattr(chapter, 'PIECES', {}):
        return event
    _, after, last, then = chapter.PIECES[stage, number]
    start = after if isinstance(after, int) else event.index(after) + 1 if after else 0
    return [*event[start:event.index(last, start) + 1 if last else None], *then]


def what_runs(chapter, event):
    """Two events of the Sand Zone go on after they have led him elsewhere. The original never comes to that. And what becomes a thing that
    he has on him is gone from its place: it is drawn with him."""
    if chapter.CHAPTER < 6:
        return event
    event = [('cmd', 'DNP', item[2][:1]) if item[:2] == ('cmd', 'CNP') and item[2][1] in chapter.ON_HIM else item for item in event]
    ends = next((i for i, item in enumerate(event) if item[0] == 'cmd' and item[1] in ('TRA', 'EVE', 'END')), len(event))
    return event[:ends + 1]


def asks_first(event, asks):
    """The event with these questions, (flag, event), in place of the ones that it begins with."""
    if asks is None:
        return event
    kept = next(i for i, item in enumerate(event) if item[:2] != ('cmd', 'FLJ') and item[1].strip())
    return [*(('cmd', 'FLJ', list(ask)) for ask in asks), *event[kept:]]


def is_left_out(chapter, stage, item, never):
    """A question that has one answer only as yet, or a word to somebody who is not there."""
    return item[:2] == ('cmd', 'FLJ') and item[2][0] in never or item[:2] == ('cmd', 'ITJ') and f'item{item[2][0]}' in never or (
        item[0] == 'cmd' and item[1] in ('ANP', 'DNP') and (stage, item[2][0]) in getattr(chapter, 'NOBODY', ()))


def is_beyond(chapter, stage, x, y):
    """Is this place left out of the room, or filled with rock?"""
    return any(x0 <= x < x1 and y0 <= y < y1 for x0, x1, y0, y1 in rock(chapter, stage))


def rock(chapter, stage):
    """What is rock in our version of a room only: columns and rows, up to."""
    if not hasattr(chapter, 'ROCK'):
        return []
    columns, rows = chapter.CUT.get(stage, (999, 999))
    return [*chapter.ROCK.get(stage, ()), (columns, 999, 0, 999), (0, 999, rows, 999), (0, getattr(chapter, 'FROM', {}).get(stage, 0), 0, 999)]


def check(game, scripts, chapter):
    names = {i: s['file'] for i, s in enumerate(game.stages)}
    kept = {(stage, n) for stage, numbers in chapter.EVENTS.items() for n in numbers}
    missing = {key for key in kept if key[1] not in scripts[key[0]] and key not in {**getattr(chapter, 'OWN', {}), **getattr(chapter, 'PIECES', {}), **chapter.INSTEAD}}
    assert not missing, f'no such events: {sorted(missing)}'
    flags = {args[0] for stage, n in kept for name, args in commands(chapter, scripts, stage, n) if name == 'FL+'}

    def want(stage, n, why):
        if n in (0, 'next') or (stage, n) in kept or (stage, n) in chapter.LATER:
            return
        if stage in scripts and n not in scripts[stage] and ('Head', n) in kept:
            return
        problems.append(f'{why} leads to {stage} {n}')

    problems = []
    always = chapter.ALWAYS if chapter.CHAPTER > 13 else set()
    for stage, n in sorted(kept):
        for command, args in commands(chapter, scripts, stage, n):
            if command in ('FLJ', 'ITJ', 'SKJ', 'ECJ', 'NCJ', 'AMJ', 'UNJ'):
                want(stage, args[1], f'{stage} {n}')
            elif command in ('EVE', 'YNJ', 'MPJ'):
                want(stage, args[0], f'{stage} {n}')
            elif command == 'TRA' and (stage, n) != chapter.EXIT:
                want(names[args[0]], args[1], f'{stage} {n}')
    for stage in chapter.EVENTS:
        if stage == 'Head' or stage == 'Shelt' and chapter.CHAPTER < 5:
            continue
        for x, y, flag, event, kind, bits in game.entities(stage):
            if not bits & RUNS_EVENT or event not in scripts[stage]:
                continue
            if not any(first <= x < last for first, last in chapter.PARTS.get(stage, [(0, 999)])) or is_beyond(chapter, stage, x, y) or (stage, event, kind) in chapter.UNREACHABLE:
                continue
            if bits & HIDES and flag in always:
                continue
            if bits & APPEARS and flag not in flags | always:
                continue
            if scripts[stage][event][1]:
                want(stage, event, f'{stage} object type {kind} at {x},{y}')
    return problems


def pack(events):
    """(command bytes, strings). Key waits and page clears go inside the text;
    arriving in a room (events 90-99) is part of the door code."""
    size, strings = 0, []
    for number, items in events:
        size += 4                      # event number and offset
        words = ''
        for item in items + [('stop',)]:
            if item[0] == 'text':
                words += item[1]
            elif item[0] == 'cmd' and item[1] in INLINE and words:
                words += INLINE[item[1]]
            else:
                if words:
                    strings.append(words)
                    size += 2          # opcode and string reference
                    words = ''
                if item[0] == 'cmd' and item[1] not in DROPPED:
                    size += 1 + len(item[2]) + WIDE.get(item[1], 0)
    return size, strings


def digram(text, codes=128):
    s, code = list(text.encode('latin1')), 1000
    used = 0
    while used < codes:
        pairs = Counter(p for p in zip(s, s[1:]) if 0 not in p)
        (a, b), count = pairs.most_common(1)[0]
        if count < 4:
            break
        out, i = [], 0
        while i < len(s):
            if i + 1 < len(s) and s[i] == a and s[i + 1] == b:
                out.append(code)
                i += 2
            else:
                out.append(s[i])
                i += 1
        s, code, used = out, code + 1, used + 1
    return len(s) + 2 * used


def main():
    game = Game(sys.argv[1])
    parts = {'3': 'A', '4': 'B', '5': 'C'}
    chapter = import_module('lastcave').A if sys.argv[2:] == ['20'] else getattr(import_module('plantation'), {'17': 'A', '18': 'B', '19': 'C'}[sys.argv[2]]) if sys.argv[2:3] and sys.argv[2] in ('17', '18', '19') else import_module('sandzone').A if sys.argv[2:] == ['6'] else getattr(import_module('grasstown'), parts[sys.argv[2]]) if sys.argv[2:3] and sys.argv[2] in parts else import_module('corridor' if sys.argv[2:] == ['2'] else 'opening')
    write_letters(game, chapter)
    scripts = {stage: script(game, stage) for stage in chapter.EVENTS}
    problems = check(game, scripts, chapter)
    print('\n'.join(problems) or 'every event reached is kept or listed as later')
    for (stage, n), (source, found) in chapter.INSTEAD.items():
        scripts[stage].setdefault(n, scripts[source][found])
    for (stage, n), own in getattr(chapter, 'OWN', {}).items():
        if isinstance(own, list):
            scripts[stage][n] = n, own
    flags = {item[2][0] for stage, numbers in chapter.EVENTS.items() for n in numbers
             for item in scripts[stage][n][1] if item[0] == 'cmd' and item[1] == 'FL+'}
    code, strings, objects = 0, [], 0
    for stage, numbers in chapter.EVENTS.items():
        room = stage not in ('Head', 'Shelt')
        size, words = pack([scripts[stage][n] for n in sorted(numbers)
                            if not (room and 90 <= n <= 99)])
        code, strings = code + size, strings + words
        if room:
            objects += sum(1 for e in game.entities(stage)
                           if e[4] and not (e[5] & APPEARS and e[2] not in flags)
                           and (stage, e[3]) != ('Plant', 300))
    for name, numbers in chapter.PROGRAM_TEXT.items():
        events = {e[0]: e[1] for e in parse_events(game.script(f'data/{name}.tsc'))}
        for n in numbers:
            strings.append(' '.join(i[1] for i in events[n] if i[0] == 'text'))
            code += 2                  # string reference
    text = '\0'.join(strings)
    print(f'script {code}, text {len(text)} characters, {digram(text)} coded, '
          f'{objects} objects')
    sys.exit(bool(problems))


if __name__ == '__main__':
    main()
