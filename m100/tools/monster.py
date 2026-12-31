"""Our own pictures of Monster X's parts, for game/monster.inc. They are drawn by DrawMonster, opaque and at whole pages.

    python3 tools/monster.py        shows him, shut and open
"""


def disc(rows, x, y, radius):
    """A wheel, with a rim, and light from the upper left."""
    for j in range(len(rows)):
        for i in range(len(rows[0])):
            far = ((i - x) ** 2 + (j - y) ** 2) ** 0.5
            if far < radius + 0.5:
                rows[j][i] = '#' if far > radius - 0.8 or far < 0.8 or (i - x) + (j - y) > 1 and (i + j) % 2 == 0 else '.'


def tread(shift=0):
    """36 by 12, its plate below: an upper one. With a shift its left end is lower than its right."""
    rows = [['.'] * 36 for _ in range(12)]
    for x in range(3, 33):
        rows[0][x] = '.' if x % 3 == 2 else '#'
        for y in range(2, 7):
            rows[y][x] = '#' if y == 2 or (x + y) % 2 == 0 and 10 < x < 25 else '.'
    for y in range(1, 9):
        rows[y][1], rows[y][34] = '##' if y % 3 else '..'
    disc(rows, 6.5, 5, 4)
    disc(rows, 28.5, 5, 4)
    for y, line in enumerate(['#' + '.' * 34 + '#', '##' + '.#' * 4 + '.' * 24 + '##', '.' + '#' * 34 + '.'], 9):
        rows[y] = list(line)
    rows[8][12:24] = '#' * 12
    if shift:
        moved = [['.'] * 36 for _ in range(12)]
        for x in range(36):
            down = round((17.5 - x) / 17.5 * shift)
            for y in range(12):
                if 0 <= y - down < 12:
                    moved[y][x] = rows[y - down][x]
        rows = moved
    return [''.join(row) for row in rows]


# The upper left wing: at its left the port, that points down and out, and at its right it meets the other.
WING = '''
.....................##############.
...#####............#.............##
..#.....#############..............#
.#..###............................#
.#.#...#.....#####################.#
.#.#...#....#.....................##
..#.###....#..###############......#
...#.......#.......................#
..#.#.#....#.#.#.#.#.#.#.#.#.#.#.#.#
.#...#.#..#.#.#.#.#.#.#.#.#.#.#.#.##
#.....###.########################.#
#....#.#..............##.........#.#
##..#.#...............##.........#.#
####.#..............................
.###................................
....................................
'''.split()
# What is behind the doors.
FACE = '''
################################
#######..#####.##.######..######
########.####.#..#.#####.#######
#############.#..#.#############
########......#..#..############
########.####.####.#####....####
########.#..#......###........##
########.#..#.####.##..######..#
###....#.####.#..#.##.###..###.#
##......#.....#..#..#.##....##.#
##......#.#####..###..##.##.##..
##......#.#........#..##.##.##..
##......#.#........#..##.##.##..
##......#.#........#..##.##.##..
###....##.##########..##....##.#
###########.......###.###..###.#
#########.##.####.###..######..#
#########.#..#..#.####........##
############.#..#.######....####
############.####.##############
######..####......#####..#######
#####.##.#############..########
################################
################################
'''.split()
EYE = '..####.. .##..##. ##.##.## #.####.# #.####.# ##.##.## .##..##. ..####..'.split()
# The left door. The right one is the same the other way round.
DOOR = '''
...####################.
..#....................#
.#..#...............#..#
.#.....................#
.#......################
.#.....#...............#
.#....#...##############
..####...#.............#
...##...#..............#
...#...#....############
..#....#..##############
.#######.###############
.#......################
.#.......###############
.#.........#############
.#.....................#
.######################.
..#.................#..#
..#.................#..#
...##...............#..#
....#......##.......#..#
.....###..#..#......#..#
........#..##.......#..#
.........###############
'''.split()


# The rock in the Boulder Chamber, with a rope around it and paper hanging from that, 28 by 20.
ROCK = '''
............####............
..........##....##..........
.........#........#.........
...##...#..........##.#.....
..#.##.#............####....
.#...###...........#.#.###..
.#....###........###..##.##.
#.....#.####..###..#...#..#.
#.....#...#####.#..#..#...##
#....###..#..#..#.###..#.#.#
.#...#.#.###.#.###.#.#..#.##
.#...###.#.#.###.#.##..#.#.#
.##...#..###.#.#..#...#.#.##
##.##.###.#..###.###.#.#.#.#
#...#.#.#.##..#..#.#..#.#.##
#....####.#.#.##.###.#.#.#.#
#.#....#.###.#.#..#.#.#.#.##
.#.#.#....#.#.###..#.#.#.##.
.##.#.#.#..#.#.#.#.##.#.#.#.
..#########################.
'''.split()


def upside_down(rows):
    return rows[::-1]


def pages(rows, above=0):
    """The columns of rows, page by page, with so many empty lines above."""
    rows = ['.' * len(rows[0])] * above + rows
    return [sum((row[x] == '#') << y for y, row in enumerate(rows[at:at + 8])) for at in range(0, len(rows), 8) for x in range(len(rows[0]))]


PARTS = {
    'HIGHWING': pages(WING), 'LOWWING': pages(upside_down(WING)),
    'HIGHTREAD': pages(tread(), 4) + pages(tread(1), 4), 'LOWTREAD': pages(upside_down(tread())) + pages(upside_down(tread(1))),
    'MONSTERFACE': pages(FACE), 'MONSTEREYE': pages(EYE), 'MONSTERDOOR': pages(DOOR), 'BOULDER': pages(ROCK, 4),
}


def shown(opened=0, tilt=0):
    """All of him, as rows of text."""
    grid = [[' '] * 120 for _ in range(68)]

    def put(rows, x, y, mirrored=False):
        for j, row in enumerate(rows):
            for i, c in enumerate(row[::-1] if mirrored else row):
                grid[y + j][x + i] = c
    for y, rows in ((14, WING), (38, upside_down(WING))):
        put(rows, 60 - 16 - 18 + 3, y)
        put(rows, 60 + 16 - 18 - 3, y, True)
    for y, rows in ((2, tread(tilt)), (54, upside_down(tread(tilt)))):
        for x in 10, 74:
            put(rows, x, y)
    if opened:
        put(FACE, 44, 22)
        for x, y in ((-22, 22), (28, 22), (-15, 38), (17, 38)):
            put(EYE, 60 + x // 2 - 4, y)
    put(DOOR, 36 - opened, 22)
    put(DOOR, 60 + opened, 22, True)
    return [''.join(row) for row in grid]


if __name__ == '__main__':
    print('\n'.join(shown() + shown(16, 1)))
