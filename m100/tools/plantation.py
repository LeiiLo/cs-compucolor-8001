"""Which original events chapter 8, the Plantation, keeps, in its three parts. See tools/opening.py.

    python3 tools/opening.py GAME_DIR 17     checks part A, 18 part B

Holds event numbers only, no game text. In the source the parts are chapters 17, 18 and 19.
"""
from types import SimpleNamespace

import outerwall
from fieldart import DROP, SPRAYS
from outerwall import NO_WAY_BACK, SHUT, asks

EVENTS_A = {
    'Cent': [90, 92, 100, 110, 115, 120, 121, 130, 135, 136, 137, 140, 460, 500, 6012, 6013, 6014, 6015, 260, 261, 262, 263, 265, 266, 267, 200, 210, 220, 230, 240, 250],
    'CentW': [90, 100, 150, 152, 250],
    'Jail1': [90, 92, 94, 100, 110, 200, 201, 202, 209, 220, 6025, 6026],
    'Head': [0, 16, 40, 48, 49],
}
# Without the mask every Mimiga says the same, but for the one with the sprinklers.
MIMIGAS = (200, 210, 220, 230, 240)

# Of chapter 7's list what somebody asks for from here on, the pause shows, or the program needs. See docs/SAVE-FORMAT.md.
KEPT = [200, 201, 431, 766, 1042, *(f'item{n}' for n in (2, 15, 16, 18, 19, 20, 21, 35, 36, 37, 23, 32, 22)), 'arms1', 'arms4', 'arms13', 'arms12', 161, 162, 1372]
# What chapter 7 leaves whatever he did, or what cannot be otherwise. Itoh is met (1038), and the angler sits at the lake from the start.
ALWAYS = {*outerwall.ALWAYS, 1021, 1038}
# The flags of all three parts. New ones go to the end only.
FLAGS = [1022, 1023, 1024, 1035, 1043, 1080, 1081, 1082, 1140, 1141, 'item25', 'item26', 1026]
HAS_FLAGS = [flag for flag in KEPT if flag in {*outerwall.HAS_FLAGS}]

LOCKED = [('cmd', 'PRI', []), ('cmd', 'MSG', []), ('text', "It's locked."), ('cmd', 'NOD', []), ('cmd', 'END', [])]
LEAVES_A = {
    ('Cent', 100): LOCKED, ('Cent', 130): LOCKED, ('Cent', 140): LOCKED, ('CentW', 152): NO_WAY_BACK,
    # Who has the letter and has not read it reads it now.
    ('Jail1', 6025): [('cmd', 'FLJ', [1024, 209]), ('cmd', 'ITJ', [26, 6026]), ('cmd', 'EVE', [209])],
    # The hideout's door leads to the next tape. Whoever has not found the capsule hears of it.
    ('Cent', 6012): [('cmd', 'FLJ', [1043, 6014]), ('cmd', 'EVE', [6013])],
    ('Cent', 6013): asks('Something is left behind. Go on?'), ('Cent', 6014): asks('There is no way back. Go on?'),
    ('Cent', 6015): [('cmd', 'KEY', []), ('cmd', 'SOU', [11]), ('cmd', 'ANP', [120, 0, 2]), ('cmd', 'FAO', [3]), ('cmd', 'EVE', ['next'])],
}
CLO, OPENS = ('cmd', 'CLO', []), ('cmd', 'CMP', [24, 16, 66])
# The first row and the last, up to, and the columns of each piece of the Plantation, and in which columns and rows he is there: up to, too.
PIECES = [((28, 70, 4, 64), (0, 55, 0, 63)), ((28, 70, 44, 104), (54, 120, 0, 63)),
          ((52, 86, 4, 76), (0, 67, 60, 85)), ((52, 92, 56, 120), (65, 120, 60, 85)),
          ((74, 112, 66, 120), (76, 120, 82, 112)), ((84, 112, 0, 88), (0, 79, 88, 112))]
A = SimpleNamespace(**{
    **{name: value for name, value in vars(outerwall.C).items() if name not in ('LEVELS',)}, **dict(
        CHAPTER=17, BEFORE=outerwall.C, TAPE='CAVE8A', EVENTS=EVENTS_A, FLAGS=FLAGS, KEPT=KEPT, ALWAYS=ALWAYS, EARLIER=(), HAS_FLAGS=HAS_FLAGS,
        PROGRAM_TEXT={'ArmsItem': [5002, 5015, 5016, 5018, 5019, 5020, 5021, 5022, 5023, 5025, 5026, 5032, 5035, 5036, 5037], 'StageSelect': [1000]},
        ITEMS={n: 5000 + n for n in (2, 15, 16, 18, 19, 20, 21, 22, 23, 25, 26, 32, 35, 36, 37)}, 
        # In this order they never need a sixth line, which there is not: without the Lipstick, which is good for nothing, and Sue's letter, which he reads when he hears of it.
        LISTED=[20, 35, 22, 19, 21, 2, 36, 23, 32, 15, 18, 25], SHORT={**outerwall.C.SHORT, 25: ' Room'},
        STARTS=('Cent', 92), NO_RECORD='No game of chapter 7 found. You begin with 3 life, the Polar Star and the Fireball.', EXIT=None,
        THE_END='Next comes the tape CAVE8B. Press Z.',
        LATER={('Cent', n): 'part B or C' for n in (*range(201, 255, 10), 242, 251, 252, 253, 254, *range(310, 326), 350, 360, 370, 371, 375, 380, 400, 401, 410, 411, 415, 416)}
            | {('Cent', n): 'chapter 9' for n in (150, 151, 160, 170, 199, 450, 451, 1200)} | {('Cent', n): 'there is nothing down there' for n in (480, 481)}
            | {('CentW', 99): 'nobody comes from there', ('CentW', 300): 'nothing', ('CentW', 301): 'nothing', ('Jail1', 221): 'nothing'},
        PARTS={'Cent': [(0, 120)] * len(PIECES)}, STRIPS={}, CUT={}, ARRIVALS=set(), HURTING=False,
        LEVELS={'Cent': [piece for piece, _ in PIECES]}, HOMES={'Cent': [home for _, home in PIECES]},
        # What is above and below, the shaft up to the throne room, and the old man's cave.
        ROCK={'Cent': [(0, 120, 0, 28), (0, 120, 111, 120), (66, 84, 0, 42), (101, 120, 96, 120)]},
        PIECES={('Cent', 121): (121, None, CLO, [('cmd', 'EVE', [6012])]),
                **{('Jail1', n): (n, None, OPENS, [('cmd', 'EVE', [6025])]) for n in (201, 202)}},
        # Sue's letter is no list's here: he reads it when Mahin speaks of it. These of its pages, and then this.
        LETTERS={('Jail1', 6026): (6026, (0, 2, 4, 5, 10, 12, 15, 16, 19, 20, 21, 22), [('cmd', 'CLO', []), ('cmd', 'FL+', [1024]), ('cmd', 'EVE', [209])])},
        INSTEAD={('Cent', n): ('Cent', 299) for n in MIMIGAS}, VIEW={('CentW', 150): [(('cmd', 'PS+', [5, 6005]), None)]}, NOT_YET={('Cent', 120): {1105}, ('Cent', 250): {'item29', 1029, 1028, 1020}},
        OUT_OF_ROCK={('Cent', 33, 80, 0): (-5, 1), **{('Cent', x, y, 0): (-1, 0) for x, y in ((13, 69), (23, 74), (47, 78), (53, 78))}}, UNTIL={1025: 1026},             # of the flowers, the sprouts are there until they blossom
        OWN=LEAVES_A, ADDED={}, INVENTED={}, TARGETS=set(), LIVES={}, HARM={}, RAISED={230: 8}, NEVER_ASKED={161, 162}, MOVES=set(), UNREACHABLE=set(),
        SAME={228: 274}, LOOKS_LIKE={221: (220, 0)}, FACES={0: ''}, MADE={1, 4, 61, 86, 87, 233, 237, 273}, POSED={},
        WITHOUT={'BSL', 'NCJ', 'DNA', 'WAS', 'TAM', 'air', 'MOV', 'QUA', 'FON', 'FOM', 'MM0', 'MNP', 'AM+'},
        ROUTINES={16: 'ActPerson', 32: 'ActNothing', 61: 'ActNothing', 74: 'ActNothing', 79: 'ActPlayer', 111: 'ActNothing', 112: 'ActNothing', 150: 'ActPlayer', 220: 'ActNothing', 221: 'ActStroller',
                  228: 'ActGuard', 232: 'ActBell', 233: 'ActLampBat', 235: 'ActMidorin', 236: 'ActFish', 237: 'ActSpit', 273: 'ActBlade', 274: 'ActDroll', 308: 'ActStumpy'},
        TEXTS={**outerwall.C.TEXTS, 'ChapterText': 'Chapter 8, part A'},
    )})

# Part B: from inside the hideout until its bed. Nobody comes to the lake, nor to the cave above the fields.
EVENTS_B = {
    'Momo': [90, 93, 100, 110, 111, *range(200, 213), 280, 281, 350],
    'Cent': [90, 92, 100, 120, 121, 130, 140, 200, 201, 210, 211, 220, 221, 230, 231, 240, 241, 242, 250, 251, 252, 253, 254, 299, 400, 401, 410, 411, 415, 416],
    'lounge': [90, 100, 200, 201, 202, 203, 210, 211, 220, 221, 230, 231, 299],
    'Itoh': [92, 100, 110, 400, 401, 402, 403, 404],
    'Head': [0, 16, 40, 48, 49],
}
FLAGS_B = [*FLAGS, 1001, 1002, 1003, 1020, 1027, 1028, 1029, 1037, 1100, 1101, 1102, 1103, 1106, 1107, 1121, 'item24', 'item27', 'item28', 'item29']
# What nobody comes here without, whichever way he went in part A.
LEFT_A = {1022, 1023, 1024, 1035, 1080, 1081, 1082, 1140}
LEAVES_B = {
    ('Cent', 140): LOCKED, ('Itoh', 100): LOCKED,
    # He sleeps until part C, which does the rest of the original's 281: 1103, 1026 and 1038 off, 1105, 1030 to 1033, 1004, 1036 and 1039 on.
    ('Momo', 281): [('cmd', 'LI+', [1000]), ('cmd', 'EVE', ['next'])],
}
PIECES_B = [((58, 86, 4, 76), (0, 60, 60, 86)), ((58, 86, 44, 120), (58, 120, 60, 86))]
B = SimpleNamespace(**{
    **vars(A), **dict(
        CHAPTER=18, BEFORE=A, TAPE='CAVE8B', EVENTS=EVENTS_B, FLAGS=FLAGS_B, EARLIER=FLAGS, ALWAYS=ALWAYS | LEFT_A | {1120}, HAS_FLAGS=[flag for flag in [*KEPT, *FLAGS] if flag in {*HAS_FLAGS, *LEFT_A, 1141, 'item25', 'item26'}],
        PROGRAM_TEXT={'ArmsItem': [5002, 5015, 5016, 5018, 5019, 5020, 5021, 5022, 5023, 5024, 5027, 5028, 5029, 5032, 5035, 5036, 5037], 'StageSelect': [1000]},
        ITEMS={n: 5000 + n for n in (2, 15, 16, 18, 19, 20, 21, 22, 23, 24, 27, 28, 29, 32, 35, 36, 37)}, LISTED=[20, 35, 22, 19, 21, 2, 36, 23, 32, 15, 18, 24, 27, 28, 29],
        STARTS=('Momo', 93), NO_RECORD='No game of part A found. You begin with 3 life, the Polar Star and the Fireball.', EXIT=None,
        THE_END='Next comes the tape CAVE8C. Press Z.',
        LATER={('Cent', n): 'part A' for n in (110, 115, 122, 135, 136, 137, 260, 261, 262, 263, 265, 266, 267, 460, 500)}
            | {('Cent', n): 'part C' for n in (*range(310, 326), 350, 360, 370, 371, 375, 380)}
            | {('Cent', n): 'chapter 9' for n in (150, 151, 160, 170, 199, 450, 451, 1200)} | {('Cent', n): 'there is nothing down there' for n in (480, 481)}
            | {('lounge', 212): 'part C', ('Momo', 250): 'nothing', ('lounge', 250): 'the angler is at the lake', ('lounge', 280): 'nothing', ('Itoh', 200): 'chapter 7', ('Itoh', 94): 'chapter 7', ('Itoh', 95): 'chapter 7'},
        PARTS={'Cent': [(0, 120)] * len(PIECES_B)}, LEVELS={'Cent': [piece for piece, _ in PIECES_B]}, HOMES={'Cent': [home for _, home in PIECES_B]},
        # The ways up to the cave and down to the lake are shut.
        ROCK={'Cent': [(0, 120, 0, 60), (0, 120, 86, 120), (88, 120, 84, 86)]},
        PIECES={}, LETTERS={}, INSTEAD={}, VIEW={}, NOT_YET={('Cent', 120): {1105}, ('lounge', 210): {1033}}, OWN=LEAVES_B,
        OUT_OF_ROCK={('Cent', 33, 80, 0): (-5, 1), **{('Cent', x, y, 0): (-1, 0) for x, y in ((13, 69), (23, 74), (47, 78), (53, 78))}},
        FACES={0: '', 22: 'Momorin', 28: 'Itoh'}, STILL_SPEAKS={('Momo', n): 'Momorin' for n in (202, 203)}, MADE={1, 4, 61, 86, 87, 233, 272, 273}, MOVES={72}, BURIED={('Cent', 68, 58), ('Cent', 90, 58), ('Cent', 57, 59)}, WITHOUT=A.WITHOUT - {'MOV'} | {'CMP'}, NEVER_ASKED={161, 162, 961, 1038},
        # 272 is the drop of a sprinkler, 73 in the original: beside the blade, so that both are gone out of sight (THROWNKINDS in game/main.asm).
        INVENTED={272: dict(box=(1, 1, 1, 1), view=(1, 1, 1, 1), bits=0, life=0, damage=0, exp=0, hit=0, dies=0)}, POSED={72: SPRAYS, 272: DROP},
        ROUTINES={**A.ROUTINES, 72: 'ActSprinkler', 272: 'ActDrop', 217: 'ActItoh', 223: 'ActMomorin', 224: 'ActChie', 225: 'ActMegane', 258: 'ActNothing'},
        TEXTS={**A.TEXTS, 'ChapterText': 'Chapter 8, part B'},
    )})

# Part C: from Momorin's bed until the rocket's switch. The fields are empty, the lake is open, and the teleporter leads to the Graveyard and Ma Pignon.
EVENTS_C = {
    'Momo': [90, 93, 100, 110, 111, 280, 281],
    'Cent': [90, 92, 100, 120, 122, 135, 137, 140, 260, 263, 265, 267, 310, 311, 312, 313, 320, 321, 322, 323, 324, 325, 350, 360, 370, 371, 375, 380, 460, 6350, 6351, 6352, 6353, 6354],
    'CentW': [90, 100, 150, 152],
    'Mapi': [94, 100, 101, 400, 401, 402, 403, 404, 405, 406, 407, 408, 409, 410, 420, 500, 6033],
    'Itoh': [92, 100, 110],
    'Head': [0, 16, 40, 48, 49],
}
FLAGS_C = [*FLAGS_B, 1034, 1041, 1044, 1045, 1046, 1560, 1561, 1563, 1564, 'item33', 'item34', 'item39']
# What nobody comes here without, and what the original's 281 does while he sleeps: 1103, 1026 and 1038 are off again.
LEFT_B = {1001, 1002, 1003, 1027, 1029, 1100, 1101, 1102, 1106, 1107, 1121, 1105, 1030, 1031, 1032, 1033, 1004, 1036, 1039}
CURLY = {n: 'Curly' for n in (19, 20, 25)}
ASKS = lambda what, then: [('cmd', 'MSG', []), ('text', what), ('cmd', 'YNJ', [0]), ('cmd', 'CLO', []), ('cmd', 'EVE', [then])]
LEAVES_C = {
    ('Cent', 140): LOCKED, ('Itoh', 100): LOCKED, ('Mapi', 101): SHUT,
    # The rocket's switch is the end. Whoever leaves the Booster or Curly behind hears of it: she gives the Iron Bond once she has her memory.
    ('Cent', 6350): [('cmd', 'FLJ', [1034, 6352]), ('cmd', 'EVE', [6351])],
    ('Cent', 6351): ASKS('Without the Booster?', 6352),
    ('Cent', 6352): [('cmd', 'FLJ', [1046, 6354]), ('cmd', 'FLJ', [1042, 6353]), ('cmd', 'EVE', [6354])],
    ('Cent', 6353): ASKS('Curly is still down there. Go on?', 6354),
    ('Cent', 6354): [('cmd', 'KEY', []), ('cmd', 'SOU', [22]), ('cmd', 'FAO', [0]), ('cmd', 'END', [])],
    # The teleporter's place is in the Graveyard, and its other way out leads back.
    ('CentW', 152): [('cmd', 'PRI', []), ('cmd', 'MSG', []), ('text', 'Do you want to go to the Storage?'), ('cmd', 'YNJ', [0]), ('cmd', 'CLO', []), ('cmd', 'KEY', []),
                     ('cmd', 'CNP', [300, 111, 2]), ('cmd', 'HMC', []), ('cmd', 'WAI', [60]), ('cmd', 'ANP', [150, 1, 0]), ('cmd', 'WAI', [100]), ('cmd', 'FAO', [4]), ('cmd', 'SMC', []), ('cmd', 'TRA', [83, 94, 7, 10])],
    ('Mapi', 100): [('cmd', 'KEY', []), ('cmd', 'FLJ', [1564, 101]), ('cmd', 'SOU', [11]), ('cmd', 'ANP', [100, 0, 2]), ('cmd', 'FAO', [4]), ('cmd', 'TRA', [60, 90, 9, 9])],
}
# The columns and rows of part A's pieces, without the cave above, and with the old man's.
PIECES_C = [((58, 92, 56, 120), (65, 120, 60, 85)), *PIECES[4:]]
C = SimpleNamespace(**{
    **vars(B), **dict(
        CHAPTER=19, BEFORE=B, TAPE='CAVE8C', EVENTS=EVENTS_C, FLAGS=FLAGS_C, EARLIER=FLAGS_B, ALWAYS=ALWAYS - {1038} | LEFT_A | LEFT_B | {1120, 1141, 390, 391},
        HAS_FLAGS=[flag for flag in [*KEPT, *FLAGS_B] if flag in {*HAS_FLAGS, *LEFT_A, *LEFT_B, 1141, 'item25', 'item26', 1020, 'item24'} - {'item18'}],
        PROGRAM_TEXT={'ArmsItem': [5002, 5015, 5016, 5018, 5019, 5020, 5021, 5022, 5023, 5024, 5032, 5033, 5034, 5035, 5036, 5037, 5039], 'StageSelect': [1000]},
        ITEMS={n: 5000 + n for n in (2, 15, 16, 18, 19, 20, 21, 22, 23, 24, 32, 33, 34, 35, 36, 37, 39)}, LISTED=[20, 35, 22, 19, 21, 2, 36, 23, 32, 15, 18, 24, 33, 34, 39], SHORT={**B.SHORT, 33: 'Mushroom '},      # or the list of who has everything would need six lines
        STARTS=('Momo', 281), NO_RECORD='No game of part B found. You begin with 3 life, the Polar Star and the Fireball.',
        EXIT=('Cent', 6354), THE_END='End of chapter 8.',
        LATER={('Cent', n): 'part A' for n in (110, 115, 121, 136, 261, 262, 266, 500)}
            | {('Cent', n): 'the fields are empty' for n in (*range(200, 260), 299, 400, 401, 410, 411, 415, 416)}
            | {('Cent', n): 'chapter 9' for n in (150, 151, 160, 170, 199, 450, 451, 1200)} | {('Cent', n): 'there is nothing down there' for n in (480, 481)}
            | {('Mapi', 411): 'he reads of the badge at once', ('Cemet', 200): 'chapter 7', ('Cemet', 201): 'chapter 7', ('CentW', 99): 'nobody comes from there', ('CentW', 300): 'nothing', ('CentW', 301): 'nothing', ('CentW', 250): 'the guard is gone'},
        PARTS={'Cent': [(0, 120)] * len(PIECES_C)}, LEVELS={'Cent': [piece for piece, _ in PIECES_C]}, HOMES={'Cent': [home for _, home in PIECES_C]},
        ROCK={'Cent': [(0, 120, 0, 60), (0, 66, 60, 86), (0, 120, 111, 120)]},
        PIECES={('Momo', 281): (281, ('cmd', 'LI+', [1000]), None, []), ('Cent', 350): (350, None, CLO, [('cmd', 'EVE', [6350])]),
                ('Mapi', 410): (410, None, ('cmd', 'RMU', []), [('cmd', 'EVE', [6033])])},
        LETTERS={('Mapi', 6033): (6033, (0,), [('cmd', 'FL+', [1563]), ('cmd', 'END', [])])},
        NOT_YET={('Mapi', 400): {1562}}, OWN=LEAVES_C, UNTIL={}, VIEW={('Mapi', 420): [(('cmd', 'BSL', [500]), None)]},
        FACES={0: '', 22: 'Momorin', 28: 'Itoh', **CURLY}, STILL_SPEAKS={}, MADE={1, 4, 61, 86, 87, 233, 237, 314, 315}, MOVES=set(), BURIED=set(), WITHOUT=B.WITHOUT | {'NXT'},
        # What does not come back: the flowers in blossom, the guards, and that there is an errand left. 281 of the original's does so.
        NEVER_ASKED={161, 1562, 1026, 1038, 1103, 1037, 1028, 'item27', 'item28', 'item29'},
        INVENTED={}, POSED={}, TARGETS={313, 315}, LIVES={313: 255}, HARM={313: 0, 314: 0, 315: 0}, ACTS={('Mapi', 500, 100): 3, ('Mapi', 500, 500): 14}, LOOKS_LIKE={**B.LOOKS_LIKE, 315: (313, 0)},
        ROUTINES={**B.ROUTINES, 29: 'ActNothing', 165: 'ActInBed', 313: 'ActPignon', 314: 'ActPuff', 315: 'ActSpore'},
        TEXTS={**B.TEXTS, 'ChapterText': 'Chapter 8, part C'},
    )})
