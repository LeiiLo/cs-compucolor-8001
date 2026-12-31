"""Build the Model 100 version's own programs, untouched, beside ours, to compare with:
python3 port/original.py MODEL100_CHECKOUT     (CAVESTORY and SALVADOR as for build.py)
Each must be their program byte for byte, by their checksum. They go to m100/build/original/."""
import os
import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor
from hashlib import sha256
from pathlib import Path

root = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(root))
from build import chapters  # noqa: E402

out = root / 'm100/build/original'
env = dict(os.environ, PYTHONDONTWRITEBYTECODE='1')


def one(number):
    folder, tape = chapters()[number]
    at = f'build/{folder}'.rstrip('/')
    (out / at).mkdir(parents=True, exist_ok=True)
    subprocess.run([sys.executable, 'tools/export.py', os.path.abspath(os.environ['CAVESTORY']), at, '--chapter', str(number)], cwd=out, env=env, check=True, capture_output=True)
    subprocess.run([sys.executable, root / 'port/asm.py', f'game/{tape.lower()}.asm', f'{at}/cave.bin', f'{at}/cave.json'], cwd=out, env=env, check=True, capture_output=True)
    sum_ = out / f'tests/chapter{number}.sha256'
    if not sum_.exists():
        return number, 'no checksum of theirs'
    return number, 'theirs' if sha256((out / at / 'cave.bin').read_bytes()).hexdigest() == sum_.read_text().split()[0] else 'NOT theirs'


if __name__ == '__main__':
    out.mkdir(parents=True, exist_ok=True)
    commit = (root / 'port/commit').read_text().strip()
    archive = subprocess.run(['git', '-C', sys.argv[1], 'archive', commit, 'game', 'tools', 'tests'], check=True, capture_output=True).stdout
    subprocess.run(['tar', '-x', '-C', out], input=archive, check=True)
    for repair in [line.split()[0] for line in (root / 'port/repairs').read_text().splitlines() if line]:
        if subprocess.run(['git', '-C', sys.argv[1], 'merge-base', '--is-ancestor', repair, commit]).returncode:
            change = subprocess.run(['git', '-C', sys.argv[1], 'show', '--format=', repair, '--', 'game', 'tests/*.sha256'], check=True, capture_output=True).stdout
            subprocess.run(['patch', '-p1', '--quiet', '--no-backup-if-mismatch', '-d', out], input=change, check=True)
    with ProcessPoolExecutor() as pool:
        print(' '.join(f'{n}:{said}' for n, said in pool.map(one, chapters())))
