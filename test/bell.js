// The bell (output bit 6 of the keyboard's chip): still from the start, rings for a while when he is
// hurt or a weapon gains a level, and is still again. Program 6 (4A) has no room for it.
//     node test/bell.js [PROGRAM...]
const assert = require('assert');
const {Machine, HZ} = require('../emu/machine.js');
const {keysOf, record, buildOf, THEIR_BLOCKS} = require('./recordings.js');

let total = 0;
for (const number of process.argv.slice(2).map(Number).filter(Boolean).concat(process.argv.length > 2 ? [] : [1, 2, 5, 6, 13])) {
  const {names, bin} = buildOf(number, false), m = new Machine(bin, names.load), mem = m.mem;
  if (number > 1 && record(number - 1)) { const [at, hex] = record(number - 1); mem.set(Buffer.from(hex, 'hex'), at - THEIR_BLOCKS + names.blocks); }
  const sounding = () => (m.output & 0x40) !== 0;
  m.run(0.6 * HZ); m.until(names.scankeys, 20 * HZ);
  assert(!sounding() && m.rings === 0, `program ${number}: the bell is still at the start`);
  let before = 0, began = 0, longest = 0, shortest = Infinity, causes = 0;
  m.watch = new Map(names.ring === undefined ? [] : [[names.ring, () => causes++]]);
  const keys = keysOf(number);
  for (let k = 0; k < keys.length && !m.left; k++) {
    const now = keys[k] & ~0x400, fresh = now & ~before; before = now;
    mem[names.caught] |= fresh & 255; if (names.changecaught !== undefined) mem[names.changecaught] |= fresh >> 8 & 3; mem[names.lastkeys] = now & 255; if (names.jumpleft !== undefined) mem[names.jumpleft] = 0; mem[names.behind] = 0;
    m.run(1);
    for (let guard = 0; m.cpu.pc !== names.scankeys && !m.left && guard < 3e6; guard++) {
      m.run(1);
      if (sounding() && !began) began = m.cpu.cycles;
      if (!sounding() && began) { const long = (m.cpu.cycles - began) / HZ; longest = Math.max(longest, long); shortest = Math.min(shortest, long); began = 0; }
    }
  }
  console.log(`program ${number}: rung ${m.rings} times for ${causes} reasons${m.rings ? `, each ${Math.round(shortest * 1000)} to ${Math.round(longest * 1000)} ms` : ''}`);
  if (number === 5 || number === 6) assert.strictEqual(m.rings, 0);      // 3C and 4A have no room for it
  else if (causes) assert(m.rings > 0 && m.rings <= causes && shortest > 0.08 && longest < 0.4, `program ${number}: it rings for about 150 ms`);
  total += m.rings;
}
assert(total > 0, 'the bell never rang');
console.log('passed');
