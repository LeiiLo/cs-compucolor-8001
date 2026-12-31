"""Which original events chapter 10, the Balcony and the throne rooms, keeps, in its parts. See tools/opening.py.

    python3 tools/opening.py GAME_DIR 22     checks part A

Holds event numbers only, no game text. In the source the parts are chapters 22 to 25.
"""
from types import SimpleNamespace

import lastcave
from plantation import LOCKED
from throneart import HELICOPTER
import undeadart

B9 = lastcave.B
EVENTS_A = {
    'Blcny1': [90, 91, 94, 95, 100, 110, 120, 130, 200, 201, 210, 211, 212],
    'Prefa1': [94, 100, 200],
    'Ring1': [92, 97, 100, 110, 400, 401, 402, 500, 502, 503],
    'Head': [0, 16, 19, 40, 42, 48, 49],
}
# The flags of all four parts. New ones go to the end only. 1190 to 1192 say where the line over the Balcony throws him back to.
FLAGS = [*lastcave.FLAGS_B, 1190, 1191, 1192, 1250]
# The line over the sky follows him along all of it. It begins in the piece at the left, and the other two at the top have one of their own.
# Those at the left end follow him up to the sky: the two pieces above the ground there have both, too, for with the Booster v2.0 he gets out there.
LINES = [(60, 0, 0, 210, 46, 0x100), (100, 0, 0, 210, 46, 0x100), *((x, y, 0, event, 46, 0x1100) for y in (50, 20) for x, event in ((3, 200), (0, 42)))]
LEAVES_A = {
    ('Blcny1', 100): LOCKED,
    ('Ring1', 110): [('cmd', 'KEY', []), ('cmd', 'FAO', [1]), ('cmd', 'EVE', ['next'])],
    # The short talk at the second try is the long one, only faster, and text is as fast as it can be here.
    ('Ring1', 500): [('cmd', 'FLJ', [1020, 503]), ('cmd', 'EVE', [502])],
}
# The first row and the last, up to, and the columns of each piece, and in which columns and rows he is there: up to, too. The ground, and the sky above it.
BALCONY = [((54, 80, 0, 74), (0, 65, 62, 80)), ((52, 80, 54, 120), (63, 120, 60, 80)),
           ((28, 72, 0, 54), (0, 45, 36, 64)), ((28, 72, 34, 88), (43, 79, 36, 64)), ((28, 70, 68, 120), (77, 120, 36, 62)),
           ((0, 46, 0, 54), (0, 45, 0, 38)), ((0, 46, 34, 88), (43, 79, 0, 38)), ((0, 46, 68, 120), (77, 120, 0, 38))]
A = SimpleNamespace(**{
    **vars(B9), **dict(
        CHAPTER=22, BEFORE=B9, TAPE='CAV10A', EVENTS=EVENTS_A, FLAGS=FLAGS, EARLIER=[*lastcave.FLAGS_B], ALWAYS=B9.ALWAYS,
        # What the shorter way leaves, without a Booster: it has been through no hidden cave.
        HAS_FLAGS=[flag for flag in lastcave.A.HAS_FLAGS if flag != 'item18'],
        PROGRAM_TEXT={'ArmsItem': [5002, 5015, 5016, 5018, 5019, 5020, 5021, 5022, 5023, 5024, 5031, 5032, 5035, 5036, 5037, 5039], 'StageSelect': [1000]},
        ITEMS={n: 5000 + n for n in (2, 15, 16, 18, 19, 20, 21, 22, 23, 24, 31, 32, 35, 36, 37, 39)}, LISTED=[20, 35, 22, 19, 21, 2, 36, 32, 23, 15, 18, 24, 39, 31],
        STARTS=('Blcny1', 91), ARRIVALS={('Blcny1', 90), ('Blcny1', 91), ('Blcny1', 94), ('Ring1', 92), ('Ring1', 97)}, NO_RECORD='No finished game of chapter 9. With the Booster v2.0: tape CAVE9B. You begin with 3 life, the Polar Star and the Fireball.',
        # The warning at the left end holds him where he is: waiting until he stands would let him fall out of the upper pieces, for while an event runs he crosses no seam.
        VIEW={('Blcny1', 200): [(('cmd', 'WAS', []), ('cmd', 'PRI', [])), (('cmd', 'WAS', []), None)]},
        EXIT=None, THE_END='Next comes the tape CAV10B. Press Z.', NEXT_TAPE='Next comes the tape CAV10B. Press Z.',
        LATER={('Blcny1', 101): 'the hidden cave', ('Ring1', 101): 'part D', ('Ring1', 410): 'nothing', ('Prefa1', 150): 'nothing'},
        PARTS={'Blcny1': [(0, 120)] * len(BALCONY)}, LEVELS={'Blcny1': [piece for piece, _ in BALCONY]}, HOMES={'Blcny1': [home for _, home in BALCONY]},
        ROCK={}, OWN=LEAVES_A, ACTS={('Ring1', 400, 20): 1, ('Ring1', 400, 100): 3, ('Ring1', 400, 1000): 12, ('Ring1', 400, 1010): 13}, UNREACHABLE={('Blcny1', 199, 29)}, DRIPS=(), LIVES={253: 2}, TARGETS={247}, NEVER_ASKED=B9.NEVER_ASKED - {161},
        FACES={0: '', 15: 'Misery', 16: 'Misery', 26: 'Misery'}, ADDED={'Blcny1': LINES}, SAME={82: 247}, LOOKS_LIKE={11: (360, 0)},
        MADE={1, 4, 11, 61, 86, 87, 248, 249, 250, 251, 252, 279}, WITHOUT=B9.WITHOUT - {'CMP', 'FON', 'FOM', 'WAS', 'NXT'}, MOVES=set(),
        ROUTINES={1: 'ActEnergy', 4: 'ActSmoke', 18: 'ActOpens', 46: 'ActTrigger', 61: 'ActNothing', 82: 'ActLeaves', 86: 'ActHeart', 87: 'ActHeart', 115: 'ActRavil', 253: 'ActCapsule',
                  247: 'ActMisery', 248: 'ActBall', 249: 'ActShade', 250: 'ActSpark', 251: 'ActBolt', 252: 'ActCircler', 268: 'ActGuard', 279: 'ActBlock', 11: 'ActGuardShot'},
        TEXTS={**B9.TEXTS, 'ChapterText': 'Chapter 10, part A'},
    )})

EVENTS_B = {
    'Ring2': [91, 110, 200, 201, 202, 204, 205, 210, 211, 212, 220, 221, 222, 223, 410, 420, 500, 502],
    'Head': [0, 40, 48, 49],
}
FLAGS_B = [*FLAGS, 1270, 1271, 1272, 1274]
CAGES = (250, 251, 252, 253, 254, 255)           # one hides in each. After the fight each lets a heart fall, once
LEAVES_B = {
    ('Ring2', 110): [('cmd', 'KEY', []), ('cmd', 'FAO', [1]), ('cmd', 'EVE', ['next'])],
    ('Ring2', 500): [('cmd', 'KEY', []), ('cmd', 'DNP', [500]), ('cmd', 'EVE', [502])],
}
B = SimpleNamespace(**{
    **vars(A), **dict(
        CHAPTER=23, BEFORE=A, TAPE='CAV10B', EVENTS=EVENTS_B, FLAGS=FLAGS_B, EARLIER=FLAGS, ALWAYS=A.ALWAYS, HAS_FLAGS=[*A.HAS_FLAGS, 1250],
        STARTS=('Ring2', 91), ARRIVALS={('Ring2', 91)}, NO_RECORD='No game of part A found. You begin with 3 life, the Polar Star and the Fireball.',
        THE_END='Next comes the tape CAV10C. Press Z.', NEXT_TAPE='Next comes the tape CAV10C. Press Z.',
        LATER={('Ring2', 98): 'nothing leads there', ('Ring2', 99): 'part D', ('Ring2', 100): 'the way back to part A', ('Ring2', 450): 'nothing', ('Ring2', 203): 'nothing'},
        PARTS={}, LEVELS={}, HOMES={}, OWN=LEAVES_B, UNREACHABLE={('Ring2', 203, 0)},
        # The hole that he comes up through leads back to part A's tape: the block that shuts it when the fight begins is there at once.
        # Of the Mimigas in cages nothing moves but the hearts that they let fall, one tile above: each becomes its heart itself.
        VIEW={('Ring2', 204): [one for n in CAGES for one in ((('cmd', 'ANP', [n, 10, 5]), ('cmd', 'CNP', [n, 87, 0])), (('cmd', 'ANP', [n, 10, 5]), None))],
              ('Ring2', 502): [(('cmd', 'DNP', [401]), None)], ('Ring2', 91): [(('cmd', 'KEY', []), ('cmd', 'CMP', [3, 13, 21]))]}, LIVES={}, TARGETS={263, 267}, RAISED={230: 8},
        # The hole that he comes up through. His arrival shuts it, but whoever has no record of part A is told so before that.
        ROCK={'Ring2': [(3, 4, 13, 14)]},
        OUT_OF_ROCK={('Ring2', 25, 10): (-1, 0), ('Ring2', 30, 10): (-1, 0), **{('Ring2', x, y): (0, -1) for x, y in ((8, 7), (17, 8), (21, 5), (31, 6), (32, 6), (36, 8))}},          # their first act moves them, up, too
        ACTS={('Ring2', 400, 10): 1, ('Ring2', 400, 20): 2, ('Ring2', 400, 40): 3, ('Ring2', 400, 50): 4, ('Ring2', 410, 500): 12, ('Ring2', 420, 7): 2, ('Ring2', 420, 500): 21, ('Ring2', 420, 510): 23, ('Ring2', 420, 520): 26},
        FACES={0: '', 21: 'Doctor'}, ADDED={}, SAME={256: 263}, LOOKS_LIKE={}, MADE={1, 4, 61, 87, 257, 263, 264, 265, 266, 267, 269, 270},
        ROUTINES={1: 'ActEnergy', 4: 'ActSmoke', 18: 'ActOpens', 46: 'ActTrigger', 61: 'ActNothing', 87: 'ActHeart', 256: 'ActLooksAway', 257: 'ActCrystal', 263: 'ActDoctor', 264: 'ActWave', 265: 'ActSparkle',
                  266: 'ActRedBall', 267: 'ActSwollen', 269: 'ActRedBat', 270: 'ActBlood'},
        TEXTS={**A.TEXTS, 'ChapterText': 'Chapter 10, part B'},
    )})

EVENTS_C = {
    'Ring3': [91, 441, 500, 502, 1000, 1001, 1002, 1010],
    'Head': [0, 40, 48, 49],
}
FLAGS_C = [*FLAGS_B, 1340, 1393]
LEAVES_C = {
    # The short talk at the second try is the long one, only faster, and text is as fast as it can be here.
    ('Ring3', 500): [('cmd', 'EVE', [502])],
    ('Ring3', 1010): [('cmd', 'EVE', ['next'])],
}
CORE, CORE_WALL = 1310, 1312                     # parts of a boss are no types in the original
C = SimpleNamespace(**{
    **vars(B), **dict(
        CHAPTER=24, BEFORE=B, TAPE='CAV10C', EVENTS=EVENTS_C, FLAGS=FLAGS_C, EARLIER=FLAGS_B, ALWAYS=B.ALWAYS, HAS_FLAGS=[*B.HAS_FLAGS, 1270, 1271, 1272],
        STARTS=('Ring3', 91), ARRIVALS={('Ring3', 91)}, NO_RECORD='No game of part B found. You begin with 3 life, the Polar Star and the Fireball.',
        THE_END='Next comes the tape CAV10D. Press Z.', NEXT_TAPE='Next comes the tape CAV10D. Press Z.',
        LATER={('Ring3', 100): 'the way back to part B', ('Ring3', 600): 'nothing leads there'},
        OWN=LEAVES_C, UNREACHABLE=set(), VIEW={('Ring3', 502): [(('cmd', 'CNP', [430, 257, 0]), None), (('cmd', 'DNP', [430]), None)], ('Ring3', 1000): [(('cmd', 'FOB', [0, 16]), ('cmd', 'FON', [1000, 16])), (('cmd', 'FOB', [0, 16]), None)]},          # nobody there has that number
         LIVES={283: 188, 284: 152}, HARM={284: 4, 285: 0, 289: 2, 290: 2}, TARGETS={283, 284}, RAISED={}, OUT_OF_ROCK={},
        # The hole that he comes up through leads back to part B's tape. The talk shuts it.
        ROCK={'Ring3': [(2, 4, 14, 15), (3, 4, 15, 16)]},
        # Misery first, then Sue, and the Doctor's voice. See game/undead.inc.
        ACTS={**{('Ring3', 400, theirs): ours for theirs, ours in {13: 1, 30: 2, 40: 3, 50: 4, 10: 5, 20: 6, 99: 15}.items()},
              **{('Ring3', 410, theirs): ours for theirs, ours in {20: 6, 15: 2, 17: 4, 99: 15}.items()}, ('Ring3', 420, 10): 1, ('Ring3', 420, 20): 2},
        # The Core, or rather its face, which alone can be hurt, then what of it only stops shots.
        ADDED={'Ring3': [(35, 7, 1340, 1000, CORE, 0x4200), *((35, 7, 1340, 0, CORE_WALL, 0x4000),) * 3]}, BOSS=1000, BOSS_ACTS={1: 1, 15: 2, 20: 3, 500: 8}, MONSTER=undeadart.PARTS,
        INVENTED={CORE: dict(box=(20, 20, 20, 20), view=(8, 8, 8, 8), bits=0x20, life=188, damage=0, exp=0, hit=114, dies=52),
                  CORE_WALL: dict(box=(40, 16, 40, 16), view=(8, 8, 8, 8), bits=0x04, life=0, damage=0, exp=0, hit=0, dies=0)},
        FACES={0: '', 2: 'Sue', 15: 'Misery', 16: 'Misery', 26: 'Misery'}, SAME={}, LOOKS_LIKE={82: (67, 0), 280: (42, 0), 11: (360, 0)}, WITHOUT=B.WITHOUT - {'MNP', 'QUA'},
        MADE={1, 4, 11, 42, 61, 67, 82, 87, 257, 280, 281, 282, 283, 284, 285, 288, 289, 290, 293, 301},
        ROUTINES={1: 'ActEnergy', 4: 'ActSmoke', 11: 'ActBall', 18: 'ActOpens', 42: 'ActSue', 46: 'ActTrigger', 61: 'ActNothing', 67: 'ActMisery', 82: 'ActMisery', 87: 'ActHeart',
                  257: 'ActCrystal', 280: 'ActHangs', 281: 'ActCloud', 282: 'ActSmallCore', 291: 'ActSmallCore', 283: 'ActChanged', 284: 'ActWild', 285: 'ActSpirals', 288: 'ActRock', 289: 'ActHopper',
                  290: 'ActFlier', 293: 'ActGreatBall', 301: 'ActFish', CORE: 'ActUndead', CORE_WALL: 'ActWall'},
        TEXTS={**B.TEXTS, 'ChapterText': 'Chapter 10, part C'},
    )})

# The way out, and the end. All six rooms are left as part C found them, but that everything shakes.
EVENTS_D = {
    'Blcny2': [95, 110, 120, 121, 200, 201, 210, 211, 212, 300, 310, 330, 400, 500],
    'Prefa2': [94, 100, 200, 250, 110],
    'Ring1': [92, 93, 97, 99, 100, 101, 110],
    'Ring2': [91, 93, 99, 100, 110],
    'Ring3': [91, 100, 600],
    'Fall': [100],
    'Head': [0, 16, 40, 42, 48, 49],
}
FLIGHT = 'They fly past Egg Corridor, Grasstown and the Sand Zone, and out into the open sky.'
CREDITS = ('The end.', 'Cave Story is by Daisuke Amaya, Studio Pixel. The English words are by Aeon Genesis.', 'Thank you for playing!')
LEAVES_D = {
    ('Ring1', 100): [('cmd', 'PRI', []), ('cmd', 'FAO', [0]), ('cmd', 'EVE', [101])],              # everything shakes: it is the falling Balcony that is outside
    # The hole in the Prefab. 1531, 1534 and 1550 are chapter 11's to set: nobody comes there without them.
    ('Prefa2', 110): [('cmd', 'KEY', []), ('cmd', 'FAO', [3]), ('cmd', 'END', [])],
    # The flight to safety through four old rooms, and the credits, are words: see docs/superpowers/plans/2026-12-30-throne-10d.md.
}
FALL = (10, 26, 0, 40)                          # an empty sky: rows and columns
LINES_D = [(x, y, flag, 400 if event == 42 else event, *more) for x, y, flag, event, *more in LINES]              # over the edge he does not fall to his death, but is caught
GONE_D = {1250, 1270, 1273, 1340}               # Misery, the Doctor, the Mimigas and the Core: nobody is there any more
FLAGS_D = [*FLAGS_C, 1273, 1341, 1390, 1391, 1392]
D = SimpleNamespace(**{
    **vars(A), **dict(
        CHAPTER=25, BEFORE=C, TAPE='CAV10D', EVENTS=EVENTS_D, FLAGS=FLAGS_D, EARLIER=FLAGS_C, ALWAYS=A.ALWAYS | GONE_D, HAS_FLAGS=[*C.HAS_FLAGS, 1340],
        STARTS=('Blcny2', 300), ARRIVALS={('Blcny2', 95), ('Blcny2', 300), ('Blcny2', 310), ('Blcny2', 500), ('Ring1', 92), ('Ring1', 93), ('Ring1', 97), ('Ring1', 99), ('Ring2', 99), ('Ring2', 91), ('Ring2', 93), ('Ring3', 91), ('Ring3', 600), ('Prefa2', 94), ('Fall', 100)},
        NO_RECORD='No game of part C found. You begin with 3 life, the Polar Star and the Fireball.',
        PARTS={'Blcny2': [(0, 120)] * len(BALCONY)}, LEVELS={'Blcny2': [piece for piece, _ in BALCONY], 'Fall': [FALL]}, HOMES={'Blcny2': [home for _, home in BALCONY], 'Fall': [(0, 40, 0, 30)]},
        SEEN_FROM={'Fall': (19, 18)}, OUT_OF_ROCK={('Fall', 19, 3): (0, 7), ('Fall', 19, 9): (0, 3), ('Blcny2', 62, 53): (0, 1)},
        # The sky is another piece than the edge that he jumps from. The first end leaves no record: from it nothing goes on but his save.
        PIECES={('Fall', 100): (100, None, ('cmd', 'HMC', []), [('cmd', 'FAC', [0])] + [item for page in CREDITS for item in (('cmd', 'MSG', []), ('text', page), ('cmd', 'NOD', []))] + [('cmd', 'CLO', []), ('cmd', 'ESC', [])]),
                ('Blcny2', 400): (400, None, ('cmd', 'FAO', [0]), [('cmd', 'TRA', [70, 500, 11, 30])]),
                ('Blcny2', 500): (400, ('cmd', 'MOV', [20, 30]), ('cmd', 'CMU', [35]), [('cmd', 'FAC', [0]), ('cmd', 'MSG', []), ('text', FLIGHT), ('cmd', 'NOD', []), ('cmd', 'CLO', []), ('cmd', 'TRA', [71, 100, 1, 1])])},
        OWN=LEAVES_D, EXIT=('Prefa2', 110), THE_END='End of chapter 10.',
        # 200: as in part A.
        VIEW={('Blcny2', 200): [(('cmd', 'KEY', []), ('cmd', 'PRI', [])), (('cmd', 'KEY', []), None)], ('Blcny2', 300): [(('cmd', 'CNP', [294, 279, 2]), ('cmd', 'CNP', [294, 1279, 0])), (('cmd', 'CNP', [294, 279, 2]), None)],
              ('Blcny2', 500): [(('cmd', 'DNP', [307]), ('cmd', 'KEY', [])), (('cmd', 'DNP', [307]), ('cmd', 'FON', [500, 16]))],
              ('Blcny2', 310): [(('cmd', 'FON', [280, 16]), ('cmd', 'FOM', [])), (('cmd', 'FON', [280, 16]), None)]}, ACTS={}, UNREACHABLE=set(), LIVES={}, TARGETS=set(), LOOKS_LIKE={},           # 310: the view over his head: see game/view.inc
        LATER={('Eggs2', 1200): 'the flight, told in words', ('Fall', 101): 'the credits', ('0', 100): 'the credits', ('Ring1', 98): 'with 1341 it is 99',
               ('Blcny1', 90): 'with 1341 it is 101', ('Ring2', 98): 'with 1341 it is 99', ('Blcny2', 94): 'the way out through that door', **{('Ring2', n): 'before the Doctor' for n in (500, 410, 420)},
               **{('Ring1', n): 'before Misery' for n in (400, 500)}, **{('Ring3', n): 'before the Core' for n in (500, 441)}},
        ADDED={'Blcny2': [*LINES_D, (11, 30, 0, 500, 254, 0)]}, FACES={0: '', 1: 'Sue', 2: 'Sue', 3: 'Sue', 10: 'Kazuma', 22: 'Momorin', 28: 'Itoh'}, WITHOUT=A.WITHOUT - {'QUA'} | {'NXT'}, WIPED={254: 20}, MOST_TILES=94, SAME={}, MADE={1, 4, 61, 86, 87, 150, 212, 279, 295, 1279, 1295},
        ROUTINES={1: 'ActEnergy', 4: 'ActSmoke', 18: 'ActOpens', 42: 'ActSue', 46: 'ActTrigger', 61: 'ActNothing', 86: 'ActHeart', 87: 'ActHeart', 150: 'ActPlayer', 212: 'ActDragon', 217: 'ActItoh', 223: 'ActMomorin',
                  254: 'ActHelicopter', 279: 'ActBlock', 1279: 'ActBlock', 292: 'ActNothing', 294: 'ActNothing', 295: 'ActCloud', 1295: 'ActCloud', 296: 'ActClouds', 302: 'ActNothing', 230: 'ActNothing'},
        INVENTED={295: dict(box=(24, 16, 24, 16), view=(24, 16, 24, 16), bits=0, life=0, damage=0, exp=0, hit=0, dies=0),
                  1279: dict(box=(8, 8, 8, 8), view=(8, 8, 8, 8), bits=0x08, life=0, damage=0, exp=0, hit=0, dies=0), 1295: dict(box=(8, 8, 8, 8), view=(8, 8, 8, 8), bits=0, life=0, damage=0, exp=0, hit=0, dies=0)},
        TEXTS={**A.TEXTS, 'ChapterText': 'Chapter 10, part D'},
    )})
