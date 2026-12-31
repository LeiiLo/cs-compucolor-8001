"""Which original events chapter 5, the Labyrinth, keeps, in its three parts. See tools/opening.py.

    python3 tools/opening.py GAME_DIR 9      checks part A

Holds event numbers only, no game text. In the source the parts are chapters 9, 10 and 11.
"""
from types import SimpleNamespace

import art
import corridor
import sandzone

EVENTS_A = {
    'MazeI': [92, 202, 203, 300, 400, 402, 403, 500, 502, 503],
    'MazeH': [90, 91, 92, 100, 101, 200],
    'MazeW': [91, 92, 94, 100, 102, 103, 104, 105, 106, 120, 900, 901, 902, 903, 904],
    'MazeO': [92, 94, 100, 101, 105, 300, 301, 302, 303, 304, 310, 311, 312, 313, 320, 321, 322, 400],
    'MazeD': [90, 100, 101, 200, 300],
    'MazeA': [94, 100, 200, 210, 220, 230, 240, 310, 400, 401, 402, 403, 410],
    'Head': [0, 1, 16, 19, 40, 41, 48, 49],
}

# The flags of all three parts. Of chapter 4's list those that a later part asks for, and what he can carry. New ones go to the end only.
# Not kept: 157, 158, 561, 565, 590 to 594, 610 and 3000 to 3004, item 14, which are about dogs that are home and scenes that are over; 274 to
# 281, 595, 596, 621 to 623, skip 3 and 7, slot 3: nobody asks for them once he is down here.
KEPT = [*sandzone.KEPT, 156, 243, 262, 270, 271, 272, 273, 560, 562, 563, 564, 580, 581, 620, 624, 'item15', 'item35', 'arms4']
# arms1 is the Snake: it has the Fireball's level and energy, and he has no other of the first two then.
FLAGS = [640, 641, 642, 680, 681, *range(700, 706), 710, 711, 720, 721, 740, 741, *range(760, 767), *range(780, 784), 834,
         *(f'item{n}' for n in (16, 17, 18, 19, 20)), 'arms1']

# What the shortest way through chapter 4 leaves. Its last scene clears 156.
HAS_FLAGS = [flag for flag in KEPT if flag in {*sandzone.HAS_FLAGS_C, 243, 262, 620, 624} - {156}]

# In the hall behind the shaft a line asks him. Whoever has not heard what Curly says after the medicine is sent to her: she is gone later.
LINE = (106, 15, 0, 900, 46, 0x1100)
LEAVES = {
    ('MazeW', 900): [('cmd', 'PRI', []), ('cmd', 'MSG', []), ('cmd', 'FLJ', [760, 902]), ('text', 'The girl in the Camp comes first.'), ('cmd', 'NOD', []),
                     ('cmd', 'EVE', [901])],
    # The Arms Barrier and the Life Capsule are out of reach later.
    ('MazeW', 902): [('cmd', 'FLJ', [705, 903]), ('text', 'Something is left behind.'), ('cmd', 'NOD', []), ('cmd', 'CLR', []), ('cmd', 'EVE', [904])],
    ('MazeW', 903): [('cmd', 'FLJ', [642, 904]), ('text', 'Something is left behind.'), ('cmd', 'NOD', []), ('cmd', 'CLR', []), ('cmd', 'EVE', [904])],
    ('MazeW', 904): [('text', 'Something stirs in the hall. Go on? You cannot come back.'), ('cmd', 'YNJ', [901]), ('cmd', 'CLO', []), ('cmd', 'FAO', [4]),
                     ('cmd', 'EVE', ['next'])],
    ('MazeW', 901): [('cmd', 'CLO', []), ('cmd', 'MYB', [2]), ('cmd', 'END', [])],
}
# The original has these as tiles that hurt: two that stand, and one that comes out of the wall to the right.
SPIKES = [*((x, 18, 0, 1, 211, 0) for x in (97, 100)), (96, 8, 0, 0, 211, 0)]

A = SimpleNamespace(
    CHAPTER=9, BEFORE=corridor, TAPE='CAVE5A', EVENTS=EVENTS_A, FLAGS=FLAGS, KEPT=KEPT,
    ARRIVALS=set(),
    PROGRAM_TEXT={'ArmsItem': [5002, 5015, 5016, 5017, 5019, 5020, 5035, 5037], 'StageSelect': [1000]},
    ITEMS={n: 5000 + n for n in (2, 15, 16, 17, 19, 20, 35, 37)},
    LISTED=[2, 15, 16, 17, 35, 37, 19, 20], MAP_KEY=' (W)',
    STARTS=('MazeI', 400),
    NO_RECORD='No game of chapter 4 found. You begin with 3 life, the Polar Star and the Fireball.',
    HAS=(3, 3, 1, 0), HAS_FLAGS=HAS_FLAGS, ALWAYS=set(), GONE=set(), NEVER_ASKED=set(),
    EXIT=None, THE_END='Next comes the tape CAVE5B. Press Z.',
    ADDED={'MazeW': [LINE, *SPIKES]},
    FACES={0: '', 19: 'Curly', 20: 'Curly', 25: 'Curly'},
    # The hall up to the place where the giant machine waits, behind the shaft.
    CUT={'MazeW': (108, 20)}, ROCK={}, PARTS={}, STRIPS={'MazeI': (10, 20), 'MazeW': (40, 80)},
    LATER={('MazeA', 404): 'the Spur, for whoever still has the Polar Star of the first cave at its best', ('MazeA', 241): 'flag 720', ('MazeA', 311): 'flag 720',
           ('MazeA', 221): 'flag 1020, which nothing sets'},
    # The giant machine is part B's.
    # Of the two chests in the clinic the lower is in the rock, and the floor hides it.
    BURIED={('MazeD', 9, 11)},
    UNREACHABLE={('MazeW', 301, 46)}, HEARS=set(), SAYS_MORE={}, INSTEAD={}, NOT_YET={('MazeA', 220): {1020}, ('MazeA', 240): {720}, ('MazeA', 310): {720}}, NOBODY=set(),
    ON_HIM=set(), OUT_OF_ROCK={('MazeI', 13, 64): (-1, 0)}, TILES_BACK={},
    # Who has the Blade has no Polar Star. Each weapon is asked for in its own way there, and here by a flag.
    VIEW={('MazeA', 400): [(('cmd', 'AMJ', [2, 401]), ('cmd', 'FLJ', ['arms4', 402])), (('cmd', 'AMJ', [2, 401]), None), (('cmd', 'AMJ', [13, 404]), None),
                           (('cmd', 'EVE', [402]), ('cmd', 'EVE', [401])), (('cmd', 'EVE', [402]), None)],
          ('MazeA', 401): [(('cmd', 'AM-', [3]), None)]},
    ACTS={('MazeI', 501, 10): 0},                # he lies there from the first
    OWN={**LEAVES}, PIECES={},
    WITHOUT={'AM+', 'BSL', 'NCJ', 'MNP', 'DNA', 'CMP', 'MOV'},
    TEXTS={**{name: text for name, text in sandzone.C.TEXTS.items() if name != 'BossText'}, 'ChapterText': 'Chapter 5, part A', 'BossText': 'Puu Black'}, DRINKS=6015,
    ROUTINES={147: 'ActFlies', 148: 'ActSpark', 153: 'ActGaudi', 154: 'ActBeaten', 155: 'ActCircles', 156: 'ActSpark',
              149: 'ActBlock', 157: 'ActUpright', 61: 'ActPerson', 15: 'ActChest', 86: 'ActHeart', 150: 'ActPerson',
              160: 'ActPuu', 161: 'ActBubble', 162: 'ActSinks', 165: 'ActInBed', 138: 'ActLeaf'},
    MADE={1, 4, 61, 86, 87, 148, 154, 156, 160, 161, 162}, EVERYWHERE=set(), LOOKS_LIKE={}, SAME={157: 149, 154: 153, 162: 160}, LIVES={153: 15, 154: 1, 155: 15, 160: 150, 162: 1}, HARM={154: 0, 211: 10}, RAISED={}, INVENTED={}, DOUBLED=set(), POSES={61: 1},                   # King himself is the third stroke of his Blade
   
    MOVES={151},               # these are no part of the map here: the switch, and the robots that go away
)

EVENTS_B = {
    'MazeW': [90, 91, 110, 111, 301, 302, 1000],
    'MazeB': [90, 92, 100, 110, 200, 500, 501, 502],
    'MazeS': [90, 92, 95, 100, 101, 110, 111, 200, 201, 300, 301, 302, 303, 310, 320, 321, 322, 500, 501, 502, 600, 903, 904, 905],
    'Head': [0, 1, 16, 17, 18, 40, 48, 49],
}
# What the shortest way through part A leaves.
HAS_FLAGS_B = [*HAS_FLAGS, 640, 641, 681, 700, 702, 703, 704, 711, 760, 'item17']
# Behind the rock is the way down to the monsters' nest, which is on the next tape.
LEAVES_B = {
    ('MazeS', 111): [('cmd', 'PRI', []), ('cmd', 'MSG', []), ('cmd', 'FLJ', [766, 904]), ('cmd', 'EVE', [903])],
    ('MazeS', 903): [('text', 'Something is left behind.'), ('cmd', 'NOD', []), ('cmd', 'CLR', []), ('cmd', 'EVE', [904])],
    ('MazeS', 904): [('text', 'Go on? You cannot come back.'), ('cmd', 'YNJ', [905]), ('cmd', 'CLO', []), ('cmd', 'FAO', [4]), ('cmd', 'EVE', ['next'])],
    ('MazeS', 905): [('cmd', 'CLO', []), ('cmd', 'END', [])],
}
B = SimpleNamespace(**{
    **vars(A), **dict(
        CHAPTER=10, TAPE='CAVE5B', EVENTS=EVENTS_B,
        PROGRAM_TEXT={'ArmsItem': [5002, 5015, 5017, 5018, 5019, 5020, 5035, 5037], 'StageSelect': [1000]},
        ITEMS={n: 5000 + n for n in (2, 17, 15, 18, 37, 19, 35, 20)}, LISTED=[2, 17, 15, 18, 37, 19, 35, 20],
        STARTS=('MazeW', 90), NO_RECORD='No game of part A found. You begin with 3 life, the Polar Star and the Fireball.', HAS_FLAGS=HAS_FLAGS_B,
        THE_END='Next comes the tape CAVE5C. Press Z.',
        # Monster X: his treads, the upper two first, then he, then his eyes, see game/monster.inc. He is there until 680.
        ADDED={'MazeW': [*((x, y, 680, 0, 1201, 0x4000) for y in (9, 15) for x in (124, 132)), (128, 12, 680, 1000, 1200, 0x4200), *((128, 12, 680, 0, 1202, 0x4000),) * 4]},
        BOSS=1000, BOSS_ACTS={1: 0, 10: 1}, MONSTER=True, WALLROWS=6,
        INVENTED={1200: dict(box=(24, 24, 24, 24), view=(8, 8, 8, 8), bits=0x20, life=175, damage=0, exp=0, hit=72, dies=52),
                  1201: dict(box=(28, 8, 28, 16), view=(8, 8, 8, 8), bits=0x04, life=0, damage=0, exp=0, hit=0, dies=0),
                  1202: dict(box=(5, 5, 5, 5), view=(8, 8, 8, 8), bits=0x20, life=60, damage=0, exp=0, hit=71, dies=51)},
        ROUTINES={**A.ROUTINES, 13: 'ActWalls', 16: 'ActChest', 158: 'ActSwims', 159: 'ActWreck', 167: 'ActBooster', 9: 'ActArrives', 117: 'ActPushes', 168: 'ActRock', 169: 'ActFights', 170: 'ActHunts', 1200: 'ActMonster', 1201: 'ActTread', 1202: 'ActEye'},
        MADE={1, 4, 61, 86, 87, 154, 156, 158, 159, 170}, SAME={157: 149, 154: 153, 9: 169, 12: 169}, LIVES={153: 15, 154: 1, 155: 15, 169: 125},
        FACES={0: '', 5: 'Balrog', 14: 'Balrog', 17: 'Booster', 19: 'Curly', 20: 'Curly', 23: 'Balrog', 25: 'Curly'},
        # The hall from behind the line on. The shaft before that is filled up: it is on the other tape.
        FROM={'MazeW': 100}, CUT={}, ROCK={'MazeW': [(100, 105, 0, 20)]}, STRIPS={'MazeW': (140, 170), 'MazeB': (10,), 'MazeS': (10,)},
        LATER={('MazeB', 201): 'flag 744, which part C sets', ('MazeB', 503): 'item 30, which nobody has yet'}, BURIED={('MazeW', x, y) for x in (130, 174) for y in range(11, 16)}, UNREACHABLE={('MazeW', 0, 157)}, NEVER_ASKED={202}, NOT_YET={('MazeB', 200): {744}, ('MazeB', 501): {'item30'}},
        OUT_OF_ROCK={}, VIEW={('MazeW', 1000): [(('cmd', 'FOB', [0, 16]), ('cmd', 'FON', [1000, 16])), (('cmd', 'FOB', [0, 16]), None),
              (('cmd', 'CNP', [300, 0, 0]), ('cmd', 'ANP', [300, 20, 0])), (('cmd', 'CNP', [300, 0, 0]), None)],
              # The place to push from is put aside there. After the first time its event says nothing any more, and the second time it can go.
              # There is no such screen: he wears whatever he has.
              ('MazeB', 501): [(('text', 'Use it on the'), ('text', "It's switched on already.")), (('text', 'Use it on the'), None)],
              ('MazeS', 310): [(('text', ':'), None)],                           # a slip in the original's command, never seen
              ('MazeS', 321): [(('cmd', 'MNP', [320, 0, 0, 0]), None)],
              ('MazeS', 600): [(('cmd', 'MNP', [320, 0, 0, 0]), ('cmd', 'DNP', [320])), (('cmd', 'MNP', [320, 0, 0, 0]), None)]}, ACTS={('MazeS', n, 80): 40 for n in (310, 330)}, OWN={**LEAVES_B},
        POSED={117: art.PUSHES},
        # Its only water is three puddles, a tile deep. Without them there is room for Balrog's fight.
        DRAINED=True, WITHOUT={*A.WITHOUT, 'water'},
        TEXTS={**A.TEXTS, 'ChapterText': 'Chapter 5, part B', 'BossText': 'Monster X', 'BalrogText': 'Balrog'},
    )})

EVENTS_C = {
    'MazeM': [92, 99, 100, 110, 111, 112, 113, 301, 310, 330, 331],
    'MazeA': [100, 200, 210, 220, 230, 240, 241, 301, 310, 311, 400, 401, 402, 403, 410],
    'Head': [0, 16, 40, 41, 48, 49],
}
# What the shortest way through part B leaves: whoever has only the Polar Star does not get up to the rock without the Booster.
HAS_FLAGS_C = [*HAS_FLAGS_B, 680, 740, 741, 761, 762, 764, 765, 781, 'item18']
# At the end of the lowest hall she goes ahead, and he is asked. 780 and 781 say to the dark place that she is with him.
SHUT = [('cmd', 'PRI', []), ('cmd', 'MSG', []), ('text', "It won't open..."), ('cmd', 'NOD', []), ('cmd', 'END', [])]
LEAVES_C = {
    ('MazeM', 100): SHUT,
    # Without the Booster nobody gets back up to the shop's teleporter. In the original he then walks through all that is on the other tapes.
    ('MazeA', 100): [('cmd', 'KEY', []), ('cmd', 'MSG', []), ('text', 'You go the long way round.'), ('cmd', 'NOD', []), ('cmd', 'CLO', []), ('cmd', 'FAO', [4]), ('cmd', 'TRA', [45, 92, 2, 5])],
    ('MazeM', 110): [('cmd', 'PRI', []), ('cmd', 'MSG', []), ('cmd', 'FLJ', [721, 112]), ('text', 'Something is left behind.'), ('cmd', 'NOD', []), ('cmd', 'CLR', []),
                     ('cmd', 'EVE', [112])],
    ('MazeM', 112): [('text', 'Go on? You cannot come back.'), ('cmd', 'YNJ', [113]), ('cmd', 'CLO', []), ('cmd', 'EVE', [111])],
    ('MazeM', 113): [('cmd', 'CLO', []), ('cmd', 'END', [])],
}
NEST = [(0, 46), (24, 72), (50, 98), (76, 134)]
C = SimpleNamespace(**{
    **vars(A), **dict(
        CHAPTER=11, TAPE='CAVE5C', EVENTS=EVENTS_C, ARRIVALS={('MazeM', 92), ('MazeM', 99)}, HURTING=True, OPENED=True,
        PROGRAM_TEXT={'ArmsItem': [5002, 5015, 5017, 5018, 5019, 5020, 5035, 5037], 'StageSelect': [1000]},
        ITEMS=B.ITEMS, LISTED=B.LISTED,
        STARTS=('MazeM', 92), NO_RECORD='No game of part B found. You begin with 3 life, the Polar Star and the Fireball.', HAS_FLAGS=HAS_FLAGS_C,
        EXIT=('MazeM', 111), THE_END='End of chapter 5.',
        ADDED={}, FACES={0: ''}, FROM={}, CUT={'MazeM': (134, 56)}, ROCK={},
        # Four pieces. The last has no lowest hall.
        PARTS={'MazeM': NEST}, ROWS={'MazeM': [56, 56, 56, 40]}, LOWS={'MazeM': [0, 0, 0, 0]}, STRIPS={'MazeM': (10, 24, 36, 46, 50, 60, 72, 76, 88, 98, 110, 118, 126)},
        LATER={('MazeA', 404): 'the Spur, for whoever still has the Polar Star of the first cave at its best', ('MazeA', 221): 'flag 1020, which nothing sets',
               **{('MazeM', n): 'the dark place' for n in (90, 91, 93, 94)}},
        BURIED=set(), UNREACHABLE=set(), NEVER_ASKED={783}, NOT_YET={('MazeA', 220): {1020}}, OUT_OF_ROCK={}, ACTS={}, OWN={**LEAVES_C},
        ROUTINES={**A.ROUTINES, 171: 'ActWhirr', 172: 'ActFlames', 173: 'ActArmoured', 174: 'ActBlades', 175: 'ActEgg', 176: 'ActNest', 177: 'ActBuyobuyo', 180: 'ActFriend',
                  187: 'ActFuzz', 188: 'ActFuzzBall'},
        MADE={1, 4, 61, 86, 87, 148, 154, 156, 172, 174, 177, 188}, SAME={154: 153}, LIVES={153: 15, 154: 1, 173: 15, 175: 11, 176: 61}, HARM={154: 0},
        MOVES=set(), WITHOUT={'AM+', 'BSL', 'NCJ', 'MNP', 'NXT', 'DNA', 'MOV'},
        TEXTS={**{name: text for name, text in A.TEXTS.items() if name != 'BossText'}, 'ChapterText': 'Chapter 5, part C'},
    )})
