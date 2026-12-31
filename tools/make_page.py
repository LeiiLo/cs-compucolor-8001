"""Make the play page:  python3 tools/make_page.py OUT.html [--ready] [--root FOLDER]

With --ready it holds the programs that build.py made (m100/build/), and so data converted from Cave
Story: such a page is for whoever may have that data. Without, it holds the project's own converter,
and makes each tape in the browser from the player's own zip of the game.
"""
import base64
import json
import sys
import zlib
from pathlib import Path

here = Path(__file__).resolve().parent.parent


def handover(names):
    """What the page needs to know of a program to load the next one: see web/page.html."""
    found = {key: names.get(key) for key in ('load', 'onchapter', 'onnxt', 'ontape', 'showtitle', 'comeson')}
    if found['ontape'] and 'tapefile' in names:          # one program has it elsewhere when it runs
        found['ontape'] += names['tapeplace'] - names['tapefile']
    return found


def page(out, ready, root=here, built=here):
    sys.path.insert(0, str(built))
    import build
    programs = [{'number': n, 'folder': f, 'tape': t} for n, (f, t) in sorted(build.chapters().items())]
    sources = {'LIST': programs}
    for name in ('LICENSE', 'THIRD-PARTY.md'):
        path = root / name if root != here else root / 'web/public' / name
        sources[name] = path.read_text()
    tapes = ''
    if ready:
        listed = []
        for program in programs:
            folder = built / 'm100/build' / program['folder']
            names = json.loads((folder / 'cave.json').read_text())
            listed.append({'number': program['number'], 'tape': program['tape'], 'folder': program['folder'],
                           **handover(names),
                           # packed, to keep the page under the million bytes some viewers stop at
                           'zip': base64.b64encode(zlib.compress((folder / 'cave.bin').read_bytes(), 9)).decode()})
        tapes = json.dumps(listed, separators=(',', ':'))
    else:
        for path in sorted((root / 'm100').rglob('*')):
            name = path.relative_to(root).as_posix()
            if name.startswith(('m100/build', 'm100/game/original')) or path.suffix not in ('.asm', '.inc', '.py'):
                continue
            sources[name] = path.read_text(encoding='latin1')
    safe = lambda text: text.replace('<', '\\u003c')
    html = (root / 'web/page.html').read_text()
    html = html.replace('/*SCRIPTS*/', (root / 'emu/cpu8080.js').read_text() + (root / 'emu/machine.js').read_text())
    html = html.replace('/*TAPES*/', safe(tapes)).replace('/*SOURCES*/', safe(json.dumps(sources, separators=(',', ':'))))
    Path(out).write_text(html)
    return len(html)


if __name__ == '__main__':
    arguments = [a for a in sys.argv[1:]]
    ready = '--ready' in arguments
    root = Path(arguments[arguments.index('--root') + 1]).resolve() if '--root' in arguments else here
    print(page(arguments[0], ready, root), 'bytes')
