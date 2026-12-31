// The keyboard itself, as it is typed, on chapter 1:  node test/keys.js
// Walking, looking up, the two jumps, pause and its list, and quitting.
const assert = require('assert');
const {Machine, HZ} = require('../emu/machine.js');
const {buildOf} = require('./recordings.js');
const CODE = {left: 26, right: 25, up: 28, down: 10, jump: 90, fire: 88, hop: 67, pause: 80, map: 77, stop: 32};
const {names, bin} = buildOf(1);
const m = new Machine(bin, names.load), mem = m.mem;
const run = seconds => m.run(seconds * HZ);
const key = (which, then = 0.15) => { m.press(CODE[which]); run(then); };
const byte = name => mem[names[name]];
const word = name => mem[names[name]] | mem[names[name] + 1] << 8;
const panel = () => {                                // the lines beside the view
  const lines = [];
  for (let row = 4; row < 20; row += 2) {
    let line = '';
    for (let column = 53; column < 76; column++) { const c = m.cell(column, row)[0]; line += c > 32 && c < 127 ? String.fromCharCode(c) : ' '; }
    lines.push(line.trimEnd());
  }
  return lines.join(' | ').replace(/( \| )+$/, '');
};

run(1); key('jump', 3);                              // a new game
for (let i = 0; byte('scripton') || byte('nocontrol'); i++) { assert(i < 60, 'the opening scene ends'); key('jump', 1.2); }
run(1.5);
const x = () => word('selfx'), y = () => word('selfy');
let was = x(); key('left', 0.8); assert(x() < was, 'an arrow starts a walk');
key('left', 0.8); was = x(); run(0.5); assert.strictEqual(x(), was, 'the same arrow ends it');
key('right', 0.4); key('stop', 0.8); was = x(); run(0.5); assert.strictEqual(x(), was, 'space ends it too');
key('up'); assert(byte('keys') & names.up, 'he looks up'); key('up', 0.3); assert(!(byte('keys') & names.up), 'and no more');
was = y(); key('jump', 0.4); const long = was - y(); run(1.5);
key('hop', 0.4); const short = was - y(); run(1.5);
assert(long > short && short > 0, `a jump ${long} is higher than a hop ${short}`);
const beside = panel();
key('pause', 1); assert(byte('paused') && panel() !== beside, 'pause shows its list'); console.log('pause :', panel());
key('pause', 1); assert(!byte('paused'), 'and pause ends it');
key('fire', 0.3); key('down', 0.5); key('map', 0.5);  // no gun or map yet: nothing happens, and nothing breaks
assert(!m.left, 'still in the game');
console.log('passed; lowest stack', m.lowestSp.toString(16));
