"""Which original events chapter 9, the rocket and the Last Cave, keeps, in its two parts. See tools/opening.py.

    python3 tools/opening.py GAME_DIR 20     checks part A, and 21 part B

Holds event numbers only, no game text. In the source the parts are chapters 20 and 21.
"""
from types import SimpleNamespace

import plantation
from plantation import ASKS, LOCKED

C = plantation.C
EVENTS_A = {
    'Cent': [92, 150, 151, 350, 450, 451, 6150, 6151, 6152, 6153, 6154],
    'Priso1': [90, 92, 100, 110, 200, 201, 202, 203],
    'Head': [0, 16, 40, 48, 49],
}
# The flags of both parts. New ones go to the end only.
FLAGS = [*C.FLAGS, 1040, 1320]
# What nobody comes here without, and what is over: whom he met in the hideout, the lake and the Storage, and what he carried there.
LEFT = {1105, 1030, 1031, 1032, 1033, 1004, 1036, 1039}
LEAVES_A = {
    # The door at the top of the shaft. The Puppy's Life Capsule can only be had before it.
    ('Cent', 150): [('cmd', 'KEY', []), ('cmd', 'FLJ', [1040, 6152]), ('cmd', 'EVE', [6151])],
    ('Cent', 6151): ASKS('Something is left behind. Go on?', 6152),
    # Which cave there is behind it is up to the Booster, and the one for the v2.0 is on the next tape.
    # He who went up without a word to Momorin has none, and jumps 3 tiles where the cave asks for 4.
    ('Cent', 6152): [('cmd', 'KEY', []), ('cmd', 'ITJ', [18, 6153]), ('cmd', 'ITJ', [23, 6153]), ('cmd', 'EVE', [6154])],
    ('Cent', 6154): ASKS('It is too high in there without the Booster. Momorin has it: load CAVE8C, then New game here. Go in all the same?', 6153),
    ('Cent', 6153): [('cmd', 'KEY', []), ('cmd', 'SOU', [11]), ('cmd', 'ANP', [150, 0, 2]), ('cmd', 'FAO', [2]), ('cmd', 'ITJ', [23, 6150]), ('cmd', 'EVE', [151])],
    ('Cent', 151): [('cmd', 'TRA', [63, 92, 7, 52])],
    ('Cent', 6150): [('cmd', 'EVE', ['next'])],
    ('Priso1', 100): LOCKED,
}
# The first row and the last, up to, and the columns of each piece, and in which columns and rows he is there: up to, too.
SHAFT = [((6, 82, 60, 92), (0, 120, 0, 120))]
CAVE = [((0, 16, 0, 60), (0, 51, 0, 12)), ((0, 38, 40, 86), (49, 76, 0, 32)), ((10, 54, 4, 60), (0, 51, 16, 47)), ((14, 54, 40, 100), (49, 100, 26, 47)),
        ((38, 58, 0, 60), (0, 51, 45, 60)), ((38, 58, 40, 100), (49, 100, 45, 60))]
A = SimpleNamespace(**{
    **vars(C), **dict(
        CHAPTER=20, BEFORE=C, TAPE='CAVE9A', EVENTS=EVENTS_A, FLAGS=FLAGS, EARLIER=C.FLAGS, ALWAYS=C.ALWAYS | LEFT,
        HAS_FLAGS=[flag for flag in [*C.KEPT, *C.FLAGS] if flag in {*C.HAS_FLAGS, *LEFT, 1034, 'item18'} - {1020, 'item24', 'item25', 'item26'}],
        PROGRAM_TEXT={'ArmsItem': [5002, 5015, 5016, 5018, 5019, 5020, 5021, 5022, 5023, 5024, 5032, 5035, 5036, 5037, 5039], 'StageSelect': [1000]},
        ITEMS={n: 5000 + n for n in (2, 15, 16, 18, 19, 20, 21, 22, 23, 24, 32, 35, 36, 37, 39)}, LISTED=[20, 35, 22, 19, 21, 2, 36, 23, 32, 15, 18, 24, 39],
        STARTS=('Cent', 92), NO_RECORD='No game of chapter 8 found. You begin with 3 life, the Polar Star and the Fireball.',
        EXIT=('Priso1', 110), THE_END='End of chapter 9.', NEXT_TAPE='Next comes the tape CAVE9B. Press Z.',
        LATER={('Blcny1', 91): 'chapter 10', ('Cent', 160): 'part B'},
        PARTS={'Cent': [(0, 120)], 'Priso1': [(0, 100)] * len(CAVE)},
        LEVELS={'Cent': [piece for piece, _ in SHAFT], 'Priso1': [piece for piece, _ in CAVE]}, HOMES={'Cent': [home for _, home in SHAFT], 'Priso1': [home for _, home in CAVE]},
        # The fields to both sides of the shaft, and what lies below its foot.
        ROCK={'Cent': [(0, 62, 0, 120), (90, 120, 0, 120), (0, 120, 78, 120), (0, 64, 59, 120), (86, 120, 59, 120)]},
        PIECES={}, LETTERS={}, NOT_YET={}, OWN=LEAVES_A, UNTIL={}, VIEW={}, INSTEAD={}, OUT_OF_ROCK={}, RAISED={}, HURTING=True,
        # Momorin, Itoh and what grew or flew about are gone. Where the cave's bats come from is no thing here: see BatsCome in lastcave.inc.
        UNREACHABLE={('Cent', 370, 223), ('Cent', 360, 217), ('Cent', 0, 232), ('Priso1', 0, 243)},
        FACES={0: ''}, DRIPS=(10, 15, 20, 50), MADE={1, 4, 61, 86, 87, 242, 244}, WITHOUT=C.WITHOUT - {'NXT'},
        NEVER_ASKED=C.NEVER_ASKED, ACTS={}, TARGETS=set(), LIVES={}, HARM={}, LOOKS_LIKE={}, MOVES={231},
        ROUTINES={**C.ROUTINES, 231: 'ActRocket', 238: 'ActShuts', 241: 'ActCritter', 242: 'ActBat', 244: 'ActLava', 245: 'ActDrips', 246: 'ActPress', 97: 'ActFan', 275: 'ActPuppy'},
        TEXTS={**C.TEXTS, 'ChapterText': 'Chapter 9, part A'},
    )})

# Part B: the same cave as it is for whoever has the Booster v2.0, from its lower door until the Balcony's.
EVENTS_B = {
    'Priso2': [92, 100, 110, 241, 250, 251, 6092],
    'Head': [0, 1, 40, 48, 49],                  # nobody can save there
}
# 1321 is ours: the Demon is beaten. It is there again when he comes back over a seam before he has opened its chest.
FLAGS_B = [*FLAGS, 'item31', 1321]
LEAVES_B = {
    # Whoever has no v2.0 has been through the other cave, which was all of the chapter for him.
    ('Priso2', 6092): [('cmd', 'KEY', []), ('cmd', 'ITJ', [23, 92]), ('cmd', 'MSG', []), ('text', 'Without the Booster v2.0 part A was all of chapter 9, and you have done it. Go on with chapter 10.'),
                       ('cmd', 'NOD', []), ('cmd', 'CLO', []), ('cmd', 'ESC', [])],
    ('Priso2', 100): LOCKED,
}
CAVE_B = [((0, 18, 0, 60), (0, 51, 0, 12)), ((0, 28, 40, 100), (49, 100, 0, 21)), ((10, 44, 10, 60), (0, 51, 12, 37)), ((12, 48, 40, 90), (49, 81, 19, 41)),
          ((12, 54, 70, 100), (79, 100, 19, 47)), ((28, 58, 0, 60), (0, 51, 35, 60)), ((38, 58, 40, 100), (49, 100, 45, 60))]
B = SimpleNamespace(**{
    **vars(A), **dict(
        CHAPTER=21, BEFORE=A, TAPE='CAVE9B', EVENTS=EVENTS_B, FLAGS=FLAGS_B, EARLIER=[*FLAGS, 1321],          # which no event of the original sets
        HAS_FLAGS=[flag for flag in [*C.KEPT, *FLAGS] if flag in {*A.HAS_FLAGS, 'item23'} - {'item18'}],
        PROGRAM_TEXT={'ArmsItem': [5002, 5015, 5016, 5019, 5020, 5021, 5022, 5023, 5024, 5031, 5032, 5035, 5036, 5037, 5039], 'StageSelect': [1000]},
        ITEMS={n: 5000 + n for n in (2, 15, 16, 19, 20, 21, 22, 23, 24, 31, 32, 35, 36, 37, 39)}, LISTED=[20, 35, 22, 19, 21, 2, 36, 32, 23, 15, 24, 39, 31],
        SHORT={**A.SHORT, 23: ' v2.0', 31: ' Figure'},             # and in this order: else the list of him who has nearly everything needs a sixth line
        ARRIVALS={('Priso2', 92)}, STARTS=('Priso2', 6092), NO_RECORD='No game of part A found. You begin with 3 life, the Polar Star and the Fireball.',
        EXIT=('Priso2', 110), NEXT_TAPE='', LATER={('Priso2', n): 'nothing blows there' for n in (200, 201, 202, 203)} | {('Priso2', 240): 'nothing', ('Priso2', 242): 'nothing'},
        PARTS={'Priso2': [(0, 100)] * len(CAVE_B)}, LEVELS={'Priso2': [piece for piece, _ in CAVE_B]}, HOMES={'Priso2': [home for _, home in CAVE_B]}, ROCK={}, OWN=LEAVES_B, VIEW={('Priso2', 92): [(('cmd', 'FRE', []), None)], ('Priso2', 241): [(('cmd', 'ANP', [242, 100, 250]), None), (('cmd', 'FON', [242, 16]), None)], ('Priso2', 250): [(('cmd', 'FOM', [16]), None), (('cmd', 'ANP', [250, 50, 5]), ('cmd', 'FL+', [1321])), (('cmd', 'CNP', [240, 0, 0]), ('cmd', 'ANP', [240, 20, 0])), (('cmd', 'CNP', [240, 0, 0]), None)]},
        # The hall is wider than the view, so that goes with him there, too, and what it would look at is no thing here.
        UNREACHABLE={('Priso2', 0, 243), ('Priso2', 242, 302)},
        DRIPS=(10, 40, 50), LIVES={253: 2}, TARGETS={276},          # it can be shot once it is woken
         MADE={1, 4, 13, 15, 21, 61, 86, 87, 242, 244, 277}, WITHOUT=C.WITHOUT | {'NXT'}, MOVES=set(),
        ROUTINES={**{kind: routine for kind, routine in A.ROUTINES.items() if kind not in (231, 238, 275, 97)}, 13: 'ActField', 15: 'ActChest', 21: 'ActNothing', 46: 'ActTrigger', 87: 'ActHeart', 253: 'ActCapsule', 276: 'ActDemon', 277: 'ActDemonShot'},
        TEXTS={**A.TEXTS, 'ChapterText': 'Chapter 9, part B'},
    )})
