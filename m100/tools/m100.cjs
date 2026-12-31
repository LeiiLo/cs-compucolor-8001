'use strict';
// A Model 100 for tests: CloudT's CPU and LCD chips with the real ROM.
const fs = require('node:fs');
const path = require('node:path');
const vm = require('node:vm');
const zlib = require('node:zlib');
const assert = require('node:assert/strict');
const {execFileSync} = require('node:child_process');

const root = path.join(__dirname, '..');
const cloudT = process.env.CLOUDT || path.join(root, '../tools/cloudt');
const CLOCK = 2_457_600;
const TICK = CLOCK / 250;        // RST 7.5
const LCD_BUSY = 35;             // cycles an HD44102 needs after each write
const CALLER = 0x7ffe;           // return address given to code started by a test
const KEYS_WAITING = 0xffaa;
const REGISTERS = ['pc', 'sp', 'hl', 'de', 'bc', 'acc', 'zf', 'cf', 'sf', 'pf', 'acf', 'vf', 'kf', 'intm'];
// The keys as they are wired: eight to a column, one bit each. The last column is on port B.
// Each has its diode but the F keys, so that any others can be held together.
const KEYBOARD = `Z X C V B N M L  A S D F G H J K  Q W E R T Y U I  O P [ ; ' , . /  1 2 3 4 5 6 7 8
    9 0 - = LEFT RIGHT UP DOWN  SPACE BKSP TAB ESC PASTE LABEL PRINT ENTER
    F1 F2 F3 F4 F5 F6 F7 F8  SHIFT CTRL GRPH CODE NUM CAPS none PAUSE`.split(/\s+/);
const ARROWS = ['LEFT', 'RIGHT', 'UP', 'DOWN'];
const LEFT = 0x10, RIGHT = 0x20, UP = 0x40, DOWN = 0x80;

function readSymbols(file) {
    return Object.fromEntries([...fs.readFileSync(file, 'utf8')
        .matchAll(/^(\w+) +\.EQ +\$([0-9a-f]+) /gim)]
        .map(([, name, hex]) => [name.toUpperCase(), parseInt(hex, 16)]));
}

// CloudT has the wrong cycle counts for NOP, MOV M,r, JNZ, RNZ and RP, and loses interrupts. tests/emulator.cjs checks every instruction.
// forgets: loses them still, for games recorded before 2026-12-24.
function correct(source, forgets) {
    const change = (from, to) => {
        assert(source.match(from), `8085.js has changed: ${from}`);
        source = source.replace(from, to);
    };
    for (const name of ['rnz', 'jnz_w']) {
        change(new RegExp(`(function ${name}\\(\\) \\{\\s*if \\(zf\\) \\{\\s*jumped = )true([^}]*\\}\\s*jumped = )false`),
            '$1false$2true');
    }
    change(/var jumpCost = \[[^\]]*\];/, `$&
        cycles[0] = 4;
        for (var r of [0, 1, 2, 3, 4, 5, 7]) cycles[0x70 + r] = 7;
        cycles[0xf0] = jumpCost[0xf0] = 6;`);
    // An RST 7.5 that comes while interrupts are off waits, in bit 6 of RIM, until one instruction after EI. CloudT forgets it there.
    if (!forgets) {
        change(/instr\[fetchByte\(pc, true\)\]\(\);\s*intm \|= 8;/, 'intm |= 8;');
        change(/\/\/ handle interrupts if signalled\s*if \(\(intm & 0x4C\) == 0x48\) \{\s*int75\(\);\s*\}/, '');
        change(/jumped = false;\s*return count;/, `jumped = false;
            if (op !== 0xfb && (intm & 0x4c) === 0x48) { int75(); intm &= 0xf7; count += 12; }
            return count;`);
        change(/intm \|= 0x40;\s*var nintm = ~intm;\s*if \(\(intm & 8\) && \(nintm & 4\)\) \{\s*int75\(\);\s*\}\s*return 12;/, 'intm |= 0x40;');
    }
    // And no wire from the recorder: bit 7 of RIM.
    change(/(function rim\(\) \{\s*acc = intm)/, '$1 | (s2m.serial.level() ? 0x80 : 0)');
    return source;
}

function loadChips(forgets = false) {
    const context = vm.createContext({console, s2m: {serial: {level: () => false}}});
    for (const file of ['8085.js', 'hd44102.js']) {
        const source = fs.readFileSync(path.join(cloudT, file), 'utf8');
        vm.runInContext(file === '8085.js' ? correct(source, forgets) : source, context, {filename: file});
    }
    return context.s2m;
}

// By chapter. The parts of chapter 3 are chapters 3, 4 and 5 here, and the first of chapter 4 is 6, those of chapter 5 are 9 to 11.
const PROGRAMS = [, 'opening', '2/cave', '3/cave', '4/cave', '5/cave', '6/cave', '7/cave', '8/cave', '9/cave', '10/cave', '11/cave', '12/cave', '13/cave', '14/cave', '15/cave', '16/cave', '17/cave', '18/cave', '19/cave', '20/cave', '21/cave', '22/cave', '23/cave', '24/cave', '25/cave', '26/cave', '27/cave', '28/cave', '29/cave', '30/cave'],
    TAPES = [, 'CAVE1', 'CAVE2', 'CAVE3A', 'CAVE3B', 'CAVE3C', 'CAVE4A', 'CAVE4B', 'CAVE4C', 'CAVE5A', 'CAVE5B', 'CAVE5C', 'CAVE6A', 'CAVE6B', 'CAVE7A', 'CAVE7B', 'CAVE7C', 'CAVE8A', 'CAVE8B', 'CAVE8C', 'CAVE9A', 'CAVE9B', 'CAV10A', 'CAV10B', 'CAV10C', 'CAV10D', 'CAV11A', 'CAV11B', 'CAV11C', 'CAV11D', 'CAV11E'];

// The bytes of a tape, from when the wire to the recorder turned high or low, in cycles. The high half of a wave of
// 2400 Hz is a 1, of one of 1200 Hz a 0; the low half after the last bit of a byte is longer. A leader of $55 and one $7F
// come before each block, and before each byte of it a 0.
function readWire(turns) {
    const blocks = [];
    let bits = '';
    const close = () => {
        if (!bits) return;
        const begins = bits.indexOf('01111111');
        assert(begins > 1000, 'a leader');
        blocks.push(Buffer.from(bits.slice(begins + 8).match(/0[01]{8}/g).map(nine => parseInt(nine.slice(1), 2))));
        bits = '';
    };
    turns.forEach(([at, level], i) => {
        const half = (turns[i + 1]?.[0] ?? Infinity) - at;
        if (!level) return half > CLOCK / 100 && close();        // the motor is off
        assert(half > 480 && half < 560 || half > 960 && half < 1100, `${half} cycles`);
        bits += half < 750 ? 1 : 0;
    });
    return blocks;
}

// boot() starts the program directly. boot({basic: true}) stops at the BASIC
// prompt with the program's tape in the recorder and nothing loaded. The title and the message
// that begins a new game are skipped. {title: true} stops at the title, {story: true} at the
// message.
function boot({chapter = +process.env.CHAPTER || 1, name = PROGRAMS[chapter], media = TAPES[chapter],
               basic = false, story = false, title = false, forgets = false} = {}) {
    const symbols = readSymbols(path.join(root, 'build', name + '.sym'));
    const co = fs.readFileSync(path.join(root, 'build', media + '.CO'));
    const start = co.readUInt16LE(0), entry = co.readUInt16LE(4);
    const image = co.subarray(6);

    const {cpu8085: cpu, HD44102, serial} = loadChips(forgets);
    const screen = new Uint8Array(240 * 64);
    const lcd = Array.from({length: 10}, (_, chip) => {
        const x0 = (chip % 5) * 50, y0 = Math.floor(chip / 5) * 32;
        return HD44102({
            set(x, y, on) { if (x0 + x < 240) screen[(y0 + y) * 240 + x0 + x] = on ? 1 : 0; },
            show() {},
            hide() {
                for (let y = y0; y < y0 + 32; y++) screen.fill(0, y * 240 + x0, y * 240 + Math.min(x0 + 50, 240));
            },
        }, chip);
    });

    let cycles = 0, nextTick = TICK, maskedFor = 0, held = [];
    let portA = 0xff, portB = 0xff, selected = [];
    // The 81C55's timer divides the clock for the speaker, which bit 2 of port B cuts off.
    const timer = {low: 0, high: 0, count: 0, repeats: 0};
    const tones = [];                // [cycles, divider] at each change, 0 for silence
    const tone = () => !(portB & 4) && portB & 0x20 && timer.repeats && timer.count;
    const listen = () => { if ((tones.at(-1)?.[1] || 0) !== (tone() || 0)) tones.push([cycles, tone() || 0]); };
    const readyAt = Array(10).fill(0);
    const stats = {prematureWrites: 0, maskedMax: 0, dataWrites: 0};
    const ours = () => cpu.regs.pc() >= start && cpu.regs.pc() < 0xf5f0;       // the ROM's hooks are above

    cpu.reset();
    cpu.patch('rom', fs.readFileSync(path.join(cloudT, 'M100.BX')));
    const select = () => {
        const mask = portA | portB << 8;
        selected = lcd.map((_, i) => i).filter(i => mask & 1 << i);
    };
    select();
    cpu.onOutput(0xb9, (port, value) => { portA = value; select(); });
    cpu.onOutput(0xba, (port, value) => { portB = value; select(); listen(); });
    cpu.onOutput(0xbc, (port, value) => { timer.low = value; });
    cpu.onOutput(0xbd, (port, value) => { timer.high = value; });
    cpu.onOutput(0xb8, (port, value) => {
        if (value >> 6 === 1) timer.count = 0;
        if (value >> 6 === 3) {
            assert(!ours() || timer.high >> 6 === 1, 'the timer must make a square wave');
            timer.count = (timer.high & 0x3f) << 8 | timer.low;
            timer.repeats = timer.high >> 6 & 1;
        }
        listen();
    });
    cpu.onInput(0xb9, () => portA);
    cpu.onInput(0xba, () => portB);
    cpu.onInput(0x82, () => 0xa2);
    cpu.onOutputRange(0xe0, 0xef, (port, value) => cpu.optRomEnable(value & 1));
    cpu.onInput(0xe8, () => {
        let bits = 0;
        for (const key of held) {
            const at = KEYBOARD.indexOf(key);
            if (at >= 64 ? !(portB & 1) : !(portA >> (at >> 3) & 1)) bits |= 1 << (at & 7);
        }
        return 0xff ^ bits;
    });
    cpu.onInput(0xfe, () => selected.length
        ? lcd[selected[0]].readCtrl() | (cycles < readyAt[selected[0]] ? 0x80 : 0) : 0);
    cpu.onInput(0xff, () => selected.length ? lcd[selected[0]].readData() : 0);
    const lcdWrite = (method, value) => {
        for (const i of selected) {
            if (ours() && cycles < readyAt[i]) stats.prematureWrites++;
            lcd[i][method](value);
            readyAt[i] = cycles + LCD_BUSY;
        }
    };
    cpu.onOutput(0xfe, (port, value) => lcdWrite('writeCtrl', value));
    cpu.onOutput(0xff, (port, value) => { stats.dataWrites++; lcdWrite('writeData', value); });

    function step(ticking) {
        if (cpu.regs.pc() === CALLER) cycles += 4;
        else {
            // RST 7.5 is off when IE (8) is clear or its own mask (4) is set.
            const masked = ours() && !leaving && (cpu.regs.intm() & 0x0c) !== 8;
            const spent = cpu.once();
            cycles += spent;
            maskedFor = masked ? maskedFor + spent : 0;
            if (maskedFor > stats.maskedMax) stats.maskedMax = maskedFor;
        }
        if (cycles >= nextTick) {
            nextTick += TICK;
            if (ticking) cpu.int75();
        }
    }
    function runMs(ms) {
        const end = cycles + ms * CLOCK / 1000;
        while (cycles < end) step(true);
    }
    function until(done, timeoutMs) {
        const begin = cycles, end = cycles + timeoutMs * CLOCK / 1000;
        while (!done()) {
            assert(cycles < end, `not reached in ${timeoutMs} ms with ${JSON.stringify(held)}: ${done}`);
            step(true);
        }
        return (cycles - begin) * 1000 / CLOCK;
    }
    function address(symbol) {
        const value = symbols[symbol.toUpperCase()];
        assert(value !== undefined, `${symbol} is not in ${name}.sym`);
        return value;
    }
    // Whether the program has given the machine back to whoever called it, as it does for the next tape.
    let leaving = false;
    const gone = () => leaving && !(cpu.regs.pc() >= start && cpu.regs.pc() < 0xf5f0);
    const peek = (at, length) => Buffer.from(Array.from({length}, (_, i) => cpu.fetchByte(at + i)));

    // CloudT's cassette byte transport. The BASIC and CLOADM code is the ROM's own.
    let tape = Buffer.alloc(0), position = 0;
    const FAST = {0x702a: [0xdb, 0x90, 0x57, 0xc3, 0x9f, 0x72], 0x1499: [0xb7, 0xc9], 0x263b: [0xc3, 0xaa, 0x14],
        0x6f85: [0xcd, 0x9f, 0x72, 0xd8, 0xc9, 0xd3, 0x91, 0xcd, 0xa8, 0x14, 0xc3, 0x85, 0x6f], 0x2668: [0x8a, 0x6f]};
    const PATCHED = Object.fromEntries(Object.entries(FAST).map(([at, bytes]) => [at, [...peek(+at, bytes.length)]]));
    const fastTape = () => { for (const [at, bytes] of Object.entries(FAST)) cpu.patch('rom', bytes, +at); };

    const machine = {
        symbols, image, start, stats, until, runMs, peek, address,
        get prematureWrites() { return stats.prematureWrites; },
        get maskedMax() { return stats.maskedMax; },
        reg: name => cpu.regs[name](),
        set: (name, value) => { cpu.regs[name](value); },
        get ports() { return [portA, portB]; },
        get cycles() { return cycles; },
        get pc() { return cpu.regs.pc(); },
        get speaker() { return portB & 0x24; },
        get tone() { return tone() || 0; },
        get timer() { return [timer.count, timer.high >> 6]; },
        tones,
        // Hold these keys and no others: by their names in KEYBOARD, or by what they do.
        press({direction = 0, jump, fire, pause, map, keys = []} = {}) {
            held = [...ARROWS.filter((_, i) => direction & 0x10 << i), ...jump ? ['SPACE'] : [], ...fire ? ['X'] : [],
                ...pause ? ['Q'] : [], ...map ? ['W'] : [], ...keys];
            held.forEach(key => assert(KEYBOARD.includes(key), `no such key: ${key}`));
        },
        // A new game without the event it begins with. In chapter 2 that is dark at first, and he is not to be seen.
        begin() {
            machine.call('NewGame');
            machine.call('OnEND');
            for (const name of ['Hidden', 'Faded']) machine.poke(name, 0);
        },
        // Quit as a player does: the last choice of the title, or of the pause.
        leave() {
            const tap = keys => { machine.press(keys); runMs(130); machine.press(); runMs(130); };
            tap();
            if (!machine.ram('AtTitle') && !machine.ram('Paused')) tap({pause: true});
            while (machine.ram('Chosen') !== machine.ram('LastChoice')) tap({direction: DOWN});
            machine.press({jump: true});
            runMs(200);
            machine.press();
            runMs(300);
        },
        ram: (symbol, offset = 0) => cpu.fetchByte(address(symbol) + offset),
        poke(symbol, value, offset = 0) {
            const bytes = typeof value === 'number' ? [value] : value;
            bytes.forEach((byte, i) => cpu.store(address(symbol) + offset + i, byte));
        },
        write: (at, bytes) => bytes.forEach((byte, i) => cpu.store(at + i, byte)),
        // What seen returns must not reach the CPU, which would take a number for the instruction.
        onExec: (symbol, seen) => cpu.onExec('ram', address(symbol) - 0x8000, 1, at => { seen(at); }),
        // The same for every byte from there on. seen gets how far it is from $8000.
        onRange: (from, count, seen) => cpu.onExec('ram', from - 0x8000, count, at => { seen(at); }),
        // Quit, if it has not been left yet, and CALL the program again.
        restart({left = false} = {}) {
            if (!left) machine.leave();
            stats.maskedMax = 0;                         // whoever leaves may take a moment
            cpu.regs.sp(start - 2);
            cpu.storeWord(start - 2, CALLER);
            cpu.regs.pc(entry);
        },
        // The RESET button: the processor and the LCD begin anew, memory stays.
        reset() {
            screen.fill(0);
            cpu.regs.pc(0);
            cpu.regs.sp(0);
            cpu.regs.intm(0x0f);
        },
        // The power switch: the ROM hears of it at whatever instruction this is, and halts.
        // When it is on again, the ROM goes on there, or at its menu.
        switchOff({menu = false} = {}) {
            cpu.store(0xf656, menu ? 1 : 0);
            cpu.regs.sp(cpu.regs.sp() - 2);
            cpu.storeWord(cpu.regs.sp(), cpu.regs.pc());
            cpu.regs.pc(0x24);
            while (cpu.regs.pc() !== 0x1458) step(false);
            machine.reset();
        },
        // All there is but the picture on the LCD, which the program never reads: to go back to, on this machine.
        snapshot: () => ({left: leaving, cpu: REGISTERS.map(register => cpu.regs[register]()), memory: peek(0x8000, 0x8000), clock: [cycles, nextTick, maskedFor, portA, portB], timer: {...timer}, readyAt: [...readyAt], held}),
        goBack({left, cpu: values, memory, clock, timer: was, readyAt: ready, held: keys}) {
            REGISTERS.forEach((register, i) => cpu.regs[register](values[i]));
            memory.forEach((byte, i) => cpu.store(0x8000 + i, byte));
            [cycles, nextTick, maskedFor, portA, portB] = clock;
            Object.assign(timer, was);
            ready.forEach((at, i) => { readyAt[i] = at; });
            held = keys;
            leaving = left;
            select();
        },
        // Back at the title, or gone for the next tape: see game/tape.inc.
        over: () => gone() || peek(address('AtTitle'), 1)[0] > 0,
        gone,
        // Runs on to the wait between two frames, where nothing is half done.
        settle() { if (cpu.regs.pc() !== CALLER) until(() => gone() || cpu.regs.pc() === symbols.WAITFRAME, 1000); },
        // Runs one routine between frames, without interrupts, and gives its cycles.
        // seen(pc, cycles) hears of every instruction.
        call(symbol, registers = {}, seen = null) {
            machine.settle();
            const names = REGISTERS;
            const saved = names.map(register => cpu.regs[register]());
            cpu.regs.sp(saved[1] - 2);
            cpu.storeWord(saved[1] - 2, CALLER);
            for (const [register, value] of Object.entries(registers)) cpu.regs[register](value);
            cpu.regs.pc(address(symbol));
            cpu.regs.intm(cpu.regs.intm() & 0xbf);
            const begin = cycles;
            while (cpu.regs.pc() !== CALLER) {
                assert(cycles - begin < CLOCK * 4, `${symbol} did not return`);
                const pc = cpu.regs.pc(), before = cycles;
                step(false);
                if (seen) seen(pc, cycles - before);
            }
            const spent = cycles - begin;
            machine.result = {acc: cpu.regs.acc(), hl: cpu.regs.hl(), de: cpu.regs.de(), bc: cpu.regs.bc(), cf: cpu.regs.cf()};
            names.forEach((register, i) => cpu.regs[register](saved[i]));
            return spent;
        },
        pixel: (x, y) => screen[y * 240 + x],
        // What the speaker played from one time to another, as a WAV file: square waves.
        saveWav(file, from = 0, to = cycles) {
            const rate = 22050, samples = Buffer.alloc(Math.ceil((to - from) * rate / CLOCK));
            let i = tones.findLastIndex(([at]) => at <= from), phase = 0;
            for (let n = 0; n < samples.length; n++) {
                const at = from + n * CLOCK / rate;
                while (i + 1 < tones.length && tones[i + 1][0] <= at) i++;
                const divider = i < 0 ? 0 : tones[i][1];
                // Eight looks at the wave for each sample, or high notes would whistle.
                let level = 0;
                for (let k = 0; k < 8 && divider; k++) {
                    phase = (phase + CLOCK / rate / 8 / divider) % 1;
                    level += phase < 0.5 ? 1 : -1;
                }
                samples[n] = 128 + level * 5;
            }
            const head = Buffer.alloc(44);
            head.write('RIFF'); head.writeUInt32LE(36 + samples.length, 4); head.write('WAVEfmt ', 8);
            head.writeUInt32LE(16, 16); head.writeUInt16LE(1, 20); head.writeUInt16LE(1, 22);
            head.writeUInt32LE(rate, 24); head.writeUInt32LE(rate, 28); head.writeUInt16LE(1, 32); head.writeUInt16LE(8, 34);
            head.write('data', 36); head.writeUInt32LE(samples.length, 40);
            fs.writeFileSync(file, Buffer.concat([head, samples]));
        },
        // Put a tape in: its two blocks as they come after the leaders. None is an empty one.
        insert([header, data] = [Buffer.alloc(0), Buffer.alloc(0)]) {
            tape = Buffer.concat([header.subarray(0, 18), data]);         // the ROM's own has 20 zeros after each block
            position = 0;
        },
        // Play a recording of -1 and 1, so many a second, on the wire into the machine, with the ROM's own routines all through.
        listen(samples, rate) {
            for (const [at, bytes] of Object.entries(PATCHED)) cpu.patch('rom', bytes, +at);
            const from = cycles;
            serial.level = () => samples[Math.floor((cycles - from) * rate / CLOCK)] > 0;
        },
        // What BASIC sends to the recorder while it does this line, taken from the level of the wire itself: the blocks.
        record(line, ms) {
            for (const [at, bytes] of Object.entries(PATCHED)) cpu.patch('rom', bytes, +at);
            const turns = [];
            for (const [at, level] of [[0x6f7b, 1], [0x6f82, 0]]) cpu.onExec('rom', at, 1, () => { turns.push([cycles, level]); });
            machine.typeBasic(line);
            runMs(ms);
            for (const at of [0x6f7b, 0x6f82]) cpu.cancelOnExec('rom', at, 1);
            fastTape();
            return readWire(turns);
        },
        text: () => peek(0xfe00, 320).toString('latin1').match(/.{40}/gs).join('\n'),
        typeBasic(line) {
            const keys = Buffer.from(line + '\r', 'ascii');
            for (let offset = 0; offset < keys.length; offset += 32) {
                assert.equal(cpu.fetchByte(KEYS_WAITING), 0, 'keys were already waiting for BASIC');
                const chunk = keys.subarray(offset, offset + 32);
                cpu.patch('ram', [...chunk].flatMap(value => [value, 0]), KEYS_WAITING + 1 - 0x8000);
                cpu.store(KEYS_WAITING, chunk.length);
                runMs(400);
            }
        },
        savePng(file, scale = 4) {
            const width = 240 * scale, height = 64 * scale;
            const rows = Buffer.alloc((width + 1) * height);
            for (let y = 0; y < height; y++) {
                for (let x = 0; x < width; x++) {
                    rows[y * (width + 1) + 1 + x] = screen[Math.floor(y / scale) * 240 + Math.floor(x / scale)] ? 0x20 : 0xc8;
                }
            }
            const chunk = (type, data) => {
                const body = Buffer.concat([Buffer.from(type), data]);
                const out = Buffer.alloc(body.length + 8);
                out.writeUInt32BE(data.length, 0);
                body.copy(out, 4);
                out.writeUInt32BE(zlib.crc32(body), body.length + 4);
                return out;
            };
            const header = Buffer.alloc(13);
            header.writeUInt32BE(width, 0);
            header.writeUInt32BE(height, 4);
            header[8] = 8;
            fs.writeFileSync(file, Buffer.concat([Buffer.from('\x89PNG\r\n\x1a\n', 'latin1'),
                chunk('IHDR', header), chunk('IDAT', zlib.deflateSync(rows)), chunk('IEND', Buffer.alloc(0))]));
        },
    };

    if (symbols.EXIT) {
        cpu.onExec('ram', symbols.EXIT - 0x8000, 1, () => { leaving = true; });
        for (const name of ['ENTRY', 'COMESON']) if (symbols[name]) cpu.onExec('ram', symbols[name] - 0x8000, 1, () => { leaving = false; });
    }
    for (const end = CLOCK; cycles < end || (cpu.regs.intm() & 0x0c) !== 8;) step(true);    // nor in the middle of the ROM's own tick
    if (basic) {
        tape = execFileSync('python3', [path.join(root, 'verify_tape.py'), media, '--blocks'], {cwd: root});
        fastTape();
        cpu.onInput(0x90, () => tape[position++] ?? 0);
        cpu.onOutput(0x91, () => { position = 0; });
        machine.typeBasic('');
    } else {
        cpu.patch('ram', image, start - 0x8000);
        cpu.regs.sp(start - 2);
        cpu.storeWord(start - 2, CALLER);
        cpu.regs.pc(entry);
        if (!title && symbols.GAMELOOP) {
            until(() => cpu.regs.pc() === symbols.WAITFRAME, 2000);
            if (story) machine.call('NewGame');
            else machine.begin();
        }
    }
    return machine;
}

module.exports = {cloudT, correct, TAPES, boot, loadChips, LEFT, RIGHT, UP, DOWN, KEYBOARD};
