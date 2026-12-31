#!/usr/bin/env node
'use strict';
// Mends the keys of a chapter's playthrough after a change that only shifts the time: CHAPTER=9 tools/mend.cjs OLD_DIR
// OLD_DIR holds the program for which the keys were found, built. Both play side by side. Where they part, the last keys are tried a
// frame earlier or later until all is again as it was in the old one: where he is, what lives there, and the next random number.
const fs = require('node:fs');
const path = require('node:path');

const there = path.resolve(process.argv[2]);
const {load, frames, read, write, KEYS, FILE} = require('../tests/replay.cjs');
const old = require(path.join(there, 'tests/replay.cjs'));

const WORDS = ['OffsetX', 'OffsetY', 'PlayerXM', 'PlayerYM', 'Seed'], BYTES = ['TileX', 'TileY', 'Life', 'Stage', 'ScriptOn', 'ScriptState', 'Armed', 'GunLevel', 'GunEnergy', 'Facing', 'AtTitle'];
const flying = shot => shot[0] ? shot : shot.map(() => 0);           // the end of one is only seen
// The kinds may have got other numbers. Before the title is over there is only what was in the memory.
const kinds = dir => require(path.join(dir, 'tests/story.cjs')).names.kinds, oldKinds = kinds(there), newKinds = kinds(path.join(__dirname, '..'));
const inOld = Object.fromEntries(Object.entries(newKinds).map(([type, n]) => [n, oldKinds[type]]));
const things = m => { const all = Buffer.from(m.peek(m.address('Things'), 16 * m.symbols.MOSTTHINGS)); if (m === now && taken.length > 20) for (let i = 0; i < all.length; i += 16) all[i] = inOld[all[i]] ?? all[i]; return all; };
const state = m => Buffer.concat([...WORDS.map(name => m.peek(m.address(name), 2)), ...BYTES.map(name => m.peek(m.address(name), 1)),
    ...Array.from({length: m.symbols.MOSTSHOTS}, (_, i) => flying(m.peek(m.address('Shots') + 8 * i, 7))), things(m)].map(b => Buffer.from(b)));
const text = fs.readFileSync(old.FILE, 'utf8'), keys = old.read(text);
const before = old.load(), was = old.frames(before), now = load(), is = frames(now);
const BACK = 4, AHEAD = 3, MOST = 3;             // how far back, how many frames more have to be right, and how many keys may change

const states = [], taken = [], kept = [];
const wanted = i => {                            // how it was after frame i
    while (states.length <= i && states.length < keys.length) { was(keys[states.length]); states.push(state(before)); }
    return states[Math.min(i, keys.length - 1)];
};
const same = i => wanted(i).equals(state(now));
// His shots tell early that something is about to go another way, but a shot that is over may look as it likes.
const SHOTS = 2 * WORDS.length + BYTES.length, THINGS = SHOTS + 7 * now.symbols.MOSTSHOTS;
const nearly = i => [wanted(i), state(now)].map(all => Buffer.concat([all.subarray(0, SHOTS), all.subarray(THINGS)])).reduce((a, b) => a.equals(b));
const go = key => { kept.push(now.snapshot()); if (kept.length > 40) kept[kept.length - 41] = null; is(key); taken.push(key); };
const back = to => { now.goBack(kept[to]); kept.length = taken.length = to; };

// All ways to press other keys in the frames from to up to end, those with the fewest changes first.
function* ways(from, end) {
    const choices = [];
    for (let i = from; i < end; i++) {
        const near = [keys[i], keys[i - 1] ?? 0, keys[i + 1] ?? 0];
        choices.push([...new Set([...near, ...near.map(key => key | KEYS.h), 0])]);
    }
    let lists = [[0, []]];
    for (const some of choices) lists = lists.flatMap(([count, list]) => some.map((key, n) => [count + (n > 0), [...list, key]])).filter(([count]) => count <= MOST);
    yield* lists.sort((a, b) => a[0] - b[0]).map(([, list]) => list);
}
const FIELDS = [...WORDS.map(name => [name, 2]), ...BYTES.map(name => [name, 1]), ['Shots', 7 * now.symbols.MOSTSHOTS]];
const differs = i => { const a = wanted(i), b = state(now); let at = 0; const out = []; for (const [name, n] of FIELDS) { if (!a.subarray(at, at + n).equals(b.subarray(at, at + n))) out.push(`${name} ${a.subarray(at, at + n).toString('hex')} ${b.subarray(at, at + n).toString('hex')}`); at += n; }
    for (let k = 0; at < a.length; k++, at += 16) if (!a.subarray(at, at + 16).equals(b.subarray(at, at + 16))) out.push(`thing ${k} ${a.subarray(at, at + 16).toString('hex')} ${b.subarray(at, at + 16).toString('hex')}`); return out.join(', '); };
let mended = 0;
for (let i = 0; i < keys.length; i++) {
    go(keys[i]);
    if (same(i)) continue;
    if (process.env.VERBOSE) console.log(`frame ${i}, keys ${keys.slice(i - 6, i + 3)}: ${differs(i)}`);
    let found = false, best = -1, chosen = null;
    const first = Math.max(0, i - BACK), pressed = taken.slice(first);
    for (let from = i; from >= Math.max(0, i - BACK) && !found; from--) {
        const end = Math.min(keys.length, i + 1);
        for (const way of ways(from, end)) {
            back(from);
            way.forEach(go);
            if (!same(i)) continue;
            // It has to go on so. If nothing does, what goes on longest is taken, and mended in its turn.
            let right = 0;
            while (right < AHEAD && i + right + 1 < keys.length) { go(keys[i + right + 1]); if (!same(i + right + 1)) break; right++; }
            if (right > best) { best = right; chosen = [from, way]; }
            if (right === AHEAD || i + right + 1 >= keys.length) { found = true; break; }
        }
    }
    if (chosen) { back(chosen[0]); chosen[1].forEach(go); found = true; }
    if (!found) {
        back(first);
        pressed.forEach(go);
        if (nearly(i)) continue;
        console.log(`frame ${i} of ${keys.length} cannot be mended`);
        fs.writeFileSync((process.argv[3] || FILE) + '.part', write(taken));
        process.exit(1);
    }
    mended++;
    if (process.env.VERBOSE) console.log(`frame ${i}: ${mended} mended`);
}
// The scenes begin where they did.
let at = 0;
const parts = text.split(/^(#.*)$/m), out = [];
for (const part of parts) {
    if (part.startsWith('#')) out.push(part + '\n');
    else { const n = read(part).length; if (n) out.push(write(taken.slice(at, at + n)).trimEnd() + '\n'); at += n; }
}
fs.writeFileSync(process.argv[3] || FILE, out.join(''));
console.log(`${mended} places mended in ${keys.length} frames`);
