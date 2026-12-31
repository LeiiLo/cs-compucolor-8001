"""Export a chapter for the 8001:  python3 tools/export8001.py GAME_DIR OUT_DIR CHAPTER

Their exporter does the work. After it, the colour tables are added to area.inc: see color8001.inc.
The colours are ours; the Model 100 has none."""
import json
import os
import struct
import sys
from pathlib import Path
import export
import zx0

# (solid ground, what is behind) for each of the original's tile sets
TILESETS = {
    'Pens': ('YELLOW', 'WHITEINK'), 'Eggs': ('CYAN', 'GREEN'), 'EggX': ('CYAN', 'WHITEINK'), 'EggIn': ('CYAN', 'WHITEINK'),
    'Store': ('YELLOW', 'WHITEINK'), 'Weed': ('GREEN', 'YELLOW'), 'Barr': ('WHITEINK', 'CYAN'), 'Maze': ('YELLOW', 'WHITEINK'),
    'Sand': ('YELLOW', 'YELLOW'), 'Mimi': ('GREEN', 'YELLOW'), 'Cave': ('YELLOW', 'WHITEINK'), 'River': ('CYAN', 'GREEN'),
    'Gard': ('GREEN', 'WHITEINK'), 'Almond': ('WHITEINK', 'CYAN'), 'Oside': ('CYAN', 'WHITEINK'), 'Cent': ('GREEN', 'YELLOW'),
    'Jail': ('WHITEINK', 'CYAN'), 'White': ('WHITEINK', 'CYAN'), 'Fall': ('YELLOW', 'WHITEINK'), 'Hell': ('YELLOW', 'RED'),
    'Labo': ('CYAN', 'WHITEINK'),
}
# By npc number. Any other that hurts him is magenta, and the rest are white.
NPCS = {1: 'GREEN', 86: 'GREEN', 87: 'RED', 4: 'WHITEINK', 15: 'YELLOW', 16: 'CYAN', 17: 'GREEN', 18: 'YELLOW', 21: 'YELLOW',
        32: 'RED', 59: 'YELLOW', 64: 'GREEN', 70: 'CYAN', 111: 'RED', 150: 'RED'}
# The characters: the colour of each, and the npc numbers they are drawn as. Their name and what they
# say in the panel have the same colour. Ours, loosely after how they look in the original.
PEOPLE = {
    'Sue': ('YELLOW', [42, 92]), 'Kazuma': ('GREEN', [55, 62]), 'Toroko': ('CYAN', [60, 63, 140]),
    'King': ('YELLOW', [61]), 'Jack': ('WHITEINK', [74]), 'Jenka': ('MAGENTA', [133, 143]),
    'Balrog': ('WHITEINK', [9, 12, 19, 36, 68]), 'Misery': ('GREEN', [66, 67, 82]),
    'Booster': ('WHITEINK', [113, 167]), 'Curly': ('YELLOW', [117, 118, 165, 180]), 'Doctor': ('MAGENTA', [139]),
    'Igor': ('CYAN', [83, 88, 89]), 'Ballos': ('MAGENTA', [340]), 'Itoh': ('WHITEINK', [217]), 'Momorin': ('CYAN', [223]), 'Robot': ('WHITEINK', []),
}


def who_names(faces):
    """Theirs, with the colour of each as text after their name's 0: see SpeakerColor."""
    begins, names = {}, bytearray()
    for face in faces:
        if face not in begins:
            begins[face] = len(names)
            colour = PEOPLE[face][0] if face else 'WHITEINK'   # a new speaker must be given one
            names += (face and face + ':').encode('ascii') + bytes([0, INKS.index(colour)])
    return begins, names


INKS = [None, 'RED', 'GREEN', 'YELLOW', 'BLUE', 'MAGENTA', 'CYAN', 'WHITEINK']


def colours(game_dir, out):
    names = json.loads((out / 'area.json').read_text())
    game = export.Game(game_dir)
    table, kinds = game.read('data/npc.tbl'), len(game.type_bits)
    by_kind = {}
    for npc, ours in names['kinds'].items():
        npc = int(npc)
        hurts = npc >= kinds or struct.unpack_from('<i', table, 12 * kinds + 4 * npc)[0] > 0
        colour = NPCS.get(npc, 'MAGENTA' if hurts else 'WHITEINK')
        if ours not in by_kind or colour != 'WHITEINK':
            by_kind[ours] = colour
    attributes = (out / 'area.inc').read_text().split('TileAttributes:\n')[1].split(':')[0]
    tiles = sum(len(line.split(',')) for line in attributes.split('\n') if line.lstrip().startswith('.db'))
    assert tiles <= 128, f'{tiles} tiles: TILECOLORS has room for 128'
    for person, (colour, numbers) in PEOPLE.items():    # whatever else is drawn the same way
        for npc in numbers:
            if str(npc) in names['kinds']:
                by_kind[names['kinds'][str(npc)]] = colour
    sets = {stage['file']: stage['tileset'] for stage in game.stages}
    lines = ['; Ours: the colours, see color8001.inc.', 'KindColors:']
    lines += [f'        .db     {by_kind.get(kind, "WHITEINK")}' for kind in range(max(by_kind) + 1)]
    lines.append('StagePalettes:')
    for name in names['stages']:
        tiles = next(sets[name[:end]] for end in range(len(name), 0, -1) if name[:end] in sets)  # a part has a number after it
        solid, behind = TILESETS.get(tiles, ('WHITEINK', 'WHITEINK'))
        lines.append(f'        .db     {solid},{behind}      ; {name}')
    with open(out / 'area.inc', 'a') as area:
        area.write('\n'.join(lines) + '\n')


limit = []
if not os.environ.get('SALVADOR'):             # our own compressor, which packs a little less tightly
    export.zx0 = zx0.compress
    limit = ['--limit', '12000']
game_dir, out = sys.argv[1], Path(sys.argv[2])
sys.argv = [sys.argv[0], sys.argv[1], sys.argv[2], '--chapter', sys.argv[3], *limit]
export.who_names = who_names
export.main()
colours(game_dir, out)
