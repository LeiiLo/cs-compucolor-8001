"""Which original events chapter 11, the Sanctuary, keeps, in its five parts. See tools/opening.py.

    python3 tools/opening.py GAME_DIR 26     checks part A

    python3 tools/opening.py GAME_DIR 27     checks part B

    python3 tools/opening.py GAME_DIR 28     checks part C

Holds event numbers only, no game text. In the source the parts are chapters 26 to 30.
"""
from types import SimpleNamespace

import throne
from art import PLAYER

D10 = throne.D
EVENTS_A = {
    'Hell1': [90, 93, 95, 96, 110, 111, 200, 400, 500, 900, 901],
    'Hell2': [92, 100, 110, 900, 901],
    'Head': [0, 40, 48, 49],
}
# Of chapter 8's list, which chapters 9 and 10 go on with, what the pause shows or the program needs. See docs/SAVE-FORMAT.md.
KEPT = [200, 201, 431, 766, *(f'item{n}' for n in (2, 15, 16, 18, 19, 20, 21, 35, 36, 37, 23, 32, 22, 24, 39, 31)), 'arms1', 'arms4', 'arms13', 'arms12', 161, 162, 1372]
# The flags of all five parts. New ones go to the end only.
FLAGS = [1530, 1531, 1532, 1533, *(f'skip{n}' for n in range(20, 27))]
# What chapter 10 leaves whatever he did, or what cannot be otherwise. The hole in the Prefab sets 1534, and the island falls.
ALWAYS = {*D10.ALWAYS, 1534, 1341, 1393}
HAS_FLAGS = [flag for flag in KEPT if flag in {*D10.HAS_FLAGS, 'item23'}]
LEAVES_A = {
    ('Hell2', 110): [('cmd', 'PRI', []), ('cmd', 'FAO', [3]), ('cmd', 'EVE', ['next'])],
}
# The hall is longer than places can be counted. It is in two pieces, each with columns of its own. The rows and the columns of each, and in which columns and rows he is there: up to.
HALL = [((0, 16, 0, 94), (0, 84, 0, 16)), ((0, 16, 66, 160), (76, 160, 0, 16))]
A = SimpleNamespace(**{
    **vars(D10), **dict(
        CHAPTER=26, BEFORE=D10, TAPE='CAV11A', EVENTS=EVENTS_A, FLAGS=FLAGS, KEPT=KEPT, ALWAYS=ALWAYS, EARLIER=[1531], HAS_FLAGS=HAS_FLAGS,
        STARTS=('Hell1', 93), ARRIVALS={('Hell1', 90), ('Hell1', 93), ('Hell1', 95), ('Hell1', 96), ('Hell2', 92)}, NO_RECORD='Nobody has gone down the hole in the Prefab on tape CAV10D. You begin with 3 life, the Polar Star, the Fireball and the Booster v2.0.',
        EXIT=None, THE_END='Next comes the tape CAV11B. Press Z.', NEXT_TAPE='Next comes the tape CAV11B. Press Z.',
        HALL='Hell2', PARTS={'Hell2': [(0, 160)] * len(HALL)}, LEVELS={'Hell2': [piece for piece, _ in HALL]}, HOMES={'Hell2': [home for _, home in HALL]},
        SEEN_FROM={}, OUT_OF_ROCK={}, PIECES={}, OWN=LEAVES_A, HURTING=True, ROCK={},
        VIEW={('Hell1', 96): [(('cmd', 'FRE', []), None)]},
        LATER={('Hell1', 420): 'the view down the shaft: see game/view.inc', ('Hell2', 95): 'nobody comes back from part B', ('Hell2', 200): 'nothing leads to it in the original either'},
        ADDED={}, FACES={0: '', 20: 'Curly'}, WITHOUT=(D10.WITHOUT | {'WAS', 'SVP', 'AE+'}) - {'NXT'}, WIPED={}, MADE={1, 4, 61, 86, 87, 259, 279, 316, 1279},
        UNREACHABLE={('Hell1', 0, 292), ('Hell2', 0, 292), ('Hell2', 0, 294), ('Hell1', 430, 302), ('Hell1', 0, 320), ('Hell2', 0, 320)},
        ROUTINES={1: 'ActEnergy', 4: 'ActSmoke', 18: 'ActOpens', 46: 'ActTrigger', 61: 'ActNothing', 86: 'ActHeart', 87: 'ActHeart', 32: 'ActNothing', 117: 'ActNothing', 253: 'ActCapsule', 259: 'ActOnRope', 279: 'ActBlock', 1279: 'ActBlock',
                  309: 'ActBute', 316: 'ActButeDies'},
        INVENTED={1279: D10.INVENTED[1279]}, LIVES={253: 2, 309: 4}, HARM={309: 5}, TARGETS={309}, MONSTER={},
        TEXTS={**D10.TEXTS, 'ChapterText': 'Chapter 11, part A'},
    )})
del A.MONSTER

# The third floor, from the right to the left, with Curly awake, and the Heavy Press at its end.
EVENTS_B = {
    'Hell3': [95, 110, 200, 241, 243, 245, 251, 253, 255, 257, 290, 291, 300, 390, 400, 401, 402, 900, 901, 1000],
    'Head': [0, 1, 40, 48, 49],
}
LEAVES_B = {
    # The way in. Curly wakes and flies along: 200, which part A has no use for. The floor of the Heavy Press is shut from the start, so that 201 has nothing to do.
    ('Hell3', 95): [('cmd', 'KEY', []), ('cmd', 'FLJ', [1532, 200]), ('cmd', 'FAI', [3]), ('cmd', 'END', [])],
    ('Hell3', 200): [('cmd', 'CNP', [200, 320, 0]), ('cmd', 'FL-', [1532]), ('cmd', 'FL+', [1533]), ('cmd', 'WAI', [2]), ('cmd', 'FAI', [3]), ('cmd', 'END', [])],
    # The floor breaks and he falls with the press into the room below, which is part C's.
    ('Hell3', 110): [('cmd', 'PRI', []), ('cmd', 'FAO', [3]), ('cmd', 'EVE', ['next'])],
}
# What the program makes of the map there: see comes_of in tools/export.py. The Heavy Press shows as its life goes, and goes itself in the end; a bomb leaves nothing
# of its two tiles; a roller leaves the one that held it; and a press that has fallen is a tile from then on, on whatever floor it meets.
BOMBS = [(21, 11), (23, 11), (42, 2), (42, 8), (42, 12), (54, 11), (66, 2), (99, 12), (103, 3), (112, 8)]
STEPS_B = [[[*((x, y, 0 if y == 8 else 126 if y == 7 else 109) for y in range(8, 0, -1) for x in range(8, 13) if (x, y) != (10, 7)),
             *((x, y, 0) for y in range(1, 8) for x in range(8, 13) if (x, y) != (10, 7)), *((x, 14, 0) for x in range(7, 14))]],
           *([[(x, y, 0), (x, y + 1, 0)]] for x, y in BOMBS), *([[(108, y, 0)]] for y in (12, 14)), *([[(x, y, 127)] for y in range(6, 14)] for x in (135, 139, 144))]
EYE = 1322
# The chest's.
FLAGS_B = [*FLAGS, 1551]
HALL_B = [((0, 16, 0, 72), (0, 62, 0, 16)), ((0, 16, 44, 116), (54, 106, 0, 16)), ((0, 16, 88, 160), (98, 160, 0, 16))]      # so many things live there that two pieces would have no room for them
NEVER_B = [240, 242, 244, 250, 252, 254, 256]   # numbers of the generators, not events
B = SimpleNamespace(**{
    **vars(A), **dict(
        CHAPTER=27, BEFORE=A, TAPE='CAV11B', EVENTS=EVENTS_B, FLAGS=FLAGS_B, EARLIER=FLAGS, ALWAYS=ALWAYS | {1550}, HAS_FLAGS=[*HAS_FLAGS, 1532],
        STARTS=('Hell3', 95), ARRIVALS={('Hell3', 95)}, NO_RECORD='Nobody has come through the hall on tape CAV11A. You begin with 3 life, the Polar Star, the Fireball and the Booster v2.0.',
        THE_END='Next comes the tape CAV11C. Press Z.', NEXT_TAPE='Next comes the tape CAV11C. Press Z.',
        HALL='Hell3', PARTS={'Hell3': [(0, 160)] * len(HALL_B)}, LEVELS={'Hell3': [piece for piece, _ in HALL_B]}, HOMES={'Hell3': [home for _, home in HALL_B]},
        WITHOUT=A.WITHOUT - {'DNA', 'AM+'}, OWN=LEAVES_B, ACTS={},
        # 202 goes with 766, which is in the list: his are Super Missiles.
        VIEW={('Hell3', 400): [(('cmd', 'FLJ', [202, 402]), ('cmd', 'FLJ', [766, 402])), (('cmd', 'FLJ', [202, 402]), None)]},
        # Nobody goes back up, and the floor in columns 7 to 13 is shut from the start: only the end of the press opens it.
        # Two spikes stand in star blocks: once those are shot nothing would hold them.
        BURIED={('Hell3', 107, 10), ('Hell3', 109, 10)},
        ROCK={'Hell3': [(152, 156, 1, 2), (7, 14, 14, 15)]},
        LATER={('Hell3', 100): 'nobody goes back to part A', ('Hell3', 201): 'the floor is shut from the start', ('Hell3', 301): 'what the view looks at', ('Hell3', 302): 'it lies in the rock',
               **{('Hell3', n): 'the number of what throws, and no event' for n in NEVER_B}, ('Hell3', 292): 'nothing', ('Hell3', 1001): 'a block', ('Hell3', 1002): 'a block'},
        # The eye of the Heavy Press, which alone can be hurt. The rest of it is in the map, see game/press.inc.
        STEPS={'Hell3': STEPS_B},
        TILES={'PRESS': ('Hell3', 8, 1, 109), 'PRESSLOW': ('Hell3', 8, 7, 126), 'HANG': ('Hell3', 8, 1, 127)},
        ADDED={'Hell3': [(10, 7, 0, 1000, EYE, 0x0200)]}, MOVED={'Hell3': {(2, 3): (153, 3), (3, 3): (153, 4)}}, FACES={0: ''}, MADE={1, 4, 21, 61, 86, 87, 312, 316, 318, 319, 320, 323, 325, 330}, UNREACHABLE={('Hell3', 0, 292)},
        ROUTINES={1: 'ActEnergy', 4: 'ActSmoke', 15: 'ActChest', 18: 'ActOpens', 21: 'ActNothing', 46: 'ActTrigger', 61: 'ActNothing', 86: 'ActHeart', 87: 'ActHeart', 117: 'ActNothing', 246: 'ActPress', 253: 'ActCapsule', 259: 'ActNothing',
                  309: 'ActBute', 310: 'ActSwordsman', 311: 'ActArcher', 312: 'ActArrow', 316: 'ActButeDies', 317: 'ActMesa', 318: 'ActButeDies', 319: 'ActMesaBlock', 320: 'ActCurly', 322: 'ActDeleet', 323: 'ActSpinner',
                  324: 'ActGenerator', 325: 'ActLightning', 330: 'ActRoller', EYE: 'ActThePress'},
        INVENTED={EYE: dict(box=(6, 8, 6, 8), view=(8, 8, 8, 8), bits=0x20, life=175, damage=0, exp=0, hit=0, dies=0)}, LIVES={253: 2, 309: 4, 310: 4, 311: 8, 317: 64, 322: 32}, HARM={309: 5, 310: 3, 311: 3, 317: 6, 319: 10, 312: 8, 330: 6, 325: 10}, TARGETS={309, 310, 311, 317, 322}, BOSS=1000, BOSS_ACTS={100: 1, 500: 2},
        TEXTS={**A.TEXTS, 'ChapterText': 'Chapter 11, part B', 'BossText': 'Heavy Press'}, OPENED=False,
    )})

# The room below the third floor, the Statue Chamber, the corridor, and Ballos until he falls for the first time.
EVENTS_C = {
    'Hell42': [95, 96, 110, 120, 130, 900],
    'Statue': [92, 100, 101, 210, 211, 212, 213, 220, 221, 222, 223],
    'Ostep': [92, 100, 110, 900],
    'Ballo1': [95, 500, 900],
    'Head': [0, 40, 48, 49],
}
WRECK = 1323                                    # the Heavy Press as it falls down the shaft, and lies there
LEAVES_C = {
    # He is not to be seen until the press is past him. It breaks the four floors itself, see game/ballos.inc.
    ('Hell42', 95): [('cmd', 'KEY', []), ('cmd', 'HMC', []), ('cmd', 'WAI', [2]), ('cmd', 'FAI', [3]), ('cmd', 'BOA', [30]), ('cmd', 'WAI', [60]), ('cmd', 'SMC', []), ('cmd', 'WAI', [18]), ('cmd', 'WAS', []), ('cmd', 'END', [])],
    ('Hell42', 96): [('cmd', 'BOA', [20]), ('cmd', 'WAI', [4]), ('cmd', 'FAI', [0]), ('cmd', 'END', [])],
    # Each statue knows from its place and its flag how it looks.
    ('Statue', 92): [('cmd', 'FAI', [2]), ('cmd', 'END', [])],
    # What comes after it is part D's.
    ('Ballo1', 900): [('cmd', 'ANP', [900, 1000, 5]), ('cmd', 'FON', [900, 16]), ('cmd', 'WAI', [300]), ('cmd', 'PRI', []), ('cmd', 'FAO', [3]), ('cmd', 'EVE', ['next'])],
}
FLAGS_C = [*FLAGS_B, 1590, 1591, 1592, 1593, 1620]
C = SimpleNamespace(**{
    **{name: value for name, value in vars(B).items() if name != 'HALL'}, **dict(
        CHAPTER=28, BEFORE=B, TAPE='CAV11C', EVENTS=EVENTS_C, FLAGS=FLAGS_C, EARLIER=FLAGS_B, ALWAYS=(ALWAYS | {1533}) - {1532}, HAS_FLAGS=[*HAS_FLAGS, 1533],
        STARTS=('Hell42', 95), ARRIVALS={('Hell42', 95), ('Hell42', 96), ('Statue', 92), ('Ostep', 92), ('Ballo1', 95)},
        NO_RECORD='Nobody has beaten the Heavy Press on tape CAV11B. You begin with 3 life, the Polar Star, the Fireball and the Booster v2.0.',
        THE_END='Next comes the tape CAV11D. Press Z.', NEXT_TAPE='Next comes the tape CAV11D. Press Z.',
        PARTS={}, LEVELS={}, HOMES={}, WITHOUT=A.WITHOUT - {'WAS'}, OWN=LEAVES_C, VIEW={('Ballo1', 500): [(('cmd', 'ANP', [402, 100, 900]), None), (('cmd', 'FON', [402, 16]), None)]}, BURIED=set(), ROCK={}, STEPS={}, FACES={0: '', 29: 'Ballos'},
        ACTS={('Ballo1', 900, 10): 1, ('Ballo1', 900, 1000): 15, ('Ostep', 201, 10): 1},
        LATER={('Hell42', 100): 'nobody goes back to part B', ('Hell42', 200): 'a place', **{('Statue', n): 'the number of a statue, and no event' for n in range(200, 204)}, ('Statue', 300): 'not with the way that leads here',
               ('Ostep', 201): 'the number of a ghost', ('Ballo1', 100): 'the door that shuts behind him', ('Ballo1', 400): 'a place', ('Ballo1', 401): 'a place', ('Ballo1', 402): 'a place'},
        TILES={'WRECK': ('Hell42', 8, 8, 152)},
        ADDED={'Hell42': [(10, 4, 0, 1000, WRECK, 0)]}, MOVED={}, WIPED={WRECK: 32}, MADE={1, 4, 61, 86, 87, 331, 332, 333, 1146},
        UNREACHABLE={(room, 0, 292) for room in EVENTS_C} | {('Statue', 300, 337)}, SAME={349: 0},
        ROUTINES={1: 'ActEnergy', 4: 'ActSmoke', 18: 'ActOpens', 46: 'ActTrigger', 61: 'ActNothing', 86: 'ActHeart', 87: 'ActHeart', 320: 'ActCurly', 331: 'ActBone', 332: 'ActShock', 333: 'ActMark', 340: 'ActBallos', 351: 'ActStatue', 357: 'ActGhost',
                  1146: 'ActStrike', WRECK: 'ActWreck'},
        INVENTED={WRECK: dict(box=(0, 0, 0, 0), view=(8, 8, 8, 8), bits=0x8, life=0, damage=0, exp=0, hit=0, dies=0), 1146: dict(box=(6, 16, 6, 16), view=(8, 16, 8, 16), bits=0x8, life=0, damage=10, exp=0, hit=0, dies=0)},
        SETS={1590, 1591, 1592, 1593}, LIVES={340: 250, 351: 200}, HARM={331: 4, 332: 8, 340: 3, 1146: 10}, TARGETS={331, 340, 351}, BOSS=1000, BOSS_ACTS={30: 1, 20: 2},
        TEXTS={**A.TEXTS, 'ChapterText': 'Chapter 11, part C', 'BossText': 'Ballos'},
    )})

# Ballos as a ball, in the same room: he falls on whoever stands there, then eight eyes circle round him, and in the end he hangs over spikes in a ring of plates.
ORB, LEFTEYE, RIGHTEYE, BREAST, BROW, BELLY, EYEBARE, EYEFALLS = range(1360, 1368)
EVENTS_D = {'Ballo1': [95, 1000, 1001], 'Head': [0, 40, 48, 49]}
LEAVES_D = {
    ('Ballo1', 95): [('cmd', 'KEY', []), ('cmd', 'FAI', [3]), ('cmd', 'WAI', [300]), ('cmd', 'BOA', [100]), ('cmd', 'WAI', [200]), ('cmd', 'ANP', [402, 100, 0]), ('cmd', 'FON', [402, 16]),
                     ('cmd', 'BOA', [200]), ('cmd', 'END', [])],
    ('Ballo1', 1001): [('cmd', 'KEY', []), ('cmd', 'BOA', [1000]), ('cmd', 'WAI', [200]), ('cmd', 'PRI', []), ('cmd', 'FAO', [3]), ('cmd', 'EVE', ['next'])],
}
FLAGS_D = [*FLAGS_C, 1600]


def part(box, bits=0x20, life=200, damage=0):
    return dict(box=box, view=(8, 8, 8, 8), bits=bits, life=life, damage=damage, exp=0, hit=0, dies=0)


def orb_parts():
    import ballosart
    return ballosart.PARTS


D = SimpleNamespace(**{
    **vars(C), **dict(
        CHAPTER=29, BEFORE=C, TAPE='CAV11D', EVENTS=EVENTS_D, FLAGS=FLAGS_D, EARLIER=FLAGS_C, STARTS=('Ballo1', 95), ARRIVALS={('Ballo1', 95)},
        NO_RECORD='Nobody has beaten Ballos on tape CAV11C. You begin with 3 life, the Polar Star, the Fireball and the Booster v2.0.',
        THE_END='Next comes the tape CAV11E. Press Z.', NEXT_TAPE='Next comes the tape CAV11E. Press Z.',
        OWN=LEAVES_D, VIEW={}, FACES={0: ''}, ACTS={('Ballo1', 402, 100): 1},
        LATER={('Ballo1', 100): 'the door that shuts behind him', ('Ballo1', 400): 'a place', ('Ballo1', 401): 'a place', ('Ballo1', 500): 'of part C', ('Ballo1', 900): 'of part C'},
        TILES={}, MONSTER=orb_parts(),
        ADDED={'Ballo1': [(20, 1, 0, 1000 if kind == ORB else 0, kind, 0x0200 if kind == ORB else 0) for kind in range(ORB, BELLY + 1)]}, WIPED={ORB: 24}, MADE={1, 4, 61, 86, 87, 312, 331, 332, 333, 338, 342, 345, 346, 350, 353, EYEBARE, EYEFALLS},
        UNREACHABLE={('Ballo1', 0, 292), ('Ballo1', 1, 211), ('Ballo1', 100, 18), ('Ballo1', 500, 46), ('Ballo1', 900, 340)}, SAME={349: 0}, LOOKS_LIKE={EYEBARE: (342, 0), EYEFALLS: (342, 0)},
        ROUTINES={1: 'ActEnergy', 4: 'ActSmoke', 61: 'ActNothing', 86: 'ActHeart', 87: 'ActHeart', 302: 'ActBetween', 312: 'ActArrow', 320: 'ActCurly', 331: 'ActBone', 332: 'ActShock', 333: 'ActMark',
                  338: 'ActGreenDevil', 342: 'ActEye', 345: 'ActSkull', 346: 'ActPlate', 350: 'ActWinged', 353: 'ActSwooper', ORB: 'ActOrb', LEFTEYE: 'ActNothing', RIGHTEYE: 'ActNothing', BREAST: 'ActNothing', BROW: 'ActNothing',
                  BELLY: 'ActNothing', EYEBARE: 'ActEye', EYEFALLS: 'ActEyeFalls'},
        # Those five are only what his shots meet: all harm goes to the first.
        INVENTED={ORB: part((32, 48, 32, 48), 0), LEFTEYE: part((12, 0, 12, 16)), RIGHTEYE: part((12, 0, 12, 16)), BREAST: part((48, 24, 48, 32)), BROW: part((32, 8, 32, 8)), BELLY: part((32, 0, 32, 48)),
                  EYEBARE: part((12, 12, 12, 12), 0x20, 200, 10), EYEFALLS: part((12, 12, 12, 12), 0x4, 0, 5)},
        SETS=set(), LIVES={342: 200}, HARM={312: 8, 331: 4, 332: 8, 338: 3, 342: 14, 345: 4, 350: 3, 353: 5, EYEBARE: 10, EYEFALLS: 5},
        TARGETS={338, 342, 350, 353, LEFTEYE, RIGHTEYE, BREAST, BROW, BELLY, EYEBARE}, BOSS=1000, BOSS_ACTS={100: 1, 200: 6, 220: 10, 300: 13, 311: 16, 1000: 33},
        TEXTS={**A.TEXTS, 'ChapterText': 'Chapter 11, part D', 'BossText': 'Ballos'},
    )})


# The end: the walls close in, Balrog carries the two away, and then the names go by beside whom one has met.
def cmd(name, *args):
    return 'cmd', name, list(args)


FILM = [cmd('KEY'), cmd('HMC')]
WALL, ROLLER, LASTBALROG = 354, 1370, 1352
ROOMS_E = {'e_Maze': (74, 6), 'e_Jenk': (75, 5), 'e_Malc': (76, 3), 'e_Ceme': (77, 1), 'e_Sky': (78, 4), 'e_Labo': (89, 4), 'e_Blcn': (93, 5)}        # their numbers, and the first row that one sees
EVENTS_E = {'Ballo2': [500], 'Fall': [120, 121, 130], '0': [200, 1010, 1020, 1030, 1040, 1050, 1060, 1090],
            'e_Maze': [100, 101, 110], 'e_Jenk': [100, 110], 'e_Malc': [100], 'e_Ceme': [100], 'e_Sky': [100], 'e_Labo': [100], 'e_Blcn': [100], 'Head': [0, 40, 48, 49]}


def runs_on(ticks, room=None):
    """He falls through the dark, and runs on. Then the next room, if there is one."""
    return [*FILM, cmd('CNP', 400, 150, 0), cmd('ANP', 400, 99, 0), cmd('FAI', 1), cmd('WAI', ticks), *([cmd('FAO', 1), cmd('TRA', ROOMS_E[room][0], 100, 15, 8)] if room else [])]


LEAVES_E = {
    # The original shows pictures beside its first names, which we have no room for: here one sees them fly on.
    ('Fall', 130): [*FILM, cmd('FON', 240, 16), cmd('ANP', 250, 5, 0), cmd('ANP', 230, 10, 0), cmd('WAI', 2), cmd('FAI', 1), *[cmd('WAI', 750)] * 6, cmd('ANP', 230, 20, 2), cmd('WAI', 240), cmd('FAO', 1), cmd('TRA', 0, 200, 15, 8)],
    ('0', 200): runs_on(610, 'e_Maze'), ('0', 1010): runs_on(400, 'e_Jenk'), ('0', 1020): runs_on(400, 'e_Malc'), ('0', 1030): runs_on(400, 'e_Ceme'), ('0', 1040): runs_on(400, 'e_Sky'), ('0', 1050): runs_on(400, 'e_Labo'),
    ('0', 1060): runs_on(400, 'e_Blcn'),
    # The last ones come down beside him one after another. 9 waits until all the names have gone by.
    ('0', 1090): [*runs_on(700), cmd('WAI', 492), cmd('ANP', 400, 2, 0), cmd('WAI', 50), *[one for n in (510, 511, 509, 512, 508, 513, 507) for one in (cmd('CNP', n, LASTBALROG if n == 509 else 352, 0), cmd('WAI', 20))],
                  cmd('ANP', 400, 0, 0), cmd('ANP', 610, 9, 0), cmd('WAI', 100), cmd('ANP', 610, 11, 0), cmd('NOD'), cmd('CLO'), cmd('FAO', 1), cmd('ESC')],
    # On to him, without the helicopter and the other dragon.
    ('e_Sky', 100): [*FILM, cmd('WAI', 52), cmd('FAI', 1), cmd('WAI', 300), cmd('FAO', 1), cmd('TRA', 0, 1050, 15, 8)],
}
def credits(script):
    """The original's list of names as rows of ours, for who takes the way through the Sanctuary. One of our rows is as high as what goes by there in 32 ticks."""
    import re
    import textwrap
    rows, ticks, past = [], 0, None
    for text, word, first, second in re.findall(r'\[(.*?)\]|([-fjl])(\d{4})(?::(\d{4}))?', script):
        if word == 'l' and first == past:
            past = None
        elif past:
            continue
        elif word in ('f', 'j'):
            past = second or first               # the only flag is that he has come this way
        elif word == '-':
            ticks += int(first)
        elif text:
            rows += [''] * (ticks // 32 - len(rows))
            text = text.rstrip().replace('~', '-')         # we have no such letter
            text = text if len(text) < 24 else text.strip()
            rows += [text] if len(text) < 24 else [part.strip() for part in text.split(': ')] if ': ' in text else textwrap.wrap(text, 23)
            assert max(map(len, rows)) < 24, rows
    return [*rows, *[''] * 4]                    # the last one comes to rest in the middle


FLAGS_E = FLAGS_D
# Of each room what one sees, and what it takes to get there: rows and columns.
LEVELS_E = {'Ballo2': (8, 56, 0, 21), 'Fall': throne.FALL, '0': (10, 18, 8, 20), **{name: (top & ~1, top + 8, 8, 21) for name, (_, top) in ROOMS_E.items()}}
E = SimpleNamespace(**{
    **vars(D), **dict(
        CHAPTER=30, BEFORE=D, TAPE='CAV11E', EVENTS=EVENTS_E, FLAGS=FLAGS_E, EARLIER=FLAGS_D, ALWAYS=D.ALWAYS | {2000}, STARTS=('Ballo2', 500), ARRIVALS=set(),
        NO_RECORD='Nobody has beaten Ballos on tape CAV11D. This is how it ends.', THE_END=None, NEXT_TAPE='', CREDITS='Credit',
        FROM={}, CUT={}, TOP={}, CREDITS_OF=credits,
        LEVELS={name: [level] for name, level in LEVELS_E.items()}, HOMES={name: [(0, 40, 0, 99)] for name in LEVELS_E},
        SEEN_FROM={'Fall': (19, 18), '0': (15, 16), **{name: (15, top + 6) for name, (_, top) in ROOMS_E.items()}},
        OWN=LEAVES_E, INSTEAD={}, PIECES={},
        VIEW={('Fall', 120): [(cmd('CNP', 230, 356, 2), None), (cmd('DNP', 220), None), (cmd('TRA', 0, 100, 1, 15), cmd('EVE', 130))], ('Fall', 121): [(cmd('TRA', 0, 100, 1, 15), cmd('EVE', 130))]},
        FACES={0: '', 5: 'Balrog', 14: 'Balrog', **dict.fromkeys((19, 20, 23, 25), 'Curly')},
        BY_WORDS={('Fall', 120)}, POSED={150: [PLAYER[name] for name in ('stands', 'looks up', 'steps', 'steps on', 'back')]},
        ACTS={('Ballo2', 400, 80): 40, ('Ballo2', 401, 70): 30, ('Ballo2', 402, 100): 20, **{('0', 400, act): 50 for act in (99, 100)}, **{('e_Malc', n, act): act // 5 for n in (210, 220, 230, 240) for act in (100, 110)}},
        LATER={('Fall', 100): 'the other way to end', ('Fall', 101): 'the other way to end', ('0', 100): 'pictures, see 130 of the sky'},
        TILES={'WALL': ('Ballo2', 5, 30, 109)}, MONSTER={}, ADDED={'Fall': [(19, 19, 0, 230, 356, 0x1000), (19, 17, 0, 250, ROLLER, 0)], 'e_Sky': [(15, 10, 0, 210, 356, 0x1000)], '0': [(15, 11, 0, 610, ROLLER, 0)], 'e_Ceme': [(15, 3, 0, 0, ROLLER, 0)]},
        MOVED={'e_Labo': {(12, 7): (13, 6)}}, WIPED={WALL: 28}, MADE={1, 4, 61, 86, 87, 295, 1295, 355},
        UNREACHABLE={('Fall', 200, 150), ('Fall', 210, 0), ('Fall', 220, 296), ('Fall', 230, 212), ('e_Sky', 200, 254), ('e_Sky', 210, 212)}, SAME={9: 12, 356: 12, LASTBALROG: 12}, LOOKS_LIKE={},
        ROUTINES={1: 'ActEnergy', 4: 'ActSmoke', 61: 'ActNothing', 86: 'ActHeart', 87: 'ActHeart', 9: 'ActArrives', 12: 'ActBalrog', 150: 'ActQuote', 117: 'ActHer', WALL: 'ActWall', 355: 'ActRider', 356: 'ActFlies', 296: 'ActClouds', 295: 'ActCloud', 1295: 'ActCloud',
                  ROLLER: 'ActRoller', 304: 'ActGaudi', 306: 'ActBlinks', 133: 'ActBlinks', 130: 'ActPlays', 131: 'ActNothing', 305: 'ActPlays', 329: 'ActPlays', 18: 'ActNothing', 113: 'ActNothing', 102: 'ActNothing', 109: 'ActNothing', 107: 'ActPowers',
                  326: 'ActCured', 223: 'ActNothing', 55: 'ActNothing', 93: 'ActNothing', 40: 'ActNothing', 358: 'ActMisery', 352: 'ActLastly', LASTBALROG: 'ActLastly'},
        INVENTED={**{kind: throne.D.INVENTED[kind] for kind in (295, 1295)}, ROLLER: dict(box=(0, 0, 0, 0), view=(0, 0, 0, 0), bits=0, life=0, damage=0, exp=0, hit=0, dies=0),
                  LASTBALROG: dict(box=(20, 12, 20, 12), view=(20, 12, 20, 12), bits=0, life=0, damage=0, exp=0, hit=0, dies=0)},
        NEVER_ASKED=D.NEVER_ASKED | {1460, 2000}, SETS=set(), LIVES={}, HARM={}, TARGETS=set(), BOSS=None, BOSS_ACTS={}, TEXTS={**A.TEXTS, 'ChapterText': 'Chapter 11, part E', 'BossText': 'Ballos'},
    )})
del E.MONSTER
