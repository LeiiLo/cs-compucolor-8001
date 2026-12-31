// Their own program on a bare Model 100 and ours on the 8001, side by side on the same keys: at
// every frame the game's state and the picture must be the same. node test/lockstep.js [NUMBER ...]
// Needs port/original.py's builds. The keys are their recordings; where those lead is beside the
// point here (they are timed to their own emulator), only that both programs do the same.
const fs = require('fs'), path = require('path');
const {Machine, HZ} = require('../emu/machine.js');
const {Model100} = require('./model100.js');
const {NAMES, keysOf, record, programs, buildOf, THEIR_BLOCKS} = require('./recordings.js');

const STATE = ['stage', 'selfx', 'selfy', 'life', 'maxlife', 'gunlevel', 'seed', 'framecount', 'playerxm', 'playerym', 'facing', 'scripton', 'nocontrol', 'attitle', 'flags'];
const WIDTH = {selfx: 2, selfy: 2, seed: 2, playerxm: 2, playerym: 2, flags: 8};

function side(number, original) {
  const {build, names, bin} = buildOf(number, original);
  const m = original ? new Model100(bin, names) : new Machine(bin, names.load), mem = m.mem;
  if (number > 1 && record(number - 1)) {      // without it he begins the part alone, as their programs let him
    const [at, hex] = record(number - 1);
    mem.set(Buffer.from(hex, 'hex'), original ? at : at - THEIR_BLOCKS + names.blocks);
  }
  if (!original && names.viewmode !== undefined) mem[names.viewmode] = 1;    // their recordings are timed to their view
  const symbols = Object.entries(names).filter(([, v]) => v >= (original ? 0x8500 : names.load) && v <= names.ramend).sort((a, b) => a[1] - b[1]);
  const where = pc => { let name = '?'; for (const [n, v] of symbols) { if (v > pc) break; name = `${n}+${pc - v}`; } return `${pc.toString(16)} ${name}`; };
  const next = () => {
    try { if (m.until(names.scankeys, 20 * HZ)) return; } catch (e) { throw new Error(`${original ? 'theirs' : 'ours'}: ${e.message}`); }
    const sp = m.cpu.sp, stack = [0, 2, 4, 6].map(i => where(mem[sp + i] | mem[sp + i + 1] << 8));
    throw new Error(`${original ? 'theirs' : 'ours'} stopped asking for keys at ${where(m.cpu.pc)}${m.left ? ', left the program' : ''}, sp ${sp.toString(16)}, stack ${stack.join(' | ')}`);
  };
  m.run(0.6 * HZ);
  next();
  return {m, mem, names, next};
}
const bytes = (s, name) => s.names[name] === undefined ? '' : Buffer.from(s.mem.slice(s.names[name], s.names[name] + (WIDTH[name] || 1))).toString('hex');
function picture(s) {
  const p = [];
  for (let page = 0; page < 8; page++) p.push(Buffer.from(s.mem.slice(s.names.frame + page * s.names.stride, s.names.frame + page * s.names.stride + 96)));
  return Buffer.concat(p);
}

function compare(number) {
  const keys = keysOf(number);
  let theirs, ours, before = 0, k = 0;
  const stages = new Set(), pictures = new Set(), left = new Uint8Array(768), stale = new Map();
  try {
    theirs = side(number, true); ours = side(number, false);
    for (; k < keys.length; k++) {
      for (const name of STATE) {
        const a = bytes(theirs, name), b = bytes(ours, name);
        if (a !== b) return `differ at frame ${k} of ${keys.length}: ${name} is ${a} there, ${b} here`;
      }
      const a = picture(theirs), b = picture(ours);
      // One change is meant: a faded view is all dark dots there and all black here. Where the map
      // does not reach, that stays until something is drawn over it.
      const faded = a.every(v => v === 255) && b.every(v => v === 0);
      const wrong = [];
      for (let i = 0; i < a.length; i++) {
        if (a[i] === b[i]) left[i] = 0;
        else if (faded || left[i] && a[i] === 255 && b[i] === 0) left[i] = 1;
        else wrong.push(i);
      }
      // While paused the buffer keeps other things, addresses among them, and is not shown. Nor is what
      // of that is still there, unchanged, in the first frame after, before the picture is drawn again.
      const paused = theirs.mem[theirs.names.paused];
      const unshown = i => stale.get(i) === a[i] * 256 + b[i];
      const real = paused ? [] : wrong.filter(i => !unshown(i));
      stale.clear();
      if (paused) for (const i of wrong) stale.set(i, a[i] * 256 + b[i]);
      if (real.length) return `differ at frame ${k} of ${keys.length}: the picture, ${real.length} bytes, first at ${real[0]}: ${a[real[0]]} there, ${b[real[0]]} here`;
      stages.add(theirs.mem[theirs.names.stage]);
      pictures.add(a.toString('base64'));
      const now = keys[k] & ~0x400, fresh = now & ~before;
      before = now;
      for (const s of [theirs, ours]) {
        s.mem[s.names.caught] |= fresh & 255;
        if (s.names.changecaught !== undefined) s.mem[s.names.changecaught] |= fresh >> 8 & 3;
        s.mem[s.names.lastkeys] = now & 255;
        if (s.names.jumpleft !== undefined) s.mem[s.names.jumpleft] = 0;
        s.mem[s.names.behind] = 0;                       // lateness is each machine's own
        s.m.run(1);
        s.next();
      }
    }
  } catch (error) {
    // Quitting: theirs first waits for the keys to be let go, ours goes at once.
    if (ours && ours.m.left && theirs) {
      const caller = theirs.mem[theirs.m.cpu.sp] | theirs.mem[theirs.m.cpu.sp + 1] << 8, from = caller - theirs.names.exit;
      if (from > 0 && from < 12) return `SAME for ${k} frames, to where the recording quits (${stages.size} rooms, ${pictures.size} different pictures)`;
    }
    return `frame ${k} of ${keys.length}: ${error.message}`;
  }
  return `SAME for ${keys.length} frames (${stages.size} rooms, ${pictures.size} different pictures)`;
}

const numbers = process.argv.slice(2).map(Number);
let failed = 0;
for (const number of numbers.length ? numbers : programs().map(p => p.number)) {
  const from = Date.now(), result = compare(number);
  failed += !result.startsWith('SAME');
  console.log(String(number).padStart(3), NAMES[number - 1].padEnd(12), result, `(${((Date.now() - from) / 1000).toFixed(0)} s)`);
}
process.exitCode = failed ? 1 : 0;
