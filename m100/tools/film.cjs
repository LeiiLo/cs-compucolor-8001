'use strict';
// Films the chapter as tests/playthrough.cjs plays it, with its sound. Needs ffmpeg.
//   [CHAPTER=2] node tools/film.cjs OUT.mp4 [the first scene] [the last scene]
const fs = require('node:fs');
const os = require('node:os');
const path = require('node:path');
const {spawn} = require('node:child_process');
const {load, frames, read, FILE} = require('../tests/replay.cjs');

const [out, first = 'title', last = ''] = process.argv.slice(2);
const FRAME = 157286.4, SCALE = 4, EDGE = 2;             // cycles; dots of the case around the screen
const scenes = fs.readFileSync(process.env.KEYS || FILE, 'utf8').split(/^# /m).slice(1);
const folder = fs.mkdtempSync(path.join(os.tmpdir(), 'film-')), sound = path.join(folder, 'sound.wav'), silent = path.join(folder, 'silent.mp4');
const wide = 240 + 2 * EDGE, high = 64 + 2 * EDGE;
const run = (args, input) => new Promise((done, fail) => {
    const ffmpeg = spawn(process.env.FFMPEG || 'ffmpeg', ['-loglevel', 'error', '-y', ...args], {stdio: [input ? 'pipe' : 'ignore', 'inherit', 'inherit']});
    ffmpeg.on('exit', code => code ? fail(new Error(`ffmpeg: ${code}`)) : done());
    if (input) input(ffmpeg.stdin);
});

(async () => {
    const m = load(), play = frames(m), pictures = [];
    let began = 0, on = false;
    for (const part of scenes) {
        const name = part.split('\n')[0];
        if (name === first) { on = true; began = m.cycles; }
        for (const keys of read(part.slice(name.length))) {
            play(keys);
            if (!on || began + pictures.length * FRAME > m.cycles) continue;
            const picture = Buffer.alloc(wide * high, 0xc8);
            for (let y = 0; y < 64; y++) for (let x = 0; x < 240; x++) if (m.pixel(x, y)) picture[(y + EDGE) * wide + x + EDGE] = 0x20;
            while (began + pictures.length * FRAME <= m.cycles) pictures.push(picture);
        }
        if (name === last) break;
    }
    m.saveWav(sound, began, m.cycles);
    await run(['-f', 'rawvideo', '-pix_fmt', 'gray', '-s', `${wide}x${high}`, '-r', '15.625', '-i', '-', '-vf', `scale=iw*${SCALE}:ih*${SCALE}:flags=neighbor`,
        '-pix_fmt', 'yuv420p', '-c:v', 'libx264', '-crf', '20', '-r', '30', silent], async stdin => {
        for (const picture of pictures) if (!stdin.write(picture)) await new Promise(done => stdin.once('drain', done));
        stdin.end();
    });
    await run(['-i', silent, '-i', sound, '-c:v', 'copy', '-c:a', 'aac', '-b:a', '96k', '-movflags', '+faststart', '-shortest', out]);
    fs.rmSync(folder, {recursive: true});
    console.log(`${(pictures.length / 15.625).toFixed(0)} seconds`);
})();
