// For ports of this game to other machines: what the keys were at each frame of a play, and in which frames nothing was drawn.
//   CHAPTER=6 node tools/portkeys.cjs OUT_DIR [NAME]
// writes OUT_DIR/chapterNAME-keys.txt and chapterNAME-not-drawn.txt from the play that tests/replay.cjs finds for that program (WITHOUT=1: its other one).
const fs = require('node:fs');
const path = require('node:path');
const {load, frames, read, FILE} = require('../tests/replay.cjs');
const N = +process.env.CHAPTER, [out, name = ['1', '2', '3a', '3b', '3c', '4a', '4b', '4c'][N - 1] ?? `${N}`] = process.argv.slice(2);
const m = load(), word = n => m.ram(n) | m.ram(n, 1) << 8, hex = n => n.toString(16).padStart(4, '0');
const drew = [], scenes = [];
let runs = [], first = null, pass = 0;
m.onExec('Playing', () => {
    first ??= hex(word('Seed'));
    drew[pass++] = false;
    const text = ['Keys', 'Pressed', 'ChangesNow'].map((of, i) => i < 2 || m.ram(of) ? m.ram(of).toString(16) : null).filter(v => v !== null).join('.');
    if (runs.at(-1)?.[0] === text) runs.at(-1)[1]++; else runs.push([text, 1]);
});
m.onExec('DrawShots', () => { if (pass) drew[pass - 1] = true; });
const play = frames(m), wrap = words => words.join(' ').replace(/(.{1,115})( |$)/g, '$1\n').trimEnd();
for (const part of fs.readFileSync(FILE, 'utf8').split(/^# /m).slice(1)) {
    const scene = part.split('\n')[0], head = `# ${scene} FrameCount ${hex(word('FrameCount'))} Seed ${hex(word('Seed'))} pass ${pass}`;
    for (const keys of read(part.slice(scene.length))) play(keys);
    scenes.push(head, wrap(runs.map(([text, n]) => text + (n > 1 ? `*${n}` : ''))));
    runs = [];
}
const gaps = [];
drew.forEach((done, i) => { if (!done) { if (gaps.at(-1)?.[1] === i - 1) gaps.at(-1)[1] = i; else gaps.push([i, i]); } });
const keys = `chapter${name}-keys.txt`, from = path.relative(path.join(__dirname, '..'), FILE);
fs.writeFileSync(path.join(out, keys), `What ScanKeys left (Keys.Pressed.ChangesNow in hex, *times) at each pass through Playing, while ${from} is played on tools/m100.cjs. Made by tools/portkeys.cjs.
FrameCount, Seed and the number of passes are as they were at the beginning of each scene. Before it lies in memory only what the part before leaves, see load in tests/replay.cjs.
Seed at the first pass ${first}, ${pass} passes, life at the end ${m.ram('Life')}
${scenes.join('\n')}\n`);
fs.writeFileSync(path.join(out, `chapter${name}-not-drawn.txt`), `The passes through Playing, counted from 0 as in ${keys}, in which DrawShots does not run: the picture is left out because the game is late, or there is
none (a pause, the map, black). A missile's puffs take random numbers in DrawShots, so whoever draws in one of these parts from the recording.
${drew.filter(done => !done).length} of ${pass} passes
${wrap(gaps.map(([a, b]) => a === b ? `${a}` : `${a}-${b}`))}\n`);
console.log(N, pass, 'passes', drew.filter(done => !done).length, 'not drawn', 'life', m.ram('Life'));
