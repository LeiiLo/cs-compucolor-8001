'use strict';
// Finds keys that take Quote through a stage, past its enemies, by the game's own code. The
// tests play them back, and need new ones when his or the enemies' movement changes.
//   node tools/route.cjs Cave 53,36 55,9 [frames a key is held] [states kept] [seconds]
// At the goal he stands, and the door that is an enemy is dead. It prints pairs for
// tests/combat.cjs: keys (l r left right, z jump, f fire), and for how many times.
const {boot, LEFT, RIGHT} = require('./m100.cjs');
const {stages, things} = require('../tests/story.cjs');

const [stage, from, to, hold = 8, kept = 24, seconds = 100] = process.argv.slice(2);
const [start, goal] = [from, to].map(place => place.split(',').map(Number));
const HOLD = +hold, JUMP = 1, FIRE = 4, STAR = 0x43, WALL = 0x41;
const m = boot(), s = m.symbols;
m.runMs(300);
m.settle();
m.call('EnterStage', {acc: stages.indexOf(stage), bc: start[0] << 8 | start[1]});
m.call('OnAMON');
m.poke('Keys', 0);
m.poke('Pressed', 0);

// How far each tile is from the goal through the air.
const width = m.ram('MapWidth'), height = m.ram('MapHeight');
const price = [];
for (let i = 0; i < width * height; i++) {
    m.call('AttrAt', {bc: i % width << 8 | i / width | 0});
    price.push(m.result.acc === WALL ? Infinity : m.result.acc === STAR ? 4 : 1);
}
const far = Array(width * height).fill(Infinity), queue = [goal[1] * width + goal[0]];
far[queue[0]] = 0;
for (const tile of queue) {
    for (const [dx, dy] of [[1, 0], [-1, 0], [0, 1], [0, -1]]) {
        const x = tile % width + dx, y = (tile / width | 0) + dy, next = y * width + x;
        if (x < 0 || y < 0 || x >= width || y >= height || far[tile] + price[next] >= far[next]) continue;
        far[next] = far[tile] + price[next];
        queue.push(next);
    }
}

const ram = s.IMAGEEND, size = s.RAMEND - ram, map = 900 + 4 * 256;
const save = () => Buffer.concat([m.peek(ram, size), m.peek(m.address('MapCells'), map)]);
const load = state => {
    m.poke('ImageEnd', state.subarray(0, size));
    m.poke('MapCells', state.subarray(size));
};
const door = things[stage].find(t => t.type === 59)?.kind;
const actions = {r: RIGHT, l: LEFT, rz: RIGHT | JUMP, lz: LEFT | JUMP, z: JUMP, '-': 0};
for (const [name, keys] of Object.entries(actions)) actions[name.replace('-', '') + 'f'] = keys | FIRE;

let states = [{ram: save(), held: 0, path: null}];
const seen = new Set(), began = Date.now();
for (let depth = 1; Date.now() - began < seconds * 1000 && states.length; depth++) {
    const next = [];
    for (const state of states) {
        for (const [name, keys] of Object.entries(actions)) {
            load(state.ram);
            m.poke('Keys', keys);
            m.poke('Pressed', keys & ~state.held);
            for (let i = 0; i < HOLD; i++) {
                for (const routine of ['UpdatePlayer', 'Shoot', 'UpdateThings', 'UpdateShots']) m.call(routine);
                m.poke('Pressed', 0);
            }
            const life = m.ram('Life'), x = m.ram('TileX'), y = m.ram('TileY'), stands = m.ram('Touching') & 8;
            if (!life || x >= width || y >= height) continue;
            const slot = door ? [...Array(32).keys()].find(i => m.ram('Things', 16 * i) === door) : undefined;
            const guard = slot === undefined ? 0 : m.ram('Things', 16 * slot + 15);
            const path = [name, state.path];
            if (x === goal[0] && y === goal[1] && stands && !guard) {
                const keys = [];
                for (let step = path; step; step = step[1]) keys.unshift(step[0]);
                const runs = [];
                for (const key of keys) {
                    if (runs.length && runs.at(-1)[0] === key && !key.includes('f')) runs.at(-1)[1]++;
                    else runs.push([key, 1]);
                }
                console.log(`${keys.length * HOLD} frames, life ${life}`);
                console.log(runs.map(([key, times]) => key + (times > 1 ? times : '')).join(' '));
                process.exit();
            }
            const level = m.ram('GunLevel'), signed = (name, bits) => (m.ram(name, 1) << 24 >> 24) >> bits;
            const key = [x, y, m.ram('OffsetX', 1) >> 3, signed('PlayerYM', 2), signed('PlayerXM', 1), life, guard, level, keys & JUMP].join();
            if (seen.has(key)) continue;
            seen.add(key);
            const score = far[y * width + x] - 12 * life + 3 * guard - 3 * level - 0.3 * m.ram('GunEnergy') - (stands ? 1 : 0);
            next.push({ram: save(), held: keys & ~FIRE, path, score, place: `${x},${y}`});
        }
    }
    next.sort((a, b) => a.score - b.score);
    // Not too many in one place, so that not all are caught in the same corner.
    const crowd = {};
    states = next.filter(state => (crowd[state.place] = (crowd[state.place] || 0) + 1) <= 3).slice(0, +kept);
    if (process.env.VERBOSE && depth % 10 === 0) console.log(depth, states[0].score, states[0].place);
}
console.log('no way found');
process.exit(1);
