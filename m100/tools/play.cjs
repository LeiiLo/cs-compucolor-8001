'use strict';
// Plays the chapter from the tape to its end, by keys, and writes them down for
// tests/playthrough.cjs, which plays them again. It has to be run anew when anything changes
// how the game moves or how long it takes to talk.
//   node tools/play.cjs [the scene to begin with, whose name is in that file]
// With CHAPTER=2 to 20 before it plays that one, from where the keys of the one before end, and writes them to playthrough.txt in
// tests/corridor, tests/grasstown, tests/grasstown-b, tests/grasstown-c, tests/sandzone-a or tests/sandzone-b. KEYS=FILE before it writes them there instead,
// and ANEW=1, 2, 3 or 4 finds other ways.
// To get somewhere it tries out keys on a second machine with the game's own code. The whole
// chapter takes it some eight minutes.
const assert = require('node:assert/strict');
const fs = require('node:fs');
const path = require('node:path');
const {boot, LEFT, RIGHT, UP, DOWN} = require('./m100.cjs');
const {CHAPTER, names, stages, slots} = require('../tests/story.cjs');
const duel = require('./duel.cjs');
const {load, frames: player, write, read: recorded, FILE} = require('../tests/replay.cjs');

const {fighter} = CHAPTER === 2 ? require('../tests/corridor/fighter.js') : {};

const file = process.env.KEYS || FILE, ANEW = +process.env.ANEW || 0;
const JUMP = 1, PAUSE = 2, FIRE = 4, MAP = 8, WALL = 0x41, STAR = 0x43, NONE = 0xff;
const POLAR = 0, LAUNCHER = 1, FIREBALL = 2;                          // Armed
const TIMER = 10, COUNT = 14, LIFE = 15;
const [DOORMAN, TOROKO, ATTACKS, BALROG, QUEEN] = [59, 60, 63, 68, 94].map(type => names.kinds[type]);

const ghost = boot(), s = ghost.symbols, taken = [];
let m = load(), play = player(m);
// The same keys lead to the same place again. After a mistake he goes on from before it.
// Every 20 frames he remembers how all is, and goes back to there; from further back he plays it all again.
let kept = [], wary = 0, lowest = 0;                        // with less life than that he does not go on, nor below that row
// In the Last Cave he shoots what he looks at on his way.
let prey = [];
const aimed = () => { const x = place(m, 'SelfX'), y = place(m, 'SelfY'), way = m.ram('Facing') ? -1 : 1; return slots(m).some(t => prey.includes(t.kind) && (t.x - x) * way > 0 && (t.x - x) * way < 6 * 512 && Math.abs(t.y - y) < 600); };
const step = (all, times = 1) => {
    for (let i = 0; i < times; i++) {
        if (m.gone()) return;                                      // for the next tape
        const keys = all | (prey.length && taken.length % 2 && aimed() ? FIRE : 0);
        if (taken.length % 20 === 0) { kept.push([taken.length, m.snapshot()]); if (kept.length > 400) kept.shift(); }
        play(keys);
        taken.push(keys);
        if (m.ram('Life') < wary) throw Error('something hits him');
        if (lowest && m.ram('TileY') > lowest) throw Error('he falls');
    }
};
function rewind(count) {
    kept = kept.filter(([at]) => at <= count);
    const last = kept.pop(), again = taken.slice(last ? last[0] : 0, count);
    if (last) m.goBack(last[1]);
    else { m = load(); play = player(m); }
    taken.length = last ? last[0] : 0;
    for (const keys of again) step(keys);
}
const say = text => console.log(`${(taken.length / 15.625).toFixed(0).padStart(4)} s  ${text}`);
const stage = () => stages[m.ram('Stage')];
// Is there an event? Some places begin one in every frame that ends at once: the one by Santa until he has the key, the one
// under the Sunstones until Omega is beaten, and the one before Jenka's house until he brings the last dog. So do the two by the
// shutters of the base, below the lift until the second console is used and before the Core until the hall is flooded. The one before the Heavy Press shuts a
// floor that is shut in ours from the start: with a minus, it is there while the flag is set, and wider.
const IDLE = {3: [['Weed', 16, 'item3']], 6: [['Sand2', 22, 272]], 7: [['Sand', 40, 280]], 12: [['Almond', 9, 825, 18], ['Almond', 35, 830]], 27: [['Hell3', 20, -1550]]}[CHAPTER];
const idles = (m, [there, column, done, below = 0]) => stages[m.ram('Stage')] === there && !['ScriptState', 'Message', 'NoControl', 'Frozen'].some(name => m.ram(name))
    && Math.abs(place(m, 'SelfX') / 512 - column) < (done < 0 ? 1.4 : 0.6) && m.ram('TileY') >= below && (done < 0 ? flag(-done) : !flag(done));
const runs = m => m.ram('ScriptOn') && !(IDLE && IDLE.some(one => idles(m, one)));
const place = (m, name) => m.ram(name) | m.ram(name, 1) << 8;
const number = event => [...names.events.Head, ...names.events[stage()]].indexOf(event);

const VARIABLES = s.IMAGEEND, SIZE = s.FRAME - 8 - VARIABLES, FROM = CHAPTER > 3 ? s.PANEL : s.MAPCELLS, CELLS = CHAPTER === 1 ? 900 + 256 : 0xf500 - FROM;
const save = () => [ghost.peek(VARIABLES, SIZE), ghost.peek(FROM, CELLS)];
const restore = ([variables, cells]) => { ghost.write(VARIABLES, variables); ghost.write(FROM, cells); };
// What a frame does, but for the pictures.
const ROUTINES = CHAPTER === 1 ? ['UpdatePlayer', 'Shoot', 'UpdateThings', 'UpdateShots', 'UpdateCamera']
    : ['SpawnRest', 'UpdatePlayer', 'CrossSeam', 'ChangeWeapon', 'Shoot', 'UpdateThings', 'UpdateShots', 'UpdateCamera'].filter(name => name.toUpperCase() in s);

const FIRST = [{}, {Eggs: 0, Eggs2: 100, Eggs3: 188}, {Weed: 0, Weed2: 24, Weed3: 56, Weed4: 80}, {Weed: 120, Weed2: 168, Weed3: 208},
    {Weed: 0, Weed2: 24, Weed3: 56, Weed4: 104, Weed5: 152, Weed6: 192, Weed7: 224}, {Sand: 0, Sand2: 32, Sand3: 80, Sand4: 152},
    {Sand: 0, Sand2: 36, Sand3: 58, Sand4: 94, Sand5: 140, Sand6: 164}, {Sand: 30, Sand2: 58, Sand3: 94, Sand4: 140, Sand5: 164}, {MazeI: 0, MazeH: 0, MazeW: 0, MazeO: 0, MazeD: 0, MazeA: 0}, {MazeW: 0, MazeB: 0, MazeS: 0},
    {MazeM: 0, MazeM2: 24, MazeM3: 50, MazeM4: 76}, {Drain: 0, Almond: 0}, {River: 0, River2: 52, River3: 84, River4: 110}, {},
    {Eggs2: 0, Eggs22: 56, Eggs23: 110, Eggs24: 166, Eggs25: 220}, {Oside6: 0, Oside5: 0, Oside4: 0, Oside3: 0, Oside2: 0, Oside: 0},
    {Cent: 0, Cent2: 0, Cent3: 0, Cent4: 0, Cent5: 0, Cent6: 0}, {Cent: 0, Cent2: 0}, {Cent: 0, Cent2: 0, Cent3: 0},
    {Priso1: 0, Priso12: 0, Priso13: 0, Priso14: 0, Priso15: 0, Priso16: 0},
    {Priso2: 0, Priso22: 0, Priso23: 0, Priso24: 0, Priso25: 0, Priso26: 0, Priso27: 0},
    {Blcny1: 0, Blcny12: 0, Blcny13: 0, Blcny14: 0, Blcny15: 0, Blcny16: 0, Blcny17: 0, Blcny18: 0}, {Ring2: 0}, {Ring3: 0},
    {Blcny2: 0, Blcny22: 0, Blcny23: 0, Blcny24: 0, Blcny25: 0, Blcny26: 0, Blcny27: 0, Blcny28: 0}, {Hell2: 0, Hell22: 66}, {Hell3: 0, Hell32: 44, Hell33: 88}, {}, {}, {}][CHAPTER - 1];           // stored as several stages
// The pieces of the wall lie one above the other, and this is the first row of each.
const HALLS = CHAPTER === 26 || CHAPTER === 27;                             // the Sanctuary's, whose columns count from the first of all
const TOP = CHAPTER === 27 ? {Hell3: 0, Hell32: 0, Hell33: 0} : CHAPTER === 26 ? {Hell2: 0, Hell22: 0} : CHAPTER === 25 ? {Blcny2: 54, Blcny22: 52, Blcny23: 28, Blcny24: 28, Blcny25: 28, Blcny26: 0, Blcny27: 0, Blcny28: 0} : CHAPTER === 24 ? {Ring3: 0} : CHAPTER === 23 ? {Ring2: 0} : CHAPTER === 22 ? {Blcny1: 54, Blcny12: 52, Blcny13: 28, Blcny14: 28, Blcny15: 28, Blcny16: 0, Blcny17: 0, Blcny18: 0} : CHAPTER === 21 ? {Priso2: 0, Priso22: 0, Priso23: 10, Priso24: 12, Priso25: 12, Priso26: 28, Priso27: 38} : CHAPTER === 20 ? {Priso1: 0, Priso12: 0, Priso13: 10, Priso14: 14, Priso15: 38, Priso16: 38} : {Oside6: 132, Oside5: 106, Oside4: 80, Oside3: 50, Oside2: 16, Oside: 0, Cent: CHAPTER > 17 ? 58 : 28, Cent2: CHAPTER === 19 ? 74 : CHAPTER === 18 ? 58 : 28, Cent3: CHAPTER === 19 ? 84 : 52, Cent4: 52, Cent5: 74, Cent6: 84};
let climbs = 0;                                                          // he is on his way up there, or down with -1

// How far it is from each tile to that one, by ways that he can jump. In the air a place is a
// tile, how many tiles he can still rise, and whether he has gone sideways at this height: that
// he can do once, and then loses a tile of height for each tile he goes.
// In the east of Grasstown the gaps are wider: a run carries him two tiles a height when he falls.
const ASIDE = CHAPTER > 3 ? 2 : 1;
// The Waterway is one map to him: tiles are counted from its first column. Against the current he gets nowhere, and spikes are a detour of some tiles.
let river = null;
const fields = {};                                                       // what is worked out once for each aim
function wholeRiver() {
    const now = save(), high = 44, wide = 160, kinds = Array(wide * high).fill(WALL);
    for (const [name, first] of Object.entries(FIRST)) {
        ghost.call('LoadStage', {acc: stages.indexOf(name)});
        const width = ghost.ram('MapWidth');
        for (let y = 0; y < high; y++) for (let x = 0; x < width; x++) { ghost.call('AttrAt', {bc: x << 8 | y}); kinds[y * wide + first + x] = ghost.result.acc; }
    }
    restore(now);
    return {width: wide, height: high, kinds};
}
const FLOWS = {0xa0: [-1, 0], 0xa1: [0, -1], 0xa2: [1, 0], 0xa3: [0, 1]}, SPIKES = [0x08, 0x28, 0x42, 0x62];
// The Plantation is one map to him, too, with the rows of all of it.
let plantation = null;
function wholePlantation() {
    const now = save(), wide = HALLS ? 160 : 120, high = HALLS ? 16 : 120, kinds = Array(wide * high).fill(WALL);
    for (const name of Object.keys(FIRST)) {
        ghost.call('LoadStage', {acc: stages.indexOf(name)});
        const [left, last] = [ghost.ram('MapLeft'), ghost.ram('MapEnds')];                // blocks
        for (let y = 0; y < ghost.ram('MapHeight'); y++) for (let x = 2 * left; x < 2 * last + 2; x++) { ghost.call('AttrAt', {bc: x << 8 | y}); kinds[(y + TOP[name]) * wide + x + FIRST[name]] = ghost.result.acc === 5 ? WALL : ghost.result.acc; }
    }
    ghost.call('LoadStage', {acc: stages.indexOf(stage())});
    restore(now);
    return {width: wide, height: high, kinds};
}
function distances(...aims) {
    if (CHAPTER === 13 && stage() in FIRST) return adrift(aims);
    const whole = CHAPTER > 16 && stage() in FIRST && (plantation ??= wholePlantation()), id = whole && JSON.stringify([aims, flag('item18') || flag('item23')]);
    if (whole && fields[id]) return fields[id];
    // With the Booster he flies on for some seven more.
    const FLIES = CHAPTER > 9 && 'FUEL' in s && (flag('item18') || CHAPTER > 13 && flag('item23')) ? CHAPTER > 13 ? +(process.env.FLIES || 6) : 7 : 0, CLIMB = 3 + FLIES, NODES = 3 * (CLIMB + 1);
    const width = whole ? whole.width : ghost.ram('MapWidth'), height = whole ? whole.height : ghost.ram('MapHeight'), kinds = whole ? whole.kinds : [];
    if (!whole) for (let i = 0; i < width * height; i++) { ghost.call('AttrAt', {bc: i % width << 8 | i / width | 0}); kinds.push(ghost.result.acc); }
    const kind = (x, y) => x >= 0 && y >= 0 && x < width && y < height ? kinds[y * width + x] : WALL;
    // From the upper halves of slopes he gets as high as from a floor, and from the lower not quite.
    const upper = kind => [0x54, 0x57].includes(kind & 0x5f), lower = kind => [0x55, 0x56].includes(kind & 0x5f);
    // A fan with power blows six tiles up, and he flies on for a few more. On a press he can stand.
    const lying = slots(ghost).map(t => ({...t, x: t.x >> 9, y: t.y >> 9})), ofKind = type => lying.filter(t => names.kinds[type] && t.kind === names.kinds[type]);
    const blowing = type => ofKind(type).filter(t => t.bits & 0x10), fans = blowing(97), presses = ofKind(114);
    // In the Sanctuary traps cover the steps: whoever touches one is dead.
    const deadly = new Set(HALLS ? [...ofKind(27).flatMap(t => [0, 1].map(i => `${t.x + i - 0},${t.y}`)), ...ofKind(211).map(t => `${t.x},${t.y}`)] : []);
    const lifted = (x, y) => fans.some(t => t.x === x && t.y >= y && t.y - y <= 10);
    // One in a wall blows to a side, and who runs in the wind of the one before the Gum room and jumps flies far. The other is above no floor.
    const blown = (x, y) => [[98, 1, 3], [96, -1, 0]].flatMap(([type, to, high]) => blowing(type).filter(t => y <= t.y && t.y - y <= high && (x - t.x) * to >= 0 && (x - t.x) * to <= 16).map(() => to));
    // A block of two by two tiles goes from wall to wall, to and fro or up and down: he can stand on it where it is, and where it soon will be.
    const rides = new Set(), wall = (x, y) => [0, 1].some(i => [0, 1].some(j => kind(x + i, y + j) === WALL));
    if (CHAPTER > 8) for (const [type, dx, dy] of [[149, 1, 0], [157, 0, 1]]) for (const {x, y} of ofKind(type)) for (const way of [1, -1])
        for (let i = 0; i < 4 && !wall(x + way * dx * i, y + way * dy * i); i++) for (const side of [0, 1]) rides.add(`${x + way * dx * i + side},${y + way * dy * i - 1}`);
    const low = (x, y) => lower(kind(x, y)) || upper(kind(x, y + 1));
    const ground = (x, y) => low(x, y) || upper(kind(x, y)) || [WALL, STAR].includes(kind(x, y + 1)) || presses.some(t => t.x === x && t.y === y + 1) || rides.has(`${x},${y}`);
    const basil = CHAPTER === 2 && stages[ghost.ram('Stage')] in FIRST;            // who runs along the lowest row of the corridor
    const node = (x, y, climb, aside = 0) => NODES * (y * width + x) + 3 * climb + aside, before = Array.from({length: NODES * width * height}, () => []);
    for (let y = 0; y < height; y++) for (let x = 0; x < width; x++) {
        if (kind(x, y) === WALL) continue;
        const go = (from, dx, dy, climb, aside, more = 0) => {
            const next = kind(x + dx, y + dy);
            if (next !== WALL) before[node(x + dx, y + dy, climb, aside)].push([from, 1 + more + (next === STAR ? 3 : 0) + (basil && y + dy > 13 ? 12 : 0) + ([15, 16, 20, 21, 26, 27].includes(CHAPTER) && SPIKES.includes(next) ? 30 : 0) + (deadly.has(`${x + dx},${y + dy}`) ? 60 : 0)]);
        };
        for (let climb = 0; climb <= CLIMB; climb++) for (const aside of [0, 1, 2]) {
            const from = node(x, y, climb, aside), stands = ground(x, y);
            go(from, 0, 1, 0, 0);
            if (lifted(x, y)) { go(from, 0, -1, CLIMB, 0); go(from, 1, 0, CLIMB, 0); go(from, -1, 0, CLIMB, 0); }
            for (const to of new Set(blown(x, y))) go(from, to, 0, climb, 0);
            if (stands) {
                go(from, 0, -1, low(x, y) ? CLIMB - 2 : CLIMB - 1, 0);
                if (low(x, y)) go(from, 0, -1, CLIMB - 1, 0, 100);
            } else if (climb) go(from, 0, -1, climb - 1, 0);
            for (const dx of [1, -1]) {
                if (stands) go(from, dx, 0, 0, 0);
                else if (aside < (climb ? 1 : ASIDE)) go(from, dx, 0, climb, aside + 1);
                else if (climb) go(from, dx, 0, climb - 1, 1);
            }
        }
    }
    const far = Array(before.length).fill(Infinity), rows = [[]];
    for (const aim of aims) for (let i = 0; i < NODES; i++) { far[node(...aim, 0) + i] = 0; rows[0].push(node(...aim, 0) + i); }
    for (let i = 0; i < rows.length; i++) for (const at of rows[i] || []) if (far[at] === i) for (const [from, price] of before[at]) {
        if (far[from] <= i + price) continue;
        far[from] = i + price;
        (rows[i + price] ??= []).push(from);
    }
    return fields[id] = (x, y, speed) => far[node(x + (FIRST[stages[ghost.ram('Stage')]] || 0) * (HALLS), whole ? y + TOP[stages[ghost.ram('Stage')]] : y, (speed < 0 ? Math.min(3, Math.round(3 * (speed / 0x500) ** 2)) : 0) + (FLIES && Math.round(FLIES * ghost.ram('Fuel') / 50)))];
}

function adrift(aims) {
    const {width, height, kinds} = river ??= wholeRiver(), CLIMB = flag('item18') ? 10 : 4, first = FIRST[stage()];
    const kind = (x, y) => x >= 0 && y >= 0 && x < width && y < height ? kinds[y * width + x] : WALL, solid = (x, y) => kind(x, y) === WALL;
    const node = (x, y, climb) => (CLIMB + 1) * (y * width + x) + climb, id = JSON.stringify([aims.map(([x, y]) => [x + first, y]), CLIMB]);
    function field() {
        const before = Array.from({length: (CLIMB + 1) * width * height}, () => []);
        for (let y = 0; y < height; y++) for (let x = 0; x < width; x++) {
            if (solid(x, y)) continue;
            const flows = FLOWS[kind(x, y)], stands = solid(x, y + 1) || (kind(x, y) & 0x50) === 0x50 && !flows || (kind(x, y + 1) & 0x50) === 0x50 && !FLOWS[kind(x, y + 1)];
            for (let climb = 0; climb <= CLIMB; climb++) {
                const go = (dx, dy, left) => {
                    if (solid(x + dx, y + dy)) return;
                    const against = flows && dx * flows[0] + dy * flows[1] < 0, meets = FLOWS[kind(x + dx, y + dy)], into = meets && dx * meets[0] + dy * meets[1] < 0;
                    before[node(x + dx, y + dy, left)].push([node(x, y, climb), 1 + (against ? 400 : 0) + (into ? 60 : 0) + (SPIKES.includes(kind(x + dx, y + dy)) ? 60 : 0)]);
                };
                if (flows) go(...flows, flows[1] < 0 ? Math.max(climb, 2) : climb);
                go(0, 1, 0);
                if (stands) go(0, -1, CLIMB - 1); else if (climb) go(0, -1, climb - 1);
                for (const dx of [1, -1]) go(dx, 0, stands ? 0 : Math.max(0, climb - 1));
            }
        }
        const far = Array(before.length).fill(Infinity), rows = [[]];
        for (const [x, y] of aims) for (let i = 0; i <= CLIMB; i++) { const at = node(x + first, y, i); far[at] = 0; rows[0].push(at); }
        for (let i = 0; i < rows.length; i++) for (const at of rows[i] || []) if (far[at] === i) for (const [from, price] of before[at]) {
            if (far[from] <= i + price) continue;
            far[from] = i + price;
            (rows[i + price] ??= []).push(from);
        }
        return far;
    }
    const far = fields[id] ??= field();
    return (x, y, speed) => far[node(x + FIRST[stages[ghost.ram('Stage')]], y, Math.min(CLIMB, (speed < 0 ? Math.min(3, Math.round(3 * (speed / 0x500) ** 2)) : 0) + (CLIMB > 4 && Math.round(7 * ghost.ram('Fuel') / 50))))];
}

const where = m => [...m.peek(s.OFFSETX, 6), m.ram('Life')].join();
// In chapter 2 a frame can be so full that a new key counts one later. He goes on as long as he is near. In chapter 6 that is so wherever water is in view.
const isNear = (one, other) => {
    const [a, b] = [one, other].map(text => text.split(',').map(Number)), at = (p, i) => (p[i] | p[i + 1] << 8) + p[i + 2] * 0x2000;
    return CHAPTER > 1 && a[6] === b[6] && Math.abs(at(a, 0) - at(b, 0)) < (HALLS ? 0x600 : CHAPTER > 11 ? 0x1800 : 0xc00) && Math.abs(at(a, 3) - at(b, 3)) < (HALLS ? 0x800 : CHAPTER > 11 ? 0x2800 : 0x1000);
};
// How many tiles he goes around for one life.
const CARE = CHAPTER === 1 ? 12 : 24;
// In the corridor some begin to move later than on the other machine, when there is much to do. Is
// one near him not where it was to be?
const things = m => CHAPTER > 1 && m.peek(s.THINGS, 16 * s.MOSTTHINGS);
const isAstray = expected => {
    const now = things(m), him = place(m, 'SelfX'), word = (all, at) => all.readUInt16LE(at);
    for (let at = 0; at < now.length; at += 16) {
        if (!now[at] && !expected[at] || CHAPTER === 16 && [now, expected].every(all => all[at] < 5) || Math.abs(word(now[at] ? now : expected, at + 2) - him) > (CHAPTER > 16 ? 3 : 7) * 512) continue;
        if (now[at] !== expected[at] || [2, 4].some(i => Math.abs(word(now, at + i) - word(expected, at + i)) > 96)) { if (process.env.ASTRAY) say(`    astray: ${at / 16}, kind ${now[at]} ${word(now, at + 2) / 512},${word(now, at + 4) / 512}, act ${now[at + 9]}, not ${expected[at]} ${word(expected, at + 2) / 512},${word(expected, at + 4) / 512}, act ${expected[at + 9]}`); return true; }
    }
    return false;
};
// Keys, and where he then is, that take him to where this is true, or null. aim is the tile to head
// for, or a list of them, or for go what gives it. After so many steps the best way so far will do.
function search(done, aim, {hold = 6, kept = 24, steps = 200, enough = false, quiet = false} = {}) {
    ghost.settle();
    ghost.write(m.start, m.peek(m.start, 0xf5f0 - m.start));
    const aims = Array.isArray(aim[0]) ? aim : [aim], far = distances(...aims), start = stage();
    const ways = [RIGHT, LEFT, RIGHT | JUMP, LEFT | JUMP, JUMP, 0];
    const shells = [3, 5].includes(CHAPTER) && m.ram('Armed') === LAUNCHER;
    if (quiet) ;                                             // there is something that he must not hit
    else if (CHAPTER > 1) {
        if (CHAPTER < 9 || CHAPTER > 13 && flag('item23')) ways.push(UP, UP | JUMP);              // in the Labyrinth it costs more time than it saves
        if (shells) ways.push(...ways.map(keys => keys | FIRE));
        else ways.forEach((keys, i) => { ways[i] |= FIRE; });    // always, which halves the work
    } else if (m.ram('GunLevel')) ways.push(...ways.map(keys => keys | FIRE));
    let states = [{ram: save(), held: [16, 19].includes(CHAPTER) && taken.at(-1) || 0, path: null}];                // a key that he still holds does nothing new
    // In the Waterway the next piece is only nearer or not.
    const from = CHAPTER === 13 && start in FIRST && far(ghost.ram('TileX'), ghost.ram('TileY'), 0);
    const nears = () => climbs && stages[ghost.ram('Stage')] !== start ? stages[ghost.ram('Stage')] in TOP && (TOP[start] - TOP[stages[ghost.ram('Stage')]]) * climbs > 0 : from !== false && stages[ghost.ram('Stage')] !== start && stages[ghost.ram('Stage')] in FIRST && far(ghost.ram('TileX'), ghost.ram('TileY'), 0) < from;
    const seen = new Set(), width = ghost.ram('MapWidth'), height = ghost.ram('MapHeight');
    for (let depth = 0; depth < steps && states.length; depth++) {
        const next = [];
        for (const state of states) for (const keys of ways) {
            restore(state.ram);
            let held = state.held, path = state.path, over = false;
            for (let i = 0; i < hold && !over; i++) {
                const now = i < hold - 2 ? keys : keys & ~FIRE;     // the finger leaves the key
                ghost.poke('Keys', now);
                ghost.poke('Pressed', now & ~held);
                for (const routine of ROUTINES) ghost.call(routine);
                held = now;
                path = [now, path, where(ghost), things(ghost)];
                if (done(ghost) || ghost.ram('WantedEvent') !== NONE || nears()) {   // some places begin an event
                    return whole(path);
                }
                over = !ghost.ram('Life');
            }
            const x = ghost.ram('TileX'), y = ghost.ram('TileY'), life = ghost.ram('Life');
            const crossed = stages[ghost.ram('Stage')] !== start;
            if (over || x >= width || y >= height && !crossed || crossed && !(CHAPTER > 16 && start in FIRST && stages[ghost.ram('Stage')] in FIRST)) continue;
            const guard = [...Array(s.MOSTTHINGS).keys()].map(i => 16 * i).filter(i => [DOORMAN, QUEEN].includes(ghost.ram('Things', i))).map(i => ghost.ram('Things', i + LIFE))[0] || 0;
            const level = ghost.ram('GunLevel'), stands = ghost.ram('Touching') & 8, signed = name => ghost.ram(name, 1) << 24 >> 24;
            // Basil kills whoever he runs into.
            const basil = CHAPTER === 2 ? Math.abs((ghost.ram('Things', 2) | ghost.ram('Things', 3) << 8) / 512 - x) : 99;
            const danger = basil < 5 && y > 11 && ghost.ram('Things') === names.kinds[7] ? 8 * (5 - basil) : 0;
            const id = [x, y, ghost.ram('OffsetX', 1) >> 2, signed('PlayerYM') >> 1, signed('PlayerXM'), life, guard, level, held].join();
            if (seen.has(id)) continue;
            seen.add(id);
            next.push({ram: save(), held, path, life, place: `${x},${y}`,
                score: danger - (shells ? 4 * ghost.ram('Shells') : 0) + Math.min(far(x, y, (signed('PlayerYM') << 8) + ghost.ram('PlayerYM')), CHAPTER === 13 ? 9999 : 1000) - CARE * life + 3 * guard - 3 * level - 0.3 * ghost.ram('GunEnergy') - (stands ? 1 : 0)
                    + 0.5 * Math.abs(x + (HALLS && FIRST[stages[ghost.ram('Stage')]] || 0) + ghost.ram('OffsetX', 1) / 32 - aims[0][0]) / width});
        }
        next.sort((a, b) => a.score - b.score);
        // Not too many in one place, so that not all are caught in the same corner.
        const crowd = {};
        states = next.filter(state => (crowd[state.place] = (crowd[state.place] || 0) + 1) <= 3).slice(0, kept);
        if (process.env.VERBOSE) console.log(depth, states.length, states[0]?.score.toFixed(1), states[0]?.place, 'life', states[0]?.life);
    }
    return enough && states.length ? whole(states[0].path) : null;
}
const whole = path => {
    const all = [];
    for (let at = path; at; at = at[1]) all.unshift([at[0], at[2], at[3]]);
    return all;
};

// Go there, and look for a new way if the enemies did something else than on the other machine.
// Who dies on the way, or finds no way on, goes back a few plans and makes others, by other steps.
let peaceful = false;                                                   // he does not shoot
function go(done, aim, what, {ahead = stage() in FIRST, quiet = peaceful} = {}) {
    const marks = [];
    let failures = 0, stuck = 0, before = '';
    const least = Math.min(3, Math.ceil(m.ram('Life') / 2));
    const fails = why => {
        assert(++failures < 16, `cannot get to ${what}`);
        if (process.env.PICTURES) m.savePng(`${process.env.PICTURES}/${taken.length}.png`, 2);
        marks.splice(marks.length - stuck, stuck);                // where he got nowhere there is nothing to try
        marks.length = Math.max(1, marks.length - 2 * failures + 1);
        say(`  ${why} on the way to ${what}: back to ${(marks.at(-1) / 15.625).toFixed(0)} s`);
        rewind(marks.pop());
        [stuck, before] = [0, ''];
    };
    for (let tries = 0; !done(m); tries++) {
        assert(tries < 400, `cannot get to ${what}`);
        marks.push(taken.length);
        let keys = null;
        // In the corridor it looks 90 frames ahead, and further when that gets him nowhere.
        const here = [stage(), m.ram('TileX'), m.ram('TileY'), m.ram('Life')].join();
        stuck = here === before ? stuck + 1 : 0;
        before = here;
        const ways = !ahead ? [{kept: 24}, {kept: 80}, {kept: 240}] : [16, 64, 200].map(kept => ({kept: kept << Math.min(stuck, 2), steps: 15 + 10 * stuck, enough: true}));
        const hold = [6, 5, 7, 8, 4][(failures + ANEW) % 5], life = m.ram('Life');
        for (const way of ways) keys ??= stuck < 8 && search(done, typeof aim === 'function' ? aim() : aim, {...way, hold, quiet}) || null;
        if (!keys) { fails(`stuck at ${m.ram('TileX')},${m.ram('TileY')}`); continue; }
        if (process.env.VERBOSE) say(`  ${what}: ${keys.length} frames from ${m.ram('TileX')},${m.ram('TileY')}`);
        const began = taken.length;
        // The further ahead, the less it comes to pass.
        for (const [key, expected, around] of ahead ? keys.slice(0, 60) : keys) {
            step(key);
            if (ahead && taken.length - began > 7 && isAstray(around)) break;
            if (process.env.ASTRAY && where(m) !== expected && !isNear(where(m), expected)) say(`    he is at ${where(m)}, not ${expected}, after ${taken.length - began}`);
            if (done(m) || runs(m) || where(m) !== expected && !isNear(where(m), expected)) break;
        }
        const left = m.ram('Life');
        if (!left || ahead && left < least && life >= least && failures < 8) { fails(left ? 'badly hurt' : 'dead'); continue; }
        if (runs(m)) break;
    }
}
const stands = m => m.ram('Touching') & 8;
// Go to the thing with this event, or of this kind, and look at it.
function look(event, kind) {
    const wanted = t => t.bits & 0x20 && (kind ? t.kind === kind : t.event === number(event)), t = slots(m).find(wanted);
    assert(t, `event ${event} in ${stage()}`);
    const aim = [t.x + 256 >> 9, (t.y + 256 >> 9) + (CHAPTER > 16 && TOP[stage()] || 0)];
    const near = m => {
        const now = slots(m).find(wanted), speed = (m.ram('PlayerXM') | m.ram('PlayerXM', 1) << 8) << 16 >> 16;
        return now && stands(m) && (!slides || Math.abs(speed) < 0x80) && Math.abs(place(m, 'SelfX') - now.x) <= 96 && Math.abs(place(m, 'SelfY') - now.y) < 512
            && !slots(m).some(t => t.kind === DOORMAN && Math.abs(t.x - now.x) < 512);
    };
    let slides = false;                                      // off a small ledge, when he comes to it with speed
    for (let tries = 0; !runs(m); tries++) {
        slides = tries > 0;
        assert(tries < 40, `event ${event} in ${stage()} does not begin`);
        go(near, aim, `event ${event} in ${stage()}`);
        step(0);
        // He may have run on. Then he waits until he stands, and goes back by single steps.
        for (let i = 0; i < 40 && stands(m) && !runs(m); i++) {
            const now = slots(m).find(wanted), off = now ? now.x - place(m, 'SelfX') : 0;
            if (m.ram('PlayerXM') || m.ram('PlayerXM', 1)) step(0);
            else if (Math.abs(off) > 96) step(off > 0 ? RIGHT : LEFT);
            else break;
        }
        if (runs(m)) { say(`${stage()}: an event on the way`); read(); continue; }
        step(DOWN, 2);
        step(0);
        if (process.env.VERBOSE) say(`  looks at ${m.ram('TileX')},${m.ram('TileY')} ${place(m, 'SelfX')},${place(m, 'SelfY')} ${runs(m)}`);
    }
    say(`${stage()}: event ${event}`);
}
const panel = () => String.fromCharCode(...m.peek(s.PANEL, 8 * 23).map(c => c & 127)).replace(/\s+/g, ' ');
// Read on until the event is over, and answer Yes, or what is asked for here.
function read(patience = 6, answers = []) {
    for (let i = 0; runs(m); i++) {
        assert(i < (CHAPTER === 8 ? 9000 : 3000), `the event does not end: ${panel()}, state ${m.ram('ScriptState')}`);
        assert(m.ram('Life'), 'he is dead');
        const waits = m.ram('ScriptState');
        step(0, waits === s.KEYWAIT ? patience : 1);
        if (waits === s.ASKING && !m.ram('ScriptCount') && answers.shift() === false) { step(RIGHT); step(0); }
        if (waits === s.KEYWAIT || waits === s.ASKING) step(JUMP, CHAPTER > 17 ? 2 : 1);           // where a picture is left out one step is half a millisecond
        if (m.over()) break;
    }
    step(0, 2);
}
const visit = event => { look(event); read(); say(`  now in ${stage()}, life ${m.ram('Life')}`); };
const flag = number => { const i = names.flags.indexOf(number); return m.ram('Flags', i >> 3) >> (i & 7) & 1; };

// Someone who watches Balrog's legs: keeps off and shoots, jumps over a charge, and runs from a leap.
function fight() {
    let jumping = 0, away = LEFT, fire = false;
    const slot = () => [...Array(s.MOSTTHINGS).keys()].find(i => m.ram('Things', 16 * i) === BALROG);
    while (!runs(m)) {
        assert(m.ram('Life'), 'loses to Balrog');
        const at = 16 * slot(), field = i => m.ram('Things', at + i);
        const x = (field(2) | field(3) << 8) / 32, act = field(9), timer = field(TIMER), count = field(COUNT), him = place(m, 'SelfX') / 32;
        const far = him - x, off = Math.abs(far), flee = far > 0 ? RIGHT : LEFT, back = far > 0 ? LEFT : RIGHT, room = far > 0 ? 226 - him : him - 78;
        const comes = !!(field(6) & 0x10) === far > 0, leaps = act === 4 || act === 3 && count === 0;
        let direction = 0;
        if (jumping > 0 && --jumping > 0) direction = away;
        else if (act === 3 && comes && !leaps && off > 14 && off < 44 && timer > 4) { jumping = 10; direction = away = back; }
        else if (comes && leaps && off < 80) {
            direction = room > 84 - off ? flee : back;
            if (direction === back && act === 3 && timer < 8 && off < 50) { jumping = 10; away = back; }
        } else if (act === 3 && comes) direction = 0;
        else if (off < 54) direction = room > 6 ? flee : 0;
        else if (off > 70) direction = back;
        if (!direction && !m.ram('Facing') === far > 0) direction = back;
        fire = !fire;
        step(direction | (jumping > 0 ? JUMP : 0) | (fire ? FIRE : 0));
    }
}

const has = kind => [...Array(s.MOSTTHINGS).keys()].some(i => m.ram('Things', 16 * i) === kind);
const opening = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); },
    start() { visit(16); visit(100); },                  // he saves at the disk
    capsule() { visit(400); },
    gun() { visit(110); visit(200); visit(100); },
    cave() { look(102); read(); },
    map() { visit(200); step(MAP); step(0, 30); step(MAP); },
    save() { visit(109); visit(16); visit(100); },
    locket() { visit(103); visit(300); visit(100); },
    toroko() {
        visit(105);
        go(m => runs(m), [9, 9], 'the middle of the Shack');
        read();
        while (has(ATTACKS)) {
            const she = slots(m).find(t => t.kind === ATTACKS);
            for (let i = 0; i < 4; i++) step((she.x > place(m, 'SelfX') ? RIGHT : LEFT) | (i === 2 ? FIRE : 0));
        }
        step(0, 10);
    },
    balrog() { look('of Toroko', TOROKO); read(); fight(); say(`Balrog is beaten, life ${m.ram('Life')}`); read(); visit(100); },
    jack() { visit(104); visit(104); },
    key() { visit(300); visit(100); },
    arthur() { visit(100); visit(200); look(500); read(); },   // the computer first, then the teleporter
};

// Columns are those of all of the corridor, or of Grasstown.
const PARTS = Object.keys(FIRST), SEAMS = [[], [113, 201], [37, 68, 93], [181, 221], [36, 68, 116, 164, 204, 236], [43, 92, 164], [45, 67, 103, 149, 185], [67, 103, 149, 185], [], [], [35, 61, 87], [], [], [], [69, 123, 179, 233], [], [], [], [], [], [], [], [], [], [], [], [], [], [], []][CHAPTER - 1],
    BACK = SEAMS.map(seam => seam - (CHAPTER === 15 ? 3 : CHAPTER > 6 ? 2 : 3));
// Basil is after him in the lowest row, where he cannot get out of its way. And at column 164, where two parts meet, he is over a trap
// which nobody survives: there he has to come high.
const isDoomed = m => CHAPTER === 2 ? m.ram('TileY') > 11 && m.ram('Things') === names.kinds[7]
        && Math.abs((m.ram('Things', 2) | m.ram('Things', 3) << 8) / 512 - m.ram('TileX')) < 14
    : CHAPTER > 2 && slots(m).some(t => t.kind && m.ram('KindTable', t.kind * s.KINDSIZE + s.KINDHARM) === 127 && Math.abs(t.x - place(m, 'SelfX')) < 1024 && Math.abs(t.y - place(m, 'SelfY')) < 1280);
const attribute = (x, y) => { ghost.settle(); ghost.write(m.start, m.peek(m.start, 0xf5f0 - m.start)); ghost.call('AttrAt', {bc: x << 8 | y}); return ghost.result.acc; };
function toPart(wanted, rows = () => true) {
    assert(stage() in FIRST, `he is in ${stage()}`);
    const at = () => PARTS.indexOf(stage()), held = c => PARTS.findLastIndex(p => c >= FIRST[p]);
    while (at() !== wanted && !runs(m)) {
        const from = at(), right = wanted > from, x = (right ? SEAMS[from] : BACK[from - 1]) - FIRST[PARTS[from]];
        const free = [...Array(m.ram('MapHeight')).keys()].filter(y => attribute(x, y) !== WALL && rows(y));
        // It is no way there to go back over the seam that he has just come from.
        const there = m => stages[m.ram('Stage')] === PARTS[from + (right ? 1 : -1)] && rows(m.ram('TileY'));
        go(m => (m === ghost ? there(m) : stages[m.ram('Stage')] !== PARTS[from]) && !isDoomed(m), free.map(y => [x, y]), `the ${right ? 'next' : 'last'} part`);
        say(`  ${stage()}, life ${m.ram('Life')}, gun ${m.ram('GunLevel')}`);
    }
}
function along(column, row) {
    if (SEAMS.length) toPart(SEAMS.filter(seam => column >= seam).length);
    if (runs(m)) return;
    const x = column - FIRST[stage()];
    // In the Labyrinth's shaft the ledges are small: he has to come to a halt on them.
    const slow = m => CHAPTER < 9 || Math.abs((m.ram('PlayerXM') | m.ram('PlayerXM', 1) << 8) << 16 >> 16) < 0x100 && m.ram('TileY') === row;
    go(m => stands(m) && Math.abs(m.ram('TileX') - x) <= 1 && Math.abs(m.ram('TileY') - row) <= 1 && slow(m), [x, row], `column ${column}`);
}
// A long jump onto a block, which needs a run and leaves no room for shots or detours: from this ledge, that way, to that block.
function leap([from, floor], way, [column, row], near = 1, bears = 0) {        // bears: the life that a hit in the air may cost him, if there is no other way
    const there = m => stands(m) && Math.abs(m.ram('TileX') + (FIRST[stages[m.ram('Stage')]] || 0) - column) <= near && Math.abs(m.ram('TileY') - row) <= 0;
    for (let tries = 0; !there(m); tries++) {
        assert(tries < 40, `cannot leap to ${column},${row}`);
        if (bears && m.ram('TileY') > floor + 3) throw Error('he falls');
        if (stage() in FIRST) { if (!stands(m) || m.ram('TileY') !== floor || Math.abs(m.ram('TileX') + FIRST[stage()] - from) > 1) along(from, floor); }
        else go(m => stands(m) && m.ram('TileX') === from && m.ram('TileY') === floor, [from, floor], 'the ledge', {ahead: false, quiet: true});
        // A tile beside it is near enough, but not everywhere.
        if (stage() in FIRST && tries > 1 && tries % 2 === 0) go(m => stands(m) && m.ram('TileX') + (FIRST[stages[m.ram('Stage')]] || 0) === from && m.ram('TileY') === floor, [from - FIRST[stage()], floor], 'the ledge itself');
        while (m.ram('PlayerXM') || m.ram('PlayerXM', 1)) step(0);
        ghost.settle();
        ghost.write(m.start, m.peek(m.start, 0xf5f0 - m.start));
        const begins = save(), life = m.ram('Life');
        const least = tries > 2 && life > 2 * bears ? life - bears : life;
        const attempt = (aside, run, hold, turn) => {        // turn: when he begins to brake in the air
            const keys = [];
            let held = 0;
            const press = now => {
                ghost.poke('Keys', now);
                ghost.poke('Pressed', now & ~held);
                for (const routine of ROUTINES) ghost.call(routine);
                held = now;
                keys.push(now);
                return ghost.ram('Life') >= least && ghost.ram('WantedEvent') === NONE;
            };
            restore(begins);
            for (let i = 0; i <= aside + run + 2 || !stands(ghost); i++) {
                const back = i < aside || i >= aside + run + turn;
                if (i > aside + run + 40 || !press((back ? way ^ LEFT ^ RIGHT : way) | (i >= aside + run && i < aside + run + hold ? JUMP : 0))) return null;
            }
            if (!there(ghost)) return null;
            // And there he has to come to a halt.
            const lands = save(), so = keys.length;
            // When there is much to do a key counts one frame later: he has to come to a halt there in that case, too.
            const halts = (brake, late) => {
                restore(lands);
                keys.length = so;
                held = way;
                return (!late || press(way)) && [...Array(12).keys()].every(i => press(i < brake ? way ^ LEFT ^ RIGHT : 0)) && there(ghost);
            };
            for (const brake of [0, 2, 4, 6]) if ((CHAPTER < 9 || halts(brake, true)) && halts(brake, false)) return keys;
            return null;
        };
        let keys = null;
        for (const turn of [40, 12, 9, 15, 6]) for (const aside of [0, 4, 8]) for (const hold of [20, 10]) for (let run = 0; run < 16; run++) keys ??= attempt(aside, run, hold, turn);
        if (!keys) { step(0, 5 + tries); continue; }
        const begun = taken.length;
        for (const key of keys) step(key);
        // Whom something hits in the air tries that again a little later.
        if (tries < 12 && (m.ram('Life') < least || !there(m) && !runs(m))) { rewind(begun); step(0, 5 + 4 * tries); continue; }
        say(`  leaps to ${m.ram('TileX') + (FIRST[stage()] || 0)},${m.ram('TileY')}, life ${m.ram('Life')}`);
    }
}
// With a run over two gaps, and only one block between them: he jumps again as soon as he is on that.
function bound([from, floor], way, middle, to) {
    const by = (m, [column, row]) => stands(m) && Math.abs(m.ram('TileX') + FIRST[stages[m.ram('Stage')]] - column) <= 1 && m.ram('TileY') === row;
    for (let tries = 0; !by(m, to); tries++) {
        assert(tries < 30, `cannot bound to ${to}`);
        along(from, floor);
        while (m.ram('PlayerXM') || m.ram('PlayerXM', 1)) step(0);
        ghost.settle();
        ghost.write(m.start, m.peek(m.start, 0xf5f0 - m.start));
        const begins = save(), life = m.ram('Life');
        const attempt = (aside, run, wait) => {
            const keys = [];
            let held = 0;
            const press = now => {
                ghost.poke('Keys', now);
                ghost.poke('Pressed', now & ~held);
                for (const routine of ROUTINES) ghost.call(routine);
                held = now;
                keys.push(now);
                return ghost.ram('Life') === life && ghost.ram('WantedEvent') === NONE;
            };
            // Up, and on until he stands again.
            const jump = () => {
                for (let i = 0; i < 40; i++) {
                    if (!press(i < 14 ? way | JUMP : way)) return false;
                    if (i > 3 && stands(ghost)) return true;
                }
                return false;
            };
            restore(begins);
            for (let i = 0; i < aside; i++) if (!press(way ^ LEFT ^ RIGHT)) return null;
            for (let i = 0; i < run; i++) if (!press(way)) return null;
            if (!jump() || !by(ghost, middle)) return null;
            for (let i = 0; i < wait; i++) if (!press(way)) return null;
            return jump() && by(ghost, to) ? keys : null;
        };
        let keys = null;
        for (const aside of [0, 2, 4]) for (let run = 6; run < 24; run++) for (const wait of [0, 1, 2]) keys ??= attempt(aside, run, wait);
        if (!keys) { step(0, 5 + tries); continue; }
        for (const key of keys) step(key);
        say(`  bounds to ${m.ram('TileX') + FIRST[stage()]},${m.ram('TileY')}, life ${m.ram('Life')}`);
    }
}
// Go to this place of the corridor first, as what is there may be in another part.
const at = (column, row, event) => {
    along(column, row);
    if (runs(m) && !(event === 401 || event === 402)) { say(`  on the way in ${stage()} at ${m.ram('TileX')},${m.ram('TileY')}: ${panel()}`); read(); if (stage() in FIRST) along(column, row); }
    visit(event);
};
// Go in where a touch is enough.
function enter(column, row, event) {
    along(column, row);
    go(m => runs(m), [column - FIRST[stage()], row], `event ${event}`);
    read();
    say(`  now in ${stage()}, life ${m.ram('Life')}`);
}
const LIFT = names.kinds[25], IGOR = names.kinds[88];
// Up one floor from this row. He waits beside the lift until it has come from below and halts, steps
// on, and is there when it halts again.
function ride(row) {
    const lift = () => slots(m).find(t => t.kind === LIFT), x = lift().x + 256 >> 9, halts = row > 8 ? 0 : 2;
    go(m => stands(m) && m.ram('TileX') === x + 2, [x + 2, row], 'the lift');
    while (lift().act !== (halts + 7) % 8) step(0);
    while (lift().act !== halts) step(0);
    for (let i = 0; i < 40 && Math.abs(place(m, 'SelfX') - lift().x) > 96; i++) step(LEFT);
    while (lift().act !== halts + 2) step(0);
}
const corridor = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); },
    home() { visit(100); visit(17); visit(16); look(500); read(); },         // Arthur's House, to rest and save
    sue() {
        visit(400);
        go(m => stands(m) && m.ram('TileY') < 10, [2, 9], 'the way out of the pit', {ahead: false});       // Basil runs there
        along(99, 6); assert(runs(m));
        say('Sue and Igor');
        read();
    },
    cthulhu() { at(125, 12, 106); visit(200); visit(16); visit(100); at(114, 2, 401); },
    card() { enter(179, 10, 101); assert.equal(stage(), 'Egg6'); visit(200); visit(100); },
    launcher() {
        at(220, 7, 103);
        assert.equal(stage(), 'EggR');
        ride(8);
        visit(300);
        visit(501);
        ride(12);
        visit(16);
        visit(100);
    },
    shield() { enter(259, 10, 107); assert.equal(stage(), 'Egg1'); visit(200); visit(100); },
    igor() {
        along(283, 7);
        for (let i = 0; !runs(m); i++) { assert(i < 60, 'nothing brings Igor'); step(RIGHT); }      // a trigger two tiles on
        read();
        assert(slots(m).some(t => t.kind === IGOR));
        say(`Igor, life ${m.ram('Life')}`);
        const from = taken.length;
        for (let tries = 0; ; tries++) {
            assert(tries < 10, 'cannot beat Igor');
            step(0, tries);
            for (const keys = fighter(m); !runs(m); ) step(keys());
            if (m.ram('Life')) break;
            say('  loses to Igor');
            rewind(from);
        }
        say(`Igor is beaten, life ${m.ram('Life')}`);
        read();
    },
    egg() { at(291, 8, 108); if (!runs(m)) visit(200); visit(100); },
    side() { at(297, 8, 110); visit(17); visit(16); visit(100); },
    back() { toPart(1); },
    back2() { toPart(0); },
    end() { along(5, 6); visit(100); },
};
function arm(weapon) { while (m.ram('Armed') !== weapon) { step(0x200); step(0, 2); } }
// By the queen of the jellies: missiles until her event begins.
function hunt() {
    arm(LAUNCHER);
    const from = taken.length, she = () => slots(m).find(t => t.kind === QUEEN);
    go(m => runs(m), () => [she().x + 256 >> 9, she().y + 256 >> 9], 'the end of the queen');
    read();
    arm(POLAR);
    say(`the queen is beaten, ${m.ram('Shells')} missiles left, life ${m.ram('Life')}, ${((taken.length - from) / 15.625).toFixed(0)} s`);
}
const grasstown = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); },
    home() { visit(17); visit(16); visit(102); },                         // Arthur's House, to rest and save
    sue() { visit(610); visit(600); visit(100); look(500); read(); },
    santa() { at(18, 13, 500); },
    key() { at(54, 14, 200); },
    fire() {
        along(20, 13);
        go(m => runs(m), [16, 12], 'Santa');
        read();
        at(6, 12, 101);
        visit(500);
        visit(17);
        visit(16);
        visit(100);
    },
    capsule() {                                                            // his shots break the block at 54,5, so he goes without
        along(61, 12);
        along(60, 9);
        leap([53, 7], RIGHT, [61, 5]);
        leap([61, 5], RIGHT, [65, 6]);
        leap([65, 6], LEFT, [61, 3]);
        visit(305);
    },
    chaco() { at(119, 17, 103); visit(200); visit(300); visit(200); visit(16); visit(100); },
    queen() { along(61, 12); along(60, 9); along(54, 7); hunt(); visit(202); },
    juice() { at(119, 17, 103); visit(300); visit(210); visit(16); visit(200); },
    // To the question before the gap, yes, and to the page after which BASIC asks for the next tape.
    east() {
        along(126, 14);
        while (!runs(m)) step(RIGHT);
        while (!/CAVE3B/.test(panel()) || m.ram('ScriptState') !== s.KEYWAIT) step(m.ram('ScriptState') === s.ASKING && taken.at(-1) !== JUMP ? JUMP : 0);
        step(0, 6);
    },
};
// Beats this one, with keys tried out on a second machine, and reads what comes then. Who loses begins anew a little later.
function beat(kind, what, room, weapon = POLAR, {replies = [], ...more} = {}) {
    say(`${what}, life ${m.ram('Life')}, gun ${m.ram('GunLevel')}`);
    const from = taken.length;
    for (let tries = 0; ; tries++) {
        assert(tries < 6, `cannot beat ${what}`);
        arm(weapon);
        step(0, 3 * tries);
        duel(m, step, {kind: names.kinds[kind], room, ...more});
        while (more.pauses && m.ram('Life') && !m.ram('ScriptOn')) { more.pauses(); duel(m, step, {kind: names.kinds[kind], room, ...more}); }
        if (m.ram('Life') && !(s.WATERY && !(m.ram('Air') | m.ram('Air', 1)))) break;
        say(`  loses to ${what}`);
        rewind(from);
    }
    say(`${what} is beaten, life ${m.ram('Life')}, ${((taken.length - from) / 15.625).toFixed(0)} s`);
    if (!more.quiet) read(6, [...replies]);
}
const east = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); },
    rest() { at(187, 13, 107); visit(17); visit(16); visit(100); },
    kazuma() { at(217, 16, 220); visit(230); visit(220); visit(230); },          // the key, and that his door has no keyhole
    power() { at(171, 17, 104); look(200); read(); beat(36, 'Balrog', [4, 17]); },
    malco() { visit(300); visit(100); },
    rest2() { at(187, 13, 107); visit(17); visit(16); visit(100); },
    gumKey() { at(217, 16, 220); visit(230); },
    // The first press lies on a block that can be shot from below, and it kills who does not step aside at once. Then he comes
    // up beside the second, and from its place to the capsule. The first now lies before the door, until he shoots it.
    chamber() {
        at(233, 17, 108);
        const presses = () => slots(m).filter(t => t.kind === names.kinds[114]), floor = m => stands(m) && m.ram('TileY') === 9;
        // At the left end of the block, from where it is not far.
        const here = () => place(m, 'SelfX') / 512, under = x => x > 9.55 && x < 9.85;
        for (let i = 0; !under(here()) || m.ram('PlayerXM') || m.ram('PlayerXM', 1); i++) {
            assert(i < 400, 'he does not get under the block');
            step(i % 4 ? 0 : here() > 9.7 ? LEFT : RIGHT);
        }
        assert.equal(presses().length, 2);
        for (let i = 0; !presses().some(t => t.y > 5 * 512); i++) { assert(i < 200, 'the block holds'); step(UP | (i % 2 ? FIRE : 0)); }
        step(LEFT, 30);
        assert(m.ram('Life'), 'he is under the press');
        // The second lies too high under the ceiling to stand on. He shoots it to pieces from the ledge and stands on its block.
        go(m => stands(m) && m.ram('TileY') === 5 && place(m, 'SelfX') < 9.6 * 512, [9, 5], 'the ledge', {ahead: false, quiet: true});
        for (let i = 0; presses().length > 1; i++) { assert(i < 400, 'the second press holds'); step(i < 2 ? RIGHT : i % 2 ? FIRE : 0); }
        go(m => stands(m) && m.ram('TileY') === 5 && Math.abs(place(m, 'SelfX') - 11 * 512) < 96, [11, 5], 'its block', {ahead: false, quiet: true});
        const block = () => attribute(11, 3) === STAR;
        for (let i = 0; block(); i++) { assert(i < 100, 'the upper block holds'); step(UP | (i % 2 ? FIRE : 0)); }
        step(0, 2);
        go(m => stands(m) && m.ram('TileY') === 2, [9, 2], 'the capsule', {ahead: false, quiet: true});
        visit(304);
        go(m => floor(m) && place(m, 'SelfX') < 9.4 * 512, [9, 9], 'the floor', {ahead: false});
        for (let i = 0; presses().some(t => t.y > 8 * 512 && t.x >> 9 < 11); i++) { assert(i < 400, 'the press holds'); step(i < 2 ? RIGHT : i % 2 ? FIRE : 0); }
        visit(100);
    },
    chest() { at(216, 5, 302); },
    hut() { toPart(2); visit(113); visit(300); visit(100); },          // up in the wind of the fan at 227, 17, so all of it in the last part
    rest3() { at(275, 11, 16); },
    gum() { at(273, 6, 109); },
    frog() { look(200); read(); beat(1001, 'the frog', [2, 18], +(process.env.WEAPON || FIREBALL), JSON.parse(process.env.MORE || '{}')); },
    // To the question at the door, yes, and to the page after which BASIC asks for the next tape.
    next() {
        look(100);
        while (!/CAVE3C/.test(panel()) || m.ram('ScriptState') !== s.KEYWAIT) step(m.ram('ScriptState') === s.ASKING && taken.at(-1) !== JUMP ? JUMP : 0);
        step(0, 6);
    },
};
// Where the search finds no way, as it takes the nearest places for the best: keys by chance on the second machine, until this is true.
// Most of them lead this way, and at every other try the other.
function chance(done, what, {frames = 110, most = 6000, to = LEFT} = {}) {
    let seed = 1 + ANEW;
    const random = below => (seed = seed * 48271 % 0x7fffffff) % below, life = m.ram('Life');
    for (let tries = 0; !done(m); tries++) {
        assert(tries < 6, `no chance to get to ${what}`);
        ghost.settle();
        ghost.write(m.start, m.peek(m.start, 0xf5f0 - m.start));
        const begins = save(), on = tries & 1 ? LEFT ^ RIGHT ^ to : to;
        let found = null;
        for (let i = 0; i < most && !found; i++) {
            restore(begins);
            const keys = [];
            for (let held = 0, now = 0, left = 0; keys.length < frames && !found; held = now) {
                if (!left--) { now = [on, on, on, on | JUMP, on | JUMP, JUMP, 0, LEFT ^ RIGHT ^ on][random(8)]; left = random(10); }
                ghost.poke('Keys', now);
                ghost.poke('Pressed', now & ~held);
                for (const routine of ROUTINES) ghost.call(routine);
                keys.push(now);
                if (ghost.ram('Life') < life || ghost.ram('WantedEvent') !== NONE) break;
                if (done(ghost)) found = keys;
            }
        }
        if (found) for (const keys of found) step(keys); else step(0, 5);
        say(`  ${what}: ${done(m) ? 'there' : 'not there'}, ${m.ram('TileX') + (FIRST[stage()] || 0)},${m.ram('TileY')}`);
    }
}
// Back from the Gum room's door through all of Grasstown for what Malco needs, and to the end on the bike.
const rest = () => { at(187, 13, 107); visit(17); visit(16); visit(100); };
const queen = () => { along(61, 12); along(60, 9); along(54, 7); hunt(); visit(202); };
const bomb = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); arm(POLAR); },
    rest,
    // Up in the wind of the fan by the Power Room and out of its shaft to the left, which is as hard in the original.
    west() {
        along(180, 18);
        chance(m => stands(m) && stages[m.ram('Stage')] === 'Weed5' && m.ram('TileX') + FIRST.Weed5 <= 177 && m.ram('TileY') <= 9, 'the ledge over the fan');
        toPart(2);
    },
    queen,
    charcoal() { along(20, 13); at(6, 12, 101); visit(300); assert(flag('item12')); visit(17); visit(16); visit(100); },
    queen2: queen,
    // He sleeps there. The way through the fire would cost the juice, which is Malco's.
    chaco() { at(119, 17, 103); visit(210); visit(16); visit(100); assert(flag('item8') && flag('item12')); },
    // Out of the pit by Chaco's house in the wind of its fan, which stands beyond a seam.
    malco() {
        const over = m => stages[m.ram('Stage')] === 'Weed4' && m.ram('TileX') + FIRST.Weed4 >= 117 && m.ram('TileY') <= 10;
        // The wind bears him for a while only: from another place, or a moment later, it goes otherwise.
        for (const from of [112, 113, 111, 114, 112, 113]) if (!over(m)) { along(from, 11); chance(over, 'the ledge over the pit', {to: RIGHT}); }
        along(119, 10);
        at(171, 17, 104);
        visit(303);
        assert(flag('item13'));
        visit(100);
    },
    rest2: rest,
    shelter() { at(217, 16, 220); assert.equal(stage(), 'Shelt'); visit(17); visit(16); },
    ride() { look(100); read(); assert(m.over()); },
};
// The upper half of the Sand Zone, and back to the Sunstones. Something may be said on the way anywhere.
const pass = (column, row) => { for (along(column, row); runs(m); along(column, row)) read(); };
const over = (column, row, event) => { pass(column, row); visit(event); };
const sand = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); },
    sue() { visit(625); visit(17); visit(16); },
    teleport() { look(500); read(); assert.equal(stage(), 'Sand'); },
    pit() { over(3, 12, 101); assert.equal(stage(), 'Curly'); },
    // He is no killer, and takes her Machine Gun for his Polar Star.
    curly() {
        go(m => runs(m), [13, 9], 'Curly');
        read();
        beat(118, 'Curly', [2, 18], +(process.env.WEAPON || POLAR), {replies: [false, true], ...JSON.parse(process.env.MORE || '{}')});
        assert(flag('arms4') && flag(562) && !flag(565));
    },
    children() { visit(200); assert(flag(564)); visit(101); visit(17); visit(16); visit(400); assert(flag(274)); visit(100); visit(100); },
    top() { over(74, 4, 500); },
    presses() {
        pass(190, 7);
        peaceful = true;                                                // or he shoots a press down into the tunnel
        visit(17);
        // The presses lie on the star blocks. He shoots only the lowest row of them, from the floor, and walks through under the rest.
        const row = () => [50, 51, 52, 53, 54, 55].filter(x => attribute(x, 11) === STAR);
        arm(POLAR);
        go(m => stands(m) && m.ram('TileX') === 49 && m.ram('TileY') === 11, [49, 11], 'the blocks', {ahead: false, quiet: true});
        for (let i = 0; row().length; i++) { assert(i < 400, `the blocks ${row()} hold, he is at ${place(m, 'SelfX') / 512},${place(m, 'SelfY') / 512} with ${m.ram('Armed')}, ${m.ram('Rounds')} shots, facing ${m.ram('Facing')}`); step((m.ram('TileX') < row()[0] - 2 || m.ram('Facing') ? RIGHT : 0) | (i % 2 ? FIRE : 0)); }
        go(m => runs(m), [217 - 152, 13], 'Misery', {ahead: false, quiet: true});
        read();
        peaceful = false;
    },
    omega() {
        // In the sand his missiles would only shut it. On its legs, below 140 of its 200, it is over him, and they do it the most harm.
        const legs = () => { for (let i = 0; i < s.MOSTTHINGS; i++) if (m.ram('Things', 16 * i) === names.kinds[1100]) return m.ram('Things', 16 * i + LIFE) < 141; };
        // The Machine Gun loads again only in his hand, and while he does not shoot.
        let loads = false;
        const fires = () => { const rounds = m.ram('Rounds'); loads = rounds && m.ram('Armed') === POLAR && (loads ? rounds < 60 : rounds < 3); return !loads; };
        beat(1100, 'Omega', [54, 76], POLAR, {up: true, near: 24, fires, turn: () => arm(legs() && m.ram('Shells') ? LAUNCHER : POLAR), ...JSON.parse(process.env.MORE || '{}')});
        assert(flag(272));
    },
    back() { pass(55, 9); while (!runs(m)) step(LEFT); read(); assert(flag(273)); },
    // Into the hole, yes, and to the page after which BASIC asks for the next tape.
    next() {
        while (!runs(m)) step(LEFT);
        while (!/CAVE4B/.test(panel()) || m.ram('ScriptState') !== s.KEYWAIT) step(m.ram('ScriptState') === s.ASKING && taken.at(-1) !== JUMP ? JUMP : 0);
        step(0, 6);
    },
};
// The zone's lower half: Jenka gets her dogs, one after another. The way to her begins in the shaft, on the stars in row 25.
// The Machine Gun loads only while he does not shoot. When it is nearly empty he waits, or in a fight goes without for a while.
const reload = () => { for (let i = 0; i < 90 && m.ram('Armed') === POLAR && m.ram('Rounds') && m.ram('Rounds') < (i ? 30 : 10) && !runs(m); i++) step(0); };
let loads = false;
const spares = m => { const rounds = m.ram('Rounds'); loads = rounds && m.ram('Armed') === POLAR && (loads ? rounds < 40 : rounds < 3); return !loads; };
// He keeps off the skulls and what else is on his floor, and shoots them before he goes on.
function clear(what = [49, 135], frames = 300) {
    const kinds = what.map(type => names.kinds[type]);
    for (let i = 0; i < frames && !runs(m); i++) {
        const x = place(m, 'SelfX'), y = place(m, 'SelfY');
        const [near] = slots(m).filter(t => kinds.includes(t.kind) && Math.abs(t.y - y) < 900 && Math.abs(t.x - x) < 4000).sort((a, b) => Math.abs(a.x - x) - Math.abs(b.x - x));
        if (!near) return;
        const to = near.x > x ? RIGHT : LEFT, off = Math.abs(near.x - x), away = to ^ LEFT ^ RIGHT;
        const free = attribute(m.ram('TileX') + (away === RIGHT ? 1 : -1), m.ram('TileY')) !== WALL;
        if (off < 1500 && free) step(i % 12 < 10 ? away : to | FIRE);
        else if (off < 1300) step(i % 20 < 8 ? to | JUMP : to);                // over it, out of the corner
        else step((!m.ram('Facing') === (to === RIGHT) ? 0 : to) | (i % 2 ? FIRE : 0));
    }
}
// Right in the middle of this column, by single steps.
function halt(column) {
    for (let i = 0; i < 200; i++) {
        const off = place(m, 'SelfX') - column * 512, moves = m.ram('PlayerXM') || m.ram('PlayerXM', 1);
        if (!moves && Math.abs(off) < 90) return;
        step(moves ? 0 : off > 0 ? LEFT : RIGHT);
    }
}
// Straight up through a hole that is only as wide as he is, and to that side on top of it.
function rise(column, row, way, top) {
    for (let tries = 0; m.ram('TileY') !== top || !stands(m); tries++) {
        assert(tries < 20, `cannot rise at ${column},${row}`);
        if (m.ram('TileY') !== row || Math.abs(m.ram('TileX') + FIRST[stage()] - column) > 1) along(column, row);
        halt(column - FIRST[stage()]);
        const up = 6 + tries % 4;
        for (let i = 0; i < up + 8; i++) step(i < up ? JUMP : i < up + 5 ? way | JUMP : 0);
    }
    say(`  rises to ${m.ram('TileX') + FIRST[stage()]},${m.ram('TileY')}`);
}
// Down through each of the rows of stars that are left: he jumps on one, and shoots down.
// Whom something hurts there goes back to before that row, or the one above it, and comes a little later.
function dig(...rows) {
    const from = [], lives = [], fails = rows.map(() => 0);
    for (let i = 0, all = 0; i < rows.length;) {
        [from[i], lives[i]] = [taken.length, m.ram('Life')];
        step(0, 9 * fails[i]);
        // Later on he bears some of it.
        const least = lives[i] - (all < 4 || lives[i] < 18 ? 0 : all < 12 || lives[i] < 26 ? 8 : 16);
        digRow(rows[i], least);
        if (m.ram('Life') >= least) { i++; continue; }
        assert(++all < 40, `the stars in row ${rows[i]} cost him his life`);
        say(`  hurt by the stars in row ${rows[i]}, life ${m.ram('Life')} of ${lives[i]}: again`);
        // He may have come down right beside it.
        if (++fails[i] % 2 === 0 && i) { fails[i] = 0; fails[--i]++; }
        rewind(from[i]);
    }
    say(`  down at ${m.ram('TileX') + FIRST[stage()]},${m.ram('TileY')}, life ${m.ram('Life')}`);
}
function digRow(row, least) {
    const hurt = () => m.ram('Life') < least;
    for (let tries = 0; m.ram('TileY') < row && !hurt(); tries++) {
        assert(tries < 60, `the stars in row ${row} hold`);
        toPart(CHAPTER === 8 ? 0 : 1);                                        // he may have slid over the seam
        const SHAFT = 47 - FIRST[stage()];
        // With a skull in the room he is in there is a fight first, for he has nowhere to go from it.
        const pick = (m, at) => [row - 2, row - 1].includes(m.ram('Things', at + 5) >> 1);
        const right = CHAPTER === 8 && row === 28 ? 23 : 18;                   // there is a pocket beside the shaft
        if (stands(m) && m.ram('TileX') > 10 && m.ram('TileX') <= right) for (const type of [49, 135]) duel(m, step, {kind: names.kinds[type], room: [11, right], most: 150, near: 56, fires: spares, over: m => runs(m) || hurt(), pick});
        if (hurt()) return;
        reload();
        if (hurt()) return;
        const holes = [...Array(9).keys()].map(i => SHAFT + i).filter(x => ![STAR, WALL].includes(attribute(x, row)) && ![row - 1, row + 1].some(y => attribute(x, y) === WALL));
        // To where he lands, so that he lands on nobody.
        const lands = x => { let y = row; while (![STAR, WALL].includes(attribute(x, y + 1))) y++; return [x, y]; };
        if (holes.length) { go(who => who === m && hurt() || who.ram('TileY') > row && stands(who), holes.map(lands), `the hole in row ${row}`, {ahead: false}); break; }
        const stars = [...Array(9).keys()].map(i => SHAFT + i).filter(x => attribute(x, row) === STAR && attribute(x, row - 1) !== WALL && attribute(x, row + 1) !== WALL), x = m.ram('TileX');      // and no pocket under it
        // Not where his shots, or he, would go on through the row after that.
        const deep = a => 9 * (attribute(a, row + 3) === STAR);
        // Under a low ceiling he cannot jump high enough to shoot down.
        const low = a => 99 * [2, 3, 4].some(up => attribute(a, row - up) === WALL) + 3 * (attribute(a, row - 2) === STAR);
        // And nobody should be where he would come down.
        const under = a => tries < 4 && slots(m).some(t => [49, 135].some(type => names.kinds[type] === t.kind) && t.y >> 9 >= row && t.y >> 9 <= row + 4 && Math.abs(t.x / 512 - a) < 3.5);
        const costs = new Map(stars.map(a => [a, Math.abs(a - x) + deep(a) + low(a) + 12 * under(a)]));
        const aim = stars.sort((a, b) => costs.get(a) - costs.get(b))[0];
        if (aim === undefined) break;
        // Further right his shots hit what is beside it.
        go(who => who === m && hurt() || stands(who) && who.ram('TileX') === aim && who.ram('OffsetX', 1) < 8 && who.ram('TileY') === row - 1 && !who.ram('PlayerXM', 1), [aim, row - 1], `the stars in row ${row}`, {ahead: false, quiet: true});
        // What is right over his head goes first, or he cannot jump.
        for (let i = 0; i < 60 && !hurt() && attribute(aim, row - 2) === STAR; i++) step(UP | (i % 2 ? FIRE : 0));
        // Whoever comes near is shot first.
        const comes = () => slots(m).some(t => [49, 135].some(type => names.kinds[type] === t.kind) && [row - 2, row - 1].includes(t.y >> 9) && Math.abs(t.x - place(m, 'SelfX')) < 2500);
        for (let i = 0; i < 90 && !(stands(m) && comes()) && m.ram('TileY') < row && attribute(aim, row) === STAR; i++) step(i % 30 < 5 ? JUMP : i % 30 < 26 ? DOWN | (i % 2 && !under(aim) ? FIRE : 0) : 0);
        if (attribute(aim, row) === STAR) step(0, 12);                        // or he falls already, and sees to it where
    }
}
// Up the shaft, and through the stars to the right into the hidden way.
function hidden() {
    along(51, 12);
    dig(13);
    clear();
    // From where the floor still holds he shoots a hole over himself, jumps through it, and shoots the way free that goes off to the
    // right in that row.
    const x = [17, 16, 15, 18].find(x => [STAR, WALL].includes(attribute(x, 16)));
    for (let tries = 0; [x, 18, 19].some(x => attribute(x, 13) === STAR); tries++) {
        assert(tries < 20, 'the stars hold');
        go(m => stands(m) && m.ram('TileX') === x && m.ram('TileY') === 15, [x, 15], 'the way under the stars', {ahead: false, quiet: true});
        halt(x);
        for (let i = 0; i < 60 && attribute(x, 13) === STAR; i++) step(UP | (i % 2 ? FIRE : 0));
        for (let i = 0; i < 40; i++) step((i < 12 ? JUMP : 0) | (m.ram('TileY') <= 13 ? RIGHT | (i % 2 ? FIRE : 0) : 0));
    }
    go(m => stands(m) && m.ram('TileX') >= 19 && m.ram('TileY') === 13, [20, 13], 'the hidden way', {ahead: false, quiet: true});
}
const down = () => { along(49, 24); dig(25, 28, 30); };                                  // from Jenka's house to the lower way
const up = () => { for (const [column, row] of [[70, 47], [55, 46], [53, 43], [49, 41], [51, 38]]) unhurt(() => along(column, row)); rise(51, 38, LEFT, 35); rise(50, 35, RIGHT, 32); };
// A piece of the way on which something may hit him: then he goes back to where it began, and comes a little later.
function unhurt(way, most = 14, loses = 0) {                     // loses: so much life it may cost him
    const begun = taken.length, life = m.ram('Life'), before = wary;
    for (let tries = 0; ; tries++) {
        wary = tries < most ? life - loses : before;
        try { way(); wary = before; return; }
        catch (error) {
            wary = before;
            if (tries >= most) throw error;
            say(`  ${error.message} at ${m.ram('TileX') + (FIRST[stage()] || 0)},${m.ram('TileY')}, life ${m.ram('Life')} of ${life}: again`);
        }
        rewind(begun);
        step(0, 6 + 5 * tries);
    }
}
// From the lowest floor far into the east: with a run over the gap, through the pit with the Skullsteps, whom he shoots from its edge, up at
// its other end, back under the ledge, and over that.
function across() {
    // The ledge before the gap is too high from the floor: from block to block, beginning further west.
    for (const [column, row] of [[75, 44], [78, 43], [82, 41], [89, 39]]) unhurt(() => along(column, row));
    unhurt(() => leap([88, 39], RIGHT, [98, 43]));
    unhurt(() => bound([97, 43], RIGHT, [107, 43], [114, 43]));
    unhurt(() => { rise(115, 43, LEFT, 40); along(118, 39); });
    unhurt(() => leap([119, 39], RIGHT, [127, 39]));
    clear();
    unhurt(() => { along(139, 41); clear([54], 900); along(154, 37); });
    unhurt(() => { along(149, 35); along(140, 35); along(134, 32); along(137, 30); along(144, 29); });
    // Two more of them, whom he does not get past: from where he sees them, and again where they may have gone.
    // Those on that ledge, wherever he is: to be out of its reach is not to have beaten it.
    const pick = (m, at) => {
        const x = (m.ram('Things', at + 3) >> 1) + FIRST[stages[m.ram('Stage')]], y = m.ram('Things', at + 5) >> 1;
        return x > 137 && x < 158 && y > 24 && y < 33;
    };
    const fight = () => {
        // They walk to and fro there, and he waits until one is near.
        const near = () => [...Array(s.MOSTTHINGS).keys()].some(i => m.ram('Things', 16 * i) === names.kinds[54] && pick(m, 16 * i));
        for (let i = 0; i < 100 && !near() && !runs(m); i++) step(0);
        const x = m.ram('TileX');
        duel(m, step, {kind: names.kinds[54], room: [x - 7, x + 5], most: 300, near: 72, fires: spares, over: runs, pick});
        say(`  the Skullsteps are gone, life ${m.ram('Life')}`);
    };
    unhurt(() => { fight(); fight(); toPart(PARTS.length - 2, row => row < 31); fight(); along(156, 33); }, 12);
    // Behind the end of the ledge it goes down into a cave: he leaps over that.
    leap([156, 33], RIGHT, [161, 39]);
    // From pillar to pillar, with spikes between them.
    leap([162, 39], RIGHT, [170, 39], 2);
    leap([171, 39], RIGHT, [179, 39], 2);
    leap([180, 39], RIGHT, [188, 39], 2);
}
// With little life left he first shoots from below whoever waits in the shaft.
function snipe() {
    if (m.ram('Life') > 16) return;
    along(51, 24);
    for (const type of [49, 135]) duel(m, step, {kind: names.kinds[type], room: [12, 17], most: 900, up: true, over: m => runs(m) || !m.ram('Life') || m.ram('TileY') > 25, fires: spares,
        pick: (m, at) => { const y = m.ram('Things', at + 5) >> 1, x = m.ram('Things', at + 3) >> 1; return x > 8 && x < 20 && y > 12 && y < 26; }});
    say(`  the shaft is free, life ${m.ram('Life')}`);
}
const climb = () => { along(49, 24); clear(); snipe(); along(50, 12); toPart(0, row => row < 13); };     // out at the top, to Curly's house
const home = count => { dig(13, 16, 19, 22); along(49, 24); clear(); at(35, 26, 103); assert.equal(stage(), 'Jenka1'); visit(200); assert(flag(589 + count) && !flag(274)); visit(16); visit(100); };
const lower = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); },
    first() { home(1); },                                   // Curly's, that he has with him
    // Up the shaft again, and through the stars to the right.
    rest() { climb(); at(3, 12, 101); visit(101); visit(17); visit(16); visit(100); visit(100); },
    chest() { hidden(); along(60, 16); along(76, 18); at(99, 24, 501); visit(412); assert(flag(274)); },
    second() { along(60, 16); along(55, 13); home(2); },       // up the step in the hidden way first
    stairs() { down(); along(75, 44); along(78, 43); along(82, 41); along(89, 39); along(88, 37); along(91, 34); rise(91, 34, RIGHT, 31); along(88, 29); },
    dark() { at(73, 26, 104); assert.equal(stage(), 'Dark'); visit(400); assert(flag(274)); visit(100); },
    back() { up(); },
    third() { home(3); },
    // With so little life left he goes up to Curly's bed first.
    below() { climb(); at(3, 12, 101); visit(101); visit(17); visit(100); visit(100); dig(13, 16, 19, 22); down(); },
    // It runs from him. He looks, and waits until it comes by.
    shy() {
        for (const column of [66, 78, 92, 104, 114, 124]) unhurt(() => { clear([134, 49]); along(column, 47); });
        const dog = () => slots(m).find(t => t.kind === names.kinds[126]);
        // Who throws bones at him there he beats first.
        const near = (m, at) => Math.abs((m.ram('Things', at + 2) | m.ram('Things', at + 3) << 8) - place(m, 'SelfX')) < 4500 && Math.abs((m.ram('Things', at + 4) | m.ram('Things', at + 5) << 8) - place(m, 'SelfY')) < 2000;
        const guard = () => {
            const x = m.ram('TileX');
            for (const type of [135, 134, 49]) duel(m, step, {kind: names.kinds[type], room: [x - 8, x + 8], most: 400, near: 64, fires: spares, over: runs, pick: near});
        };
        guard();
        while (!dog()?.act) step(LEFT);
        for (let i = 0; !runs(m); i++) {
            assert(i < 1500, 'it does not come by');
            assert(m.ram('Life'), 'he is dead');
            step(m.ram('Inspecting') || i % 4 ? 0 : DOWN);
            if (i % 16 === 0) guard();
        }
        read();
        assert(flag(274));
    },
    again() { up(); },
    fourth() { home(4); },
    // With little life left he rests at Curly's once more before the long way.
    rest4() { climb(); at(3, 12, 101); visit(101); visit(17); visit(100); visit(100); unhurt(() => dig(13, 16, 19, 22), 14, 2); unhurt(down, 14, 4); },
    lower() { arm(FIREBALL); for (const [column, row] of [[49, 41], [53, 43], [55, 46], [70, 47], [75, 44]]) unhurt(() => along(column, row)); },      // the Machine Gun is always empty on such ways
    // The last dog is on a ledge, two leaps from block to block. Over that is a spot that heals, on a star block.
    far() {
        across();
        // The flock is in the air over the next gap. A few hits are no harm so near to what heals him.
        const loses = Math.floor(m.ram('Life') / 2);
        unhurt(() => {
            leap([188, 39], RIGHT, [198, 41], 1, 8);
            for (const [column, row] of [[206, 39], [233, 35]]) along(column, row);
        }, 40, loses);
        unhurt(() => along(229, 32), 14, 8);
        unhurt(() => leap([229, 32], LEFT, [222, 32]));
        unhurt(() => leap([222, 32], LEFT, [215, 32]));
        unhurt(() => along(210, 29));
        halt(210 - FIRST[stage()]);
        arm(POLAR);                                                         // the Fireball leaves star blocks whole
        reload();
        for (let i = 0; i < 200 && attribute(210 - FIRST[stage()], 27) === STAR; i++) step(UP | (i % 2 ? FIRE : 0));
        step(0, 30);
        visit(17);
        arm(FIREBALL);
        at(213, 32, 401);
        assert(flag(274));
    },
    // Back over the pillars, and through the cave under the ledge.
    last() {
        for (const [column, row] of [[208, 38], [198, 41], [191, 42]]) unhurt(() => along(column, row));
        unhurt(() => leap([191, 42], LEFT, [189, 39]));
        for (const [from, to] of [[187, 181], [178, 172], [169, 163]]) unhurt(() => leap([from, 39], LEFT, [to, 39], 2));
        for (const [column, row] of [[157, 36], [153, 41], [140, 41], [124, 47]]) unhurt(() => along(column, row));
        up();
        arm(POLAR);
        reload();
        along(49, 24);
    },
    // He cannot come back from part C, so he sleeps first.
    rest5() { climb(); at(3, 12, 101); visit(101); visit(17); visit(100); visit(100); dig(13, 16, 19, 22); along(49, 24); },
    next() {
        along(35, 26);
        look(103);
        while (!/CAVE4C/.test(panel()) || m.ram('ScriptState') !== s.KEYWAIT) step(m.ram('ScriptState') === s.ASKING && taken.at(-1) !== JUMP ? JUMP : 0);
        step(0, 6);
    },
};
// With the last dog at Jenka's, down once more, and to the storehouse. The Life Pot he drinks when Toroko has him nearly beaten.
const storehouse = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); assert.equal(stage(), 'Jenka2'); },
    jenka() { visit(220); assert(flag('item15')); visit(16); visit(100); },
    down() { down(); },
    lower() { arm(FIREBALL); for (const [column, row] of [[49, 41], [53, 43], [55, 46], [70, 47], [75, 44]]) unhurt(() => along(column, row)); },             // the Machine Gun is always empty on such ways
    across() { across(); },
    door() { at(231, 36, 230); assert.equal(stage(), 'Gard'); assert(slots(m).some(t => t.kind === names.kinds[140])); },
    toroko() {
        const drinks = () => {
            say(`  drinks the Life Pot, life ${m.ram('Life')}`);
            step(PAUSE); step(0, 2); step(UP); step(0, 2); step(JUMP); step(0, 2);
            read();
        };
        beat(140, 'Toroko', [5, 24], +(process.env.WEAPON || POLAR), {near: 56, up: true, fires: spares, over: m => m.ram('ScriptOn') || m.ram('Life') && m.ram('Life') < 14 && flag('item15'), pauses: drinks});
    },
    king() { visit(505); visit(505); assert(m.ram('BladeLevel')); },        // his last words, and then what he leaves
    outside() { visit(100); assert(m.over()); },
};
// Up the shaft to the switch, through the hall to the shop and the Camp, to the clinic for the medicine, and out by the chest upstairs.
// Whoever is near him, or where he wants to go, is shot first, from the ledge that he stands on.
const hush = to => {
    const by = ([column, row], x, y, wide) => Math.abs(x / 512 - column) < wide && Math.abs(y / 512 - row) < 3;
    if (Math.abs(to[0] - m.ram('TileX')) > 6 || Math.abs(to[1] - m.ram('TileY')) > 4) return;
    // On a small ledge there is no room for a fight.
    const [column, row] = [m.ram('TileX'), m.ram('TileY')], holds = x => attribute(x, row + 1) === WALL;
    if (!holds(column) || ![1, -1].some(way => holds(column + way) && holds(column + 2 * way)) && !(holds(column - 1) && holds(column + 1))) return;
    const near = (x, y) => Math.abs(y / 512 - row) < 2.5 && (by([column, row], x, y, 3) || by(to, x, y, 3));
    const pick = (m, at) => near(m.ram('Things', at + 2) | m.ram('Things', at + 3) << 8, m.ram('Things', at + 4) | m.ram('Things', at + 5) << 8);
    for (const type of [147, 153]) for (let i = 0; i < 2 && slots(m).some(t => t.kind === names.kinds[type] && near(t.x, t.y)); i++) {
        const x = m.ram('TileX');
        reload();
        duel(m, step, {kind: names.kinds[type], room: [x - 2, x + 3], most: 80, near: 40, up: true, ahead: 20, floor: m.ram('TileY'), fires: spares, over: runs, pick});
    }
};
const by = (...places) => { for (const [column, row] of places) { unhurt(() => { hush([column, row]); along(column, row); }, +(process.env.MOST || 8), 3); say(`  at ${m.ram('TileX')},${m.ram('TileY')}, life ${m.ram('Life')}`); } };
const hop = (from, way, to, loses = 3, most = 40) => {
    unhurt(() => {
        lowest = m.ram('TileY') <= from[1] + 1 && from[1] + 2;
        try { hush(from); along(...from); hush(to); leap(from, way, to); } finally { lowest = 0; }
    }, most, loses);
};
// Onto the block that goes to and fro in this row and the one below it, wherever it is.
const aboard = row => {
    const block = m => slots(m).find(t => t.kind === names.kinds[149] && t.y >> 9 === row), column = () => block(m).x >> 9;
    unhurt(() => {
        lowest = m.ram('TileY') <= row + 4 && row + 5;
        try {
            go(m => stands(m) && m.ram('TileY') === row - 1 && Math.abs(place(m, 'SelfX') - 256 - block(m).x) < 480, () => [[column(), row - 1], [column() + 1, row - 1]], `the block in row ${row}`);
        } finally { lowest = 0; }
    }, 40, 9);
    say(`  aboard at ${m.ram('TileX')},${m.ram('TileY')}, life ${m.ram('Life')}`);
};
// He stands still until the block in that row is there.
const until = (row, there) => { for (let i = 0; i < 200 && !there(slots(m).find(t => t.kind === names.kinds[149] && t.y >> 9 === row).x / 512); i++) step(0); };
// Onto the block that goes up and down in this column and the next, when it is at the bottom, and on it up to that row.
const lift = (at, row) => {
    const block = m => slots(m).find(t => t.kind === names.kinds[157] && t.x >> 9 === at), on = m => stands(m) && Math.abs(place(m, 'SelfX') - 256 - block(m).x) < 500 && Math.abs(block(m).y - 768 - place(m, 'SelfY')) < 200;
    say(`  the lift is at ${block(m).x / 512},${block(m).y / 512}, he at ${place(m, 'SelfX') / 512},${place(m, 'SelfY') / 512}`);
    // It sleeps up there until he is under it, and comes down on him who stays.
    const begins = block(m).y;
    go(m => block(m).y !== begins, [at, m.ram('TileY')], 'under the lift');
    // At the bottom it fills the way in up to the lintel. So he has to be past it before it is down, over the spikes on its other side, and
    // to come down on it from there, on its right half: over the left one there is a wall.
    ghost.settle();
    ghost.write(m.start, m.peek(m.start, 0xf5f0 - m.start));
    const wakes = save(), life = m.ram('Life'), dice = (low, high) => low + (seed = seed * 48271 % 0x7fffffff) % (high - low + 1);
    let seed = 1 + ANEW;
    let keys = null, tries = 0;
    for (; !keys && tries < 20000; tries++) {
        const aim = [[0, dice(0, 45)], [RIGHT, dice(1, 12)], [RIGHT | JUMP, dice(4, 18)], [JUMP, dice(0, 8)], [LEFT | (dice(0, 1) && JUMP), dice(1, 12)], [RIGHT, dice(0, 4)], [0, 14]].flatMap(([key, times]) => Array(times).fill(key));
        let held = 0;
        restore(wakes);
        if (aim.every((now, i) => {
            ghost.poke('Keys', now);
            ghost.poke('Pressed', now & ~held);
            for (const routine of ROUTINES) ghost.call(routine);
            held = now;
            return ghost.ram('Life') === life && (i < aim.length - 14 || i % 7 || block(ghost).y > begins);
        }) && on(ghost) && place(ghost, 'SelfX') - 256 - block(ghost).x > 0) {
            // Not every one works there as here, if a key counts a frame later.
            const begun = taken.length;
            for (const key of aim) step(key);
            if (on(m)) keys = aim;
            else { say('  not there'); rewind(begun); }
        }
        if (tries % 100 === 99) say(`  ${tries + 1} jumps tried`);
    }
    assert(keys, 'he cannot get onto the lift');
    say(`  aboard at ${m.ram('TileX')},${m.ram('TileY')}, life ${m.ram('Life')}`);
    for (let i = 0; i < 300 && m.ram('TileY') > row; i++) step(0);
    say(`  up at ${m.ram('TileX')},${m.ram('TileY')}, life ${m.ram('Life')}`);
};
const labyrinth = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); assert.equal(stage(), 'MazeI'); },
    // King's Blade beats a Critter at one stroke.
    // If the two over the first ledge are awake, no waiting there helps: then he comes a little later.
    shaft() {
        arm(3);
        const begun = taken.length;
        for (let late = 0; ; late++) {
            try {
                step(0, 23 * late);
                by([13, 54]);
                hop([14, 54], RIGHT, [18, 51], 3, 8);
                hop([19, 51], LEFT, [17, 48], 3, 8);
                assert(m.ram('Life') > 11, 'too much life lost');
                hop([17, 48], LEFT, [12, 48], 3, 8);
                break;
            } catch (error) {
                if (late > 20) throw error;
                say(`  not now: ${error.message}`);
                rewind(begun);
            }
        }
    },
    left() { hop([11, 48], LEFT, [4, 49]); hop([5, 49], LEFT, [4, 46]); hop([4, 46], RIGHT, [5, 43]); hop([5, 43], RIGHT, [8, 40]); },
    right() { hop([9, 40], RIGHT, [16, 41]); hop([16, 41], RIGHT, [19, 39]); hop([19, 39], LEFT, [17, 37]); hop([17, 37], LEFT, [15, 34]); },
    upper() { hop([15, 34], LEFT, [12, 31]); hop([12, 31], LEFT, [9, 28]); hop([8, 28], LEFT, [5, 25]); },
    // In the pocket beside it, which he comes into from above.
    capsule() { visit(300); assert(flag(642)); by([5, 25]); hop([5, 25], RIGHT, [5, 22]); },
    // From block to block, which begin to move when he comes near.
    // The second goes over his head while he rides on the first, and he gets onto it at the right end.
    blocks() { aboard(21); until(18, x => x > 21); aboard(18); until(18, x => x < 13); by([9, 16]); },
    // It waits at the other end until he is in its row.
    ride() { by([4, 13]); until(11, x => x < 3); aboard(11); },
    second() { go(m => stands(m) && m.ram('TileY') === 8, [[20, 8], [21, 8]], 'the ledge in row 9'); },
    third() { aboard(6); },
    switch() { visit(402); assert(flag(641)); },
    down() { by([8, 16], [6, 22], [12, 54]); visit(202); assert.equal(stage(), 'MazeH'); },
    hut() { by([25, 12], [10, 10]); visit(101); assert.equal(stage(), 'MazeW'); },
    shop() { by([20, 15]); visit(106); assert.equal(stage(), 'MazeA'); visit(400); visit(16); visit(100); },
    hall() { by([39, 7], [47, 11], [52, 12], [57, 10], [61, 15], [70, 15], [82, 15]); visit(102); assert.equal(stage(), 'MazeO'); },
    camp() { visit(300); assert(flag('item17')); visit(19); visit(16); visit(100); },
    clinic() { by([73, 12], [73, 10], [78, 7], [73, 6], [69, 3]); visit(103); assert.equal(stage(), 'MazeD'); arm(+(process.env.WEAPON || 3)); reload(); },
    ghost() { look(200); read(); beat(160, 'Puu Black', [2, 14], +(process.env.WEAPON || 3), {near: 36, up: true, fires: spares}); assert(flag(711) && !flag(710)); },
    medicine() { visit(100); visit(102); visit(19); visit(300); assert(flag(702)); },
    curly() { visit(320); assert(flag(760)); visit(16); },
    out() { visit(100); assert.equal(stage(), 'MazeW'); },
    line() { by([73, 12], [73, 10], [78, 7], [83, 11], [87, 13], [91, 16]); },
    // Up the shaft without ledges, and down the next.
    lifts() { by([92, 17]); lift(95, 4); by([98, 3], [100, 6], [102, 15]); },
    next() {
        go(m => runs(m), [106, 15], 'the line');
        while (!/CAVE5B/.test(panel()) || m.ram('ScriptState') !== s.KEYWAIT) step([s.ASKING, s.KEYWAIT].includes(m.ram('ScriptState')) && taken.at(-1) !== JUMP ? JUMP : 0);
        step(0, 6);
    },
};
const boulder = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); assert.equal(stage(), 'MazeW'); },
    hall() { say(`  weapon ${m.ram('Armed')}, ${m.ram('Rounds')} rounds, ${m.ram('Shells')} missiles, life ${m.ram('Life')}`); read(); go(m => m.ram('TileX') > 12, [14, 16], 'the hall'); read();
        // He sleeps until one has gone by him.
        go(m => runs(m), [49, 16], 'Monster X'); read(); },
    // His eyes first, then what is behind the hatch.
    monster() {
        beat(1200, 'Monster X', [32, 72], +(process.env.WEAPON || 3), {near: 50, up: true, fires: spares, parts: [names.kinds[1202]], turns: 0, ...JSON.parse(process.env.MORE || '{}')});
        assert(flag(680));
    },
    door() { visit(110); assert.equal(stage(), 'MazeB'); read(); },
    booster() { visit(501); assert(flag('item18')); },
    up() { visit(17); visit(16); visit(110); assert.equal(stage(), 'MazeS'); },
    curly() { visit(300); assert(flag(761)); visit(320); },
    balrog() { beat(169, 'Balrog', [3, 17], +(process.env.WEAPON || 3), {near: 40, up: true, fires: spares}); assert(flag(764) && !flag(763)); },
    chest() { visit(200); assert(flag(766)); },
    next() {
        look(110);
        while (!/CAVE5C/.test(panel()) || m.ram('ScriptState') !== s.KEYWAIT) step([s.ASKING, s.KEYWAIT].includes(m.ram('ScriptState')) && taken.at(-1) !== JUMP ? JUMP : 0);
        step(0, 6);
    },
};
// With Curly: along the first hall, down the shaft at its end, back through the middle one to the button, and through the lowest to the door.
const nest = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); assert.equal(stage(), 'MazeM'); },
    first() { by([12, 10], [30, 10], [45, 10], [60, 10]); },
    second() { by([76, 6], [87, 10], [103, 8], [116, 10]); },
    shaft() { by([124, 10]); by([124, 24]); },
    middle() { by([112, 33], [100, 32], [84, 32], [68, 31]); },
    button() { by([44, 31], [28, 30], [20, 28], [9, 33]); visit(330); assert(flag(782)); },
    down() { by([8, 53]); },
    shop() { visit(310); assert.equal(stage(), 'MazeA'); visit(400); visit(16);
        // Down again, and up on the other side.
        go(m => stands(m) && m.ram('TileX') > 18 && m.ram('TileY') > 7, [20, 9], 'the other side of the shop');
        visit(310); assert.equal(stage(), 'MazeM'); },
    lowest() { by([20, 55], [40, 55], [60, 55], [76, 55]); },
    out() { look(110); while (!m.over()) read(); step(0, 6); },
};
// Through the base: the first console, the shutter that Curly cannot get through, the lift, the console below, and up to the Core.
const core = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); assert.equal(stage(), 'Drain'); },
    drain() { visit(110); assert.equal(stage(), 'Almond'); visit(200); assert(flag(822)); },
    // What it is caught on is over his head.
    caught() {
        arm(+(process.env.WEAPON || POLAR));
        go(m => stands(m) && Math.abs(place(m, 'SelfX') / 512 - 30) < 0.3 && Math.abs(place(m, 'PlayerXM') << 16 >> 16) < 0x40, [30, 16], 'the shutter');
        for (let i = 0; !runs(m); i++) { assert(i < 200, 'nothing gives way'); step(UP | (i & 1 ? FIRE : 0)); }
        read();
        assert(flag(823));
    },
    lift() { visit(200); assert(flag(824)); visit(210); assert(flag(825)); },
    robot() { by([36, 16], [44, 16]); visit(255); },
    // For one without the Booster: what saves her lies at the lower end of the hall.
    rope() { if (process.env.WITHOUT) { visit(240); assert(flag('item30')); } },
    // She speaks, and then it wakes.
    core() { visit(450); say(`  weapon ${m.ram('Armed')}, ${m.ram('Rounds')} rounds, ${m.ram('Shells')} missiles, life ${m.ram('Life')}`);
        beat(1300, 'the Core', [42, 75], +(process.env.WEAPON || 3), {near: 40, up: true, fires: spares, turns: 1, ...JSON.parse(process.env.MORE || '{}')});
        assert(flag(4000), 'he has not beaten it'); },
    // Misery and the doctor, the flood, and how he wakes.
    flood() { for (let i = 0; !flag('item21') || runs(m); i++) { assert(i < 5000, 'he does not wake'); if (runs(m)) read(); else step(0); } say(`  he wakes, life ${m.ram('Life')}`); },
    curly() { visit(306); if (flag('item30')) assert(flag(836)); },
    out() { visit(100); assert.equal(stage(), 'Drain'); },
    next() {
        look(121);
        while (!/CAVE6B/.test(panel()) || m.ram('ScriptState') !== s.KEYWAIT) step([s.ASKING, s.KEYWAIT].includes(m.ram('ScriptState')) && taken.at(-1) !== JUMP ? JUMP : 0);
        step(0, 6);
    },
};
// Down the river: the cabin, the pools, the drain, and Ironhead.
const drifts = (column, row, near = 1) => go(m => stages[m.ram('Stage')] in FIRST && Math.abs(m.ram('TileX') + FIRST[stages[m.ram('Stage')]] - column) <= near && Math.abs(m.ram('TileY') - row) <= near,
    () => [column - FIRST[stage()], row], `${column},${row}`);
const waterway = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); assert.equal(stage(), 'River4'); },
    cabin() { drifts(152, 16, 2); visit(120); assert.equal(stage(), 'Pixel'); },
    // Who carries her finds out there what to do.
    curly() {
        if (!flag(836)) { visit(250); return; }
        visit(250); visit(200); visit(221); visit(250); visit(250);
        look(250); read(6, [false]);
        assert(flag(1444) && flag(836));
    },
    save() { visit(16); visit(100); assert.equal(stage(), 'River4'); },
    river() {
        // By the pools there is something for who carries her.
        for (let i = 0; stage() !== 'Stream'; i++) { assert(i < 9, 'he does not get there'); go(m => runs(m), () => [136 - FIRST[stage()], 38], 'the drain'); read(); }
    },
    iron() { beat(1400, 'Ironhead', [14, 34], +(process.env.WEAPON || POLAR), {swims: true, near: 0, fires: spares, turns: 0, over: m => m.ram('ScriptOn') || m.over(), ...JSON.parse(process.env.MORE || '{}')}); },
    end() { while (!m.over()) { if (runs(m)) read(); else step(0); } step(0, 6); },
};
// The village without anybody: Mr. Little by the graves, the gunsmith in his cave, and the teleporter. One Quote has traded the
// Polar Star away and flies with the first Booster, the other has kept it and gets the second.
const last = (door, tape) => {
    look(door);
    while (!tape.test(panel()) || m.ram('ScriptState') !== s.KEYWAIT) step([s.ASKING, s.KEYWAIT].includes(m.ram('ScriptState')) && taken.at(-1) !== JUMP ? JUMP : 0);
    step(0, 6);
};
// Up through a room from ledge to ledge: a plan for all of it would be too long.
const stops = (...places) => { for (const [x, y] of places) { go(m => stands(m) && Math.abs(m.ram('TileX') - x) < 2 && Math.abs(m.ram('TileY') - y) < 2, [x, y], `${x},${y}`); say(`  at ${x},${y}, life ${m.ram('Life')}`); } };
// A long flight with the Booster from this ledge, that way, to where he stands then: when he runs, jumps, and presses again and again is tried out
// by chance, a little different from the best so far, until it comes to pass on this machine, too.
function flight([x, y], way, there) {
    let seed = 1 + ANEW;
    const random = most => { seed = Math.imul(seed, 1103515245) + 12345 & 0x7fffffff; return (seed >> 8) % most; };
    for (let tries = 0; !there(m); tries++) {
        assert(tries < 20, `cannot fly from ${x},${y}`);
        stops([x, y]);
        step(0, 6);
        ghost.settle();
        ghost.write(m.start, m.peek(m.start, 0xf5f0 - m.start));
        const begins = save();
        let best = [], found = null;
        for (let n = 0; n < 20000 && !found; n++) {
            const plan = best.length && random(4) ? best[random(best.length)].plan.map(value => random(3) ? value : Math.max(0, value + random(5) - 2)) : [12, 16, 3, 20, 6, 12, 6, 12, ...flag('item23') ? [6, 6] : []].map(random);
            // The second Booster goes up while he holds that arrow, for so many frames of the second press and of the third.
            const keys = plan.slice(0, 8).flatMap((times, i) => Array.from({length: times}, (_, n) => (n < (plan[(13 + i) / 2] || 0) && i > 2 && i % 2 ? UP : way) | (i % 2 ? JUMP : 0)));
            restore(begins);
            let held = 0, high = 99;
            for (let i = 0; i < 80; i++) {
                const now = keys[i] ??= way;
                ghost.poke('Keys', now);
                ghost.poke('Pressed', now & ~held);
                for (const routine of ROUTINES) ghost.call(routine);
                held = now;
                high = Math.min(high, ghost.ram('TileY') + (way === LEFT ? 1 : -1) * ghost.ram('TileX') / 2);
                if (there(ghost)) { found = keys.slice(0, i + 1); break; }
                if (i > 30 && stands(ghost) || !ghost.ram('Life')) break;
            }
            best.push({plan, high});
            best.sort((a, b) => a.high - b.high);
            best.length = Math.min(best.length, 8);
        }
        assert(found, `no way to fly from ${x},${y}`);
        for (const keys of found) step(keys);
        for (let i = 0; i < 20 && !stands(m); i++) step(0);
        say(`  flew to ${m.ram('TileX')},${m.ram('TileY')}, life ${m.ram('Life')}`);
    }
}
const village = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); assert.equal(stage(), 'Pool'); },
    pool() { visit(100); assert.equal(stage(), 'Mimi'); },
    // At the house the Professor waits for whoever has left the first Booster behind.
    ...process.env.WITHOUT && {house() { visit(100); assert.equal(stage(), 'Pens1'); if (!runs(m)) go(m => runs(m), [9, 8], 'the Professor'); read(); assert(flag('item23')); visit(17); visit(16); visit(102); }},
    ...{
        graves() { visit(104); visit(200); visit(100); assert(flag(391)); },
        save() { visit(109); visit(17); visit(16); visit(100); },
        cave() { flight([23, 29], LEFT, m => stands(m) && m.ram('TileX') < 11 && m.ram('TileY') < 22); stops([9, 17], [9, 10]); visit(110); assert.equal(stage(), 'Cave'); stops([37, 11], [33, 13], [21, 19], [12, 27], [19, 35], [32, 36], [37, 38]); visit(110); assert.equal(stage(), 'Pole'); },
        gunsmith() { visit(301); visit(301); assert(flag('arms4') || flag('arms13')); visit(100); },
        back() { stops([37, 38], [32, 36], [19, 35], [13, 31], [12, 27], [12, 22], [16, 19], [33, 13], [37, 11]); visit(102); assert.equal(stage(), 'Mimi'); visit(109); visit(17); visit(16); visit(100); while (stage() === 'Mimi') visit(100); }              // beside the door there is a sign,
    },
    leave() { last(500, /CAVE7B/); },
};
// Basus follow him wherever he goes, and shoot: he shoots those near him first, from where he stands.
const swat = () => {
    for (let i = 0; i < 6; i++) {
        const near = (x, y) => Math.abs(x - place(m, 'SelfX')) < 7 * 512 && Math.abs(y - place(m, 'SelfY')) < 5 * 512;
        const found = slots(m).find(t => t.kind === names.kinds[208] && near(t.x, t.y));
        if (!found) return;
        const x = m.ram('TileX');
        arm(+(process.env.WEAPON || POLAR));
        duel(m, step, {kind: found.kind, room: [x - 3, x + 4], most: 160, near: 50, up: true, ahead: 20, fires: spares, over: runs});
    }
};
const past = (...places) => { for (const [column, row] of places) { unhurt(() => { swat(); along(column, row); }, 12, Math.min(8, m.ram('Life') - 1)); say(`  at ${m.ram('TileX') + FIRST[stage()]},${m.ram('TileY')}, life ${m.ram('Life')}`); } };
// The ruined corridor. The one with the first Booster goes by the Sisters' room, the other opens its chest.
const ruin = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); assert.equal(stage(), 'Eggs2'); },
    robot() { visit(210); },
    first() { by([16, 7], [22, 10], [34, 11], [52, 12], [64, 10], [76, 12]); },
    chest() { visit(320); assert(flag(880)); },
    // Up over the two boxes, through a hole behind the second, and out by the Abode.
    second() { past([80, 8], [84, 6], [90, 7], [96, 7], [98, 3], [102, 6], [113, 4], [118, 6]); },
    // The way up is shut by star blocks, and on each lies a press. From the edge below he shoots the block away and steps aside.
    abode() {
        visit(106);
        assert.equal(stage(), 'Cthu2');
        const press = column => slots(m).find(t => t.kind === names.kinds[114] && Math.abs(t.x / 512 - column) < 0.5), here = () => place(m, 'SelfX') / 512;
        for (const [column, floor, low, high, away] of [[12, 9, 11.5, 11.78, LEFT], [11, 6, 11.2, 11.48, RIGHT]]) unhurt(() => {
            const lay = press(column).y;
            // Beside the hole are spikes, and in the room above on the left: from the press that fell he jumps up, as often as it
            // takes to find a jump that costs him nothing.
            const hop = (way, there, what) => {
                const from = taken.length, life = m.ram('Life');
                for (let up = 2; up < 18; up++) for (let side = 0; side < 12; side++) for (let late = 0; late < up + 3; late += 2) {
                    for (let i = 0; i < up + 24 && m.ram('Life') === life; i++) step((i < up ? JUMP : 0) | (i >= late && i < late + side ? way : 0));
                    if (m.ram('Life') === life && stands(m) && there()) return say(`  ${what}: ${up}, ${side}, ${late}`);
                    rewind(from);
                }
                assert.fail(`no jump leads ${what}`);
            };
            const rises = () => {
                go(m => stands(m) && m.ram('TileX') === 10 && m.ram('TileY') === 9, [10, 9], 'the floor beside the press', {ahead: false, quiet: true});
                halt(10.5);
                hop(RIGHT, () => m.ram('TileX') === 12 && m.ram('TileY') === 8, 'onto the press');
                halt(11.9);
                hop(LEFT, () => m.ram('TileY') === 6, 'up through the hole');
            };
            if (floor === 6) rises();
            const still = () => !m.ram('PlayerXM') && !m.ram('PlayerXM', 1);
            for (let i = 0; !(here() > low && here() < high && still() && m.ram('TileY') === floor); i++) {
                assert(i < 400, 'he does not get to the edge');
                if (m.ram('TileY') !== floor || Math.abs(here() - 11.2) > 1) go(m => stands(m) && m.ram('TileY') === floor && Math.abs(place(m, 'SelfX') / 512 - 11) < 0.5, [11, floor], 'the edge', {ahead: false, quiet: true});
                else step(still() ? here() >= high ? LEFT : RIGHT : 0);
            }
            for (let i = 0; press(column).y < lay + 256; i++) { assert(i < 300, 'the block holds'); step(UP | (i % 2 ? FIRE : 0)); }
            // Beside the second he falls back through the hole, straight down between the spikes.
            if (away === LEFT) step(LEFT, 25);
            else for (let i = 0; i < 40; i++) step(here() < 11.8 ? RIGHT : here() > 12 ? LEFT : 0);
            assert(m.ram('Life'), 'he is under the press');
            say(`  a press falls, life ${m.ram('Life')}`);
        }, 12, 0);
        visit(100); assert.equal(stage(), 'Eggs23'); },
    // Below the floor to the shaft before the Observation Room.
    third() { past([142, 12], [154, 11], [166, 13], [178, 12], [185, 7], [189, 6], [195, 6], [198, 12], [194, 14], [201, 14], [204, 10], [206, 8], [208, 6]); visit(101); assert.equal(stage(), 'EggR2'); },
    ...process.env.WITHOUT && {sisters() {
        visit(302);
        // The line comes along the chest's row to him. Only after it do they wake.
        for (let i = 0; !runs(m); i++) { assert(i < 100, 'the line does not come'); step(0); }
        read();
        beat(1500, 'the Sisters', [2, 18], +(process.env.WEAPON || POLAR), {near: 30, up: true, fires: spares, parts: [names.kinds[1502]], turns: 1, ...JSON.parse(process.env.MORE || '{}')});
        assert(flag(920));
    }, disk() { step(0, 30); visit(16); }},                      // it falls down
    out() { visit(101); assert.equal(stage(), 'Eggs24'); },
    fourth() { past([232, 7], [237, 7], [241, 3], [250, 11], [256, 10], [262, 7], [274, 7], [286, 8]); },
    side() { visit(110); assert.equal(stage(), 'EgEnd2'); visit(17); visit(16); visit(100); },
    leave() { last(108, /CAVE7C/); },
};
// The Outer Wall. The one with the first Booster has Mr. Little with him and gets the Nemesis for the Blade, the other opens the chest by the clock.
const wallRow = m => m.ram('TileY') + TOP[stages[m.ram('Stage')]];
const ascend = (...places) => {
    for (const [x, y, near = 1] of places) {
        const there = m => stages[m.ram('Stage')] in TOP && stands(m) && Math.abs(m.ram('TileX') - x) <= near && wallRow(m) === y;
        for (let tries = 0; !there(m); tries++) {
            assert(tries < 12, `cannot climb to ${x},${y}`);
            climbs = Math.sign(wallRow(m) - y);
            // What is in another piece is up or down there, in the highest row of this one, or the lowest.
            const aims = () => {
                const at = y - TOP[stage()], high = m.ram('MapHeight');
                if (at >= 0 && at < high) return [x, at];
                const edge = at < 0 ? 0 : high - 1, free = [...Array(9).keys()].map(i => [x - 4 + i, edge]).filter(([x]) => x >= 0 && attribute(x, edge) !== WALL);
                return free.length ? free : [[x, edge]];
            };
            const from = stage();
            go(m => there(m) || m !== ghost && stages[m.ram('Stage')] !== from, aims, `${x},${y}`);
            if (runs(m)) { say(`  an event at ${m.ram('TileX')},${wallRow(m)}: ${panel()}`); read(); }
        }
        climbs = 0;
        say(`  at ${m.ram('TileX')},${wallRow(m)}, life ${m.ram('Life')}, gun ${m.ram('GunLevel')}`);
    }
};
const cliff = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); assert.equal(stage(), 'EggX2'); },
    // Kazuma asks him to come along. The second says yes, but does not go to him outside.
    egg() { look(500); read(6, [!!process.env.WITHOUT]); visit(110); assert.equal(stage(), 'Oside6'); },
    ...!process.env.WITHOUT && {little() {
        ascend([29, 167], [26, 169, 3], [16, 170, 2], [10, 170], [3, 173]);
        visit(130);
        assert.equal(stage(), 'Little');
        visit(210); visit(200);
        assert(flag(1370) && flag(1372));
        visit(100);
        ascend([10, 170], [16, 170, 2], [26, 169, 3], [29, 167]);
    }},
    ...!process.env.WITHOUT && {kazuma() { ascend([24, 167]); visit(400); }},
    foot() { ascend([24, 161], [21, 157], [19, 153], [22, 144], [24, 141], [23, 139], [24, 137], [25, 134], [24, 131], [25, 128], [27, 125]); },
    ...process.env.WITHOUT && {clock() { ascend([23, 122], [16, 123, 2], [9, 121]); visit(140); assert.equal(stage(), 'Clock'); visit(200); assert(flag('item22')); visit(100); ascend([16, 123, 2], [23, 122]); }},
    ledges() { ascend([27, 118], [27, 115], [22, 109], [24, 106], [28, 106], [32, 106], [40, 104], [37, 101]); },
    middle() { ascend([30, 101, 3], [22, 99], [24, 93], [21, 90], [22, 85], [25, 80], [27, 75], [30, 71], [37, 69], [40, 64], [40, 61], [45, 57]); },
    upper() { ascend([49, 54], [48, 49], [56, 46], [54, 43], [56, 39, 2], [56, 37], [56, 31], [54, 28], [56, 25], [54, 22], [56, 19]); },
    top() { ascend([56, 11], [57, 9], [62, 8], [66, 7], [70, 6], [75, 5]); visit(120); assert.equal(stage(), 'Itoh'); },
    itoh() { if (runs(m)) read(); visit(400); visit(400); visit(16); },
    leave() { last(110, /End of chapter/); },
};
// Through the Plantation, by the rows of all of it.
function wade(...spots) {
    for (const [x, y, near = 1] of spots) {
        const there = m => stages[m.ram('Stage')] in FIRST && m.ram('Life') && stands(m) && Math.abs(m.ram('TileX') + FIRST[stages[m.ram('Stage')]] - x) <= near && Math.abs(wallRow(m) - y) <= Math.min(near, 1);
        go(there, [x, y], `${x},${y}`);
        if (runs(m)) { say(`  an event at ${m.ram('TileX')},${wallRow(m)}: ${panel()}`); read(); }
        say(`  at ${m.ram('TileX')},${wallRow(m)} on ${stage()}, life ${m.ram('Life')}, gun ${m.ram('GunLevel')}`);
    }
}
const plants = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); assert.equal(stage(), 'Cent4'); },
    lake() { wade([20, 104]); visit(265); visit(260); visit(265); visit(260); },
    // The second gets the capsule, and looks into the jail before he is caught.
    ...process.env.WITHOUT && {capsule() { wade([19, 33]); visit(500); assert(flag(1043)); }, early() { wade([102, 55]); visit(110); assert.equal(stage(), 'Jail1'); visit(100); }},
    // Out of the lake he gets by the Booster from its ground, beside the wall that the ledge is over.
    teleporter() {
        wade([6, 109, 1]);
        for (let i = 0; i < 160 && !(wallRow(m) <= 103 && m.ram('TileX') < 3 && stands(m)); i++) step(LEFT | (i % 8 < 6 && wallRow(m) > 102 ? JUMP : 0));
        wade([1, 103]);
        visit(135);
        assert.equal(stage(), 'CentW');
    },
    trap() { visit(150); assert.equal(stage(), 'Jail1'); },
    jail() { visit(200); visit(200); assert(flag(1024)); stops([24, 13], [27, 13], [27, 9]); visit(110); assert(stage() in FIRST); },
    leave() { wade([72, 84]); last(120, /CAVE8B/); },
};
// "Are you busy right now?" No, and the bed: yes. The second goes out first, talks to everybody and sees Itoh before Momorin.
const talks = (event, ...answers) => { look(event); read(6, answers); say(`  now in ${stage()}, life ${m.ram('Life')}`); };
const errands = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); assert.equal(stage(), 'Momo'); },
    ...process.env.WITHOUT && {first() { visit(110); visit(280); visit(111); visit(100); wade([53, 78]); visit(210); wade([118, 83]); visit(100); visit(400); visit(400); visit(16); visit(110); wade([72, 84]); visit(120); talks(200); assert(!flag('item24')); }},
    mask() { talks(200, false); assert(flag('item24')); if (process.env.WITHOUT) { visit(110); visit(280); visit(111); } },
    broken() { visit(100); if (process.env.WITHOUT) { for (const event of [200, 210, 220]) visit(event); wade([22, 74]); visit(230); } wade([14, 69]); visit(240); visit(250); visit(415); assert(flag('item28')); },
    exchange() { visit(130); if (process.env.WITHOUT) for (const event of [230, 220, 210]) visit(event); visit(200); assert(flag('item29')); visit(100); },
    sets() { visit(120); visit(200); assert(flag(1102)); },
    itoh() { visit(100); wade([118, 83]); visit(100); while (!flag('item27')) visit(400); visit(110); },
    controller() { visit(120); visit(200); assert(flag(1103)); visit(110); },
    bed() { visit(16); last(280, /CAVE8C/); },
};
// The first has saved nobody and goes to the rocket. The second gets his Booster, sees Curly and the old man by the lake, beats Ma Pignon for her, and comes back with the Iron Bond.
const upFromTheLake = () => {
    wade([6, 109, 1]);
    for (let i = 0; i < 160 && !(wallRow(m) <= 103 && m.ram('TileX') < 3 && stands(m)); i++) step(LEFT | (i % 8 < 6 && wallRow(m) > 102 ? JUMP : 0));
    wade([1, 103]);
};
const rocket = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); assert.equal(stage(), 'Momo'); },
    momorin() { visit(111); visit(100); wade([73, 78]); visit(360); visit(370); assert(flag(process.env.WITHOUT ? 'item23' : 'item18') && !flag('item24')); },
    ...process.env.WITHOUT && {
        curly() { wade([108, 104]); visit(310); wade([110, 104]); visit(320); assert(flag(1041)); wade([108, 104]); visit(310); assert(flag(1044)); },
        badge() { upFromTheLake(); visit(135); assert.equal(stage(), 'CentW'); talks(150, true); assert.equal(stage(), 'Mapi'); talks(400, true, true, false, true, true, false); assert(flag('item33')); },
        fight() { look(400); read(); beat(313, 'Ma Pignon', [4, 17], POLAR, {near: 30, up: true, fires: spares, turns: 1, ...JSON.parse(process.env.MORE || '{}')}); assert(flag('item34')); visit(100); assert.equal(stage(), 'CentW'); visit(100); },
        memory() { wade([110, 104]); talks(320, true); assert(flag(1045)); visit(320); assert(flag('item39')); wade([108, 104]); visit(310); },
        back() { wade([99, 95], [96, 83, 2], [88, 82, 2], [80, 80, 2], [74, 77]); visit(370); },
    },
    leave() { last(350, /End of chapter/); },
};
// Up the shaft on the rocket, off it to the Puppy, down again, and up to the door. The first has the Booster v0.8 and goes through the cave behind
// it, the second has the v2.0 and is told to put in the next tape. Of the shaft the rows count from its piece's first, 6.
const upTheShaft = (row, way, most) => {
    look(350); read();
    assert(slots(m).some(t => t.kind === names.kinds[231] && t.act === 13), 'it flies');
    const from = taken.length, life = m.ram('Life');
    for (let below = most; below >= 0; below--) for (const up of [0, 2, 5, 9]) for (const aside of [6, 12, 20]) {     // off it so far below, with such a jump
        for (let i = 0; i < 300 && m.ram('TileY') > row + below; i++) step(0);
        for (let i = 0; i < 40 && !(i > 4 && m.ram('TileY') === row && stands(m)); i++) step((i < up ? JUMP : 0) | (i < aside ? way : 0));
        for (let i = 0; i < 20 && (m.ram('PlayerXM') || m.ram('PlayerXM', 1)); i++) step(0);
        if (m.ram('TileY') === row && stands(m) && m.ram('Life') === life && (m.ram('TileX') - 74) * (way === LEFT ? -1 : 1) > 0) return say(`  off the rocket at ${m.ram('TileX')},${row}: ${below}, ${up}, ${aside}`);
        rewind(from);
    }
    throw Error('he does not get off');
};
// He stands and shoots what comes near before he goes on.
const guard = (frames = 60) => {
    for (let i = 0; i < frames; i++) {
        const x = place(m, 'SelfX'), y = place(m, 'SelfY'), [near] = slots(m).filter(t => prey.includes(t.kind) && (Math.abs(t.x - x) < 5 * 512 && Math.abs(t.y - y) < 3 * 512 || Math.abs(t.x - x) < 8 * 512 && Math.abs(t.y - y) < 512)).sort((a, b) => Math.abs(a.x - x) - Math.abs(b.x - x));
        if (!near) return;
        const to = near.x > x ? RIGHT : LEFT;
        step(!m.ram('Facing') === (to === RIGHT) ? 0 : to);
    }
};
// To each of these ledges, at first without any harm, then with a little, and if there is no other way with that of a spike.
const through = (...spots) => {
    for (const spot of spots) {
        const from = taken.length, life = m.ram('Life'), before = wary;
        for (let tries = 0; ; tries++) {
            wary = Math.max(1, life - (tries < 8 ? 0 : tries < 16 ? 6 : 10));
            try { if (tries % 3) guard(30 * (tries % 3)); wade(spot); wary = before; break; }
            catch (error) {
                wary = before;
                if (tries > 30) throw error;
                say(`  ${error.message} at ${m.ram('TileX')},${wallRow(m)}, life ${m.ram('Life')} of ${life}: again`);
            }
            rewind(from);
            step(0, 4 + 3 * tries);
        }
    }
};
const hunt9 = () => { arm(flag(1372) ? 3 : POLAR); prey = [241, 242].map(type => names.kinds[type]); };
const lastcave = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); assert.equal(stage(), 'Cent'); },
    puppy() { upTheShaft(38, LEFT, 8); visit(450); assert(flag(1040) && flag('item15')); },
    top() { stops([68, 71]); for (let i = 0; i < 600 && !slots(m).some(t => t.kind === names.kinds[231] && t.act < 2); i++) step(0); upTheShaft(3, RIGHT, 1); stops([79, 3]); },
    ...process.env.WITHOUT ? {leave() { last(150, /CAVE9B/); }} : {
        door() { visit(150); assert(stage() in FIRST); },
        floor() { hunt9(); through([15, 54], [27, 54], [33, 53], [43, 54], [52, 54], [64, 54], [70, 54], [75, 52], [85, 53], [96, 50], [91, 47]); },
        middle() { hunt9(); through([92, 40], [89, 39], [80, 39, 0], [78, 39, 0], [75, 37, 0], [70, 38], [67, 39], [61, 39], [55, 39], [50, 39], [47, 39]); },
        west() { hunt9(); through([43, 40], [41, 37, 0], [38, 40], [36, 37, 0], [32, 37], [28, 39, 0], [17, 40], [15, 39], [12, 36]); },
        upper() { hunt9(); through([20, 32], [24, 30], [26, 28], [29, 26, 0], [35, 26, 0], [39, 23], [45, 23, 0], [47, 23, 0], [53, 23, 0], [55, 23, 0], [59, 19, 0], [61, 19, 0], [65, 15], [62, 11], [58, 8]); },
        presses() { hunt9(); through([48, 8], [40, 8], [33, 8, 0], [28, 8], [22, 8], [11, 8], [8, 4]); },
        leave() { last(110, /End of chapter/); },
    },
};
// Through the same cave with the Booster v2.0: along its floor, up on the right, back through the middle, up on the left, over all of it to the shaft on the right,
// and by the Red Demon to the door. 1320: its chest is open.
const [DEMON, WAITS] = [names.kinds[276], 250];
const caveX = () => place(m, 'SelfX') / 512, caveY = () => place(m, 'SelfY') / 512 + TOP[stage()];
// To each of these places by trying everything: three frames at a time, and of all that he comes to so the best few go on, those that are near and lost little.
const feel = (...spots) => {
    prey = [];
    for (const [x, y] of spots) {
        const way = caveX() > x ? LEFT : RIGHT, least = Math.max(1, m.ram('Life') - 16), first = m.snapshot(), seen = new Set();
        // How far it is from each free tile of the cave, by free ones; none is a spike if there is another way.
        const {width: wide, kinds} = plantation ??= wholePlantation();
        const steps = Array(kinds.length).fill(999), wave = [Math.floor(y) * wide + Math.floor(x)], solid = at => [0x41, 0x43, 0x46].includes(kinds[at]);
        steps[wave[0]] = 0;
        while (wave.length) {
            const at = wave.shift();
            for (const by of [1, -1, wide, -wide]) {
                const to = at + by, cost = steps[at] + (SPIKES.includes(kinds[to]) ? 6 : 1);
                if (to < 0 || to >= steps.length || solid(to) || Math.abs(at % wide - to % wide) > 1 || steps[to] <= cost) continue;
                steps[to] = cost;
                wave.push(to);
            }
        }
        const toGo = () => {
            const [a, b] = [caveX(), caveY()], [i, j] = [Math.floor(a), Math.floor(b)];
            let sum = 0, weight = 0;
            for (const [di, dj] of [[0, 0], [1, 0], [0, 1], [1, 1]]) {
                const one = steps[(j + dj) * wide + i + di] ?? 999, much = Math.abs(1 - di - (a - i)) * Math.abs(1 - dj - (b - j));
                if (one < 999) { sum += one * much; weight += much; }
            }
            return weight ? sum / weight : 999;
        };
        let dear = 0.12;                                                // what life is worth to him: less and less
        const far = () => toGo() - dear * m.ram('Life'), done = () => Math.abs(caveX() - x) < 0.8 && Math.abs(caveY() - y) < 0.6 && stands(m);
        let few = [{all: first, keys: []}], found = null;
        for (let depth = 0; depth < 120 && !found && few.length; depth++) {
            const next = [];
            dear = Math.max(0.03, 0.3 - 0.007 * Math.max(0, depth - 25));
            for (const {all, keys} of few) for (const move of [[way, way, way], [0, way | JUMP, way | JUMP], [way | JUMP, way | JUMP, way | JUMP], [0, 0, 0], [way | FIRE, way, way | FIRE], [way ^ (LEFT | RIGHT), 0, 0], [0, UP | JUMP, UP | JUMP], [UP | JUMP, UP | JUMP, UP | JUMP]]) {
                m.goBack(all);
                for (const key of move) play(key);
                if (m.ram('Life') < least || m.ram('AtTitle')) continue;
                const place = [Math.round(caveX() * 4), Math.round(caveY() * 3), m.ram('PlayerXM', 1), m.ram('PlayerYM', 1), depth >> 2].join();
                if (seen.has(place)) continue;
                seen.add(place);
                const one = {all: m.snapshot(), keys: [...keys, ...move], far: far(), at: Math.round(caveX())};
                if (done()) { found = one; break; }
                next.push(one);
            }
            // The best, but of each column a few only, so that some wait behind while a press comes down.
            const column = {};
            few = next.sort((a, b) => a.far - b.far).filter(one => (column[one.at] = (column[one.at] ?? 0) + 1) <= 10).slice(0, 60);
            if (process.env.DEBUG && few[0]) { m.goBack(few[0].all); say(`      ${depth}: ${few.length} of ${next.length}, best ${few[0].far.toFixed(1)} at ${caveX().toFixed(1)},${caveY().toFixed(1)}, life ${m.ram('Life')}`); }
        }
        m.goBack(first);
        if (!found) throw Error(`he does not find the way to ${x},${y}`);
        for (const key of found.keys) step(key);
        say(`    at ${caveX().toFixed(1)},${caveY().toFixed(1)}, life ${m.ram('Life')}, gun ${m.ram('GunLevel')}`);
    }
};
const hall = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); assert(stage() in FIRST); },
    floor() { hunt9(); through([14, 54], [23, 54], [30, 54], [42, 54], [52, 54]); feel([60, 54]); hunt9(); through([66, 54], [73, 53, 1], [78, 54], [88, 54]); },
    right() { hunt9(); through([93, 55, 1], [95, 48, 1], [91, 44, 1], [91, 40]); },
    middle() { hunt9(); through([82, 39], [83, 32, 1], [81, 30, 1], [71, 34, 2], [70, 39], [61, 39], [54, 39], [45, 39], [43, 40]); },
    west() { hunt9(); through([38, 40]); feel([30, 40]); hunt9(); through([26, 41], [16, 40], [15, 39], [12, 36]); },
    upper() { hunt9(); through([17, 35], [24, 30], [27, 28], [35, 23], [40, 23], [47, 28, 1], [53, 28, 1], [53, 23, 1], [57, 19]); feel([64, 19], [70, 19], [78, 19], [83, 19]); },
    shaft() { feel([94.6, 21], [92, 8]); },
    demon() {
        prey = [];
        stops([84, 8]);
        arm(flag(1372) ? 3 : POLAR);
        for (let i = 0; i < 90 && !runs(m); i++) step(LEFT);
        read();
        beat(276, 'the Red Demon', [71, 84], flag(1372) ? 3 : POLAR, {near: 40, up: true, over: m => m.ram('ScriptOn') || slots(m).some(t => t.kind === DEMON && t.act >= 50), fires: spares, ...JSON.parse(process.env.MORE || '{}')});
        read();
        visit(251);
        assert(flag(1320) && flag('item31'));
    },
    hall() { step(0, 9 * (+process.env.ANEW || 0)); hunt9(); feel([66, 8], [59, 8], [50, 11], [39, 8]); },
    presses() { feel([36, 8], [28.5, 8], [22.5, 8], [11.5, 8]); hunt9(); through([8, 4]); },
    leave() { last(110, /End of chapter/); },
};
// Over the Balcony, with a rest in the Prefab Building, by the guard, and Misery beaten on her throne.
const mine = () => flag(1372) ? 3 : POLAR, CLOSE = {near: 40, up: true, fires: spares};
const balcony = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); assert(stage() in FIRST); },
    ravils() { arm(mine()); prey = [115].map(type => names.kinds[type]); through([18, 74], [30, 73], [48, 71], [62, 71], [70, 72], [78, 73]); },
    rest() { visit(120); assert.equal(stage(), 'Prefa1'); visit(200); visit(19); visit(16); visit(100); assert(stage() in FIRST); },
    guard() { through([88, 72], [91, 68]); beat(268, 'the guard', [90, 107], mine(), {...CLOSE, ...JSON.parse(process.env.MORE || '{}')}); },
    door() { prey = [115].map(type => names.kinds[type]); through([106, 67], [111, 64], [117, 62]); for (let i = 0; !runs(m); i++) { assert(i < 60, 'no way to the throne'); step(RIGHT); } read(); assert.equal(stage(), 'Ring1'); },
    misery() {
        for (let i = 0; !runs(m); i++) { assert(i < 400, 'she says nothing'); step(RIGHT | (i % 16 < 6 ? JUMP : 0)); }
        read();
        beat(247, 'Misery', [19, 37], mine(), {...CLOSE, ...JSON.parse(process.env.MORE || '{}')});
        assert(flag(1250));
    },
    leave() {
        go(runs, [3, 1], 'the door above');
        while (!/CAV10B/.test(panel()) || m.ram('ScriptState') !== s.KEYWAIT) step([s.ASKING, s.KEYWAIT].includes(m.ram('ScriptState')) && taken.at(-1) !== JUMP ? JUMP : 0);
        step(0, 6);
    },
};
// The King's Table: the Doctor, twice, the hearts out of the cages, and up over the blocks.
const table = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); assert.equal(stage(), 'Ring2'); arm(mine()); },
    talk() { for (let i = 0; !runs(m); i++) { assert(i < 400, 'he says nothing'); step(RIGHT | (i % 16 < 6 ? JUMP : 0)); } read(); assert(flag(1271)); },
    doctor() { beat(263, 'the Doctor', [2, 38], mine(), {...CLOSE, ...JSON.parse(process.env.MORE || '{}')}); assert(!flag(1270)); },
    swollen() { beat(267, 'the Doctor, swollen', [2, 38], mine(), {...CLOSE, ...JSON.parse(process.env.MORE || '{}')}); assert(flag(1270)); },
    hearts() { visit(200); assert(flag(1272)); visit(200); assert(flag(1274)); },
    leave() {
        // Without a Booster the first block is a whole jump above the ledge at the left, and too high from anywhere else.
        for (const [x, y] of flag('item23') ? [[5, 12]] : [[1, 11], [3, 8]]) go(m => stands(m) && m.ram('TileY') === y && Math.abs(place(m, 'SelfX') / 512 - x) < 0.5, [x, y], `the step at ${x},${y}`);
        // The others lie right above one another: off to the right, up, and back over the edge.
        // With the Booster v2.0 he flies up beside them, and over to the last.
        const high = () => stands(m) && m.ram('TileY') === 2 && Math.abs(place(m, 'SelfX') / 512 - 3) < 0.6;
        // He comes there with a run, and must not slide off.
        const there = [taken.length, flag('item23') ? 12 : 8];
        for (let i = 0; !i || !stands(m) || m.ram('TileY') !== there[1]; i++) {
            assert(i < 12, 'he slides off');
            if (i) rewind(there[0]);
            step(LEFT, i);
            step(0, 16 - i);
        }
        for (let i = 0, from = taken.length; flag('item23') && !high(); i++) {
            assert(i < 200, 'he does not fly up');
            if (i) rewind(from);
            step(0, 6);
            step(LEFT, 2 + (i >> 1) % 5);                              // over there the ceiling is lower
            step(JUMP, 4 - i % 2);
            step(0);
            step(UP | JUMP, 12);
            step(LEFT | JUMP, 3 + (i >> 2) % 6);
            for (let k = 0; k < 12 && !high(); k++) step(0);
        }
        for (const y of flag('item23') ? [] : [5, 2]) {
            step(0, 6);
            const from = taken.length;
            let done = false;
            for (let i = 0; !done; i++) {
                assert(i < 200, 'he does not get up');
                const here = () => place(m, 'SelfX') / 512, [aim, lead, off, back] = [3.3 + i % 3 / 10, 1 + (i / 3 | 0) % 2, 2 + (i / 6 | 0) % 3, 5 + (i / 18 | 0) % 4];
                for (let k = 0; k < 9 && stands(m) && Math.abs(here() - aim) > 0.08; k++) { step(here() < aim ? RIGHT : LEFT); step(0, 4); }
                step(0, 2);
                step(RIGHT, lead);
                step(RIGHT | JUMP, off);
                step(LEFT | JUMP, back);
                for (let k = 0; k < 14 && !(done = stands(m) && m.ram('TileY') === y); k++) step(JUMP);
                if (!done) rewind(from);
            }
            step(0, 3);
        }
        for (let k = 0; k < 20 && Math.abs(place(m, 'SelfX') / 512 - 3) > 0.1; k++) { step(place(m, 'SelfX') / 512 < 3 ? RIGHT : LEFT); step(0, 4); }
        for (let i = 0; !runs(m); i++) { assert(i < 60, 'no way out'); step(i % 24 < 14 ? JUMP : 0); }
        while (!/CAV10C/.test(panel()) || m.ram('ScriptState') !== s.KEYWAIT) step([s.ASKING, s.KEYWAIT].includes(m.ram('ScriptState')) && taken.at(-1) !== JUMP ? JUMP : 0);
        step(0, 6);
    },
};
// Black Space: past both lines, and all three of them.
const black = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); assert.equal(stage(), 'Ring3'); arm(mine()); },
    talk() { for (let i = 0; m.ram('CoreIs') < 5; i++) { assert(i < 900, `they say nothing at ${m.ram('TileX')},${m.ram('TileY')}, core ${m.ram('CoreIs')}, ${flag(1340)}, life ${m.ram('Life')}`); step(RIGHT | (i % 24 < 12 ? JUMP : 0)); if (runs(m)) read(); } assert(flag(1340)); },
    misery() { beat(283, 'Misery', [2, 38], mine(), {...CLOSE, over: lies(283), ...JSON.parse(process.env.MORE || '{}')}); },
    sue() { beat(284, 'Sue', [2, 38], mine(), {...CLOSE, over: lies(284), ...JSON.parse(process.env.MORE || '{}')}); },
    core() { beat(1310, 'the Core', [2, 38], mine(), {...CLOSE, near: 56, quiet: true, ...JSON.parse(process.env.MORE || '{}')}); },
    leave() {
        while (!/CAV10D/.test(panel()) || m.ram('ScriptState') !== s.KEYWAIT) step([s.ASKING, s.KEYWAIT].includes(m.ram('ScriptState')) && taken.at(-1) !== JUMP ? JUMP : 0);
        assert(flag(1340));
        step(0, 6);
    },
};
// The island falls: back down through the throne rooms, over the Balcony under the rocks, and off its edge, or into the Prefab Building, where it is open.
const collapse = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); assert.equal(stage(), 'Ring3'); },
    down() { for (const next of ['Ring2', 'Ring1']) { go(runs, [3, 15], 'the hole in the ground'); read(); assert.equal(stage(), next); } go(runs, [0, 10], 'the way out'); read(); assert.equal(stage(), 'Blcny22'); },
    rocks() { feel([111, 64], [106, 67], [91, 68], [80, 73]); },
    ...process.env.WITHOUT ? {
        prefab() { visit(121); assert.equal(stage(), 'Prefa2'); },
        leave() { go(runs, [9, 11], 'the hole'); while (!/End of chapter/.test(panel()) || m.ram('ScriptState') !== s.KEYWAIT) step([s.ASKING, s.KEYWAIT].includes(m.ram('ScriptState')) && taken.at(-1) !== JUMP ? JUMP : 0); step(0, 6); },
    } : {
        west() { feel([70, 72], [62, 72], [55, 71], [44, 72], [31, 72], [18, 74]); go(runs, [10, 67], 'Sue'); read(); },
        leap() { for (let i = 0; !runs(m); i++) { assert(i < 300, 'he does not leap'); step(LEFT | (i % 20 > 6 ? JUMP : 0)); } },
        leave() { while (!/The end/.test(panel()) || m.ram('ScriptState') !== s.KEYWAIT) step([s.ASKING, s.KEYWAIT].includes(m.ram('ScriptState')) && taken.at(-1) !== JUMP ? JUMP : 0); read(); step(0, 6); },
    },
};
// Down the shaft of the Sanctuary, past traps that kill at once, to Curly; then with her on his back through the hall under the falling blocks.
// An event on the way ends a go: he hears it out and goes on.
const onward = (done, aim, what) => { do { if (runs(m)) read(); go(done, aim, what); } while (runs(m)); };
const rests = (...places) => { for (const [x, y] of places) onward(m => stands(m) && Math.abs(m.ram('TileX') - x) < 2 && Math.abs(m.ram('TileY') - y) < 2, [x, y], `${x},${y}`); };
const descent = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); assert.equal(stage(), 'Hell1'); },
    // There is a trap on every step: he flies over all of them, and rests on a spike.
    stairs() { rests([15, 6]); onward(m => m.ram('TileX') <= 4 && m.ram('TileY') >= 19, [4, 20], 'the foot of the stairs'); say(`  at ${m.ram('TileX')},${m.ram('TileY')}, life ${m.ram('Life')}`);
        onward(m => stands(m) && m.ram('TileX') > 14 && m.ram('TileY') < 22, [16, 21], 'the ledge'); say(`  over it, life ${m.ram('Life')}`); },
    // Every step of the last passage kills. The ground above it is the last where the Booster is filled: it has to do for the passage and for the ledge.
    passage() { rests([18, 26], [18, 32], [16, 32]); },
    // The ledge with the Life Capsule is a fall of 55 rows away.
    shaft() {
        const middle = at => { const x = place(m, 'SelfX') / 512; step(x < at - 0.1 ? RIGHT : x > at + 0.1 ? LEFT : 0); };
        const begun = taken.length, some = n => Math.floor(Math.random() * n);
        let best = null;
        for (let i = 0; i < 1500 && !(best?.fuel > 17 || i > 400 && best?.fuel > 10); i++) {
            rewind(begun);
            const [leap, first, low] = [some(3), 12.5 + some(12) / 4, 35 + some(24) / 8];
            try {
                step(0, some(3));
                if (leap) step(LEFT | JUMP, some(4) + 1);
                for (let k = 0; k < 60 && m.ram('Life') && m.ram('TileY') < 39 && place(m, 'SelfX') / 512 > 4.4; k++) {
                    const x = place(m, 'SelfX') / 512, y = place(m, 'SelfY') / 512;
                    if (x < first && y > low - 0.5 * (x > 9) && taken.at(-1) === LEFT) step(LEFT | JUMP, 1 + some(4)); else step(LEFT);
                }
                if (m.ram('Life') && m.ram('TileY') < 40 && place(m, 'SelfX') / 512 <= 4.4 && m.ram('Fuel') > (best?.fuel || 0)) { best = {keys: taken.slice(begun), fuel: m.ram('Fuel')}; say(`  into the shaft with ${best.fuel} ticks of fuel, try ${i}`); }
            } catch (error) { if (!/he is dead/.test(error.message)) throw error; }
        }
        assert(best, 'he does not get to the shaft');
        rewind(begun);
        for (const key of best.keys) step(key);
        for (let k = 0; m.ram('TileY') < 77; k++) { assert(k < 300, 'he does not fall'); if (runs(m)) read(); else middle(3.3); }
        say(`  he falls at ${m.ram('TileX')},${m.ram('TileY')}, life ${m.ram('Life')}, fuel ${m.ram('Fuel')}`);
        const from = taken.length;
        let there = false;
        // The Booster of the Sanctuary carries him level to the right as long as it burns: he falls to the opening's height and flies in.
        for (const row of [92, 91, 93, 90]) for (const at of [3.6, 3.3, 3, 3.9]) for (const slow of [0, 1, 2, 3]) for (const wait of [0, 1]) {
            if (there) break;
            rewind(from);
            try {
                for (let k = 0; m.ram('TileY') < row - (slow ? 3 : 0); k++) { assert(k < 60, 'falls'); middle(at); }
                if (slow) { step(UP | JUMP, slow); for (let k = 0; m.ram('TileY') < row; k++) { assert(k < 60, 'falls'); step(0); } }
                step(0, wait);
                step(RIGHT | JUMP, 5);
                for (let k = 0; k < 24 && !there && m.ram('Life') && m.ram('TileY') < 95; k++) { step(RIGHT); there = stands(m) && m.ram('TileX') >= 5 && m.ram('TileY') === 93; }
                if (process.env.VERBOSE) say(`  row ${row} at ${at} slow ${slow} wait ${wait}: ${m.ram('TileX')},${m.ram('TileY')}, life ${m.ram('Life')}`);
            } catch (error) { if (!/hits him|falls/.test(error.message)) throw error; }
        }
        assert(there, 'he misses the ledge');
        say(`  on the ledge, life ${m.ram('Life')}`);
        // One tile is all there is to stand on.
        for (let k = 0; !runs(m); k++) { assert(k < 40 && m.ram('TileY') === 93, 'he does not get at the capsule'); const off = place(m, 'SelfX') - 6 * 512; if (Math.abs(off) > 90) step(off < 0 ? RIGHT : LEFT); else step(k % 3 ? 0 : DOWN); }
        read();
        rests([16, 98]);
        visit(500);
        assert(flag(1532) && !flag(1531));
        visit(110);
        assert.equal(stage(), 'Hell2');
    },
    hall() { wade([15, 13], [29, 14], [42, 14], [56, 14], [70, 14], [80, 14]); },
    ruin() { wade([85, 13], [90, 11], [98, 12], [105, 14], [115, 14], [128, 14], [140, 11]); },
    leave() { go(runs, [150, 15], 'the way down'); while (!/CAV11B/.test(panel()) || m.ram('ScriptState') !== s.KEYWAIT) step([s.ASKING, s.KEYWAIT].includes(m.ram('ScriptState')) && taken.at(-1) !== JUMP ? JUMP : 0); step(0, 6); },
};
// Through the last hall from right to left. What shuts it are bombs in the wall: he shoots at one until it is lit, keeps off, and goes on when it is gone.
const opened = [];
// Butes that come at him while he is busy there he fights off first, and goes back to his place.
const fends = back => {
    const close = t => Math.abs(t.x - place(m, 'SelfX')) < 2400 && Math.abs(t.y - place(m, 'SelfY')) < 1600, types = [309, 311].map(type => names.kinds[type]);
    if (!slots(m).some(t => types.includes(t.kind) && t.act && close(t))) return;
    const at = m.ram('TileX');
    for (const kind of types) duel(m, step, {kind, room: [at - 3, at + 5], near: 72, ahead: 24, care: 24, most: 160, pick: (g, i) => close({x: g.ram('Things', i + 2) | g.ram('Things', i + 3) << 8, y: g.ram('Things', i + 4) | g.ram('Things', i + 5) << 8})});
    if (back && (m.ram('TileX') + FIRST[stage()] !== back[0] || !stands(m))) through(back);
};
const blast = (x, y, [column, row], way, jumps, off = 0) => {
    const it = () => slots(m).find(t => t.kind === names.kinds[322] && Math.abs(t.x / 512 + FIRST[stage()] - x) < 1 && Math.abs(t.y / 512 - y) < 1.2);
    through([column, row]);
    assert(it(), `no bomb at ${x},${y}`);
    for (let i = 0; it() && !it().act; i++) { if (process.env.SWAT && i % 12 === 0) { fends([column, row]); step(way); step(0); if (!it() || it().act) break; } assert(i < 500, `the bomb at ${x},${y} holds`); if (i % 40 === 39 && !m.ram('Shells')) arm(mine()); step(i < 2 ? way : ((jumps || i > 60) && i % 20 < 6 ? JUMP : 0) | (i % 2 ? FIRE : 0)); }
    say(`  lights the bomb at ${x},${y}, life ${m.ram('Life')}`);
    if (off) onward(m => stands(m) && Math.abs(m.ram('TileX') + FIRST[stages[m.ram('Stage')]] - column - off) < 2, [column + off, row], 'away from it');
    for (let i = 0; it(); i++) { assert(i < 200, 'it does not burst'); if (process.env.SWAT && i % 6 === 0) fends(); if (it()) step(0); }
    plantation ??= wholePlantation();
    for (const by of [0, 1]) plantation.kinds[(y + by) * plantation.width + x] = 0;
    for (const id of Object.keys(fields)) delete fields[id];
};
// What may cost him life he tries again a little later, until it costs none, or little.
const dares = (...ways) => { for (const way of ways) unhurtBy(way); };
function unhurtBy(way) {
    const begun = taken.length, life = m.ram('Life'), before = wary;
    for (let tries = 0; ; tries++) {
        wary = Math.max(1, life - ([0, 0, 0, 0, 6, 6, 6, 6, 12, 12, 12, 12, 18, 18, 18][tries] ?? 28));
        try { way(); wary = before; return; }
        catch (error) { wary = before; if (tries > 24) throw error; say(`  ${error.message} at ${m.ram('TileX') + FIRST[stages[m.ram('Stage')]]},${wallRow(m)}, life ${m.ram('Life')} of ${life}: once more ${slots(m).filter(t => Math.abs(t.x - place(m, 'SelfX')) < 1800 && Math.abs(t.y - place(m, 'SelfY')) < 1800).map(t => `${Object.keys(names.kinds).find(k => names.kinds[k] === t.kind)}/${t.act}@${((t.x - place(m, 'SelfX')) / 512).toFixed(1)},${((t.y - place(m, 'SelfY')) / 512).toFixed(1)}`).join(' ')}`); }
        rewind(begun);
        step(0, 5 + 7 * tries);
    }
}
const bursts = (...how) => () => { arm(m.ram('Shells') ? LAUNCHER : mine()); blast(...how); arm(mine()); };
// He fights each of these who are between two columns of the hall and near that row, and keeps between two others himself.
const clears = (types, [from, to], row, [low, high], back) => {
    const first = FIRST[stage()], begun = taken.length, had = m.ram('Life');
    const there = (g, at) => { const c = (g.ram('Things', at + 2) | g.ram('Things', at + 3) << 8) / 512 + first, r = (g.ram('Things', at + 4) | g.ram('Things', at + 5) << 8) / 512; return c >= from && c <= to && Math.abs(r - row) < 2.5; };
    let best = null;
    for (let tries = 0; tries < 5; tries++) {
        // In a dip or on a ledge out of its reach he would stay for good, so whenever a while has cost it nothing he goes back to the middle.
        for (const type of types) for (let part = 0; part < 9; part++) {
            const all = () => Array.from({length: s.MOSTTHINGS}, (_, i) => 16 * i).filter(at => m.ram('Things', at) === names.kinds[type] && there(m, at)), its = () => all().reduce((sum, at) => sum + 100 + m.ram('Things', at + 15), 0), was = its();
            if (!was || !m.ram('Life') || m.ram('ScriptOn')) break;
            duel(m, step, {kind: names.kinds[type], room: [low - first, high - first], near: tries % 2 ? 48 : 72, ahead: 30, care: 20, most: 80, pick: there});
            if (m.ram('Life') && its() === was) try { through([(low + high) / 2 + tries % 3 - 1 | 0, back ?? row]); } catch (error) { say(`  ${error.message}`); break; }
        }
        const life = m.ram('Life'), left = types.some(type => Array.from({length: s.MOSTTHINGS}, (_, i) => 16 * i).some(at => m.ram('Things', at) === names.kinds[type] && there(m, at)));
        say(`  ${types} between ${from} and ${to}: ${left ? 'not all' : 'all'} beaten, life ${life} of ${had}`);
        if (!left && life && (!best || life > best.life)) best = {life, keys: taken.slice(begun)};
        if (!left && life >= Math.min(had - 3, 30)) return;
        rewind(begun);
        step(0, 3 + 4 * tries);
    }
    assert(best, `they are too many between ${from} and ${to}`);
    rewind(begun);
    for (const keys of best.keys) step(keys);
};
// The Life Pot, once it is needed, from the list in the pause.
const drinks = () => {
    say(`  drinks the Life Pot, life ${m.ram('Life')}`);
    for (let i = 0; !/^ *>|Drink|> /m.test(panel()); i++) { assert(i < 9, `no pause in ${panel()}`); step(PAUSE); step(0, 2 + i); }
    for (let i = 0; !/> ?Drink/.test(panel()); i++) { assert(i < 24, `no pot in ${panel()}`); step(UP); step(0, 2); }
    step(JUMP); step(0, 2);
    read();
    step(0, 2);
    assert(!flag('item15') && m.ram('Life') > m.ram('MaxLife') - 15, `life ${m.ram('Life')}`);
};
const depths = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); assert.equal(stage(), 'Hell33'); },
    presses() { arm(mine()); prey = [309, 310, 311, 317].map(type => names.kinds[type]); through([146, 14], [134, 11], [129, 9], [122, 10], [117, 5]); },
    upper() { through([117, 5]); clears([317], [110, 112], 5, [112, 121]); clears([310], [106, 111], 5, [109, 121]); clears([317], [104, 108], 5, [107, 121]); dares(bursts(103, 3, [108, 5], LEFT, true)); through([102, 10]); },
    stars() { dares(bursts(112, 8, [109, 10], RIGHT, true, -5)); through([115, 14], [108, 14]); },
    lower() { if (flag('item15') && m.ram('Life') < 30) drinks(); dares(bursts(99, 12, [104, 14], LEFT, true, 4)); through([95, 13], [91, 13], [86, 12], [80, 12], [75, 12]); clears([317, 310], [58, 74], 13, [68, 80], 12); through([71, 13], [60, 13]); },
    spikes() { dares(bursts(54, 11, [58, 13], LEFT, true)); through([52, 12], [48, 13]); },
    swords() { dares(bursts(42, 12, [47, 13], LEFT, false)); through([43, 13], [29, 11]); },
    door() { dares(bursts(23, 11, [28, 11], LEFT, false), bursts(21, 11, [28, 11], LEFT, false)); through([20, 12], [17, 13]); },
    press() { while (!runs(m)) step(LEFT); read(); beat(1322, 'the Heavy Press', [2, 18], mine(), {...CLOSE, up: true, ...JSON.parse(process.env.MORE || '{}')}); },
    // The press, once beaten, comes down on whoever stands under it, and leaves a hole.
    leave() { const falls = () => slots(m).some(t => t.kind === names.kinds[1322]); for (let i = 0; !/CAV11C/.test(panel()) || m.ram('ScriptState') !== s.KEYWAIT; i++) assert(m.ram('Life') && i < 4000) || step([s.ASKING, s.KEYWAIT].includes(m.ram('ScriptState')) && taken.at(-1) !== JUMP ? JUMP : falls() ? (place(m, 'SelfX') / 512 > 5 ? LEFT : 0) : place(m, 'SelfX') / 512 < 9 ? RIGHT : place(m, 'SelfX') / 512 > 12 ? LEFT : 0); step(0, 6); },
};
// Between the Heavy Press and Ballos' other forms.
const deepest = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); for (let i = 0; i < 400 && !(stands(m) && m.ram('TileY') > 15 && !runs(m)); i++) { step(0); if (runs(m)) read(); } assert.equal(stage(), 'Hell42'); },
    // He breaks the first statue: from below, as it stands higher than his head.
    statues() {
        arm(mine()); visit(120); assert.equal(stage(), 'Statue');
        rests([8, 9]);
        for (let i = 0; !flag(1590); i++) { assert(i < 600, 'the statue holds'); step(UP | (i % 2 ? FIRE : 0)); }
        step(0, 20); visit(210); visit(100); assert.equal(stage(), 'Hell42');
    },
    passage() { visit(130); assert.equal(stage(), 'Ostep'); },
    corridor() { rests([14, 11], [26, 8]); visit(110); assert.equal(stage(), 'Ballo1'); },
    ballos() { while (!runs(m)) step(RIGHT); read(10); beat(340, 'Ballos', [2, 37], mine(), {...CLOSE, up: true, quiet: true, ...JSON.parse(process.env.MORE || '{}')}); },
    leave() { for (let i = 0; !/CAV11D/.test(panel()) || m.ram('ScriptState') !== s.KEYWAIT; i++) { assert(i < 4000); step([s.ASKING, s.KEYWAIT].includes(m.ram('ScriptState')) && taken.at(-1) !== JUMP ? JUMP : 0); } step(0, 6); },
};
// Whoever of the two is beaten stays, and does nothing.
function lies(type) { return m => runs(m) || !m.ram('Life') || Array.from({length: s.MOSTTHINGS}, (_, i) => 16 * i).some(at => m.ram('Things', at) === names.kinds[type] && m.ram('Things', at + 9) === 9); }
// Ballos' three forms after the man.
const ball = {
    title() { step(0, 20); step(JUMP); step(0, 2); read(); for (let i = 0; i < 600 && !(stands(m) && !runs(m)); i++) { step(0); if (runs(m)) read(); } assert.equal(stage(), 'Ballo1'); },
    // A scene lies between each two of his forms.
    ballos() {
        for (const form of ['hops', 'circles', 'has broken open']) {
            while (runs(m) && m.ram('OrbLastAct') < 33) step(0);
            if (m.ram('OrbLastAct') > 32) break;
            beat(1360, `Ballos, who ${form}`, [2, 37], mine(), {...CLOSE, near: 0, up: true, turns: 0, quiet: true, ...JSON.parse(process.env.MORE || '{}')});
            fs.writeFileSync(`${file}.${form.slice(0, 4)}`, write(taken));
            if (m.ram('OrbLastAct') > 32) break;
        }
    },
    leave() { for (let i = 0; !/CAV11E/.test(panel()) || m.ram('ScriptState') !== s.KEYWAIT; i++) { assert(i < 4000); step([s.ASKING, s.KEYWAIT].includes(m.ram('ScriptState')) && taken.at(-1) !== JUMP ? JUMP : 0); } step(0, 6); },
};
// The end: he only reads.
const film = {
    title() { step(0, 20); step(JUMP); step(0, 2); },
    walls() { while (stage() !== 'Fall') step(m.ram('ScriptState') === s.KEYWAIT && taken.at(-1) !== JUMP ? JUMP : 0); },
    names() { while (!m.ram('AtTitle')) step(m.ram('ScriptState') === s.KEYWAIT && taken.at(-1) !== JUMP ? JUMP : 0); step(0, 6); },
};
const scenes = [opening, corridor, grasstown, east, bomb, sand, lower, storehouse, labyrinth, boulder, nest, core, waterway, village, ruin, cliff, plants, errands, rocket, lastcave, hall, balcony, table, black, collapse, descent, depths, deepest, ball, film][CHAPTER - 1];
// After a small change to a program most of an old way still leads through it, begun a little earlier or later. BEFORE names a file with
// each scene's keys and what they came to; TRIES says how many beginnings are tried before he looks for a way himself.
const before = process.env.BEFORE ? JSON.parse(fs.readFileSync(process.env.BEFORE, 'utf8')) : [];
function asBefore(name) {
    const old = before.find(o => o.name === name), begun = taken.length;
    if (!old || !old.keys.length) return false;
    const flags = () => Buffer.from(m.peek(m.address('Flags'), old.flags.length / 2)).toString('hex');
    for (let i = 0; i < +(process.env.TRIES || 24); i++) {
        try {
            step(0, i);
            for (const keys of old.keys) { step(keys); if (!m.ram('Life')) break; }
            const ends = name !== Object.keys(scenes).at(-1) || m.gone() || /tape|End of/.test(panel());          // he may stand in the right place and not have been asked
            if (ends && stage() === old.stage && m.ram('TileX') === old.x && m.ram('TileY') === old.y && flags() === old.flags && m.ram('Life') >= Math.min(old.life, Math.max(8, old.life - 6))) { say(`  as before, ${i} frames later, life ${m.ram('Life')} for ${old.life}`); return true; }
        } catch (error) { if (error.code === 'ERR_ASSERTION') throw error; }
        rewind(begun);
    }
    return false;
}
const first = process.argv[2] || 'title';
assert(scenes[first], `the scenes are ${Object.keys(scenes)}`);
let text = first === 'title' ? '' : fs.readFileSync(file, 'utf8').split(`# ${first}\n`)[0];
step(0, 0);
for (const keys of recorded(text)) step(keys);
for (const name of Object.keys(scenes).slice(Object.keys(scenes).indexOf(first))) {
    const from = taken.length;
    say(name);
    // What he did until something went wrong is kept beside it, to be looked at.
    try { if (!asBefore(name)) scenes[name](); } catch (error) { fs.writeFileSync(`${file}.part`, `${text}# ${name}\n${write(taken.slice(from))}`); throw error; }
    text += `# ${name}\n${write(taken.slice(from))}`;
    fs.writeFileSync(file, text);
}
say(m.over() ? 'the end' : `in ${stage()}`);
