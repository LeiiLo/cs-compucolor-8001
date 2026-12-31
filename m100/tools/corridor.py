"""Which original events chapter 2, the Egg Corridor, keeps. See tools/opening.py.

    python3 tools/opening.py GAME_DIR 2      checks it

Holds event numbers only, no game text.
"""
CHAPTER = 2
EVENTS = {
    'Eggs': [94, 95, 99, 100, 101, 102, 103, 105, 106, 107, 108, 109, 110, 111, 200, 400, 401, 500, 503, 600],
    'EggX': [94, 95, 100, 110, 200, 201, 202, 203, 300],
    'Egg6': [94, 100, 200],
    'EggR': [94, 100, 150, 200, 300, *range(501, 517)],
    'EgEnd1': [94, 100],
    'Cthu': [94, 100, 101, 200, 201],
    'Egg1': [94, 100, 200, 201, 202],
    'Pens1': [99, 102, 200, 210, 500, 6001],
    'Pens2': [700, 701, 702, 703],
    'Shelt': [700, 701, 702],
    'Head': [0, 1, 16, 17, 18, 30, 40, 41, 48, 49],
}
# The events from 90 to 99 that do more than show the room.
ARRIVALS = {('Eggs', 94), ('Eggs', 95), ('Eggs', 99), ('EggX', 94), ('Pens1', 99)}
# The program itself asks for the names of items.
PROGRAM_TEXT = {'ArmsItem': [5001, 5002, 5004, 5007], 'StageSelect': [1000, 1001]}
ITEMS = {1: 5001, 2: 5002, 4: 5004, 7: 5007}
LISTED = [2, 4, 7]                               # in the pause, which has room for three
STARTS = 'Eggs', 99
# Without a record of chapter 1: what everyone has by its end, as (life, most life, level and energy
# of the gun), and the flags that the shortest way through it sets.
NO_RECORD = 'No game of chapter 1 found. You begin with 3 life and the Polar Star.'
HAS = 3, 3, 1, 0
HAS_FLAGS = [153, 301, 302, 320, 324, 327, 360, 370, 390, 430, 440, 441, 443, 1640, 1641, 1642, 'item1', 'item4', 'slot1', 'skip5']
EXIT = 'Pens2', 703                              # the event whose TRA ends the chapter
THE_END = 'End of chapter 2. The next one is on the tape CAVE3A.'
FACES = {0: '', 1: 'Sue', 2: 'Sue', 3: 'Sue', 4: 'Sue', 7: 'King', 9: 'Jack', 12: 'Igor'}

# In the original's shelter one sees who writes to Sue.
VOICES = {'Shelt': 'Kazuma'}
# While Sue writes and King comes in he is not there. The original's view shows the whole room,
# ours what is around this place: Sue at one side, the door at the other.
SEEN_FROM = {'Pens2': (12, 8)}

# The place of a thing is half tiles in one byte, so the corridor's 300 columns are three
# stages: these of its columns, up to but not with the last.
PARTS = {'Eggs': [(0, 124), (100, 212), (188, 300)]}
# Rooms that have the map of another, but for a tile or two.
TWINS = {'Pens2': 'Pens1', 'Egg1': 'Egg6'}

LATER = {
    ('Head', 31): 'a second launcher', ('Head', 32): 'a third',
    ('Pens1', 98): 'flag 341', ('Pens1', 103): 'flag 155', ('Pens1', 201): 'flag 154, and by then he is sent to Pens2',
    ('Pens1', 202): 'flag 325', ('Pens1', 203): 'flag 157', ('Pens1', 204): 'flag 158', ('Pens1', 205): 'flag 159',
    ('Pens1', 6011): 'flag 159', ('Pens1', 600): 'flag 154, the same', ('Pens1', 650): 'in the rock',
}
# Flags that are set in this chapter, but never when he comes to these events.
NOT_YET = {('Head', 30): {201}, ('EggX', 200): {120}, ('Pens1', 102): {105}, ('Pens1', 200): {154}}
# The village is closed: the front door answers as the corridor's does.
INSTEAD = {('Pens1', 102): ('Eggs', 110)}
# What the panel says, by the label that the program has for it. A space at the start or the end counts.
TEXTS = {
    'ChapterText': 'Chapter 2', 'ContinueText': '  Continue', 'NewText': '  New game', 'LeaveText': '  Quit',
    'KeysText': 'Arrow: walk/stop M: map Z: jump C: hop X: fire A/S: weapon  P: pause Down: talk, open, read',
    'LifeText': 'Life ', 'AirText': 'Air ', 'GunText': 'Polar Star, level ', 'EnergyText': 'Energy ',
    'LauncherText': 'Launcher, level ', 'ShellsText': 'Missiles ', 'BossText': 'Igor',
    'PausedText': 'Paused', 'GoOnText': '  Go on', 'QuitText': '  Quit without saving', 'MapKeyText': ': press W',
    'YesText': ' [Yes]  No ', 'NoText': '  Yes  [No]'}
# What an event says at its end, beyond what it says in the original.
SAYS_MORE = {('Head', 30): 'A or S: change weapons.'}
# Our view is 12 tiles of the 20. While Sue stands up to Igor it follows her: then all three are in it.
VIEW = {('Eggs', 500): [(('cmd', 'DNP', [500]), ('cmd', 'FON', [502])), (('cmd', 'ANP', [501, 2, 2]), ('cmd', 'FOM', []))]}
UNREACHABLE = set()
ROUTINES = {25: 'ActLift', 61: 'ActJack', 86: 'ActHeart',       # where they are not those of chapter 1
            2: 'ActBehemoth', 5: 'ActCritter', 6: 'ActBeetle', 7: 'ActBasil', 8: 'ActFollower', 58: 'ActFollower',
            11: 'ActFlying', 84: 'ActFlying', 125: 'ActHidden', 13: 'ActShield', 42: 'ActSue', 83: 'ActStands', 88: 'ActIgor', 89: 'ActFallen'}
MADE = {1, 4, 7, 11, 84, 86, 87}                 # energy, smoke, Basil, Igor's shot and a Basu's, missiles and hearts, which the program makes
EVERYWHERE = {7}                                 # Basil is where Quote is, so in no list
LOOKS_LIKE = {8: (6, 1), 11: (84, 0)}            # one Beetle has the pictures of the other, but for the first
LIVES = {125: 11, 88: 150}                       # one has 1,000, and goes when it has less than 990. Igor's are halves
HARM = {7: 50, 58: 6}                            # 50 of its 100 are death to everyone here; what a Basu does once it is awake
