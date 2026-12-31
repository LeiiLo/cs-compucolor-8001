// The Model 100 version's recordings and saves (port.py puts them in recordings/), and our builds.
const fs = require('fs'), path = require('path');
const root = path.join(__dirname, '..');
const KEYS = {z: 1, q: 2, x: 4, w: 8, l: 0x10, r: 0x20, u: 0x40, d: 0x80, a: 0x100, s: 0x200, h: 0x400};
const NAMES = ['opening', 'corridor', 'grasstown', 'grasstown-b', 'grasstown-c', 'sandzone-a', 'sandzone-b', 'sandzone-c',
  'labyrinth-a', 'labyrinth-b', 'labyrinth-c', 'core-a', 'core-b', 'wall-a', 'wall-b', 'wall-c', 'fields-a', 'fields-b', 'fields-c',
  'lastcave-a', 'lastcave-b', 'throne-a', 'throne-b', 'throne-c', 'throne-d', 'sanctuary-a', 'sanctuary-b', 'sanctuary-c', 'sanctuary-d', 'sanctuary-e'];
const records = JSON.parse(fs.readFileSync(`${root}/test/recordings/records.json`));
const record = n => records[n === 1 ? 'LEAVES' : 'LEAVES' + n];
// For a part that has no recording yet: made-up keys, the same each time. They press on through the
// talk, then walk, jump and shoot about.
function madeUp(seed, frames = 4000) {
  let state = seed;
  const next = n => (state = (state * 1103515245 + 12345) % 2147483648) % n;
  const keys = Array(30).fill(0);
  while (keys.length < frames) {
    const pressing = keys.length < 900 ? [KEYS.z, 0, 0, 0] : [KEYS.l, KEYS.r, KEYS.z, KEYS.x, KEYS.r | KEYS.z, KEYS.l | KEYS.x, KEYS.u, KEYS.d, 0];
    const key = pressing[next(pressing.length)];
    keys.push(...Array(1 + next(key === KEYS.d ? 2 : 14)).fill(key), 0);
  }
  return keys;
}
function keysOf(number, which = 'playthrough') {
  const file = `${root}/test/recordings/${NAMES[number - 1]}-${which}.txt`;
  if (!fs.existsSync(file)) return madeUp(number);
  const text = fs.readFileSync(file, 'utf8');
  return [...text.replace(/^#.*/gm, '').matchAll(/([a-z-]+)(\d*)/g)].flatMap(([, keys, times]) =>
    Array(+times || 1).fill([...keys].reduce((all, key) => all | (KEYS[key] || 0), 0)));
}
const programs = () => JSON.parse(fs.readFileSync(`${root}/m100/build/programs.json`));
function buildOf(number, original = false) {
  const program = programs().find(p => p.number === number);
  const build = `${root}/m100/build/${original ? 'original/build/' : ''}${program.folder}`;
  return {build, program, names: JSON.parse(fs.readFileSync(`${build}/cave.json`)), bin: fs.readFileSync(`${build}/cave.bin`)};
}
module.exports = {NAMES, KEYS, records, record, keysOf, programs, buildOf, THEIR_BLOCKS: 0xf100};
