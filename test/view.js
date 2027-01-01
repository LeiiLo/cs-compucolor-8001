// The three views, chosen with V, on chapter 1:  node test/view.js
// Gliding (as it starts), the Model 100 version's (FOLLOW), and instant pages.
const assert = require('assert');
const {Machine, HZ} = require('../emu/machine.js');
const {buildOf} = require('./recordings.js');
const {names, bin} = buildOf(1);
const m = new Machine(bin, names.load), mem = m.mem;
const run = seconds => m.run(seconds * HZ);
const key = (code, then = 0.15) => { m.press(code); run(then); };
const byte = name => mem[names[name]], word = name => mem[names[name]] | mem[names[name] + 1] << 8;
const x = () => word('selfx') >> 6, camera = () => word('camerax');
// Row 3 of the screen, over the picture's left end: the letters, if their colour is white on black.
const named = () => [...Array(20).keys()].map(i => mem[0x8000 + 484 + i * 2 + 1] === 7 ? String.fromCharCode(mem[0x8000 + 484 + i * 2]) : ' ').join('').trim();
const V = 86, LEFT = 26, RIGHT = 25, JUMP = 90;

run(1); key(JUMP, 3);                               // a new game
for (let i = 0; byte('scripton') || byte('nocontrol'); i++) { assert(i < 60, 'the opening scene ends'); key(JUMP, 1.2); }
run(1.5);

// V goes round the three, and each one's name is shown for about two seconds.
assert.strictEqual(byte('viewmode'), 0, 'gliding to begin with');
for (const [mode, name] of [[1, 'FOLLOW'], [2, 'PAGES'], [0, 'GLIDE (DEFAULT)']]) {
  key(V, 0.6);
  assert.strictEqual(byte('viewmode'), mode, 'V takes the next view');
  assert.strictEqual(named(), name, 'its name shows');
  run(2);
  assert.strictEqual(named(), '', 'and goes again');
}

// Walk one way for a while and then stand, noting the camera and where he is in the view at every look.
function walk(code, seconds) {
  const seen = [];
  m.press(code);
  for (let t = 0; t < seconds; t += 0.05) { run(0.05); seen.push([camera(), x() - camera()]); }
  m.press(code); run(1);                            // the same arrow ends the walk
  seen.push([camera(), x() - camera()]);
  return seen;
}
const steps = seen => seen.slice(1).map((s, i) => Math.abs(s[0] - seen[i][0])).filter(d => d);
const results = {};
for (const mode of [0, 1, 2]) {
  while (byte('viewmode') !== mode) key(V, 0.1);
  run(2.5);
  const seen = [...walk(LEFT, 2.5), ...walk(RIGHT, 2.5), ...walk(LEFT, 1.5)];
  for (const [at, place] of seen) assert(place >= 0 && place <= 88, `view ${mode}: he stays in it, ${place}`);
  const was = camera(); run(1); assert.strictEqual(camera(), was, `view ${mode}: it rests when he stands`);
  results[mode] = steps(seen);
  console.log(`view ${mode}: ${results[mode].length} moves, the largest ${Math.max(0, ...results[mode])} pixels, he is at ${Math.min(...seen.map(s => s[1]))}..${Math.max(...seen.map(s => s[1]))}`);
}
assert(results[2].length && results[2].every(d => d >= 30), 'instant pages only jump');
assert(Math.max(...results[0]) < 30, 'gliding never jumps while he walks');

// Away from the map's edge and left of the middle of the view, a short turn and back does not move it.
while (byte('viewmode') !== 0) key(V, 0.1);
walk(RIGHT, 2.5);
run(2.5);
assert(x() > 60, 'away from the edge');
const put = (place, aim) => { mem[names.viewx] = x() - place & 255; mem[names.viewx + 1] = x() - place >> 8; mem[names.viewaim] = aim; mem[names.viewstate] = 0; };
put(44, 34); run(0.3);                              // facing right
const before = camera();
m.press(RIGHT); run(0.15); m.press(LEFT); run(0.15); m.press(LEFT); run(0.3);
assert.strictEqual(camera(), before, 'gliding rests through a short turn');
// Turned (as it sees it) with too little to make it go at once, it waits more than a second and then goes.
put(34, 34);
run(0.8); assert.strictEqual(camera(), x() - 34, 'it waits');
run(2); assert(x() - camera() > 40, 'then shows more the way he faces');
assert(!m.left, 'still in the game');
console.log('passed');
