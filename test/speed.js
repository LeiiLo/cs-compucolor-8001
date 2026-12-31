// How fast it runs: game frames and pictures a second over each chapter's recorded keys. The game is
// meant to run at 16 frames a second, and leaves pictures out to keep to that.
//     node test/speed.js [NUMBER ...]
const {Machine, HZ} = require('../emu/machine.js');
const R = require('./recordings.js');
const wanted = process.argv.slice(2).map(Number);
for (const number of wanted.length ? wanted : R.programs().map(p => p.number)) {
  const {names, bin} = R.buildOf(number), m = new Machine(bin, names.load), mem = m.mem;
  if (number > 1 && R.record(number - 1)) { const [at, hex] = R.record(number - 1); mem.set(Buffer.from(hex, 'hex'), at - R.THEIR_BLOCKS + names.blocks); }
  let pictures = 0, frames = 0, before = 0;
  m.watch = new Map([[names.sendchanged, () => pictures++]]);
  m.run(0.6 * HZ); m.until(names.scankeys);
  const began = m.cpu.cycles; pictures = 0;
  for (const key of R.keysOf(number).slice(0, 3000)) {
    const now = key & 255, fresh = now & ~before;
    before = now;
    mem[names.caught] |= fresh;
    mem[names.lastkeys] = now;
    if (names.jumpleft !== undefined) mem[names.jumpleft] = 0;
    m.run(1);
    if (!m.until(names.scankeys)) break;
    frames++;
  }
  const seconds = (m.cpu.cycles - began) / HZ;
  console.log(String(number).padStart(3), R.NAMES[number - 1].padEnd(12), (frames / seconds).toFixed(1), 'frames a second,', (pictures / seconds).toFixed(1), 'pictures');
}
