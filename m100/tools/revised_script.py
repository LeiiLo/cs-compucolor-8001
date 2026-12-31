#!/usr/bin/env python3
"""Make a copy of the English game data with the revised (AGTP+) script.

    python3 tools/revised_script.py GAME_DIR PATCH_DIR HPATCHZ OUT_DIR

GAME_DIR   cavestoryen/CaveStory from the archive.org item cave-story-freeware
PATCH_DIR  doukutsu-en2-unip from cs_classic_agtpp_20220724
HPATCHZ    built from github.com/sisong/HDiffPatch
OUT_DIR    must not exist yet

Only the .tsc scripts are patched. Expect 82 patched, 0 failed.
"""
import os
import shutil
import subprocess
import sys


def files(root):
    for folder, _, names in os.walk(root):
        for name in names:
            yield os.path.relpath(os.path.join(folder, name), root)


def main():
    game, patches, hpatchz, out = sys.argv[1:5]
    shutil.copytree(os.path.realpath(game), out)      # refuses an existing folder
    by_name = {path.lower(): os.path.join(out, path) for path in files(out)}
    done = failed = 0
    for path in files(patches):
        if not path.lower().endswith('.tsc.hdiff'):
            continue
        target = by_name.get(path[:-len('.hdiff')].lower())
        ok = target and subprocess.run(
            [hpatchz, '-f', target, os.path.join(patches, path), target + '.new'],
            capture_output=True).returncode == 0
        if ok:
            os.replace(target + '.new', target)
            done += 1
        else:
            failed += 1
            print('failed:', path)
    print(f'{done} patched, {failed} failed')
    sys.exit(bool(failed))


if __name__ == '__main__':
    main()
