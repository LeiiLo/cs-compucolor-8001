# Cave Story on the Compucolor 8001

Cave Story as a demake for the Compucolor 8001, a colour computer that came out in December 1976,
fifty years before this. The whole game, in colour, in 32K of RAM: all ten chapters of the main
story to its normal ending, and the Sanctuary beyond it to the best ending and the credits.

![The title and the First Cave, on the 8001](docs/screenshot.png)

## Play
Open **https://leiilo.github.io/cs-compucolor-8001/** (or download `index.html` and open it).

## Controls
Press **jump** to start. Touch buttons on a phone, where a thumb can slide from one arrow to another, the
corner of the arrows (or the **Menu**) swaps them for a joystick, and ⛶ fills the screen; on a computer: arrows, Z jump, C hop, X fire, P
pause, M map, A and S change weapon, V changes the view. Down goes through doors and talks.

There are three views, and the new one's name shows for two seconds when you change. **Glide**, the
normal one, rests while you turn or walk a little and slides on when you see little ahead. **Follow**, as
in the Model 100 version, keeps close behind your steps. **Pages** stands still until you near its edge,
then jumps. In fights with big enemies and in scenes all three look alike. Part 4A has Follow only.

The 8001's keyboard cannot tell when a key is let go. The game itself takes an arrow as "start
walking" and the same arrow as "stop"; the page sends that stop for you when you let go (you can turn
this off in the **Menu**).

At the end of a chapter the next "tape" loads by itself. The **Menu** also starts any of them.

## The machine
An 8080 at 2 MHz, 32K of RAM, a screen of 80 x 25 characters in eight colours, each character cell
2 x 4 blocks. The game's picture is 96 x 64 pixels. The 8001 has only a bell: it rings when you are
hurt and when a weapon gains a level (not in parts 3C and 4A, which have no memory to spare). The game keeps about its intended 16 frames a second by leaving
pictures out: the screen is redrawn some 13 times a second in quiet places and 5 to 7 in busy ones. The
play page's menu can run the processor 2 or 3 times as fast, which no real 8001 could.

## What is known and what is not
- The screen, memory and key codes are as in the 8001's manual.
- The ports of its timer and keyboard chip are from ISC's schematic of the CPU board (published by
  Herb Johnson at retrotechnology.com), and the keyboard's codes from the manual: see the top of
  `port/keys8001.inc`.
- **It has never run on a real 8001**, only on the emulator here. Timing, the keyboard's answer signal
  and the bell are the likeliest places for surprises: which way its line is driven is inferred, and
  its pitch on the play page is a guess.
- The colours are ours. The version it began from, for the TRS-80 Model 100, is in black and white.
  Ground is coloured by its kind and the area, water blue and spikes red; Quote is red; what hurts is
  magenta; each character who speaks has a colour, which their words have too. In the first part of
  chapter 4, which has no room to spare, creatures colour coarser blocks and there is no bell.

## What is here
- `index.html`: the play page, made from the files below.
- `emu/`: an 8080, and as much of a Compucolor 8001 as the game touches.
- `m100/game/`, `m100/tools/`: the game and what turns your copy of Cave Story into it. It began as a
  demake for the TRS-80 Model 100.
- `port/`: what moves it to the 8001 (`port.py` says each change), with the 8001's own code.
- `test/`: the tests.

## Building it yourself
Python 3 and, for the tests, Node. `CAVESTORY` is the folder with the game's `data/` and program.

    CAVESTORY=/path/to/CaveStory python3 build.py            # all the programs, into m100/build/
    python3 tools/make_page.py page.html --ready             # one page with them in it
    node test/keys.js; node test/speed.js

`test/lockstep.js` runs each chapter side by side with the unchanged Model 100 program on the same
keys and compares the game's state and picture at every frame. It needs that program's own source,
which is not here.

## Credits
Cave Story is by Studio Pixel (Daisuke "Pixel" Amaya) and published by Nicalis. This is a fan
project, not connected with either, and `index.html` holds the game's rooms and dialogue, converted from it (English text:
Aeon Genesis, as revised by AGTP). Code from others is listed in
`THIRD-PARTY.md`.

The code is © 2026 LeiiLo, under the MIT licence (`LICENSE`). If you copy it or build on it, keep that
copyright line, with this repository's address, and the licence text.
