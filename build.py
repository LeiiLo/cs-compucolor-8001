#!/usr/bin/env python3
"""Build the programs, one to a chapter or part:  CAVESTORY=... python3 build.py [NUMBER ...]

CAVESTORY is the original game's folder (data/ and the program), which is not in this repository;
m100/build/ is never committed. SALVADOR may name that ZX0 compressor instead of our own.
Writes m100/build/programs.json: the programs that were built, with their tapes' names.
"""
import json
import os
import re
import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

m100 = Path(__file__).resolve().parent / 'm100'


def chapters():
    """Their build.sh says which there are: number, folder under build/, tape."""
    found = re.findall(r'^\s*build (\d+) (""|\S+) \S+ (\S+)$', (m100 / 'game/build.sh').read_text(), re.M)
    return {int(n): ('' if folder == '""' else folder.rstrip('/'), tape) for n, folder, tape in found}


def build(number):
    folder, tape = chapters()[number]
    out = m100 / 'build' / folder
    out.mkdir(parents=True, exist_ok=True)
    env = dict(os.environ, PYTHONDONTWRITEBYTECODE='1')
    at = out.relative_to(m100).as_posix()
    for step in ([sys.executable, 'tools/export8001.py', os.path.abspath(os.environ['CAVESTORY']), at, str(number)],
                 [sys.executable, 'tools/asm.py', f'game/{tape.lower()}.asm', f'{at}/cave.bin', f'{at}/cave.json']):
        done = subprocess.run(step, cwd=m100, env=env, capture_output=True, text=True)
        if done.returncode:
            return number, tape, None, (done.stderr or done.stdout).strip().split('\n')[-1]
    names = json.loads((out / 'cave.json').read_text())
    used = names['ramend'] - names['load'] + names['top'] - names['kept']
    free = names['top'] - names['load'] - used
    if free < 0:
        return number, tape, free, 'too big'
    return number, tape, free, ''


if __name__ == '__main__':
    wanted = [int(a) for a in sys.argv[1:]] or list(chapters())
    failed = False
    with ProcessPoolExecutor() as pool:
        for number, tape, free, error in pool.map(build, wanted):
            print(f'{number:3} {tape:7}', error or f'{free} bytes free')
            failed |= bool(error)
    listed = [{'number': n, 'folder': f, 'tape': t} for n, (f, t) in chapters().items() if (m100 / 'build' / f / 'cave.bin').exists()]
    (m100 / 'build/programs.json').write_text(json.dumps(listed))
    sys.exit(failed)
