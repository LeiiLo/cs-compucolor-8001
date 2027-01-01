"""Make m100/ from the Model 100 version:  python3 port/port.py MODEL100_CHECKOUT [COMMIT]

Takes game/ and tools/ of that commit (port/commit names the last one used) and turns them into the
8001's program: our screen and keys in place of theirs, the program moved to where the 8001 has its
RAM, and what only the Model 100 has taken out. Every change must find what it changes, so that a
new version of theirs cannot go through half ported. Recordings for the tests go to test/recordings.
"""
import json
import re
import shutil
import subprocess
import sys
from pathlib import Path

root = Path(__file__).resolve().parent.parent
theirs = Path(sys.argv[1]).resolve()
commit = sys.argv[2] if len(sys.argv) > 2 else (root / 'port/commit').read_text().strip()
commit = subprocess.run(['git', '-C', theirs, 'rev-parse', commit], check=True, capture_output=True, text=True).stdout.strip()
out = root / 'm100'
shutil.rmtree(out, ignore_errors=True)
out.mkdir()


def take(*paths):
    archive = subprocess.run(['git', '-C', theirs, 'archive', commit, *paths], check=True, capture_output=True).stdout
    subprocess.run(['tar', '-x', '-C', out], input=archive, check=True)


take('game', 'tools')
# Their repairs that are not yet in that commit, one by one. Nothing happens for one that it has.
for repair in [line.split()[0] for line in (root / 'port/repairs').read_text().splitlines() if line]:
    if subprocess.run(['git', '-C', theirs, 'merge-base', '--is-ancestor', repair, commit]).returncode:
        change = subprocess.run(['git', '-C', theirs, 'show', '--format=', repair, '--', 'game'], check=True, capture_output=True).stdout
        subprocess.run(['patch', '-p1', '--quiet', '--no-backup-if-mismatch', '-d', out], input=change, check=True)
# their housekeeping and their Model 100 test tools
for name in ('backup.sh', 'session_log.py', 'phone.cjs', 'phone'):
    subprocess.run(['rm', '-rf', out / 'tools' / name], check=True)
for name in ('asm.py', 'zx0.py', 'export8001.py'):
    shutil.copy(root / 'port' / name, out / 'tools' / name)
for name in ('screen8001.inc', 'keys8001.inc', 'color8001.inc', 'view8001.inc'):
    shutil.copy(root / 'port' / name, out / 'game' / name)
for name in ('keys.inc', 'lcd.inc'):
    (out / 'game' / name).unlink()


def read(name):
    return (out / name).read_text(encoding='latin1')


def write(name, text):
    (out / name).write_text(text, encoding='latin1')


def edit(name, old, new, times=1):
    text = read(name)
    found = text.count(old)
    if found < times or times == 1 and found != 1:
        sys.exit(f'{name}: {found} of {times} of {old!r}')
    write(name, text.replace(old, new))


def replace(name, start, end, new, keep_end=True):
    """From the text start up to the text end."""
    text = read(name)
    a = text.find(start)
    b = text.find(end, a + len(start))
    if a < 0 or b < 0 or text.count(start) != 1:
        sys.exit(f'{name}: no block from {start!r} to {end!r}')
    write(name, text[:a] + new + text[b if keep_end else b + len(end):])


m = 'game/main.asm'
# Where things lie. The 25-line screen takes $8000 to $8fff; all above is RAM.
edit(m, 'LOAD    .eq     $8500', 'LOAD    .eq     $9000            ; the 8001 with 25 lines: its screen ends at $8fff')
edit(m, "TOP     .eq     $f5f0            ; the ROM's own RAM starts here", 'TOP     .eq     $fff0')
edit(m, 'BLOCKS  .eq     $f100', 'BLOCKS  .eq     $fb00')
# Their checks of what lies before BLOCKS, and the ends of the gaps there, move with it: $a00 up.
text, found = re.subn(r'(\*>|GAP\dEND[ \t]+\.eq[ \t]+)\$F([2-5])00\b', lambda f: f'{f[1]}${0xfa00 + int(f[2]) * 0x100:X}', read(m))
assert found >= 4, found
write(m, text)
# The start: the stack lies in the screen's scratch memory, below the program.
edit(m, 'Entry:\n', 'Entry:\n        di\n        lxi     sp,LOAD\n')
replace(m, '        rim\n        ani     7\n        ori     8\n', '        call    EmptyPanel\n', '')
edit(m, '        sta     LastKeys         ; one held since BASIC is not a press\n', '')
text = read(m)
a = text.index('\nExit:\n') + 1
b = text.index('\n        ret\n', a) + len('\n        ret\n')
write(m, text[:a] + 'Exit:\n        call    GiveBack\n        jmp     0                ; back to the CRT operating system, as CPU RESET would\n' + text[b:])
replace(m, '; Make the machine ours: at the start', '        .do     CHAPTER>2\n; It was off.', '')
# Power off and on again is the Model 100's alone.
text = read(m)
a = text.index('        .do     CHAPTER>2\n; It was off.')
b = text.index('; Give the ROM its hook', a)
write(m, text[:a] + text[b:])
replace(m, '; Give the ROM its hook', 'WaitFrame:\n', '')
edit(m, 'WaitFrame:\n        rim\n        ani     7\n        cpi     OURMASK\n        .do     CHAPTER>2\n        cnz     SwitchedOn\n        .el\n        cnz     TakeOver\n        .fi\n', 'WaitFrame:\n')
edit(m, "        xra     a                ; the keys are the script's\n        sta     Keys\n        sta     Pressed\n",
     "        xra     a                ; the keys are the script's\n        sta     Keys\n        sta     Pressed\n        sta     LastKeys         ; and he stands\n        sta     JumpLeft\n")
# Faded: on the LCD all dots dark, here none lit.
edit(m, 'PaintDark:\n        lxi     h,Frame\n        lxi     b,HIGH*STRIDE\n        mvi     e,$ff\n', 'PaintDark:\n        lxi     h,Frame\n        lxi     b,HIGH*STRIDE\n        mvi     e,0\n')
# The timer is asked while painting too.
edit(m, '        call    PaintMap\n', '        call    PaintMap\n        call    PaintColors\n        call    PeekKeys         ; often, for the timer\'s sake\n')
edit(m, '        .in     game/keys.inc\n        .in     game/lcd.inc\n', '        .in     game/keys8001.inc\n        .in     game/screen8001.inc\n')
# The screen holds what it shows; only chapter 1 has other use for that room.
edit(m, 'LCDShadow .bs   768              ; what the LCD shows\n', '        .do     ONCEONLY\nLCDShadow .bs   768              ; what the LCD had: here only the talk that is kept there\n        .fi\n')

# The panel: letters are the machine's own, and beside the view is a line of blocks.
p = 'game/panel.inc'
replace(p, '        mvi     a,$42            ; column 46', '; Draw changed letters', '''        lxi     h,BARAT          ; the line: the left half of each cell
        lxi     d,159
        mvi     c,16
BarRow: mvi     m,$0f
        inx     h
        mvi     m,PLOTTED
        dad     d
        dcr     c
        jnz     BarRow
        ret

''')
replace(p, '; Draw letter A at the place', '; Clear all lines but the place.', '''; Draw letter A at the place on the screen of the cell at HL.
DrawCell:
        push    psw
        mov     a,l
        sui     #Panel
        mvi     b,$ff
FindLine:
        inr     b
        sui     WIDE
        jnc     FindLine
        adi     WIDE
        add     a
        mov     c,a              ; twice the column
        lda     Message          ; its colour: what is said is in the speaker's, what is listed
        ora     a                ; (the pause, the title) is white, and the rest goes by the line
        lda     TalkInk
        jnz     Words
        lda     Paused
        lxi     h,AtTitle
        ora     m
        jz      ItsOwn
        mvi     a,7
Words:  mov     h,a
        mov     a,b
        cpi     TEXTLINE
        mov     a,h
        jnc     HaveInk
ItsOwn: mov     e,b
        mvi     d,0
        lxi     h,LineColors
        dad     d
        mov     a,m
HaveInk:
        sta     CurColor
        mov     a,b
        add     a
        mov     e,a
        mvi     d,0
        lxi     h,PanelRows
        dad     d
        mov     e,m
        inx     h
        mov     d,m
        mov     l,c
        mvi     h,0
        dad     d
        pop     psw
        mov     m,a
        inx     h
        lda     CurColor
        mov     m,a
        ret
; Rows 4, 6, ... 18 of the screen, from column 53.
PanelRows:
        .dw     SCREEN+746,SCREEN+1066,SCREEN+1386,SCREEN+1706,SCREEN+2026,SCREEN+2346,SCREEN+2666,SCREEN+2986

''')

text, n = re.subn(r'^        ei\n', '', read('game/thing.inc'), flags=re.M)   # interrupts stay off
assert n
write('game/thing.inc', text)

# The 8001 has only a bell, so all of the sound goes, which makes room: every call of PlaySound (with
# a bare ret behind them they did nothing), the sound's number where A is loaded again right after, the
# writing of pitches, and the bytes all this was kept in.
calls = 0
CALL = re.compile(r'^(\w+:?)?([ \t]+)(call|jmp|c[zc]|cn[zc]|j[zc]|jn[zc])[ \t]+PlaySound[ \t]*(;.*)?$')


def silence(lines):
    global calls
    out_lines = []
    for i, line in enumerate(lines):
        found = CALL.match(line)
        if found:
            calls += 1
            label, space, op = found[1] or '', found[2], found[3]
            if op == 'call' and out_lines and re.match(r'^[ \t]+mvi[ \t]+a,', out_lines[-1]) \
                    and re.match(r'^[ \t]+(mvi[ \t]+a,|lda[ \t]|xra[ \t]+a\b)', lines[i + 1]):
                out_lines.pop()                      # the number of the sound
            if op.startswith('c'):
                line = label
            else:
                line = f'{label}{space}{"ret" if op == "jmp" else "r" + op[1:]}'
            if not line:
                continue
        elif re.match(r'^[ \t]+sta[ \t]+Sound\d+\+\d', line):
            continue
        out_lines.append(line)
    return out_lines


s = read('game/sound.inc')
equates = re.findall(r'^(?:\s+\.(?:do|el|fi)\b.*|\w+\s+\.eq\s+.*)$', s[:s.index('\nPlaySound:')], re.M)
write('game/sound.inc', '; The 8001 has only a bell, so the sounds of the Model 100 are left out.\n' + '\n'.join(equates) + '\n')
for path in [out / m, *sorted((out / 'game').glob('*.inc'))]:
    path.write_text('\n'.join(silence(path.read_text(encoding='latin1').split('\n'))), encoding='latin1')
assert calls > 100, calls
text = read(m)
for name in ('SoundNow', 'SoundLeft', 'SoundAt', 'SoundTone', 'SoundStep'):
    text, n = re.subn(rf'^{name}[ \t]+\.bs[ \t]+\d+.*\n', '', text, flags=re.M)
    assert n, name
write(m, text)

# The bell, for two of the sounds that went: being hurt, and a weapon's new level. See keys8001.inc.
edit('game/enemies.inc', '        mvi     m,SAFEFRAMES\n        sta     Inspecting\n', '        mvi     m,SAFEFRAMES\n        sta     Inspecting\n        .do     NOBELL\n        .el\n        call    Ring\n        .fi\n')
edit('game/enemies.inc', '\nKeepEnergy:\n', '\n        .do     NOBELL\n        .el\n        call    Ring\n        .fi\nKeepEnergy:\n')

# Colour: the hooks into their painting. See color8001.inc.
edit(m, '        .in     game/screen8001.inc\n', '        .in     game/screen8001.inc\n        .in     game/color8001.inc\n')

# Three views, chosen with V. See view8001.inc.
edit(m, '        .in     game/color8001.inc\n', '        .in     game/color8001.inc\n        .in     game/view8001.inc\n')
v = 'game/view.inc'
edit(v, '        call    AcrossCamera\n', '        .do     CHAPTER=6\n        call    AcrossCamera\n        .el\n        call    ViewAcross\n        .fi\n')
edit(v, '        dad     d\n        mov     a,h\n        ora     a\n        jp      NotAtLeft\n', '        dad     d\nClampCamera:\n        mov     a,h\n        ora     a\n        jp      NotAtLeft\n')
edit(v, '        call    AtMostHL\n        .fi\n        shld    CameraX\n', '        call    AtMostHL\n        .fi\n        shld    CameraX\n        .do     CHAPTER=6\n        .el\n        shld    ViewX\n        .fi\n')
t = 'game/map.inc'
edit(t, '\nLoadStage:\n', '\nLoadStage:\n        call    StageColors\n')
t = 'game/thing.inc'
edit(t, '\nDrawThings:\n', '\nDrawThings:\n        call    TintPlain\n')
edit(t, '\nDrawThing:\n', '\nDrawThing:\n        call    TintKind\n')
edit('game/view.inc', '\nDrawPlayer:\n', '\nDrawPlayer:\n        call    TintQuote\n')
edit('game/view.inc', '        mov     c,a              ; C = place down + 8\n', '        mov     c,a              ; C = place down + 8\n        call    Tint\n')
edit(t, '\nSetColumns:\n', '''\nSetColumns:
        push    psw              ; so many squares of colour
        adi     3
        rrc
        rrc
        ani     $3f
        sta     TintWide
        pop     psw
''')
edit('game/weapon.inc', '\nDrawShots:\n', '\nDrawShots:\n        call    TintShots\n')
edit('game/save.inc', '        lxi     d,Frame\n        call    Unpack\n        call    SendChanged\n', '        lxi     d,Frame\n        call    Unpack\n        call    TitleColors\n        call    SendChanged\n')
edit('game/minimap.inc', '\nShowMap:\n', '\nShowMap:\n        call    MapColors\n')
# Chapter 1 leaves a picture out when it is late, as the later chapters do: the 8001 takes longer to
# draw one than the Model 100, and the game is to keep its speed.
edit(m, 'Paint:\n        .do     CHAPTER>1\n', 'Paint:\n        .do     CHAPTER=1\n        lda     Behind\n        cpi     5\n        jnc     StandStill\n        .fi\n        .do     CHAPTER>1\n')

# The timer is asked in the long loops too, so that few ticks are noticed late.
edit('game/map.inc', 'PaintRow:\n        sta     RowsLeft\n', 'PaintRow:\n        sta     RowsLeft\n        call    PeekSafe\n')
edit('game/thing.inc', '\nUpdateThis:\n', '\nUpdateThis:\n        call    PeekSafe\n', times=read('game/thing.inc').count('\nUpdateThis:\n'))
edit('game/thing.inc', '\nDrawThing:\n', '\nDrawThing:\n        call    PeekSafe\n')
edit(m, '        call    Shoot\n', '        call    Shoot\n        call    PeekSafe\n')
text = read(m)
a = text.index('\nWaitFrame:\n') + 1
b = text.index('        lda     Ticks\n', a)
write(m, text[:a] + 'WaitFrame:\n        call    PeekInWait\n' + text[b:])

# The next tape. There they leave the line that loads it among the Model 100's waiting keys: at an
# address that here is in the saves. So the game only goes back to the operating system, and whoever
# loads tapes (our page does it by itself) brings the next one.
t = 'game/script.inc'
replace(t, 'OnNXT:\n', '        jmp     Exit\n', 'OnNXT:\n        pop     h\n        pop     h\n')
for name in ('game/script.inc', 'game/thing.inc'):
    text = re.sub(r"^[ \t]+\.as[ \t]+'CLOADM\"CAV\w+\":CALL\d+'\n", '', read(name), flags=re.M)
    text = re.sub(r'^NextTape:\n|^[ \t]+\.db[ \t]+13\n(?=NEXTLONG)|^NEXTLONG[^\n]*\n|^[ \t]+\.bs[ \t]+79-NEXTLONG,0\n', '', text, flags=re.M)
    write(name, text)
assert not any('CLOADM' in read(name) or 'NextTape' in read(name) for name in ('game/script.inc', 'game/thing.inc'))
tapes = 0
for path in sorted((out / 'tools').glob('*.py')):
    name = path.relative_to(out).as_posix()
    text, n = re.subn(r'Put in the tape (\w+), press its Play key, then Space\.', r'Next comes the tape \1. Press Z.', read(name))
    tapes += n
    write(name, text)
assert tapes >= 10, tapes

# A fault of theirs: chapter 2 enters its first room, and shows the panel, before it has read what
# chapter 1 left, so it says Life 0/0 until he is hurt. Show it again once it is read.
edit(m, '        mvi     a,FLAG431        ; of this game there is no save yet\n        call    ClearFlag\n',
     '        mvi     a,FLAG431        ; of this game there is no save yet\n        call    ClearFlag\n        .do     CHAPTER=2\n        call    PanelStatus\n        .fi\n')

# Their script changes are written against the later revision of the English translation (AGTP+). The
# freeware as most people download it words two places otherwise: match those by their words without
# regard to case and lines (their beginning is enough), or a command by its name.
t = 'tools/export.py'
# and quote no more of the game's dialogue than it takes to find the place
text, n = re.subn(r"'Use it on the [^']*'", "'Use it on the'", read('tools/labyrinth.py'))
assert n == 2, n
write('tools/labyrinth.py', text)
edit(t, '            at = event.index(command) - sum(earlier)', '            at = found_at(event, command) - sum(earlier)')
edit(t, '\ndef main():', '''
def found_at(event, command):
    if command in event:
        return event.index(command)
    plain = lambda text: ' '.join(text.lower().split())
    for at, item in enumerate(event):
        if item[0] == command[0] and (plain(item[1]).startswith(plain(command[1])) if command[0] == 'text' else item[1] == command[1]):
            return at
    raise ValueError(f'the script has no {command}')


def main():''')

# A message closes: what is said next is nobody's until it names them.
edit('game/script.inc', 'CloseMessage:\n        lxi     h,Message\n        mov     a,m\n        ora     a\n        rz\n        mvi     m,0\n',
     'CloseMessage:\n        lxi     h,Message\n        mov     a,m\n        ora     a\n        rz\n        mvi     m,0\n        mvi     a,7\n        sta     TalkInk\n')

# Who talks has their colour.
edit('game/script.inc', '        lxi     h,WhoNames\n        dad     d\n        mvi     c,WHOLINE\n',
     '        lxi     h,WhoNames\n        dad     d\n        call    SpeakerColor\n        mvi     c,WHOLINE\n')

# Tape to tape, in their versions from chapter 11 on: the same key buffer at the end of a chapter, and
# their words for it. Ours leaves for the operating system, and our page loads the next tape.
if (out / 'game/ontape.inc').exists():
    replace('game/ontape.inc', 'OnTAPE:\n', '        jmp     Exit\n        .fi\n', 'OnTAPE:\n        pop     h\n        pop     h\n        jmp     Exit\n', keep_end=False)
    edit('tools/export.py', "f'Put in the tape {GOES_ON[chapter.CHAPTER]}, press {play} Space.'", "f'Next comes the tape {GOES_ON[chapter.CHAPTER]}. Press Z.'")

# The words that name keys and the Model 100.
# Four lines of 23 letters, wrapped at the spaces.
KEYS1 = 'Arrow: walk/stop M: map Z: jump C: hop X: fire P: items, pause, quit Down: talk, open, read'
KEYS2 = 'Arrow: walk/stop M: map Z: jump C: hop X: fire A/S: weapon  P: pause Down: talk, open, read'
for path in [out / 'game/save.inc', *sorted((out / 'tools').glob('*.py'))]:
    name = path.relative_to(out).as_posix()
    text = read(name)
    new = re.sub(r"(KeysText \.az\s+)\"[^\"]*\"", lambda f: f'{f[1]}"{KEYS1}"', text)
    new = re.sub(r"('KeysText': )'[^']*'", lambda f: f"{f[1]}'{KEYS2 if 'A/S' in f[0] else KEYS1}'", new)
    new = new.replace('  Quit to BASIC', '  Quit')
    if new != text:
        write(name, new)

(root / 'port/commit').write_text(commit + '\n')

# The keys of their recorded playthroughs, and the records each chapter begins from, for our tests.
recordings = root / 'test/recordings'
shutil.rmtree(recordings, ignore_errors=True)
recordings.mkdir(parents=True)
names = subprocess.run(['git', '-C', theirs, 'ls-tree', '-r', '--name-only', commit, 'tests'], check=True, capture_output=True, text=True).stdout.split()
for name in names:
    if name.endswith('.txt') and re.search(r'/(playthrough|without|keys\d?)\.txt$', name):
        parts = name.split('/')
        chapter = parts[-2] if len(parts) > 2 else 'opening'
        text = subprocess.run(['git', '-C', theirs, 'show', f'{commit}:{name}'], check=True, capture_output=True).stdout
        (recordings / f'{chapter}-{parts[-1]}').write_bytes(text)
# The record each program leaves, as their replay.cjs has it: where (with their BLOCKS) and what.
js = subprocess.run(['git', '-C', theirs, 'show', f'{commit}:tests/replay.cjs'], check=True, capture_output=True, text=True).stdout
records = {}
for name, at, strings in re.findall(r"^const (\w+) = \[(0x[0-9a-f]+), ((?:'[0-9a-f]*'(?:\s*\+\s*)?)+)\];", js, re.M):
    records[name] = [int(at, 16), ''.join(re.findall(r"'([0-9a-f]*)'", strings))]
(recordings / 'records.json').write_text(json.dumps(records, indent=1))
print('ported', commit[:10], len(records), 'records')
