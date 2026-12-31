#!/usr/bin/env python3
"""Measure the original Cave Story data as this project would store it.

usage: survey.py GAME_DIR SALVADOR [--json OUT]

GAME_DIR holds the 2004 freeware "Cave Story.exe" and data/. SALVADOR is a
ZX0 compressor (https://github.com/emmanuel-marty/salvador). Nothing from the
game is written out except names, counts and sizes.
"""

import json
import re
import struct
import subprocess
import sys
import tempfile
from collections import Counter
from pathlib import Path

STAGE_TABLE, STAGE_COUNT, STAGE_SIZE = 0x937B0, 95, 200
ENTITY_TYPES = 361

# Argument counts of the script commands that take any.
ARGS = {name: count for count, names in {
    1: 'EVE FL+ FL- SK+ SK- MP+ MPJ IT+ IT- AM- EQ+ EQ- YNJ WAI MYD MYB FAI FAO DNP DNA QUA '
       'LI+ ML+ BOA BSL CMU FAC FOM GIT NUM SIL SOU SSS UNI XX1',
    2: 'FLJ SKJ ITJ AMJ NCJ ECJ UNJ AM+ MOV SMP FOB FON PS+',
    3: 'CMP CNP INP ANP TAM',
    4: 'TRA MNP SNP',
}.items() for name in names.split()}
# Commands with nothing to do on this machine: portraits, item pictures, music.
DROPPED = {'FAC', 'GIT', 'CMU', 'FMU', 'RMU', 'CSS', 'CPS', 'SPS', 'SSS', 'MLP', 'TUR'}
# Arguments that need two bytes: event targets, flags and event numbers.
WIDE = {'EVE': 1, 'FL+': 1, 'FL-': 1, 'YNJ': 1, 'MPJ': 1, 'WAI': 1, 'DNP': 1, 'DNA': 1, 'QUA': 1,
        'FLJ': 2, 'SKJ': 1, 'ITJ': 1, 'AMJ': 1, 'UNJ': 1, 'NCJ': 2, 'ECJ': 2, 'CNP': 2, 'INP': 2,
        'ANP': 2, 'MNP': 1, 'SNP': 1, 'TRA': 1, 'BSL': 1}


class Game:
    def __init__(self, root):
        self.root = Path(root)
        # The scripts disagree with the disk about upper and lower case.
        self.files = {str(p.relative_to(self.root)).lower(): p for p in self.root.rglob('*')}
        exe = self.read('cave story.exe')
        text = lambda raw: raw.split(b'\0')[0].decode('latin1')
        self.stages = []
        for i in range(STAGE_COUNT):
            r = exe[STAGE_TABLE + i * STAGE_SIZE:][:STAGE_SIZE]
            self.stages.append(dict(id=i, tileset=text(r[:32]), file=text(r[32:64]),
                                    boss=r[164], name=text(r[165:])))
        table = self.read('data/npc.tbl')
        n = ENTITY_TYPES
        self.type_bits = struct.unpack(f'<{n}H', table[:2 * n])
        self.type_life = struct.unpack(f'<{n}H', table[2 * n:4 * n])

    def read(self, name):
        path = self.files.get(name.lower())
        return path.read_bytes() if path else b''

    def map(self, file):
        raw = self.read(f'data/stage/{file}.pxm')
        assert raw[:3] == b'PXM', file
        w, h = struct.unpack('<HH', raw[4:8])
        assert len(raw) == 8 + w * h, file
        return w, h, raw[8:]

    def entities(self, file):
        raw = self.read(f'data/stage/{file}.pxe')
        if not raw:
            return []
        count = struct.unpack('<I', raw[4:8])[0]
        return [struct.unpack('<6H', raw[8 + i * 12:20 + i * 12]) for i in range(count)]

    def script(self, name):
        raw = self.read(name)
        if not raw:
            return ''
        middle = len(raw) // 2
        key = raw[middle] or 249
        return bytes(b if i == middle else (b - key) & 255
                     for i, b in enumerate(raw)).decode('latin1').replace('\r', '')


def parse_events(text, keep_breaks=False):
    """[(event number, [('cmd', name, args) or ('text', string)])]"""
    events = []
    for match in re.finditer(r'^#(\d{4})[^\n]*\n(.*?)(?=^#\d{4}|\Z)', text, re.S | re.M):
        body, items, at = match[2], [], 0
        while at < len(body):
            if body[at] == '<':
                name = body[at + 1:at + 4]
                count = ARGS.get(name, 0)
                args = [int(a) if a.isdigit() else 0
                        for a in (body[at + 4 + 5 * i:at + 8 + 5 * i] for i in range(count))]
                items.append(('cmd', name, args))
                at += 3 + 5 * count if count else 4
            else:
                end = body.find('<', at)
                end = len(body) if end < 0 else end
                # Line breaks are laid out again for the small screen.
                # So a word that was broken at its hyphen is whole again.
                line = re.sub(r'(?<=[A-Za-z]-)\n(?=[A-Za-z])', '', body[at:end])
                line = line if keep_breaks else ' '.join(line.split())
                if line:
                    items.append(('text', line))
                at = end
        events.append((int(match[1]), items))
    return events


def pack_script(events):
    """Bytes of a one-byte-opcode version: (command bytes, text)."""
    size, text = 0, []
    for _, items in events:
        size += 4          # event number and offset
        for item in items:
            if item[0] == 'text':
                size += 2  # opcode and string reference
                text.append(item[1])
            elif item[1] not in DROPPED:
                size += 1 + len(item[2]) + WIDE.get(item[1], 0)
    return size, '\0'.join(text)


def zx0(tool, data):
    if not data:
        return 0
    with tempfile.TemporaryDirectory() as folder:
        source, target = Path(folder, 'in'), Path(folder, 'out')
        source.write_bytes(data)
        subprocess.run([tool, '-classic', source, target], check=True, capture_output=True)
        return target.stat().st_size


def survey(game, tool):
    rows = []
    for stage in game.stages:
        w, h, tiles = game.map(stage['file'])
        placed = game.entities(stage['file'])
        events = parse_events(game.script(f"data/stage/{stage['file']}.tsc"))
        commands, text = pack_script(events)
        kinds = Counter(e[4] for e in placed if e[4])
        exits = sorted({i[2][0] for _, items in events for i in items
                        if i[0] == 'cmd' and i[1] == 'TRA' and i[2][0] < STAGE_COUNT})
        rows.append(dict(
            stage, w=w, h=h, map_zx0=zx0(tool, tiles), tiles_used=len(set(tiles)),
            entities=sum(kinds.values()), kinds={str(k): v for k, v in sorted(kinds.items())},
            events=len(events), script=commands, text=len(text), text_zx0=zx0(tool, text.encode('latin1')),
            commands=dict(Counter(i[1] for _, items in events for i in items if i[0] == 'cmd')),
            exits=exits))
    return rows


if __name__ == '__main__':
    result = survey(Game(sys.argv[1]), sys.argv[2])
    if '--json' in sys.argv:
        Path(sys.argv[sys.argv.index('--json') + 1]).write_text(json.dumps(result, indent=1))
    print(' id file    size      map  zx0 tiles ents kinds evts script text  zx0 exits  name')
    for r in result:
        print(f"{r['id']:3} {r['file']:7} {r['w']:3}x{r['h']:<3} {r['w'] * r['h']:6} {r['map_zx0']:5}"
              f" {r['tiles_used']:4} {r['entities']:4} {len(r['kinds']):4} {r['events']:4} {r['script']:6}"
              f" {r['text']:5} {r['text_zx0']:5} {','.join(map(str, r['exits']))}  {r['name']}")
