#!/usr/bin/env python3
"""Try each fault in its own copy of the project, side by side, and say which tests notice.

Usage: fault.py FAULTS.py TEST...
FAULTS.py sets faults = [(name, path, old text, new text), ...]
"""
import os
import re
import runpy
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
WORK = ROOT.parent
ENV = {**os.environ, 'SBASM': f'{WORK}/tools/sbasm/sbasm3/sbasm.py', 'CLOUDT': f'{WORK}/tools/cloudt',
       'SALVADOR': f'{WORK}/tools/salvador', 'CAVESTORY': f'{WORK}/study/agtpp/game'}


def failures(fault, tests):
    """What fails with this fault: test names, or why it could not be tried."""
    _, path, old, new = fault
    with tempfile.TemporaryDirectory() as scratch:
        copy = Path(scratch) / 'copy'
        shutil.copytree(ROOT, copy, ignore=shutil.ignore_patterns('.git', '.superpowers', 'docs'))
        (copy / 'docs').mkdir()
        shutil.copy(ROOT / 'docs/SAVE-FORMAT.md', copy / 'docs')    # which tests/save.cjs reads
        text = (copy / path).read_text()
        if old not in text:
            return ['TEXT NOT FOUND']
        (copy / path).write_text(text.replace(old, new, 1))
        build = subprocess.run(['game/build.sh'], cwd=copy, env=ENV, capture_output=True, text=True)
        if build.returncode:
            return ['BUILD FAILED: ' + (build.stdout + build.stderr).strip().splitlines()[-1]]
        found = []
        for test in tests:
            command = ['node', '--test', test] if test.endswith('cjs') else ['python3', test]
            try:
                out = subprocess.run(command, cwd=copy, env=ENV, capture_output=True, text=True, timeout=240)
            except subprocess.TimeoutExpired:
                found.append(f'{test} does not end')
                continue
            names = re.findall(r'^(?:not ok \d+ - |FAIL: )(.*)', out.stdout + out.stderr, re.M)
            found += names or ([test] if out.returncode else [])
            if found:
                break
        return found


def main(faults, *tests):
    faults = runpy.run_path(faults)['faults']
    broken = failures(('no fault', 'game/main.asm', '', ''), tests)
    if broken:
        sys.exit(f'Without any fault these fail already: {broken}')
    with ThreadPoolExecutor(3) as pool:
        for fault, found in zip(faults, pool.map(lambda fault: failures(fault, tests), faults)):
            print(f"{fault[0]}: {' | '.join(name[:60] for name in found) or '*** NOT CAUGHT ***'}", flush=True)


if __name__ == '__main__':
    main(*sys.argv[1:])
