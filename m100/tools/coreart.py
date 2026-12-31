"""Our own pictures of the Core and its small ones, for game/core.inc. As in docs/core-mockup.png.

    python3 tools/coreart.py OUT.png        shows them, six times as big

The Core is 80 by 56 and drawn over what is there. Its mouth has lights in it; while it is shut, CORESHUT is laid over them.
The small ones are 24 by 16, and what is behind them does not show.
"""
import math

WIDE, HIGH = 80, 56
SHUT_AT, SHUT_WIDE = (8, 24), 24                 # CORESHUT's upper left corner: at a whole page
LIGHTS = (9, 27, 1), (12, 30, 1), (16, 28, 1.3), (22, 27, 2.4), (19, 32, 1.2), (28, 28, 1.2)


def rim(inside, x, y):
    return not all(inside(x + a, y + b) for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1)))


def core():
    """A big seed that lies on its side, ragged at the left, its mouth there."""
    def inside(x, y):
        if not (0 <= x < WIDE and 0 <= y < HIGH):
            return False
        t = (x + .5) / WIDE
        half = math.sqrt(max(0, 1 - ((t - .45) / .555) ** 2.6)) if t > .45 else 1 - (.45 - t) * .75
        return not (t < .22 and t < y * 7 % 11 / 11 * .13 + .02) and abs((y + .5) / (HIGH / 2) - 1) < half

    def dark(x, y):
        if ((x - 14) / 6.2) ** 2 + ((y - 19) / 6) ** 2 < 1:       # what hangs over the mouth, with three holes in it
            return any((x - i, y - j) in ((0, 0), (1, 0), (0, 1)) for i, j in ((12, 18), (16, 16), (16, 21)))
        if ((x - 15) / 13.5) ** 2 + ((y - 28) / 11.5) ** 2 < 1 or 26 <= x < 36 and abs(y - 28) < (36 - x) * .45:
            return not any((x - i) ** 2 + (y - j) ** 2 <= r * r + .3 for i, j, r in LIGHTS)
        strand = abs(y - (18 + 5 * math.sin(x / 9))) < .5 and 34 < x < 66 or abs(y - (38 + 3 * math.sin(x / 11 + 1))) < .5 and 30 < x < 62
        return rim(inside, x, y) or strand or (x + y) % 2 == 0 and (y > HIGH * .8 or y > HIGH * .62 and y % 2 == 0)
    return [''.join('#' if inside(x, y) and dark(x, y) else '.' for x in range(WIDE)) for y in range(HIGH)]


def shut():
    """What fills the lights."""
    left, top = SHUT_AT
    return [''.join('#' if any((x - i) ** 2 + (y - j) ** 2 <= r * r + .3 for i, j, r in LIGHTS) else '.' for x in range(left, left + SHUT_WIDE)) for y in range(top, top + 16)]


def small(opened):
    """A picture, and what of it is not seen through."""
    def inside(x, y):
        t = (x + .5) / 24
        half = math.sqrt(max(0, 1 - ((t - .45) / .56) ** 2.6)) if t > .45 else 1 - (.45 - t) * .8
        return 0 <= x < 24 and 0 <= y < 16 and not (t < .15 and y % 3 == 1 and x < 1) and abs((y + .5) / 8 - 1) < half

    def dark(x, y):
        if ((x - 5.5) / 4) ** 2 + ((y - 7.5) / 3.3) ** 2 < 1:
            return not (opened and y in (7, 8) and x in (3, 4, 7, 8))
        return rim(inside, x, y) or y > 10 and (x + y) % 2 == 0
    return ([''.join('#' if inside(x, y) and dark(x, y) else '.' for x in range(24)) for y in range(16)],
            [''.join('#' if inside(x, y) else '.' for x in range(24)) for y in range(16)])


def pages(rows):
    """The bytes of a picture, a page of eight lines after the other, the top line in the lowest bit."""
    return [sum((rows[p + i][x] == '#') << i for i in range(8)) for p in range(0, len(rows), 8) for x in range(len(rows[0]))]


def masked(picture, mask):
    """What to keep of what is there, then the picture, for each of its columns."""
    return [byte for keep, own in zip(pages(mask), pages(picture)) for byte in (keep, own)]


PARTS = dict(COREBODY=pages(core()), CORESHUT=pages(shut()), SMALLOPEN=masked(*small(True)), SMALLSHUT=masked(*small(False)))

if __name__ == '__main__':
    import sys
    from PIL import Image
    big = Image.new('1', (96 * 2 + 4, 64), 1)
    for n in (0, 1):
        for at, rows, mask in (((14, 4), core(), None), ((14 + SHUT_AT[0], 4 + SHUT_AT[1]), shut() if n else [], None), ((0, 0), *small(not n)), ((4, 47), *small(not n))):
            for y, row in enumerate(rows):
                for x, c in enumerate(row):
                    if c == '#' or mask and mask[y][x] == '#':
                        big.putpixel((n * 100 + at[0] + x, at[1] + y), c != '#')
    big.resize((big.width * 6, big.height * 6)).save(sys.argv[1])
