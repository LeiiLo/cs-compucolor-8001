// What the screen shows of each picture: its blocks are those drawn, and its colours are as follows.
// Colour, at the finest the 8001 has: a cell of 2 x 4 game pixels. A cell of the view that something
// drawn reaches is its colour (the last drawn wins), unless only its last line does, which lies over the
// ground; every other cell has its square's, from the tiles. Program 6 (4A) has no room for this and keeps squares, so it is not tried.
//     node test/colour.js [PROGRAM...]
const assert = require('assert');
const {Machine, HZ} = require('../emu/machine.js');
const {keysOf, record, buildOf, THEIR_BLOCKS} = require('./recordings.js');
const SCREEN = 0x8000, VIEWAT = SCREEN + 644, COLORMAP = SCREEN + 3200, RED = 0x81;

function run(number) {
  const {names, bin} = buildOf(number, false), m = new Machine(bin, names.load), mem = m.mem, r = m.cpu.r;
  if (number > 1 && record(number - 1)) { const [at, hex] = record(number - 1); mem.set(Buffer.from(hex, 'hex'), at - THEIR_BLOCKS + names.blocks); }
  const keys = keysOf(number);
  m.run(0.6 * HZ); m.until(names.scankeys, 20 * HZ);
  let before = 0, frames = 0, cells = 0, wrong = 0, ofQuote = 0, redOutside = 0, most = 0, first = '';
  for (let k = 0; k < keys.length && !m.left; k++) {
    const now = keys[k] & ~0x400, fresh = now & ~before; before = now;
    mem[names.caught] |= fresh & 255; if (names.changecaught !== undefined) mem[names.changecaught] |= fresh >> 8 & 3;
    mem[names.lastkeys] = now & 255; if (names.jumpleft !== undefined) mem[names.jumpleft] = 0; mem[names.behind] = 0;
    const drawn = []; let sent = false, painted = false;
    m.run(1);
    for (let guard = 0; m.cpu.pc !== names.scankeys && !m.left && guard < 3e6; guard++) {
      const pc = m.cpu.pc;
      if (pc === names.paintcolors) painted = true;
      if (pc === names.sendchanged) sent = true;
      if (pc === names.tint) drawn.push({x: mem[names.spriteacross] - 7, y: r[1] - 8, width: mem[names.tintwide] * 4, ink: mem[names.curcolor]});
      m.run(1);
    }
    if (!painted || !sent || mem[names.paused]) continue;          // only a picture of this frame, shown
    frames++;
    most = Math.max(most, drawn.length);
    const want = new Map();
    for (const {x, y, width, ink} of drawn)
      for (let cy = 0; cy < 16; cy++)
        if (cy * 4 + 4 > y && cy * 4 < y + 7) for (let cx = Math.max(0, x >> 1); cx <= Math.min(47, x + width - 1 >> 1); cx++) want.set(cy * 48 + cx, ink);
    for (let cy = 0; cy < 16; cy++) for (let cx = 0; cx < 48; cx++) {
      const shown = mem[VIEWAT + cy * 160 + cx * 2 + 1], ground = mem[COLORMAP + (cy >> 1) * 56 + ((cx >> 1) + 2) * 2];
      const sprite = want.get(cy * 48 + cx), expected = sprite === undefined ? ground : sprite;
      cells++;
      // and its blocks are the picture's: four lines of two columns
      const at = names.frame + (cy >> 1) * names.stride + cx * 2, a = mem[at], b = mem[at + 1];
      const blocks = cy & 1 ? a >> 4 | b & 0xf0 : a & 0x0f | b << 4 & 0xf0;
      assert.strictEqual(mem[VIEWAT + cy * 160 + cx * 2], blocks, `program ${number}, frame ${k}, cell ${cx},${cy}: not what was drawn`);
      if (sprite === RED && shown !== RED) ofQuote++;
      if (sprite !== RED && shown === RED) redOutside++;
      if (shown !== expected) { wrong++; first ||= `frame ${k}, cell ${cx},${cy}: ${shown.toString(16)} for ${expected.toString(16)}`; }
    }
  }
  return {number, frames, cells, wrong, ofQuote, redOutside, most, first};
}

let failed = 0, pictures = 0;
for (const number of process.argv.slice(2).map(Number).filter(Boolean).concat(process.argv.length > 2 ? [] : [1, 2, 13, 28])) {
  const found = run(number);
  console.log(`program ${number}: ${found.frames} pictures, ${found.wrong} cells of the wrong colour (${found.ofQuote} of Quote's not red, ${found.redOutside} red beside him or spikes; most drawn at once ${found.most})${found.first ? '; first ' + found.first : ''}`);
  failed += found.wrong > 0;
  pictures += found.frames;
}
assert.strictEqual(failed, 0, 'colour is not as fine as the machine allows');
assert(pictures > 0, 'no picture was looked at');
console.log('passed');
