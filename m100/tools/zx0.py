"""A ZX0 (version 2) compressor in Python, so that building needs no compiled program.

ZX0 is Einar Saukas's format. The parse here is a plain shortest-path one that keeps one last
offset per position, so it packs nearly, not always exactly, as small as the original tools.
"""

WINDOW = 32640                                   # the furthest a copy can reach back
TRIES = 96                                       # candidate offsets looked at for each place
RUN = 1200                                       # the longest run of literals considered


def gamma_bits(value):
    return 2 * value.bit_length() - 1


def parse(data):
    """The blocks, as (kind, length, offset); kind is 'lit', 'last' or 'new'."""
    n = len(data)
    infinity = 1 << 60
    # best[kind][i]: (cost, previous place, previous kind, block, last offset) of the cheapest way to i
    lit, match = [None] * (n + 1), [None] * (n + 1)

    def offer(table, at, entry):
        if table[at] is None or entry[0] < table[at][0]:
            table[at] = entry

    seen = {}                                    # two bytes -> the places they were at
    for i in range(n):
        starts = [('match', match[i])]
        if i == 0:
            starts = [('start', (0, None, None, None, 1))]
        for kind, state in starts:               # literals follow a copy, or begin
            if state is None:
                continue
            cost, offset = state[0] + (kind != 'start'), state[4]
            for length in range(1, min(RUN, n - i) + 1):
                offer(lit, i + length, (cost + gamma_bits(length) + 8 * length, i, kind, ('lit', length, 0), offset))
        if lit[i] is not None:                   # after literals: the last offset again
            offset = lit[i][4]
            if offset <= i:
                length = 0
                while i + length < n and data[i + length] == data[i + length - offset]:
                    length += 1
                    offer(match, i + length, (lit[i][0] + 1 + gamma_bits(length), i, 'lit', ('last', length, offset), offset))
        arrivals = [(kind, state) for kind, state in (('lit', lit[i]), ('match', match[i])) if state is not None]
        if arrivals and i + 1 < n:
            kind, state = min(arrivals, key=lambda pair: pair[1][0])
            longest = 1
            for place in reversed(seen.get(bytes(data[i:i + 2]), ())[-TRIES:]):
                offset = i - place
                if offset > WINDOW:
                    break
                length = 2
                while i + length < n and data[place + length] == data[i + length]:
                    length += 1
                if length <= longest:            # a nearer one already reaches as far, for less
                    continue
                base = state[0] + 1 + gamma_bits((offset - 1) // 128 + 1) + 7
                for l in range(longest + 1, length + 1):
                    offer(match, i + l, (base + gamma_bits(l - 1), i, kind, ('new', l, offset), offset))
                longest = length
        if i + 1 < n:
            seen.setdefault(bytes(data[i:i + 2]), []).append(i)
    ends = [(state, kind) for kind, state in (('lit', lit[n]), ('match', match[n])) if state is not None]
    state, kind = min(ends, key=lambda pair: pair[0][0])
    blocks, at = [], n
    while state is not None and state[3] is not None:
        _, at, kind, block, _ = state
        blocks.append(block)
        state = None if kind == 'start' else (lit if kind == 'lit' else match)[at]
    return blocks[::-1]


BEST_UP_TO = 4096                                # inputs no longer than this are parsed the best way


def parse_best(data):
    """The cheapest blocks there are, as parse() gives them: ZX0's own optimizer (Einar Saukas's
    optimize.c), which follows every offset. Its work grows with the square of the length."""
    n = len(data)
    # a block: (bits, index of its last byte, offset or 0 for literals, the block before)
    start = (-1, -1, 1, None)
    literal, match = [None] * (n + 1), [None] * (n + 1)
    match[1] = start
    run, optimal, best = [0] * (n + 1), [None] * n, [0, 1, 2] + [0] * n
    elias = [0] + [gamma_bits(v) for v in range(1, n + 2)]
    for index in range(n):
        byte, size, cheapest = data[index], 2, None      # the shortest copy from a new offset is 2
        for offset in range(1, max(1, min(index, WINDOW)) + 1):
            if index and index >= offset and byte == data[index - offset]:
                before = literal[offset]
                if before:                       # a copy from the last offset
                    bits = before[0] + 1 + elias[index - before[1]]
                    match[offset] = block = (bits, index, offset, before)
                    if cheapest is None or bits < cheapest[0]:
                        cheapest = block
                run[offset] += 1
                if run[offset] > 1:              # a copy from a new offset
                    if size < run[offset]:
                        bits = optimal[index - best[size]][0] + elias[best[size] - 1]
                        while size < run[offset]:
                            size += 1
                            other = optimal[index - size][0] + elias[size - 1]
                            if other <= bits:
                                best[size], bits = size, other
                            else:
                                best[size] = best[size - 1]
                    length = best[run[offset]]
                    before = optimal[index - length]
                    bits = before[0] + 8 + elias[(offset - 1) // 128 + 1] + elias[length - 1]
                    if not match[offset] or match[offset][1] != index or match[offset][0] > bits:
                        match[offset] = block = (bits, index, offset, before)
                        if cheapest is None or bits < cheapest[0]:
                            cheapest = block
            else:
                run[offset] = 0
                before = match[offset]
                if before:                       # literals
                    length = index - before[1]
                    bits = before[0] + 1 + elias[length] + 8 * length
                    literal[offset] = block = (bits, index, 0, before)
                    if cheapest is None or bits < cheapest[0]:
                        cheapest = block
        optimal[index] = cheapest
    chain, block = [], optimal[n - 1]
    while block[3] is not None:
        chain.append(block)
        block = block[3]
    blocks, at, last = [], -1, 1
    for bits, index, offset, before in reversed(chain):
        length, at = index - at, index
        if not offset:
            blocks.append(('lit', length, 0))
        elif offset == last and blocks and blocks[-1][0] == 'lit':
            blocks.append(('last', length, offset))
        else:
            blocks.append(('new', length, offset))
            last = offset
    return blocks


class Writer:
    def __init__(self):
        self.out, self.mask, self.index, self.into_last = bytearray(), 0, 0, False

    def bit(self, value):
        if self.into_last:                       # the first bit of a length lies in the offset's byte
            self.out[-1] |= 1 if value else 0
            self.into_last = False
            return
        if not self.mask:
            self.mask, self.index = 128, len(self.out)
            self.out.append(0)
        if value:
            self.out[self.index] |= self.mask
        self.mask >>= 1

    def gamma(self, value, inverted=False):
        for i in range(value.bit_length() - 2, -1, -1):
            self.bit(0)
            self.bit((not value >> i & 1) if inverted else value >> i & 1)
        self.bit(1)


def compress(data):
    data = bytes(data)
    w, at, first = Writer(), 0, True
    for kind, length, offset in (parse_best if len(data) <= BEST_UP_TO else parse)(data) if data else []:
        if kind == 'lit':
            if not first:
                w.bit(0)
            w.gamma(length)
            w.out += data[at:at + length]
        elif kind == 'last':
            w.bit(0)
            w.gamma(length)
        else:
            w.bit(1)
            w.gamma((offset - 1) // 128 + 1, inverted=True)
            w.out.append((127 - (offset - 1) % 128) << 1)
            w.into_last = True
            w.gamma(length - 1)
        first = False
        at += length
    w.bit(1)
    w.gamma(256, inverted=True)
    return bytes(w.out)


def decompress(packed):
    """For the tests: what the game's Unpack does."""
    out, at, mask, bits, last = bytearray(), 0, 0, 0, 1
    held = None

    def byte():
        nonlocal at
        at += 1
        return packed[at - 1]

    def bit():
        nonlocal mask, bits, held
        if held is not None:
            value, held = held, None
            return value
        if not mask:
            bits, mask = byte(), 128
        value = 1 if bits & mask else 0
        mask >>= 1
        return value

    def gamma(inverted=False):
        value = 1
        while not bit():
            value = value << 1 | (bit() ^ inverted)
        return value

    state = 'lit'
    while True:
        if state == 'lit':
            for _ in range(gamma()):
                out.append(byte())
            state = 'new' if bit() else 'last'
        elif state == 'last':
            for _ in range(gamma()):
                out.append(out[-last])
            state = 'new' if bit() else 'lit'
        else:
            high = gamma(inverted=True)
            if high == 256:
                return bytes(out)
            low = byte()
            last = (high - 1) * 128 + 128 - (low >> 1)
            held = low & 1
            for _ in range(gamma() + 1):
                out.append(out[-last])
            state = 'new' if bit() else 'lit'
