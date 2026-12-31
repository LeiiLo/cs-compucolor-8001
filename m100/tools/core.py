"""Which original events chapter 6, the Core and the Waterway, keeps, in its two parts. See tools/opening.py.

    python3 tools/opening.py GAME_DIR 12     checks part A

Holds event numbers only, no game text. In the source the parts are chapters 12 and 13.
"""
from types import SimpleNamespace

import coreart
import labyrinth

EVENTS_A = {
    'Drain': [90, 91, 92, 93, 94, 95, 100, 101, 110, 120, 121, 150, 903],
    'Almond': [90, 92, 97, 98, 100, 101, 200, 201, 202, 203, 204, 210, 211, 212, 240, 241, 255,
               300, 301, 302, 304, 305, 306, 307, 340, 350, 351, 360, 361, 901, 902, 903, 450, 451, 452, 1000, 1100, 1101, 1110],
    'Head': [0, 16, 40, 41, 48, 49],
}

# Of chapter 5's list those that somebody asks for from here on, and what he can carry. Not kept: items 4 and 7, 103, 106, 640 to 783:
# whatever of theirs is asked for later is set again here. 766 is for his Super Missiles.
GONE = {'item4', 'item7', 103, 106, 640, 641, 642, 680, 681, *range(700, 706), 710, 711, 720, 721, 740, 741, *range(760, 766), *range(780, 784)}
KEPT = [flag for flag in [*labyrinth.KEPT, *labyrinth.FLAGS] if flag not in GONE]
# The flags of both parts. New ones go to the end only.
FLAGS = [800, 801, *range(820, 833), *range(835, 840), 851, 159, 160, 340, 341, 372, 411, 1042, *range(1440, 1446), 4000,
         *(f'item{n}' for n in (21, 30, 36)), 'skip6']
# What the shortest way through chapter 5 leaves.
HAS_FLAGS = [flag for flag in KEPT if flag in set(labyrinth.C.HAS_FLAGS)]

# Through the open grating he drops into the water, and is asked.
LEAVES = {
    ('Drain', 100): [('cmd', 'EVE', [101])],                       # the nest is on another tape
    ('Drain', 121): [('cmd', 'KEY', []), ('cmd', 'MSG', []), ('text', 'Go on? You cannot come back.'), ('cmd', 'YNJ', [903]), ('cmd', 'CLO', []), ('cmd', 'FAO', [3]), ('cmd', 'EVE', ['next'])],
    # The great shutter falls behind him for good: there he hears it while he can still go back.
    ('Almond', 360): [('cmd', 'FLJ', [830, 902]), ('cmd', 'END', [])],
    ('Almond', 902): [('cmd', 'FLJ', [836, 361]), ('cmd', 'ITJ', [30, 901]), ('cmd', 'EVE', [361])],
    ('Almond', 901): [('cmd', 'KEY', []), ('cmd', 'MSG', []), ('text', 'Something is left behind. Go on?'), ('cmd', 'YNJ', [903]), ('cmd', 'CLO', []), ('cmd', 'EVE', [361])],
    ('Almond', 903): [('cmd', 'CLO', []), ('cmd', 'FAO', [4]), ('cmd', 'TRA', [47, 90, 37, 16])],
    ('Drain', 903): [('cmd', 'CLO', []), ('cmd', 'END', [])],
}
# What the original puts behind the great shutter. Ours makes its own rock, see game/base.inc.
OUTWARD = {tile: [('cmd', 'CMP', [40, y, tile]) for y in (15, 16)] for tile in (30, 47)}
A = SimpleNamespace(**{
    **{name: value for name, value in vars(labyrinth.C).items() if name not in ('LOWS', 'ROWS')}, **dict(
        CHAPTER=12, BEFORE=labyrinth.C, TAPE='CAVE6A', EVENTS=EVENTS_A, FLAGS=FLAGS, KEPT=KEPT,
        PROGRAM_TEXT={'ArmsItem': [5002, 5015, 5017, 5018, 5019, 5020, 5021, 5030, 5035, 5037], 'StageSelect': [1000]},
        ITEMS={n: 5000 + n for n in (2, 15, 17, 18, 19, 20, 21, 30, 35, 37)}, LISTED=[2, 30, 37, 17, 18, 21, 19, 15, 35, 20],
        # Without these words, or all that he can have would not fit into the pause's five lines.
        SHORT={18: ' v0.8', 21: "Curly's ", 35: "Curly's ", 37: "Chako's "},
        STARTS=('Drain', 150), NO_RECORD='No game of chapter 5 found. You begin with 3 life, the Polar Star and the Fireball.', HAS_FLAGS=HAS_FLAGS,
        EXIT=None, THE_END='Next comes the tape CAVE6B. Press Z.',
        CUT={'Almond': (78, 28)}, PARTS={}, ROCK={}, FROM={}, STRIPS={'Almond': (26, 52)}, ARRIVALS={('Almond', 92), ('Almond', 97), ('Almond', 98)}, OPENED=False, HURTING=False,
        LATER={}, BURIED=set(), UNREACHABLE=set(), NEVER_ASKED={783, 1643}, NOT_YET={}, # Her two guns and the bubble around her are no things of their own here.
        VIEW={('Almond', 1000): [*((command, None) for command in (('cmd', 'DNA', [181]), ('cmd', 'DNA', [182]), ('cmd', 'CNP', [400, 82, 2]), *OUTWARD[47])),
                                 # Act 2 is only standing there, but one who has it falls however far he is.
                                 (('cmd', 'CNP', [450, 117, 4]), ('cmd', 'ANP', [450, 2, 4]), -1)],
              # The lift is rock again where it now is, and whoever drowns after the fight is not dead.
              ('Almond', 452): [*((command, None) for command in OUTWARD[30]), (('cmd', 'CNP', [258, 184, 0]), ('cmd', 'ANP', [257, 0, 0])), (('cmd', 'CNP', [450, 180, 2]), None)], ('Head', 41): [(('cmd', 'KEY', []), ('cmd', 'FLJ', [4000, ('Almond', 1100)]))],
               ('Almond', 1110): [(('cmd', 'DNA', [183]), None)]}, NOBODY={('Almond', 500)}, ACTS={}, OWN={**LEAVES},
        FACES={0: '', 16: 'Misery', 19: 'Curly', 20: 'Curly', 21: 'Doctor', 24: 'Robot', 25: 'Curly', 26: 'Misery'},
        # The Core, or rather its mouth, which alone can be hurt; then what of it only stops shots; then the small ones. See game/core.inc.
        ADDED={'Almond': [(75, 14, 0, 1000, 1300, 0x4200), *((75, 14, 0, 0, 1302, 0x4000),) * 3, *((77, 14, 0, 0, 1301, 0x4000),) * 5]},
        # What is behind a shutter that is shut and one that is open, and where they and the lift are. See game/base.inc.
        SHUTTERS={'SHUT': ('Almond', 40, 15, 30), 'OPEN': ('Almond', 10, 16)},
        CHANGED={'Almond': [(x, y, tile) for x, y in [(7, 18), (7, 21), (10, 16), (10, 17), *((x, y) for x in (18, 26, 30, 39, 40) for y in (15, 16))] for tile in (29, 30)]},
        BOSS=1000, BOSS_ACTS={0: 0, 200: 1, 500: 2, 600: 3}, MONSTER=coreart.PARTS,
        INVENTED={1300: dict(box=(20, 20, 20, 20), view=(8, 8, 8, 8), bits=0x20, life=163, damage=0, exp=0, hit=114, dies=52),
                  1301: dict(box=(24, 16, 24, 16), view=(8, 8, 8, 8), bits=0x20, life=250, damage=0, exp=0, hit=54, dies=0),
                  1302: dict(box=(40, 16, 40, 16), view=(8, 8, 8, 8), bits=0x04, life=0, damage=0, exp=0, hit=0, dies=0)},
        ROUTINES={**labyrinth.C.ROUTINES, 1300: 'ActCore', 1301: 'ActMini', 1302: 'ActCoreWall', 178: 'ActSpark', 179: 'ActWisp', 218: 'ActCoreBall',
                  184: 'ActShutter', 185: 'ActShutter', 186: 'ActLift', 190: 'ActRobot', 191: 'ActWater', 117: 'ActPerson', 16: 'ActPerson', 139: 'ActDoctor', 259: 'ActOnRope'},
        MADE={180, 1, 4, 61, 86, 87, 178, 179, 218}, SAME={}, LIVES={}, HARM={}, MOVES={16, 152, 184, 185, 186, 190, 195}, POSED={}, WITHOUT={'AM+', 'BSL', 'NCJ', 'TAM', 'DNA'},
        TEXTS={**{name: text for name, text in labyrinth.C.TEXTS.items()}, 'ChapterText': 'Chapter 6, part A', 'BossText': 'Core'},
    )})

EVENTS_B = {
    'River': [90, 93, 94, 100, 110, 120, 220, 221],
    'Pixel': [90, 94, 95, 100, 200, 201, 202, 203, 220, 221, 222, 223, 250, 251, 252, 253, 254, 255, 256, 257],
    'Stream': [90, 92, 1000, 1001, 1002, 1003, 1010, 1011, 1012],
    'Head': [0, 16, 19, 40, 41, 48, 49],
}
# What the shortest way through part A leaves: tests/core-a/without.txt with the Booster, and nobody saved.
HAS_FLAGS_B = [*HAS_FLAGS, 800, 801, *range(820, 830), 831, 832, 4000, 'item21']
# The door up to the Core stays shut. The river throws him out, and that is the end of this chapter.
LEAVES_B = {
    ('River', 100): [('cmd', 'END', [])],
    ('Stream', 1010): [('cmd', 'NCJ', [336, 1011]), ('cmd', 'EVE', [1012])],
    ('Stream', 1011): [('cmd', 'IT+', [36]), ('cmd', 'EVE', [1012])],
    ('Stream', 1012): [('cmd', 'END', [])],
}
WATERWAY = [(0, 72), (52, 104), (84, 130), (110, 160)]             # 20 columns twice, for he sees 28 pixels ahead of him in a current
B = SimpleNamespace(**{
    **vars(A), **dict(
        CHAPTER=13, BEFORE=A, TAPE='CAVE6B', EVENTS=EVENTS_B, LAST_ROOM='Stream',        # not number 0, which any program finds before there is a room
        PROGRAM_TEXT={'ArmsItem': [5002, 5015, 5017, 5018, 5019, 5020, 5021, 5030, 5035, 5036, 5037], 'StageSelect': [1000]},
        ITEMS={n: 5000 + n for n in (2, 15, 17, 18, 19, 20, 21, 30, 35, 36, 37)}, LIVES={125: 11}, LISTED=A.LISTED,               # the medal comes when he can pause no more
        STARTS=('River', 93), NO_RECORD='No game of part A found. You begin with 3 life, the Polar Star and the Fireball.', HAS_FLAGS=HAS_FLAGS_B, EARLIER=FLAGS,
        EXIT=('Stream', 1012), THE_END='End of chapter 6.',
        BOSS=1000, BOSS_ACTS={100: 0, 1000: 2}, LATER={('River', 111): 'nobody comes here again after the Artery'},
        CUT={'River': (160, 44), 'Stream': (50, 16)}, FROM={'Stream': 12}, PARTS={'River': WATERWAY}, ROWS={'River': [44] * 4}, LOWS={'River': [0] * 4}, STRIPS={'River': (18, 36, 52, 62, 72, 84, 94, 104, 110, 120, 130, 146)},
        ARRIVALS={('River', 94), ('Pixel', 94), ('Pixel', 95), ('Stream', 92)}, HURTING=True, ALIKE={'River': 186},
        # Whoever dies in the Artery goes on from the cabin.
        VIEW={('River', 110): [(('cmd', 'FLJ', [850, 111]), None), (('cmd', 'FL+', [850]), None)]},
        HARM={197: 3}, NOBODY=set(), ON_HIM={196, 219}, OWN={**LEAVES_B}, ADDED={'Stream': [(14, 8, 0, 1000, 1400, 0x5200)]}, SHUTTERS={}, CHANGED={}, NEVER_ASKED={783, 850, 1643},
        FACES={0: '', 19: 'Curly', 20: 'Curly', 25: 'Curly'},
        MADE={1, 4, 61, 86, 87, 197, 198, 271}, MOVES=set(), WITHOUT={'AM+', 'BSL', 'TAM', 'DNA', 'MNP', 'NXT', 'air'},
        INVENTED={1400: dict(box=(16, 10, 16, 10), view=(40, 12, 24, 12), bits=0x20, life=100, damage=10, exp=0, hit=54, dies=52)},
        ROUTINES={**labyrinth.C.ROUTINES, 1400: 'ActIron', 336: 'ActUnhurt', 197: 'ActFish', 198: 'ActBeam', 271: 'ActDrifts', 272: 'ActLetsGo', 28: 'ActCritter', 31: 'ActHangs', 95: 'ActJelly', 125: 'ActHidden', 165: 'ActInBed', 259: 'ActOnRope'},
        TEXTS={**A.TEXTS, 'ChapterText': 'Chapter 6, part B', 'BossText': 'Ironhead'},
    )})
