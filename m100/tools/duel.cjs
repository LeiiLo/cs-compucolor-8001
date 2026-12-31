'use strict';
// Fights one opponent by keys: every few frames it tries short plans on other machines with the game's own code,
// and plays the beginning of the one that costs him the least life and the other the most. The plans are shared out
// among threads (HANDS=1 to 4), which changes nothing but the time it takes.
const {Worker, isMainThread, parentPort, workerData} = require('node:worker_threads');
const {boot, LEFT, RIGHT, UP, DOWN} = require('./m100.cjs');

const {names} = require('../tests/story.cjs');
// Of these a part of the life is beside the slot, 64 at a time.
const MORE = {[names.kinds[1310]]: 'COREMORE', [names.kinds[283]]: 'MISERYMORE', [names.kinds[284]]: 'SUEMORE'};
const JUMP = 1, FIRE = 4, LIFE = 15, NONE = 0xff;
const ROUTINES = ['SpawnRest', 'UpdatePlayer', 'CrossSeam', 'ChangeWeapon', 'Shoot', 'UpdateThings', 'UpdateShots', 'UpdateCamera'];
const keysOf = ([one, two, at, long], i, fires) => (i < 8 ? one : two) | (i >= at && i < at + long ? JUMP : 0) | (fires ? FIRE : 0);
const x = (m, name) => (m.ram(name) | m.ram(name, 1) << 8) / 32;

// What a plan costs on this machine, from the state in memory. parts: kinds of which every one's life counts as its own.
function judge({kind, room: [from, to], ahead, care, near, floor, turns, parts, height = 0, swims = false}, pick = () => true) {
    const ghost = boot(), s = ghost.symbols, routines = ROUTINES.filter(name => name.toUpperCase() in s);
    const slot = m => { for (let i = 0; i < s.MOSTTHINGS; i++) if (m.ram('Things', 16 * i) === kind && pick(m, 16 * i)) return 16 * i; return -1; };
    // Ballos as a ball: his life in the first form, then the eyes about him that are still open or will be, then his life in the last.
    const EYES = [342, 1366].map(type => names.kinds[type]);
    const orb = m => {
        const act = m.ram('OrbLastAct'), life = m.ram('OrbLife') | m.ram('OrbLife', 1) << 8;
        if (act < 10) return 2000 + life;
        if (act > 23) return Math.min(life, 300);
        const eyes = act < 16 ? Array(8).fill(200) : [];
        if (!eyes.length) for (let i = 0; i < s.MOSTTHINGS; i++) if (EYES.includes(m.ram('Things', 16 * i)) && m.ram('Things', 16 * i + 9) < 3) eyes.push(m.ram('Things', 16 * i + 9) === 2 ? m.ram('Things', 16 * i + LIFE) : 200);
        return 500 + eyes.reduce((sum, life) => sum + 40 + Math.max(0, life - s.EYESHUTS), 0);
    };
    const his = m => {
        if ('ORBLIFE' in s) return orb(m);
        const at = slot(m);
        let life = at < 0 ? 0 : m.ram('Things', at + LIFE) + (s.LIFETOCOME ? m.ram('LifeToCome') : 0) + (MORE[kind] in s ? 64 * m.ram(MORE[kind]) : 0);         // else what comes to it looks like a loss to him
        if (parts.length) for (let i = 0; i < s.MOSTTHINGS; i++) if (parts.includes(m.ram('Things', 16 * i))) life += m.ram('Things', 16 * i + LIFE);
        return life;
    };
    const areas = [[s.IMAGEEND, s.FRAME - 8 - s.IMAGEEND], [s.PANEL, 0xf500 - s.PANEL]];
    ghost.settle();
    let before, life, had, stage;
    const take = memory => {
        ghost.write(ghost.start, memory);
        before = areas.map(part => ghost.peek(...part));
        [life, had, stage] = [ghost.ram('Life'), his(ghost), ghost.ram('Stage')];
    };
    const price = (plan, held, played, shoots) => {
        areas.forEach(([at], i) => ghost.write(at, before[i]));
        let was = held, cost = 0;
        for (let i = 0; i < ahead; i++) {
            const keys = keysOf(plan, i, shoots && (played + i) & 1);
            ghost.poke('Keys', keys);
            ghost.poke('Pressed', keys & ~was);
            was = keys;
            for (const routine of routines) ghost.call(routine);
            if (!ghost.ram('Life')) { cost += 1000 - i; break; }
            if (ghost.ram('Stage') !== stage) { cost += 500; break; }                // over a seam he would only run away
            if (s.WATERY && !(ghost.ram('Air') | ghost.ram('Air', 1))) { cost += 1000 - i; break; }       // to drown is an event too
            if (ghost.ram('WantedEvent') !== NONE || slot(ghost) < 0) { cost -= 1000; break; }
        }
        const at = slot(ghost), him = x(ghost, 'SelfX'), it = at < 0 ? him : (ghost.ram('Things', at + 2) | ghost.ram('Things', at + 3) << 8) / 32;
        const edge = Math.min(him / 16 - from, to - him / 16), off = Math.abs(him - it), looks = (ghost.ram('Facing') ? -1 : 1) === Math.sign(it - him);
        cost += care * (life - ghost.ram('Life')) + (his(ghost) - had) + (edge < 2 ? 2 * (2 - edge) : 0) + (off < near ? (near - off) / 8 : off > 80 ? (off - 80) / 16 : 0) + (looks ? 0 : turns);
        // Who swims shoots ahead only: he keeps to its height as long as it is before him.
        if (swims && at >= 0) {
            const off = (ghost.ram('SelfY') | ghost.ram('SelfY', 1) << 8) / 512 - (ghost.ram('Things', at + 4) | ghost.ram('Things', at + 5) << 8) / 512;
            if (it > him) cost += Math.abs(off);
        }
        // In water that comes and goes he stays above it as long as he can, and the more so the less air he has.
        if (s.WATERY) {
            cost += (ghost.ram('SelfY', 1) >> 1) * height;                             // it falls to the upper half of the hall first
            const under = (ghost.ram('SelfY') | ghost.ram('SelfY', 1) << 8) - (ghost.peek(ghost.address('WaterY'), 2).readInt16LE(0)), air = ghost.ram('Air') | ghost.ram('Air', 1) << 8;
            if (under > -256) cost += (under / 512 + 1) * (air < 600 ? 5 + (600 - air) / 25 : 2);
        }
        if (floor && ghost.ram('TileY') > floor) cost += 400;                        // he has fallen off his block
        return cost;
    };
    return {slot, his, take, price, symbols: s};
}

if (!isMainThread) {
    const {what, shared} = workerData, state = new Int32Array(shared.state), costs = new Float64Array(shared.costs), next = new Int32Array(shared.next), {take, price} = judge(what);
    parentPort.on('message', ({memory, all, held, played, shoots}) => {
        take(Buffer.from(memory));
        for (let i; (i = Atomics.add(next, 0, 1)) < all.length;) costs[i] = price(all[i], held, played, shoots);
        Atomics.add(state, 0, 1);
        Atomics.notify(state, 0);
    });
    return;
}

// kind is the opponent's, room the columns he can stand in, step plays a frame with these keys. up: it may be above him, so he shoots up as well.
// fires says before each choice whether he shoots at all, or lets his gun load again. turns: what it costs to look away from it.
// height: what each tile costs that he is lower, where there is water that rises.
// near: how many pixels he keeps away from it if he can. turn is called before each choice and may play frames, to change weapons.
module.exports = function duel(m, step, {kind, room, ahead = 24, first = 4, care = 12, most = 6000, up = false, near = 40, floor = 0, turn, fires = () => true, over = m => m.ram('ScriptOn'), pick, parts = [], turns = 2, height = 0, swims = false}) {
    const what = {kind, room, ahead, care, near, floor, turns, parts, height, swims}, {slot, his, take, price, symbols: s} = judge(what, pick);
    // Each plan: where to for the first frames and after them, and when he jumps and for how long.
    const plans = [];
    for (const one of [0, LEFT, RIGHT]) for (const two of [0, LEFT, RIGHT]) for (const [at, long] of [[99, 0], [0, 3], [0, 8], [6, 8]]) plans.push([one, two, at, long]);
    if (up) for (const one of [0, LEFT, RIGHT]) for (const two of [0, LEFT, RIGHT]) for (const [at, long] of [[99, 0], [0, 8]]) plans.push([one | UP, two | UP, at, long]);
    if (swims) {
        const ways = [0, LEFT, RIGHT, UP, DOWN, LEFT | UP, LEFT | DOWN, RIGHT | UP, RIGHT | DOWN];
        plans.length = 0;
        for (const one of ways) for (const two of [one, 0, UP, DOWN]) plans.push([one, two, 99, 0]);
    }
    // This thread waits for the others, so all of them work. A function of the caller's cannot go to them.
    const hands = pick ? 1 : +process.env.HANDS || 1, shared = {state: new SharedArrayBuffer(4), costs: new SharedArrayBuffer(8 * 100), next: new SharedArrayBuffer(4)};
    const state = new Int32Array(shared.state), costs = new Float64Array(shared.costs), next = new Int32Array(shared.next);
    const workers = hands < 2 ? [] : Array.from({length: hands}, () => new Worker(__filename, {workerData: {what, shared}}));
    let held = 0, played = 0, last = null;
    while (!over(m) && slot(m) >= 0 && m.ram('Life') && played < most) {
        turn?.(m);
        const shoots = fires(m);
        // What he was about to do goes on being a choice.
        const all = last ? [...plans, last] : plans, memory = m.peek(m.start, 0xf5f0 - m.start);
        if (workers.length) {
            state[0] = next[0] = 0;
            for (const worker of workers) worker.postMessage({memory, all, held, played, shoots});
            for (let done; (done = Atomics.load(state, 0)) < workers.length;) Atomics.wait(state, 0, done);
        } else {
            take(memory);
            all.forEach((plan, i) => { costs[i] = price(plan, held, played, shoots); });
        }
        const best = all.reduce((best, _, i) => costs[i] < costs[best] ? i : best, 0), plan = all[best];
        for (let i = 0; i < first && !over(m); i++) { held = keysOf(plan, i, shoots && played & 1); step(held); played++; }
        const [one, two, at, long] = plan;
        last = [one, two, at - first, long];
        if (process.env.VERBOSE && played % 40 === 0) console.log(played, 'life', m.ram('Life'), 'his', his(m), costs[best].toFixed(1), `he ${(x(m, 'SelfX') / 16).toFixed(1)},${(x(m, 'SelfY') / 16).toFixed(1)} it ${[2, 4].map(k => ((m.ram('Things', slot(m) + k) | m.ram('Things', slot(m) + k + 1) << 8) / 512).toFixed(1))} act ${m.ram('Things', slot(m) + 9)} shells ${m.ram('Shells')} gun ${m.ram('GunLevel')} rounds ${s.ROUNDS ? m.ram('Rounds') : '-'}`);
    }
    for (const worker of workers) worker.terminate();
    return played;
};
