"""Our own picture of Ballos as a ball, for game/orb.inc: 60 dots across and down, with a rim of thorns, two eyes, and a grin.

    python3 tools/ballosart.py OUT.png        shows both of them, six times as big

He is drawn over what is there, and nothing behind him shows. In his last shape his eyes and his mouth are full of skulls, and he is broken open in places.
"""
from math import hypot, atan2, cos, sin, pi

WIDE = HIGH = 60
MIDDLE = 29.5


def line(dots, *points):
    for (x0, y0), (x1, y1) in zip(points, points[1:]):
        n = int(max(abs(x1 - x0), abs(y1 - y0))) or 1
        for i in range(n + 1):
            dots.add((round(x0 + (x1 - x0) * i / n), round(y0 + (y1 - y0) * i / n)))


def disc(dots, x, y, r, ink=True):
    for j in range(HIGH):
        for i in range(WIDE):
            if hypot(i - x, j - y) <= r:
                (dots.add if ink else dots.discard)((i, j))


def ring(dots, x, y, r):
    disc(dots, x, y, r)
    disc(dots, x, y, r - 1, False)


def skull(dots, x, y):
    """Five by five, light, with two holes."""
    for i in range(-3, 4):
        for j in range(-3, 4):
            if hypot(i, j) < 4:
                dots.add((x + i, y + j))
    for i in range(-2, 3):
        for j in range(-2, 3):
            if hypot(i, j) < 2.6 and (i, j) not in ((-1, 0), (1, 0), (0, 2), (-1, -1), (1, -1)):
                dots.discard((x + i, y + j))


def body(broken=False):
    dots = set()
    # Shade from below.
    for y in range(HIGH):
        for x in range(WIDE):
            far = hypot(x - MIDDLE, y - MIDDLE)
            if far > 26.5:
                continue
            dark = y - MIDDLE
            if dark > 21 and (x + y) % 2 == 0 or dark > 16 and x % 2 == 0 and y % 2 == 0:
                dots.add((x, y))
    ring(dots, MIDDLE, MIDDLE, 27.2)
    for n, a in enumerate((-2.62, -2.05, -1.1, -.52, .38, 1.02, 2.12, 2.76)):
        x, y = MIDDLE + 27 * cos(a), MIDDLE + 27 * sin(a)
        tip = MIDDLE + 31 * cos(a), MIDDLE + 31 * sin(a)
        for b in (-.09, -.05, 0, .05, .09):
            line(dots, (MIDDLE + 26.5 * cos(a + b), MIDDLE + 26.5 * sin(a + b)), tip)
    # Brows that meet over the nose.
    line(dots, (8, 12), (15, 9), (22, 11), (27, 15))
    line(dots, (8, 13), (15, 10), (22, 12), (27, 16))
    line(dots, (51, 12), (44, 9), (37, 11), (32, 15))
    line(dots, (51, 13), (44, 10), (37, 12), (32, 16))
    line(dots, (20, 6), (27, 8), (32, 8), (39, 6))
    # Eyes.
    for x in (17, 42):
        if broken:
            disc(dots, x + .5, 17, 5.2)
            skull(dots, x, 17)
        else:
            ring(dots, x + .5, 17, 5.2)
            disc(dots, x + (2 if x < 30 else -1), 18, 2)
    # The nose.
    for x in (25, 33):
        for i, j in ((0, 0), (1, 0), (0, 1), (1, 1), (2, 1)):
            dots.add((x + i, 23 + j))
    line(dots, (29, 17), (29, 20))
    # The grin.
    def grin(x):
        return 28 + 6 * (1 - ((x - 29.5) / 19) ** 2) ** 1 - 3
    for x in range(10, 50):
        up, low = grin(x) + 1, grin(x) + 8 * (1 - ((x - 29.5) / 20.5) ** 2)
        for y in range(HIGH):
            if up < y < low:
                dots.add((x, y))
    for x in range(12, 48):
        up, low = grin(x) + 2, grin(x) + 8 * (1 - ((x - 29.5) / 20.5) ** 2) - 1.6
        for y in range(HIGH):
            if up < y < low and (x - 12) % 5:
                dots.discard((x, y))
    if broken:
        for x in range(12, 48):
            up, low = grin(x) + 2, grin(x) + 8 * (1 - ((x - 29.5) / 20.5) ** 2) - 1.6
            for y in range(HIGH):
                if up < y < low:
                    (dots.add if (x * 3 + y * 5) % 4 in (0, 1) else dots.discard)((x, y))
    # Plates of stone.
    line(dots, (3, 36), (10, 40), (17, 42), (29, 43), (41, 42), (49, 40), (56, 36))
    for x, low in ((10, 40), (20, 42), (29, 43), (39, 42), (49, 40)):
        line(dots, (x, low), (x + (1 if x < 29 else -1 if x > 29 else 0), low + 6))
    line(dots, (6, 46), (15, 48), (29, 50), (43, 48), (53, 46))
    for x, low in ((16, 48), (25, 49), (34, 49), (43, 48)):
        line(dots, (x, low), (x, low + 6))
    line(dots, (4, 22), (8, 25), (9, 32))
    line(dots, (55, 22), (51, 25), (50, 32))
    if broken:
        for x, y, r in ((6, 25, 5), (12, 45, 6)):
            disc(dots, x, y, r)
            skull(dots, x, y)
    return [''.join('#' if (min(x, WIDE - 1 - x), y) in dots else '.' for x in range(WIDE)) for y in range(HIGH)]


def pages(rows):
    """Four empty lines, and then eight lines at a time: the first line is the lowest bit. Only the left half, for the other is the same the other way round."""
    rows = ['.' * WIDE] * 4 + rows
    return [[sum((rows[page * 8 + bit][x] == '#') << bit for bit in range(8)) for x in range(WIDE // 2)] for page in range(8)]


def whole():
    """What of him is in each eight lines: their number, the first column of them that is not outside of him, how many there are to his middle, and those.
    All of him is drawn, also where he is light."""
    out = []
    for page, dots in enumerate(pages(body())):
        half = max(0, 30.6 ** 2 - min(abs(y - 4 - MIDDLE) for y in range(page * 8, page * 8 + 8)) ** 2) ** .5
        first = max(0, min([round(MIDDLE - half), *(x for x, dot in enumerate(dots) if dot)]))
        out += [page, first, WIDE // 2 - first, *dots[first:]]
    return out + [255]


def changes(rows):
    """The same of what is not as it is there."""
    out = []
    for page, (old, new) in enumerate(zip(pages(body()), pages(rows))):
        x = 0
        while x < WIDE // 2:
            if old[x] == new[x]:
                x += 1
                continue
            end = x + 1
            while any(a != b for a, b in zip(old[end:end + 4], new[end:end + 4])):
                end += 1
            out += [page, x, end - x, *new[x:end]]
            x = end
    return out + [255]


def shut():
    """With lids over his eyes."""
    rows = [list(row) for row in body()]
    for y in range(11, 23):
        for x in range(12, 24):
            if hypot(x - 17.5, y - 17) < 4.4:
                rows[y][x] = '#' if y == 19 else '.'
    return [''.join(row) for row in rows]


PARTS = {'ORBWHOLE': whole(), 'ORBBROKEN': changes(body(True)), 'ORBLIDS': changes(shut())}


if __name__ == '__main__':
    import sys
    from PIL import Image
    image = Image.new('1', (3 * 64, 64), 1)
    for n, rows in enumerate((body(), body(True), shut())):
        for y, row in enumerate(rows):
            for x, c in enumerate(row):
                if c == '#':
                    image.putpixel((64 * n + 2 + x, 2 + y), 0)
    image.resize((image.width * 6, image.height * 6)).save(sys.argv[1])
    print({name: len(part) for name, part in PARTS.items()})
