"""Which original events chapter 7, the empty village, the ruined Egg Corridor and the Outer Wall, keeps, in its three parts. See tools/opening.py.

    python3 tools/opening.py GAME_DIR 14     checks part A

Holds event numbers only, no game text. In the source the parts are chapters 14, 15 and 16.
"""
from types import SimpleNamespace

import core
from art import PLAYER

EVENTS_A = {
    'Pool': [90, 100, 410],
    'Mimi': [90, 92, 94, 100, 102, 103, 104, 105, 107, 108, 109, 110, 112, 200, 201, 500, 501, 502, 503, 504, 505],
    'MiBox': [94, 100],
    'Pens1': [94, 102, 200, 205, 210, 500, 651, 660, 6001, 6012, 6013, 6014, 6015],
    'Cemet': [92, 100, 110, 200, 201, 300],
    'Cave': [90, 94, 101, 102, 104, 110],
    'Pole': [92, 100, 201, 301, 302, 303, 304],
    'Head': [0, 16, 17, 18, 19, 40, 48, 49],
}

# Of chapter 6's list what somebody asks for from here on, and what the pause shows. 766 is for his Super Missiles, 200 and 201 for the
# missiles that lie about only for whoever has the launcher.
KEPT = [322, 200, 201, 431, 766, 160, 1042, *(f'item{n}' for n in (2, 15, 16, 17, 18, 19, 20, 21, 30, 35, 36, 37)), 'arms1', 'arms4']
# What chapter 6 leaves whatever he did, or left in the original where ours forgot to say so: no flags of this program. The exporter answers for them.
# So is the First Cave's Life Capsule, 304: chapter 4 had no room to keep that flag, and whoever took it would get a second one.
# Flag 0 the original sets with the first creature that dies: nobody sees Kazuma at the screen in Arthur's House after that.
ALWAYS = {0, 159, 301, 302, 304, 320, 324, 327, 340, 341, 360, 370, 372, 390, 1640, 1641, 1643, 'slot1'}
# The flags of all three parts. New ones go to the end only. arms13 is the Spur, arms12 the Nemesis.
FLAGS = [161, 162, 744, 303, 391, 1644, 'item23', 'item32', 'arms13', 880, 920, 921, 1700, 940, 941, 960, 1000, 1001, 1002, 1370, 1371, 1372, 'item22', 'arms12']
# What the shortest way through chapter 6 leaves: with the Booster, and nobody saved.
HAS_FLAGS = [flag for flag in KEPT if flag in {*core.HAS_FLAGS_B}]

NOBODY_THERE = [('cmd', 'PRI', []), ('cmd', 'MSG', []), ('text', 'Nobody is there any more.'), ('cmd', 'NOD', []), ('cmd', 'END', [])]
SHUT = [('cmd', 'PRI', []), ('cmd', 'MSG', []), ('text', "It won't open..."), ('cmd', 'NOD', []), ('cmd', 'END', [])]
# The teleporter leads to the next tape. Whoever has not met Mr. Little, or still has the unfinished gun, hears of it.
LEAVES = {
    **{('Mimi', n): NOBODY_THERE for n in (105, 107, 108)}, ('Cemet', 110): SHUT, ('Cave', 101): SHUT,
    ('Pens1', 6012): [('cmd', 'ITJ', [32, 6013]), ('cmd', 'EVE', [6014])],
    ('Pens1', 6013): [('cmd', 'FLJ', [1644, 6015]), ('cmd', 'FLJ', ['arms4', 6015]), ('cmd', 'FLJ', ['arms1', 6015]), ('cmd', 'EVE', [6014])],
    ('Pens1', 6014): [('cmd', 'PRI', []), ('cmd', 'MSG', []), ('text', 'Something is left behind. Go on?'), ('cmd', 'YNJ', [0]), ('cmd', 'CLO', []), ('cmd', 'EVE', [6015])],
}
CLO, NOD, AMMO = ('cmd', 'CLO', []), ('cmd', 'NOD', []), ('cmd', 'AMJ', [2, 302])
A = SimpleNamespace(**{
    **{name: value for name, value in vars(core.B).items() if name not in ('LOWS', 'ROWS', 'ALIKE', 'LAST_ROOM')}, **dict(
        CHAPTER=14, BEFORE=core.B, TAPE='CAVE7A', EVENTS=EVENTS_A, FLAGS=FLAGS, KEPT=KEPT, ALWAYS=ALWAYS, EARLIER=(),
        PROGRAM_TEXT={'ArmsItem': [5002, 5015, 5016, 5017, 5018, 5019, 5020, 5021, 5023, 5030, 5032, 5035, 5036, 5037], 'StageSelect': [1000, 1001]},
        ITEMS={n: 5000 + n for n in (2, 15, 16, 17, 18, 19, 20, 21, 23, 30, 32, 35, 36, 37)}, LISTED=[32, 35, 23, 30, 18, 21, 2, 15, 17, 36, 19, 20, 37],       # in this order they never need a sixth line
        SHORT={**core.A.SHORT, 2: ' System', 36: 'Alien '},
        STARTS=('Pool', 410), NO_RECORD='No game of chapter 6 found. You begin with 3 life, the Polar Star and the Fireball.', HAS_FLAGS=HAS_FLAGS,
        EXIT=None, THE_END='Next comes the tape CAVE7B. Press Z.',
        LATER={('Mimi', 111): 'gone since flag 327', ('Mimi', 302): 'over since flag 320', ('Pens1', 650): 'in the rock', **{(stage, n): 'other music' for stage in ('Pool', 'Mimi', 'Pens1') for n in range(95, 100)}}, PARTS={}, FROM={}, ROCK={}, CUT={'Mimi': (58, 56)}, STRIPS={'Mimi': (14, 28, 42, 50), 'Cave': (18, 36, 48)},
        ALIKE={'Mimi': 156},                         # it has 202 different ones, and 310 dots are others here
        ARRIVALS={('Pool', 410)}, HURTING=False, OPENED=False,
        # Which gun he has a flag says here. The gunsmith's words go on in 304 for whoever has not got his.
        PIECES={('Pole', 301): (301, None, AMMO, [('cmd', 'FLJ', ['arms4', 304]), ('cmd', 'FLJ', ['arms1', 304]), ('cmd', 'EVE', [302])]), ('Pole', 304): (301, AMMO, None, []),
                ('Cemet', 200): (200, None, NOD, [('cmd', 'CLR', []), ('cmd', 'EVE', [201])]), ('Cemet', 201): (201, 7, None, []),
                ('Pens1', 6001): (6001, None, ('cmd', 'YNJ', [0]), [CLO, ('cmd', 'EVE', [6012])]), ('Pens1', 6015): (6001, CLO, ('cmd', 'FAO', [4]), [('cmd', 'EVE', ['next'])])},
        # While the gunsmith has his gun he is seen without it there. Here he is seen without any.
        VIEW={('Pole', 301): [(AMMO, None)],
              ('Pole', 302): [(('cmd', name, args), None) for name, args in (('CNP', [210, 150, 12]), ('HMC', []), ('SMC', []), ('DNP', [210]))]},
        NEVER_ASKED={741, 'slot4'}, NOT_YET={('Pens1', 660): {1020}, ('Pool', 100): {371}, ('Pens1', 102): {155}, ('Cemet', 200): {1371}}, NOBODY=set(), ON_HIM=set(), OWN=LEAVES, ADDED={}, SHUTTERS={}, CHANGED={}, CROWDS={('Cave', 303): 3}, HARM={}, LIVES={},
        BURIED=set(), UNREACHABLE=set(), OUT_OF_ROCK={}, ACTS={}, MOVES={62}, INVENTED={}, SAME={}, POSED={},
        FACES={0: '', 18: 'Booster'}, MADE={1, 4, 61, 86, 87},
        WITHOUT={'BSL', 'NCJ', 'DNA', 'WAS', 'AM+', 'air', 'CMP', 'MOV', 'QUA', 'FON', 'FOM', 'MM0'},
        ROUTINES={61: 'ActPerson', 15: 'ActChest', 86: 'ActHeart', 150: 'ActPerson', 113: 'ActProfessor'},
        TEXTS={**{name: text for name, text in core.B.TEXTS.items() if name != 'BossText'}, 'ChapterText': 'Chapter 7, part A', 'SpurText': 'Spur, level '},
    )})

# Part B: the Egg Corridor after the explosion, until the door of Egg No. 00.
EVENTS_B = {
    'Eggs2': [94, 99, 100, 101, 102, 105, 106, 108, 110, 200, 201, 210, 320, 6012, 6013, 6014, 6015],
    'Cthu2': [94, 100, 101],
    'EggR2': [94, 100, 101, 110, 302, 304, 1000],
    'EgEnd2': [94, 100],
    'Head': [0, 1, 16, 17, 18, 30, 31, 40, 48, 49],
}
NO_WAY_BACK = [('cmd', 'PRI', []), ('cmd', 'MSG', []), ('text', 'It has no power any more.'), ('cmd', 'NOD', []), ('cmd', 'END', [])]


def asks(what):
    return [('cmd', 'PRI', []), ('cmd', 'MSG', []), ('text', what), ('cmd', 'YNJ', [0]), ('cmd', 'CLO', []), ('cmd', 'EVE', [6015])]


# The door of Egg No. 00 leads to the next tape. Whoever has left a chest shut hears of it.
LEAVES_B = {
    ('Eggs2', 100): NO_WAY_BACK, ('Eggs2', 108): [('cmd', 'FLJ', [880, 6012]), ('cmd', 'EVE', [6013])], ('Eggs2', 6012): [('cmd', 'FLJ', [920, 6014]), ('cmd', 'EVE', [6013])],
    ('Eggs2', 6013): asks('Something is left behind. Go on?'), ('Eggs2', 6014): asks('There is no way back. Go on?'),
    ('Eggs2', 6015): [('cmd', 'KEY', []), ('cmd', 'SOU', [11]), ('cmd', 'ANP', [108, 0, 2]), ('cmd', 'FAO', [4]), ('cmd', 'EVE', ['next'])],
}
SISTERS = 1500                                   # what nobody sees, and keeps the time; 1501 is a body and 1502 a head
B = SimpleNamespace(**{
    **{name: value for name, value in vars(A).items() if name != 'MONSTER'}, **dict(
        CHAPTER=15, BEFORE=A, TAPE='CAVE7B', EVENTS=EVENTS_B, EARLIER=FLAGS, ALWAYS=ALWAYS | {103},
        STARTS=('Eggs2', 99), NO_RECORD='No game of part A found. You begin with 3 life, the Polar Star and the Fireball.',
        THE_END='Next comes the tape CAVE7C. Press Z.',
        LATER={('Eggs2', 1200): 'a much later chapter', ('Eggs2', 300): 'nothing', ('Eggs2', 301): 'nothing'},
        PARTS={'Eggs2': [(0, 80), (56, 134), (110, 190), (166, 244), (220, 300)]}, CUT={}, STRIPS={'Eggs2': (28, 56, 80, 110, 134, 166, 190, 220, 244, 272)}, ARRIVALS={('Eggs2', 99)}, HURTING=True,
        PIECES={}, VIEW={}, NEVER_ASKED=set(), NOT_YET={('Head', 30): {202}}, OWN=LEAVES_B, CROWDS={},
        ADDED={'EggR2': [(10, 8, 920, 1000, SISTERS, 0x4200), *((10, 8, 920, 0, SISTERS + n, 0x4000) for n in (1, 2, 1, 2))]},
        BOSS=1000, BOSS_ACTS={20: 1, 1000: 5},
        INVENTED={SISTERS: dict(box=(8, 8, 8, 8), view=(8, 8, 8, 8), bits=0, life=250, damage=0, exp=0, hit=54, dies=52),
                  SISTERS + 1: dict(box=(12, 2, 12, 16), view=(20, 12, 20, 20), bits=0, life=0, damage=10, exp=0, hit=0, dies=0),
                  SISTERS + 2: dict(box=(12, 10, 12, 10), view=(20, 16, 20, 16), bits=0x20, life=250, damage=10, exp=0, hit=54, dies=52)},
        TARGETS={205}, LIVES={200: 51}, HARM={208: 6, 210: 2},              # it falls below 950 of 1000; what those do once they are awake
        SAME={208: 58, 209: 84}, LOOKS_LIKE={210: (6, 1)}, FACES={0: ''}, MADE={1, 4, 61, 86, 87, 202, 207, 209}, WITHOUT={'BSL', 'NCJ', 'DNA', 'WAS', 'TAM', 'air', 'MOV', 'QUA', 'FON', 'FOM', 'MM0', 'MNP'},
        MOVES=set(), UNREACHABLE={('Eggs2', 0, 292), ('Eggs2', 0, 302)},
        ROUTINES={16: 'ActFalls', 15: 'ActChest', 61: 'ActNothing', 25: 'ActLift', 97: 'ActFan', 114: 'ActPress', 125: 'ActHidden', 200: 'ActDragon', 201: 'ActNothing', 202: 'ActFlame', 203: 'ActCritter', 204: 'ActSpike', 205: 'ActSpike',
                  206: 'ActBomb', 207: 'ActCount', 208: 'ActFollower', 209: 'ActFlying', 210: 'ActFollower', SISTERS: 'ActSisters', SISTERS + 1: 'ActSister', SISTERS + 2: 'ActHead'},
        TEXTS={**A.TEXTS, 'ChapterText': 'Chapter 7, part B', 'BossText': 'The Sisters'},
    )})

# Part C: Egg No. 00, the Outer Wall and what is behind its doors, until the Storehouse's upper door.
EVENTS_C = {
    'EggX2': [90, 100, 110, 111, 500, 501],
    'Oside': [92, 94, 100, 120, 130, 131, 140, 200, 400, 401, 402, 410],
    'Little': [90, 100, 200, 201, 202, 203, 210, 211, 220],
    'Clock': [90, 100, 200, 201, 202],
    'Itoh': [94, 95, 100, 110, 200, 400, 401, 402, 6012, 6013, 6015],
    'Head': [0, 16, 40, 42, 48, 49],
}
LEAVES_C = {
    ('EggX2', 100): SHUT,
    ('Oside', 402): [('cmd', 'CLR', []), ('text', 'Go on from your last save?'), ('cmd', 'YNJ', [49]), ('cmd', 'CLO', []), ('cmd', 'FLJ', [431, 48]), ('cmd', 'INI', []), ('cmd', 'END', [])],
    # The upper door leads to the next chapter. Whoever still has Mr. Little, or has not opened the chest that he could, hears of it.
    ('Itoh', 110): [('cmd', 'ITJ', [32, 6012]), ('cmd', 'FLJ', [1700, 6013]), ('cmd', 'FLJ', [1042, 6012]), ('cmd', 'EVE', [6013])],
    ('Itoh', 6012): asks('Something is left behind. Go on?'), ('Itoh', 6013): asks('There is no way back. Go on?'),
    ('Itoh', 6015): [('cmd', 'KEY', []), ('cmd', 'SOU', [11]), ('cmd', 'ANP', [110, 0, 2]), ('cmd', 'FAO', [0]), ('cmd', 'END', [])],
}
C = SimpleNamespace(**{
    **{name: value for name, value in vars(B).items() if name not in ('BOSS', 'BOSS_ACTS')}, **dict(
        CHAPTER=16, BEFORE=B, TAPE='CAVE7C', EVENTS=EVENTS_C,
        PROGRAM_TEXT={'ArmsItem': [5002, 5015, 5016, 5017, 5018, 5019, 5020, 5021, 5022, 5023, 5030, 5032, 5035, 5036, 5037], 'StageSelect': [1000]},
        ITEMS={n: 5000 + n for n in (2, 15, 16, 17, 18, 19, 20, 21, 22, 23, 30, 32, 35, 36, 37)}, LISTED=[32, 35, 23, 18, 21, 2, 15, 36, 19, 20, 37, 22],       # without the Clinic Key and the Tow Rope, which are of no use any more: with them it could need six lines
        STARTS=('EggX2', 94), NO_RECORD='No game of part B found. You begin with 3 life, the Polar Star and the Fireball.', EXIT=('Itoh', 6015), THE_END='End of chapter 7.',
        LATER={('Oside', 600): "the original's cat", ('Itoh', 403): 'a much later chapter', ('Itoh', 404): 'a much later chapter'},
        PARTS={'Oside': [(0, 100)] * 6}, STRIPS={}, ARRIVALS={('Itoh', 94)}, HURTING=True,
        # The wall is 180 rows high. Each piece of it has these rows and columns, up to. What is further right looks like the last ones.
        LEVELS={'Oside': [(0, 34, 50, 92), (16, 68, 28, 74), (50, 98, 16, 64), (80, 124, 6, 56), (106, 150, 6, 56), (132, 180, 0, 46)]},
        VIEW={('Oside', 401): [(('cmd', 'WAI', [9999]), ('cmd', 'NOD', [])), (('cmd', 'WAI', [9999]), None), (('cmd', 'END', []), ('cmd', 'EVE', [402])), (('cmd', 'END', []), None)],
              ('Little', 200): [(('cmd', 'YNJ', [201]), ('cmd', 'CLR', []), 1)]},                  # its question needs the last line
        NOT_YET={('Little', 200): {1373}, ('Itoh', 400): {1003, 1102}}, OWN=LEAVES_C, ADDED={}, INVENTED={}, TARGETS=set(), LIVES={}, HARM={}, RAISED={215: 8},
        NEVER_ASKED={961, 1025, 1038},                                        # chapter 8 begins with the last two set: whoever is there has met Itoh
        SAME={215: 47}, LOOKS_LIKE={}, FACES={0: '', 10: 'Kazuma', 28: 'Itoh'}, MADE={1, 4, 61, 86, 87, 214}, POSED={150: [PLAYER['stands'], PLAYER['steps']]},
        WITHOUT={'BSL', 'NCJ', 'DNA', 'WAS', 'air', 'MOV', 'QUA', 'MM0', 'MNP', 'ML+', 'AM+', 'NXT', 'FOM'},
        MOVES=set(), UNREACHABLE={('Oside', 42, 46), ('Oside', 600, 216)},           # the game sees to it that he is never seen again
        ROUTINES={16: 'ActPerson', 21: 'ActChest', 61: 'ActNothing', 55: 'ActKazuma', 150: 'ActKazuma', 212: 'ActDragon', 213: 'ActSpirit', 214: 'ActEye', 215: 'ActCroc', 217: 'ActItoh', 278: 'ActLittle', 347: 'ActHoppy'},
        TEXTS={**{name: text for name, text in A.TEXTS.items()}, 'ChapterText': 'Chapter 7, part C'},
    )})
