"""Which original events chapter 4, the Sand Zone, keeps, in its three parts. See tools/opening.py.

    python3 tools/opening.py GAME_DIR 6      checks part A

Holds event numbers only, no game text. In the source the parts are chapters 6, 7 and 8.
"""
from types import SimpleNamespace

import corridor
import grasstown

EVENTS_A = {
    'Mimi': [420, 421, 422],
    'Pens1': [94, 99, 102, 200, 202, 204, 210, 500, 620, 621, 622, 624, 625, 626, 628, 631, 632, 634, 635, 6003],
    'Sand': [90, 92, 94, 99, 100, 101, 200, 210, 220, 221, 320, 500, 900, 901, 902],
    'Curly': [90, 94, 100, 101, 102, 200, 201, 202, 203, 204, 205, 206, 300, 400, 410, 415, 420, 500, 510, 515, 530, 901, 903],
    'CurlyS': [94, 100, 400, 401, 410, 420],
    'Head': [0, 16, 17, 18, 19, 40, 48, 49],
}

EVENTS_B = {
    'Sand': [92, 94, 101, 103, 104, 105, 150, 151, 230, 340, 341, 342, 360, 401, 402, 410, 411, 412, 413, 501],
    'Curly': [90, 94, 100, 101, 200, 201, 202, 203, 204, 205, 206, 500, 510, 515, 520, 530],
    'CurlyS': [94, 100, 400, 401, 410, 420],
    'Jenka1': [94, 100, 200, 201, 210, 211, 212, 213, 220, 221, 222, 300, 301, 302, 303, 310, 311, 312, 313],
    'Dark': [94, 100, 400, 410],
    'Head': [0, 16, 17, 18, 19, 40, 48, 49],
}

EVENTS_C = {
    'Jenka2': [94, 95, 100, 200, 220, 230, 300],
    'Sand': [92, 94, 103, 104, 105, 150, 151, 230, 232, 233, 360, 501],
    'Gard': [94, 100, 101, 500, 502, 503, 505, 600, 601],
    'SandE': [600],
    'Head': [0, 16, 17, 18, 40, 48, 49],
}

# The flags of all three parts, by a list of their own: of those before only what is asked for again, and what he can carry. A new game
# finds these in part 3C's record, by the order there. New ones go to the end only.
KEPT = [153, 154, 155, 103, 106, 120, 200, 201, 224, 320, 321, 322, 323, 324, 325, 326, 327, 329, 360, 371, 431,
        *(f'item{n}' for n in (1, 2, 3, 4, 7, 8, 9, 10, 37))]
FLAGS = [156, 157, 158, 243, 262, *range(270, 282), *range(560, 566), 580, 581, *range(590, 597), 610, *range(620, 625), *range(3000, 3005),
         'item14', 'item15', 'item35', 'skip3', 'skip7', 'slot3', 'arms4']

# What the shortest way through chapter 3 leaves set. The others may be set or not, but for those in GONE.
HAS_FLAGS = [flag for flag in KEPT if flag in grasstown.HAS_FLAGS_C and flag not in ('item11',)]

# Under the Sunstones a line from wall to wall asks him. The stones are out of the way then, and nothing leads further down on this tape.
HOLE = (51, 12, 0, 900, 46, 0x0100)
LEAVES = {
    # Whoever went past the door in the west would miss her for good.
    ('Sand', 900): [('cmd', 'PRI', []), ('cmd', 'MSG', []), ('cmd', 'FLJ', [560, 902]), ('text', 'The door far in the west comes first.'), ('cmd', 'NOD', []),
                    ('cmd', 'EVE', [901])],
    ('Sand', 902): [('text', 'Go on, further down? You cannot come back.'), ('cmd', 'YNJ', [901]), ('cmd', 'CLO', []), ('cmd', 'FAO', [4]), ('cmd', 'EVE', ['next'])],
    ('Sand', 901): [('cmd', 'CLO', []), ('cmd', 'MOV', [54, 9]), ('cmd', 'END', [])],
}

# The meeting is heard once for each time that the tape is read: only until he first leaves the house is there room for it. After that a new game
# begins when it is over, and so it is for whoever goes back to a save from before its second half.
MEETING = {
    ('Mimi', 420): [('cmd', 'FLJ', ['gone', 421]), ('cmd', 'EVE', [422])],
    ('Mimi', 421): [('cmd', 'FL-', [154]), ('cmd', 'FL+', [156]), ('cmd', 'FL+', [158]), ('cmd', 'PS+', [3, 6003]), ('cmd', 'TRA', [1, 99, 5, 8])],
    ('Pens1', 625): [('cmd', 'FLJ', ['gone', 628]), ('cmd', 'EVE', [626])],
    ('Pens1', 628): [('cmd', 'FLJ', [158, 635]), ('cmd', 'FL+', [158]), ('cmd', 'PS+', [3, 6003]), ('cmd', 'EVE', [631])],
}

# In the original Curly's talk stands there twice, for after the fight and for later. Here the two go on with the same words. Until it is
# over flag 565 is set: then he is led to the middle of her room, and everybody sits there again.
TWICE = {('Curly', 515): [('cmd', 'EVE', [415])],
         ('Curly', 901): [('cmd', 'FL-', [565]), ('cmd', 'PRI', []), ('cmd', 'CLO', []), ('cmd', 'MYD', [0]), ('cmd', 'FAO', [4]), ('cmd', 'TRA', [29, 90, 12, 9])]}
IS_IT_OVER = [('cmd', 'FLJ', [565, 901]), ('cmd', 'END', [])]
PIECES = {('Curly', 410): (410, None, ('cmd', 'WAI', [50]), [('cmd', 'EVE', [903])]), ('Curly', 903): (410, ('cmd', 'WAI', [50]), None, []),
          ('Curly', 510): (510, None, ('cmd', 'NOD', []), [('cmd', 'EVE', [903])]),
          ('Curly', 415): (415, None, ('cmd', 'WAI', [160]), [('cmd', 'NOD', []), *IS_IT_OVER]), ('Curly', 420): (420, None, ('cmd', 'PRI', []), IS_IT_OVER)}

# The original has these as tiles that hurt, two hanging and three standing. Here they are things, as in the corridor.
SPIKES = [*((x, 7, 0, 3, 211, 0) for x in (125, 130)), *((x, y, 0, 1, 211, 0) for x, y in ((127, 9), (128, 9), (133, 11)))]

# Omega: its shell, the machine under that, and the legs, in this order: see omega.inc. It waits in the rock where the original has it.
OMEGA = [(219, 14, 0, 210, 1100, 0x0200), (219, 14, 0, 210, 1101, 0), (219, 14, 0, 210, 1102, 0)]

FACES = {0: '', 1: 'Sue', 2: 'Sue', 7: 'King', 9: 'Jack', 10: 'Kazuma', 15: 'Misery', 16: 'Misery', 18: 'Booster', 19: 'Curly', 20: 'Curly', 25: 'Curly'}

A = SimpleNamespace(
    CHAPTER=6, BEFORE=corridor, TAPE='CAVE4A', EVENTS=EVENTS_A, FLAGS=FLAGS, KEPT=KEPT,
    ARRIVALS={('Pens1', 99), ('Sand', 99)},
    PROGRAM_TEXT={'ArmsItem': [5001, 5002, 5003, 5004, 5007, 5008, 5009, 5010, 5014, 5035, 5037], 'StageSelect': [1000, 1003]},
    ITEMS={n: 5000 + n for n in (1, 2, 3, 4, 7, 8, 9, 10, 14, 35, 37)},
    # Not Arthur's Key, Santa's Key (by now he has given it back) and the Silver Locket, which nobody asks for again: all would be more than five lines.
    LISTED=[2, 14, 35, 37, 9, 7, 8, 10], MAP_KEY=' (W)',
    STARTS=('Mimi', 420),
    NO_RECORD='No game of chapter 3 found. You begin with 3 life and the Polar Star.',
    HAS=(3, 3, 1, 0), HAS_FLAGS=HAS_FLAGS, ALWAYS={*HAS_FLAGS} - {154}, GONE=set(),
    NEVER_ASKED={444},
    EXIT=None, THE_END='Next comes the tape CAVE4B. Press Z.',
    ADDED={'Sand': [HOLE, *SPIKES, *OMEGA]},
    FACES=FACES,
    # Of the zone only the way along the top, the pit, and the hole that the Sunstones shut. The rest is rock here: columns and rows, up to.
    CUT={'Mimi': (32, 36), 'Sand': (230, 35)}, TOP={'Mimi': 22},
    ROCK={'Mimi': [(0, 14, 0, 36), (0, 36, 0, 22)], 'Sand': [(30, 48, 18, 30), (46, 65, 13, 35), (46, 230, 15, 35)]},
    # The first piece has the pit. The others end below the way along the top.
    PARTS={'Sand': [(0, 54), (32, 104), (80, 176), (152, 230)]},
    ROWS={'Sand': [35, 16, 16, 16]},
    STRIPS={'Mimi': (14,), 'Sand': (22, 44, 80, 104, 152, 176, 208)},
    LATER={**{at: 'flag 341' for at in (('Curly', 95), ('Curly', 99), ('Pens1', 95), ('Pens1', 98))}, ('Pens1', 650): 'in the rock'},
    # Nobody walks about in the village, nor in the ceiling. There is a second place to save behind Curly's wall, which the original has no way to either.
    UNREACHABLE={('Mimi', 109, 0), ('Mimi', 302, 0), ('Mimi', 500, 37), ('Sand', 105, 16), ('Curly', 0, 0)},
    SAYS_MORE={}, NOT_YET={},
    # Whoever came here has given the computer its first two words, and Omega's scene has no short form.
    INSTEAD={('Sand', 200): ('Sand', 202), ('Mimi', 422): ('Mimi', 420), ('Pens1', 626): ('Pens1', 625)},
    ONCE={'Pens1': [626, 620]}, BEFORE_THAT=('Mimi', 'Pens1'),
    TILES_BACK={('Sand', 200): 1, ('Sand', 210): 2},
    # Its view is almost twice as high as ours, and wider. In Arthur's House it goes to Sue just before she comes, then all who speak are in it.
    VIEW={('Sand', 200): [(('cmd', 'FON', [201, 16]), None)],
          ('Curly', 400): [(('cmd', 'FL-', [565]), None), (('cmd', 'FAO', [4]), ('cmd', 'FL-', [565]))],
          ('Sand', 320): [(('cmd', 'ANP', [310, 1, 2]), ('cmd', 'FON', [310, 16]), 2), (('cmd', 'DNP', [310]), ('cmd', 'FOM', []))],
          ('Pens1', 620): [(('cmd', 'ANP', [102, 0, 2]), ('cmd', 'FON', [625, 16]), 2), (('cmd', 'CNP', [301, 112, 2]), ('cmd', 'FOM', []))],
          ('Pens1', 626): [(('cmd', 'ANP', [625, 0, 2]), ('cmd', 'FON', [625, 16])), (('cmd', 'FL+', [158]), ('cmd', 'FOM', []))]},
    NOBODY={('Pens1', 500)},                      # the teleporter: ours does not blink
    ON_HIM={136},                                 # Jenka's puppy, see DrawPlayer
    OUT_OF_ROCK={('Pens1', 6, 7, 621): (-1, 1)},   # Booster comes out of the teleporter, and that is left of Kazuma
    OWN={('Pens1', 102): 'No time for this now.', ('Pens1', 200): [('cmd', 'FLJ', [158, 204]), ('cmd', 'EVE', [202])], **LEAVES, **MEETING, **TWICE}, PIECES=PIECES,
    WITHOUT={'AM+', 'BSL', 'NCJ', 'MNP', 'DNA', 'water'},
    TEXTS={**grasstown.B.TEXTS, 'ChapterText': 'Chapter 4, part A', 'BossText': 'Omega', 'CurlyText': 'Curly'},
    # What King does with 8 is walking, Curly sits (6 is 5 gone on), and Booster comes out of nothing.
    ACTS={('Pens1', 624, 8): 3, ('Pens1', 621, 30): 7, ('Curly', 400, 6): 5},
    BOSS=210, BOSS_ACTS={20: 1},                 # what BOA tells it: come out
    INVENTED={1100: dict(box=(16, 0, 16, 40), view=(40, 16, 40, 16), bits=0x20, life=200, damage=0, exp=1, hit=72, dies=52),
              1101: dict(box=(20, 36, 20, 16), view=(40, 16, 40, 16), bits=0x01, life=1, damage=0, exp=0, hit=0, dies=0),
              1102: dict(box=(0, 0, 0, 0), view=(40, 16, 40, 16), bits=0, life=1, damage=0, exp=0, hit=0, dies=0)},
    DOUBLED={1100, 1101, 1102},
    ROUTINES={44: 'ActPolish', 45: 'ActBaby', **{who: 'ActPerson' for who in (42, 55, 61, 113, 117)}, 118: 'ActCurly', 122: 'ActColon', 123: 'ActBullet', 47: 'ActSandcroc', 48: 'ActBalls', 56: 'ActBeetle', 67: 'ActMisery', 74: 'ActNothing', 114: 'ActPress', 124: 'ActStone', 130: 'ActPuppy', 125: 'ActHidden', 86: 'ActHeart', 1100: 'ActOmega', 1101: 'ActMachine'}, MADE={1, 4, 45, 48, 86, 87, 123}, EVERYWHERE=set(), LOOKS_LIKE={},
    POSES={42: 2, 113: 2},                       # nobody knocks Sue about here, and Booster looks as he should
    # Of Curly's life a byte holds only half: each shot counts half. A Colon is only knocked over.
    # A Polish bursts at 100 of its 120. It leaves four small ones and not ten, each worth 5 and not 2. The hidden things go at less than 990 of 1,000.
    LIVES={44: 20, 118: 160, 122: 200, 125: 11}, TARGETS={122}, HARM={211: 10}, WORTH={45: 5},
    RAISED={47: 8},                              # a Sandcroc's picture reaches 12 of our lines up. The program can do 8
)

# He has met Curly and beaten Omega, the stones lie in the wall, and what he saw on the way there is over. Curly's offer, the capsule on top and the
# puppy behind her wall anybody can have passed by. The meeting's second half he may have heard or not.
HAS_FLAGS_B = [*(flag for flag in HAS_FLAGS if flag != 154), 156, 158, 272, 273, 281, 560, 'skip7', 'slot3']
B = SimpleNamespace(
    CHAPTER=7, BEFORE=corridor, TAPE='CAVE4B', EVENTS=EVENTS_B, FLAGS=FLAGS, KEPT=KEPT,
    ARRIVALS={('Curly', 90)},
    PROGRAM_TEXT={'ArmsItem': A.PROGRAM_TEXT['ArmsItem'], 'StageSelect': [1000]}, ITEMS=A.ITEMS, LISTED=A.LISTED, MAP_KEY=A.MAP_KEY,
    STARTS=('Head', 'arrive'),                   # in the hole, falling
    NO_RECORD='No game of part A found. You begin with 3 life and the Polar Star.',
    HAS=(3, 3, 1, 0), HAS_FLAGS=HAS_FLAGS_B, ALWAYS={*HAS_FLAGS_B}, GONE={154, 157, 444, 561, 565}, NEVER_ASKED={444},
    EXIT=None, THE_END='Next comes the tape CAVE4C. Press Z.',
    ADDED={}, FACES={0: '', 5: 'Balrog', 13: 'Jenka', 14: 'Balrog', 19: 'Curly', 20: 'Curly', 25: 'Curly'},
    # Of the way along the top only what leads to Curly's door. The pit is shut, and beyond the hole there is a wall. The way inside that, from
    # the stars in the shaft to the chest with a puppy, is open.
    CUT={'Sand': (236, 50)}, ROCK={'Sand': [(0, 30, 13, 50), (30, 43, 29, 50), (56, 234, 0, 12), (66, 234, 12, 17)]},
    # The shaft is as high as the zone, the pieces of the way below have only their own rows. All count them from the top of the zone.
    PARTS={'Sand': [(0, 54), (36, 76), (58, 112), (94, 158), (140, 206), (164, 236)]}, ROWS={'Sand': [32, 50, 50, 50, 50, 50]}, LOWS={'Sand': [0, 0, 12, 20, 20, 22]},
    STRIPS={'Sand': (12, 28, 36, 44, 54, 58, 66, 76, 84, 94, 102, 112, 128, 140, 150, 158, 164, 174, 188, 200, 206, 220)},
    LATER={**{at: 'flag 341' for at in (('Curly', 95), ('Curly', 99), ('CurlyS', 99))}, ('Sand', 232): 'the key', ('Sand', 233): 'the machines behind the door',
           **{('Jenka1', n): 'the fifth dog' for n in (214, 223, 224, 314)}, ('Curly', 102): 'her fight'},
    UNREACHABLE={('Sand', 220, 46), ('Curly', 0, 0), ('Curly', 300, 46), ('Curly', 400, 0), ('Jenka1', 304, 130), ('Sand', 204, 138), ('Sand', 205, 138)}, HEARS={126}, SAYS_MORE={}, INSTEAD={},
    # With four at home and the last on his back he does not come in here any more, and the storehouse stays shut.
    NOT_YET={('Jenka1', 200): {594}, ('Jenka1', 201): {593, 594}, ('Sand', 230): {278, 620}}, NOBODY={('Jenka1', 401)}, ON_HIM={136}, OUT_OF_ROCK={}, TILES_BACK={}, VIEW={},
    ACTS={('Jenka1', 300, 100): 10, ('Jenka1', 300, 120): 12},          # the first puppy barks at Balrog, and then is quiet
    # Jenka's house has changed once four are home and he brings the last: that is part C's. So he is asked at the door.
    OWN={('Sand', 103): [('cmd', 'FLJ', [280, 105]), ('cmd', 'PRI', []), ('cmd', 'SOU', [11]), ('cmd', 'DNP', [103]), ('cmd', 'FAO', [4]), ('cmd', 'TRA', [33, 94, 12, 10])],
         ('Sand', 105): [('cmd', 'PRI', []), ('cmd', 'MSG', []), ('text', 'The last puppy. Go in? You cannot come back.'), ('cmd', 'YNJ', [0]), ('cmd', 'CLO', []),
                         ('cmd', 'SOU', [11]), ('cmd', 'FAO', [4]), ('cmd', 'EVE', ['next'])]},
    WITHOUT={'AM+', 'BSL', 'NCJ', 'MNP', 'DNA', 'water'},
    TEXTS={**{name: text for name, text in A.TEXTS.items() if name not in ('BossText', 'CurlyText')}, 'ChapterText': 'Chapter 4, part B'},
    ROUTINES={16: 'ActFalls', 17: 'ActFalls', 49: 'ActSkull', 50: 'ActBone', 51: 'ActRider', 54: 'ActStep', 57: 'ActCrow', 134: 'ActArmadillo', 135: 'ActSkeleton', 47: 'ActSandcroc', 9: 'ActArrives', 12: 'ActBalrog',
              **{who: 'ActPerson' for who in (117, 120, 121, 131)}, 126: 'ActRuns', 130: 'ActPuppy', 132: 'ActBarks', 133: 'ActJenka', 99: 'ActWind',
              **{kind: A.ROUTINES[kind] for kind in (15, 86) if kind in A.ROUTINES}},
    MADE={1, 4, 50, 86, 87}, EVERYWHERE={44, 56, 124}, LOOKS_LIKE={}, SAME={9: 12}, LIVES={}, HARM={}, RAISED={47: 8, 135: 8}, INVENTED={}, DOUBLED=set(), POSES={},
)

# All five dogs are found, four at home and the last on his back, and she waits.
HAS_FLAGS_C = [*HAS_FLAGS_B, 274, 275, 276, 279, 280, 580, 590, 591, 592, 593, 610, 'item14']
C = SimpleNamespace(
    CHAPTER=8, BEFORE=corridor, TAPE='CAVE4C', EVENTS=EVENTS_C, FLAGS=FLAGS, KEPT=KEPT,
    ARRIVALS={('Jenka2', 94)},
    PROGRAM_TEXT={'ArmsItem': [*A.PROGRAM_TEXT['ArmsItem'], 5015], 'StageSelect': [1000]}, ITEMS={**A.ITEMS, 15: 5015}, LISTED=[2, 14, 15, 35, 37, 9, 7, 8, 10], MAP_KEY=A.MAP_KEY,
    STARTS=('Jenka2', 94),
    NO_RECORD='No game of part B found. You begin with 3 life and the Polar Star.',
    HAS=(3, 3, 1, 0), HAS_FLAGS=HAS_FLAGS_C, ALWAYS={*HAS_FLAGS_C} - {274, 'item14'}, GONE=B.GONE - {565}, NEVER_ASKED={444},
    EXIT=('SandE', 600), THE_END='End of chapter 4.',
    ADDED={}, FACES={0: '', 5: 'Balrog', 6: 'Toroko', 7: 'King', 8: 'Toroko', 11: 'Toroko', 13: 'Jenka', 14: 'Balrog', 15: 'Misery', 16: 'Misery', 21: 'Doctor'},
    # Outside he only sees what lies before the door. The shaft ends where Curly's house and the hole under the Sunstones were. Nobody is there any more, nor in the Deserted House.
    CUT={'Sand': (236, 50)}, ROCK={'Sand': [(0, 30, 0, 50), (30, 43, 29, 50), (30, 234, 0, 12), (66, 234, 12, 17)]},
    PARTS={'Sand': [(30, 76), (58, 112), (94, 158), (140, 206), (164, 236)], 'SandE': [(26, 46)]}, ROWS={'Sand': [50, 50, 50, 50, 50], 'SandE': [20]},
    LOWS={'Sand': [12, 12, 20, 20, 22]},
    STRIPS={'Sand': (36, 44, 54, 58, 66, 76, 84, 94, 102, 112, 128, 140, 150, 158, 164, 174, 188, 200, 206, 220)},
    LATER={('Sand', 231): 'nobody sees the door open', ('Gard', 102): 'the way back in: the chapter is over by then', ('Jenka2', 231): 'chapter 5 comes back here',
           **{('Sand', n): 'the dogs are all found' for n in (340, 401, 402, 411, 412)}},
    # A dog stands before the Deserted House in the original for ever, and goes in when he comes. It is one of the five.
    UNREACHABLE={('Sand', 411, 132), ('Sand', 411, 46), ('Sand', 204, 138), ('Sand', 205, 138)}, HEARS=set(), SAYS_MORE={}, INSTEAD={}, NOT_YET={}, NOBODY={('Jenka2', 401)}, ON_HIM={136}, OUT_OF_ROCK={}, TILES_BACK={}, 
    # King gets up looking to the right: his 20 is any way but the left.
    VIEW={('Gard', 502): [(('cmd', 'ANP', [505, 0, 20]), ('cmd', 'ANP', [505, 0, 2])), (('cmd', 'ANP', [505, 0, 20]), None)]},
    # What they do has other numbers here: see Roles in game/toroko.inc.
    ACTS={('Gard', 503, 6): 2, ('Gard', 503, 10): 3, ('Gard', 503, 100): 12, ('Gard', 503, 140): 18,
          ('Gard', 504, 60): 18, ('Gard', 504, 50): 19,
          ('Gard', 505, 10): 1, ('Gard', 505, 60): 5, ('Gard', 505, 30): 6, ('Gard', 505, 40): 9,
          ('Gard', 502, 30): 11, ('Gard', 502, 20): 14, ('Gard', 501, 10): 0, ('Gard', 501, 20): 12, ('Gard', 501, 30): 8,
          ('SandE', 603, 2): 21, ('SandE', 603, 10): 22, ('SandE', 603, 20): 23, ('SandE', 602, 30): 27, ('SandE', 602, 70): 8,
          ('SandE', 601, 13): 25, ('SandE', 601, 30): 11},
    # The original's 500 has a second form for whoever has heard the talk before, which only shows the text faster.
    # Whoever goes out through this door does not come back: Misery sees to that.
    OWN={('Sand', 104): 'It is locked.', ('Gard', 100): [('cmd', 'PRI', []), ('cmd', 'FLJ', [621, 101]), ('cmd', 'FL+', [624]), ('cmd', 'FAO', [4]), ('cmd', 'TRA', [37, 600, 33, 14])],
         ('Gard', 500): [('cmd', 'KEY', []), ('cmd', 'EVE', [502])]},
    WITHOUT={'BSL', 'NXT', 'NCJ', 'MNP', 'TAM', 'CMP', 'MOV', 'water'},
    TEXTS={**A.TEXTS, 'ChapterText': 'Chapter 4, part C', 'BossText': 'Toroko', 'DrinkText': '  Drink the Life Pot'}, DRINKS=6015,
    ROUTINES={**{kind: B.ROUTINES[kind] for kind in (16, 17, 49, 50, 51, 54, 57, 86, 134, 135, 47, 12, 130, 133) if kind in B.ROUTINES},
              9: 'ActArrives', 143: 'ActPerson', 60: 'ActPlays', 82: 'ActPlays', 139: 'ActPlays', 67: 'ActAppears', 150: 'ActPlays', 144: 'ActCalled', 61: 'ActKing', 145: 'ActSword',
              146: 'ActLightning', 140: 'ActFrenzied', 141: 'ActBlock', 142: 'ActFlower'},
    MADE={1, 4, 50, 86, 87, 141, 142, 145, 146}, EVERYWHERE={44, 56, 124}, LOOKS_LIKE={82: (67, 1), 144: (60, 0)}, SAME={9: 12}, LIVES={140: 250}, TARGETS={140}, HARM={142: 1}, RAISED={47: 8, 135: 8}, INVENTED={}, DOUBLED=set(), POSES={},
)
