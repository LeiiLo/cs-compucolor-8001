#!/usr/bin/env python3
"""Run scripted keys through the original game's logic and return its state.

Needs a local copy of CSE2-portable (not in this repository) built headless:

    patch -p1 < driver.patch
    cmake -B build -DCMAKE_BUILD_TYPE=Release -DBACKEND_RENDERER=Software \
        -DBACKEND_AUDIO=Null -DBACKEND_PLATFORM=Null -DFORCE_LOCAL_LIBS=ON -DDOCONFIG=OFF
    cmake --build build -j8

Usage: oracle.py CSE2_DIR/game_english    checks the values the plan relies on.
Positions are in 1/512 of an original pixel, 50 ticks a second.
"""
import re, subprocess, sys

START = 'keys - 200\nkeys z 2\nkeys - 60\nkeys z 2\nkeys - 120\n'  # through the title


def run(game, script):
    """Return one dict a logged tick; 'npcs' lists every object, drops included
    (1 experience, 87 heart), and 'shots' his shots."""
    r = subprocess.run(['./CSE2'], input=START + script + 'end\n', capture_output=True,
                       text=True, cwd=game, timeout=60)
    ticks = []
    for line in r.stdout.splitlines():
        if line.startswith(('flag ', 'attr ')):
            continue
        line, *shots = line.split(' >')
        line, _, gun = line.partition(' level')
        head, *rest = line.split(' |')
        t = {k: int(v) for k, v in re.findall(r' (script|s|xm|ym|x|y|life|shock|run|air)(-?\d+)', head)}
        t['flag'] = int(re.search(r' f([0-9a-f]+)', head).group(1), 16)
        t['npcs'] = [dict([('type', int(n.split('#')[0]))] + [(k, int(v)) for k, v in
                     re.findall(r' (x|y|act|w|c|life|d)(-?\d+)', n)]) for n in rest]
        t['level'], t['exp'] = (int(n) for n in gun.split(' exp'))
        t['shots'] = [dict([('type', int(s.split(' ')[0]))] + [(k, int(v)) for k, v in
                      re.findall(r' (x|y|d|c|i)(-?\d+)', s)]) for s in shots]
        ticks.append(t)
    if r.returncode or not ticks:
        raise RuntimeError(f'exit {r.returncode}: {r.stderr[-300:]}')
    return ticks


def flags(game, script, numbers):
    """Story flags after the script: {number: bool}."""
    ask = ''.join(f'flag {n}\n' for n in numbers)
    r = subprocess.run(['./CSE2'], input=START + script + ask + 'end\n', capture_output=True,
                       text=True, cwd=game, timeout=60, check=True)
    return {int(n): v == '1' for n, v in re.findall(r'^flag (\d+) ([01])$', r.stdout, re.M)}


def rise(game, hold):
    t = run(game, f'warp 14 0 10 7\nkeys - 60\nlog 1\nkeys - 1\nkeys z {hold}\nkeys - {90 - hold}\n')
    return (t[0]['y'] - min(v['y'] for v in t)) / 1024  # our pixels


def main(game):
    held, tapped = rise(game, 60), rise(game, 1)
    walk = max(v['xm'] for v in run(game, 'warp 14 0 4 7\nkeys - 60\nlog 1\nkeys r 60\n'))
    speed = walk / 1024 * 50
    fight = run(game, 'arms 2 0\nwarp 14 0 16 7\nnpc 68 5 7\nkeys - 5\nlog 1\nkeys - 600\n')
    boss = [next(n for n in v['npcs'] if n['type'] == 68) for v in fight if v['npcs']]
    jump = next(n for n in boss if n['act'] == 4)
    a, b = next((a, b) for a, b in zip(fight, fight[1:]) if b['life'] < a['life'])
    print(f'jump held {held} px, tapped {tapped} px; walk {speed:.1f} px/s; '
          f'Balrog jumps on charge {jump["c"]}, grab {a["life"] - b["life"]}, safe {b["shock"]} ticks')
    assert 24 <= held <= 28 and tapped < 16 and 38 <= speed <= 41
    assert jump['c'] == 3 and a['life'] - b['life'] == 2 and b['shock'] == 128


if __name__ == '__main__':
    main(sys.argv[1])
