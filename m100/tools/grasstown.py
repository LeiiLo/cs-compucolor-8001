"""Which original events chapter 3, Grasstown, keeps, in its three parts. See tools/opening.py.

    python3 tools/opening.py GAME_DIR 3      checks part A

Holds event numbers only, no game text. In the source the parts are chapters 3, 4 and 5.
"""
from types import SimpleNamespace

import corridor

HEAD = [0, 1, 16, 17, 18, 40, 41, 48, 49]
EVENTS_A = {
    'Pens1': [94, 99, 102, 103, 200, 201, 202, 210, 500, 600, 601, 6002],
    'Mimi': [94, 100, 103, 104, 107, 108, 109, 110, 200, 201, 311, 312, 400, 500, 501, 502, 503, 504, 505, 600, 601, 602, 610, 611],
    'MiBox': [94, 100],
    'Comu': [94, 100, 300],                      # King and Jack are at the cage and in Arthur's House
    'Weed': [94, 98, 99, 100, 101, 102, 103, 121, 200, 201, 202, 203, 204, 207, 305, 500, 501, 502, 503, 900, 901],
    'Santa': [94, 100, 120, 300, 301, 302, 500, 503, 505],
    'Chako': [94, 100, 200, 201, 202, 210, 211, 300, 301, 302, 303],
    'Head': [*HEAD[:1], *HEAD[2:], 19],           # no empty chests here
}
EVENTS_B = {
    'Weed': [94, 104, 105, 106, 107, 108, 109, 110, 111, 113, 123, 205, 206, 220, *range(230, 238), 239, 240, 302, 450],
    'Malco': [94, 95, 100, 101, 200, 202, 203, 204, 300, 301, 302, 303, 304, 305],
    'WeedB': [94, 100, 200, 201, 202, 203, 300, 302],
    'WeedS': [94, 100],
    'WeedD': [94, 100, 304],
    'Frog': [94, 100, 101, 200, 900, 901, 1000],
    'Head': [*(event for event in HEAD if event != 41), 30, 31],      # nobody drowns where there is no water
}
EVENTS_C = {
    'Weed': [94, 99, 100, 101, 102, 103, 104, 107, 108, 109, 113, 121, 123, 200, 201, 202, 203, 204, 205, 207, 220, 230, 250, 302, 305,
             450, 500, 501, 502, 503, 600],
    'Santa': [94, 100, 120, 300, 301, 302, 500, 504, 505],
    'Chako': [94, 100, 200, 201, 202, 210, 211, 300, 301, 302, 303],
    'Malco': [94, 100, 200, 303, 305, 311, 312, 313],
    'WeedS': [94, 100],
    'Shelt': [100, 102, 200, 210, 220, 303],
    'Head': [*HEAD, 19, 30, 31],
}
# One list for all three parts, after the flags of chapters 1 and 2, so that a record of one means the same
# in the next. New ones go to the end only.
FLAGS = [210, 211, 212, 213, 214, 215, 216, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 240, 241, 242, 261, 263, 325,
         480, 481, 482, 483, 484, 485, 486, 500, 501, 520, 521, 522, 523, 525, 540, 550,
         'item3', 'item8', 'item9', 'item10', 'item11', 'item12', 'item13', 'item37', 'slot2']
# Asked for in this chapter, but set only later, or never: the Bubbler, 442, is left out.
NEVER = {156, 157, 158, 159, 202, 341, 442, 524, 830}

# What the shortest way through chapter 2 leaves set. The other flags may be set or not, but for those in GONE.
HAS_FLAGS = [*(flag for flag in corridor.HAS_FLAGS if flag not in (440, 443)), 100, 103, 105, 120, 140, 154, 155, 329, 470, 'item7']

# The east is on the next tape. Over the roof of Chaco's house or through her fireplace he comes to a deep gap. Before it he meets
# our own line from top to bottom, which asks him: up to there steps lead back to the roof.
GAP = (128, 14, 0, 900, 46, 0x0100 | 0x1000)            # column, row, flag, event, type, bits: it runs at a touch, and moves up and down
LEAVES = {
    ('Weed', 900): [('cmd', 'PRI', []), ('cmd', 'MSG', []), ('text', 'Go on to the east? You cannot come back until later.'), ('cmd', 'YNJ', [901]),
                    ('cmd', 'CLO', []), ('cmd', 'FAO', [4]), ('cmd', 'EVE', ['next'])],
    ('Weed', 901): [('cmd', 'CLO', []), ('cmd', 'MYB', [2]), ('cmd', 'END', [])],
}
# With the Gum Base he is asked at the door of its room. All of Grasstown is on the next tape again, and 901 is the door as it was.
LEAVES_B = {
    ('Frog', 100): [('cmd', 'PRI', []), ('cmd', 'FLJ', [500, 101]), ('cmd', 'FLJ', [501, 900]), ('cmd', 'EVE', [901])],
    ('Frog', 900): [('cmd', 'MSG', []), ('text', 'The bomb is on the next tape. Go on? You cannot come back.'), ('cmd', 'YNJ', [901]),
                    ('cmd', 'CLO', []), ('cmd', 'FAO', [4]), ('cmd', 'EVE', ['next'])],
}

A = SimpleNamespace(
    CHAPTER=3, BEFORE=corridor, TAPE='CAVE3A', EVENTS=EVENTS_A, FLAGS=FLAGS,
    ARRIVALS={('Pens1', 99), ('Weed', 98), ('Weed', 99)},
    PROGRAM_TEXT={'ArmsItem': [5002, 5003, 5004, 5007, 5008, 5012, 5037], 'StageSelect': [1000, 1002]},
    ITEMS={1: 5001, 2: 5002, 3: 5003, 4: 5004, 7: 5007, 8: 5008, 12: 5012, 37: 5037},
    LISTED=[2, 4, 7, 3, 8, 12, 37], MAP_KEY=': press W',
    STARTS=('Pens1', 99),
    NO_RECORD='No game of chapter 2 found. You begin with 3 life and the Polar Star.',
    HAS=(3, 3, 1, 0), HAS_FLAGS=HAS_FLAGS, ALWAYS={*HAS_FLAGS} - {155}, GONE={321, 326, 371, 440, 443},
    EXIT=None, THE_END='Next comes the tape CAVE3B. Press Z.', ADDED={'Weed': [GAP]},
    FACES={0: '', 1: 'Sue', 3: 'Sue', 7: 'King', 9: 'Jack'},
    # The place of a thing is half tiles in one byte. Part A shows the first 140 columns of 280.
    PARTS={'Weed': [(0, 48), (24, 78), (56, 104), (80, 140)]},
    LATER={
        **{(stage, 99): 'flag 341' for stage in ('Mimi', 'Comu', 'Santa', 'Chako')}, ('Pens1', 95): 'flag 341', ('Pens1', 98): 'flag 341',
        ('Mimi', 313): 'flag 156', ('Mimi', 314): 'flag 120 comes first',
        ('Mimi', 105): 'gone since flag 360', ('Mimi', 301): 'gone since flag 320', ('Mimi', 302): 'over since flag 320', ('Pens1', 650): 'in the rock',
        ('Pens1', 203): 'flag 157',
        ('Pens1', 204): 'flag 158', ('Pens1', 205): 'flag 159', ('Santa', 502): 'no such event, and 241 is set with 240',
        ('Santa', 504): 'flag 484', ('Santa', 506): 'flag 226',
        ('Weed', 130): 'flag 219',
    },
    # Two jellies that begin in rock, and how the original pushes them out: columns and rows.
    OUT_OF_ROCK={('Weed', 77, 14): (0, 1), ('Weed', 112, 15): (-1, 0)},
    CUT={'Mimi': (58, 56)},                      # columns and rows: beyond is nothing but rock, and it is the largest map
    SAYS_MORE={('Santa', 500): corridor.SAYS_MORE['Head', 30]},     # who left out the launcher has not heard it
    # What only a later part sets.
    NOT_YET={('Santa', 500): {226, 240, 484}, ('Weed', 100): {219}},
    INSTEAD={('Mimi', 100): ('Mimi', 102)},
    # The ways out of the village that lead to rooms of chapter 1.
    # And the fire that hides the Bubbler, which this version does without.
    OWN={**{('Mimi', n): 'No time for this now.' for n in (103, 104, 108, 110)}, ('Comu', 300): '*Crackle* *Snap!*', **LEAVES},
    TEXTS={**{name: text for name, text in corridor.TEXTS.items() if name != 'MapKeyText'}, 'ChapterText': 'Chapter 3, part A', 'FireText': 'Fireball, level '}, UNREACHABLE=set(),
    ROUTINES={15: 'ActChest', 61: 'ActNothing', 74: 'ActNothing', 86: 'ActHeart', 24: 'ActCritter', 28: 'ActCritter', 26: 'ActHovers', 31: 'ActHangs',
              40: 'ActPerson', 93: 'ActPerson', 94: 'ActQueen', 95: 'ActJelly', 97: 'ActFan'}, MADE={1, 4, 86, 87}, EVERYWHERE=set(), LOOKS_LIKE={26: (31, 1)}, LIVES={}, HARM={},
)

# He has come this far through the village: Sue has gone, and Arthur's teleporter knows Grasstown.
HAS_FLAGS_B = [*(flag for flag in HAS_FLAGS if flag != 155), 224, 325, 'slot2']
B = SimpleNamespace(
    CHAPTER=4, BEFORE=corridor, TAPE='CAVE3B', EVENTS=EVENTS_B, FLAGS=FLAGS,
    ARRIVALS={('Malco', 94), ('Malco', 95)},
    PROGRAM_TEXT={'ArmsItem': [5002, 5003, 5004, 5007, 5008, 5009, 5010, 5011, 5012, 5037], 'StageSelect': [1000]},
    ITEMS={n: 5000 + n for n in (1, 2, 3, 4, 7, 8, 9, 10, 11, 12, 37)},
    LISTED=[2, 7, 3, 37, 8, 4, 11, 9, 10, 12], MAP_KEY=A.MAP_KEY,                 # so that all he can have fits into the pause's five lines
    STARTS=('Head', 'arrive'),                   # as through a door
    NO_RECORD='No game of part A found. You begin with 3 life and the Polar Star.',
    HAS=(3, 3, 1, 0), HAS_FLAGS=HAS_FLAGS_B, ALWAYS={*HAS_FLAGS_B}, GONE={155, 321, 326, 371, 440, 443},
    EXIT=None, THE_END='Next comes the tape CAVE3C. Press Z.',
    # The frog, its mouth and its head follow one another. They wait in the rock under the room.
    ADDED={'Frog': [(6, 17, 0, 1000, 1000, 0x1000), (6, 17, 0, 1000, 1001, 0x0200), (6, 17, 0, 0, 1002, 0)]},
    INVENTED={1000: dict(box=(24, 16, 24, 16), view=(40, 16, 40, 16), bits=0x04, life=4, damage=5, exp=0, hit=0, dies=0),
              1001: dict(box=(16, 16, 16, 16), view=(0, 0, 0, 0), bits=0x20, life=150, damage=5, exp=0, hit=72, dies=52),
              1002: dict(box=(0, 0, 0, 0), view=(40, 16, 40, 16), bits=0, life=1, damage=0, exp=0, hit=0, dies=0)},
    PACKED={1000, 1002},
    FACES={0: '', 5: 'Balrog', 14: 'Balrog', 15: 'Misery', 23: 'Balrog'},
    STILL_SPEAKS={('Malco', 204): 'Balrog'},     # his other face comes in the middle of a page
    PARTS={'Weed': [(120, 192), (168, 232), (208, 280)]},
    STRIPS={'Weed': (152, 168, 192, 208, 232, 264)},             # where else a strip of the map begins
    # Where he came from is on the tape before.
    WALLED={'Weed': 122},
    NOBODY={('Frog', 1000)},                     # in the original the frog hears only BOA
    BOSS=1000, BOSS_ACTS={20: 1, 10: 2, 100: 3, 130: 4},                 # what BOA tells it: come, stand up, fight, be Balrog again
    LATER={
        ('Head', 32): 'a third launcher', ('Malco', 96): 'flag 830', ('Malco', 315): 'flag 830', ('Malco', 314): 'flag 520', ('Malco', 313): 'flag 486',
        ('Malco', 310): 'the Gum Base, with which he goes on to the next part', ('Weed', 250): 'the bomb',
    },
    # What its program does not know, for want of room. Nothing here asks for it.
    WITHOUT={'water', 'CMP', 'MOV', 'QUA', 'FON', 'FOM', 'MM0', 'NCJ', 'MNP'},
    CUT={}, SAYS_MORE=A.SAYS_MORE | {('Head', 30): corridor.SAYS_MORE['Head', 30]},
    NOT_YET={('Malco', 303): {'item11'}}, INSTEAD={('Frog', 901): ('Frog', 100)},
    OWN=LEAVES_B,
    TEXTS={**A.TEXTS, 'ChapterText': 'Chapter 3, part B', 'BossText': 'Balrog'}, UNREACHABLE=set(),
    ROUTINES={9: 'ActArrives', 11: 'ActFlying', 108: 'ActBall', 12: 'ActBalrog', 36: 'ActShoots', 67: 'ActMisery', **{kind: A.ROUTINES[kind] for kind in (15, 86, 28, 26, 31)},
              **dict.fromkeys((96, 97, 98), 'ActWind'), 35: 'ActMannan', 103: 'ActWave', 104: 'ActFrog', 110: 'ActFrog', 1000: 'ActBalfrog', 1001: 'ActMouth', 1002: 'ActHead', 107: 'ActMalco', 109: 'ActMended', 114: 'ActPress', 115: 'ActRavil'},
    MADE={1, 4, 11, 84, 86, 87, 103, 104, 108, 110}, EVERYWHERE=set(), LOOKS_LIKE={26: (31, 1), 11: (84, 0), 108: (84, 0)}, SAME={9: 36, 12: 36}, LIVES={35: 11}, HARM={},
)

# At the Gum room's door, with the Gum Base: Balrog and the frog are beaten, the fans blow, Kazuma has given both keys, and
# Malco waits for the other two things. Whom he passed by in part A he can still meet.
HAS_FLAGS_C = [*HAS_FLAGS_B, 214, 215, 216, 221, 222, 481, 482, 483, 484, 485, 501, 'item9', 'item10', 'item11']
C = SimpleNamespace(
    CHAPTER=5, BEFORE=corridor, TAPE='CAVE3C', EVENTS=EVENTS_C, FLAGS=FLAGS,
    ARRIVALS={('Shelt', 200), ('Weed', 600)},
    PROGRAM_TEXT={'ArmsItem': [5002, 5003, 5004, 5007, 5008, 5009, 5010, 5011, 5012, 5013, 5037], 'StageSelect': [1000]},
    ITEMS={n: 5000 + n for n in (1, 2, 3, 4, 7, 8, 9, 10, 11, 12, 13, 37)},
    LISTED=[2, 3, 37, 9, 7, 13, 12, 11, 8, 10, 4], MAP_KEY=' (W)',      # so that these fit, with the key and the juice at once
    STARTS=('Head', 'arrive'),
    NO_RECORD='No game of part B found. You begin with 3 life and the Polar Star.',
    HAS=(3, 3, 1, 0), HAS_FLAGS=HAS_FLAGS_C, ALWAYS={*HAS_FLAGS_C} - {'item11'},
    GONE={155, 225, 226, 227, 321, 326, 371, 440, 443, 480, 500},    # the wreck and its smoke lie in the west, and nobody comes there any more
    EXIT=('Weed', 600), THE_END='End of chapter 3.', ADDED={},
    FACES={0: '', 10: 'Kazuma', 18: 'Booster'},
    # As in part B, but divided where 136 blocks and 37 things are the most.
    PARTS={'Weed': [(0, 46), (24, 78), (56, 126), (104, 174), (152, 214), (192, 246), (224, 280)]},
    STRIPS={'Weed': (24, 46, 56, 78, 104, 126, 152, 174, 192, 214, 224, 246)},
    LATER={**{(stage, 99): 'flag 341' for stage in ('Santa', 'Chako')}, ('Weed', 210): 'the wreck', ('Head', 32): 'a third launcher', ('Malco', 300): 'the one in the ground',
           ('Weed', 112): 'the open door of the Shelter: from there the ride begins at once', ('Malco', 203): 'Balrog is beaten'},
    # He who never met Santa gets the Fireball before Santa offers him the charcoal. In the original he would not get it any more.
    ASKS={('Santa', 500): [(241, 504)], ('Santa', 504): [(242, 505)]},
    SAYS_MORE={(stage, n): corridor.SAYS_MORE['Head', 30] for stage, n in (('Head', 30), ('Santa', 500))},
    NOT_YET={('Malco', 100): {480}, ('Shelt', 102): {524}, ('Shelt', 220): {524}},
    # The Shelter's door opens only after all that is said there. And the Power Room's computer has nothing to ask. The first three ask for
    # a flag that is always set by now.
    INSTEAD={('Weed', 104): ('Weed', 106), ('Weed', 205): ('Weed', 206), ('Weed', 230): ('Weed', 237), ('Shelt', 100): ('Shelt', 105), ('Malco', 200): ('Malco', 202)},
    OWN={**{('Weed', n): 'It is locked.' for n in (108, 113)}, ('Weed', 100): 'Not without Kazuma.', ('Weed', 109): 'Nothing left in there.',
         ('Weed', 220): [('cmd', 'ITJ', [13, 250]), ('cmd', 'PRI', []), ('cmd', 'MSG', []), ('text', 'Rusted shut, same as always...'), ('cmd', 'NOD', []), ('cmd', 'END', [])],
         ('Malco', 94): [('cmd', 'MNA', []), ('cmd', 'FAI', [4]), ('cmd', 'END', [])], 
         # Two places that the original gives no event, or an empty one.
         ('Shelt', 210): [('cmd', 'END', [])], ('Shelt', 303): [('cmd', 'END', [])],
         ('Malco', 303): [('cmd', 'FLJ', [486, 313]), ('cmd', 'ITJ', [8, 311]), ('cmd', 'EVE', [305])]},
    # Kazuma and Booster stand (1) without a look at him, and Booster appears (7). He, the disk and the refill come where they land in the original. The bike: both are on it (1), it goes (2).
    ACTS={**{('Shelt', who, 0): 1 for who in (210, 303)}, ('Shelt', 303, 30): 7, **{('Weed', who, 0): 1 for who in (451, 452)}, ('Weed', 450, 10): 1, ('Weed', 450, 20): 2,
          ('Chako', 200, 10): 5, ('Chako', 300, 10): 5},
    # The original shows all of the Shelter, and him not at all while he waits in the rock above. Ours looks at Kazuma until he goes, and is there before it is light.
    VIEW={('Shelt', 200): [(('cmd', 'FAI', [4]), ('cmd', 'FON', [210])), (('cmd', 'FAI', [4]), ('cmd', 'WAI', [20])), (('cmd', 'DNP', [210]), ('cmd', 'FOM', []))]},
    OUT_OF_ROCK={**A.OUT_OF_ROCK, ('Shelt', 16, 9): (-1, 1), ('Shelt', 3, 8): (0, 2), ('Shelt', 4, 8): (0, 2)}, WITHOUT={'CMP', 'BSL', 'DNA', 'NXT'}, CUT={}, UNREACHABLE={('Shelt', 0, 62)},                    # Kazuma at his computer, before the door opens
    TEXTS={**B.TEXTS, 'ChapterText': 'Chapter 3, part C'},
    MOVES={192},                                 # the bike, which only stood there in part B
    ROUTINES={55: 'ActPerson', 113: 'ActPerson', 192: 'ActBike', **A.ROUTINES, **B.ROUTINES}, MADE={1, 4, 84, 86, 87, 103, 104}, EVERYWHERE=set(), LOOKS_LIKE={26: (31, 1)}, LIVES={35: 11}, HARM={},
)
