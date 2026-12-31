// The play page as a player meets it, at a phone's size and a computer's: it starts, takes keys, keeps
// what is saved, and at the end of a chapter loads the next tape by itself.
//     node test/page.js [PAGE] [PICTURES]        (a page made with tools/make_page.py --ready)
const {chromium} = require('playwright');
const assert = require('assert');
const path = require('path');
const {keysOf, buildOf} = require('./recordings.js');
const page_ = path.resolve(process.argv[2] || `${__dirname}/../m100/build/cave-story-compucolor-8001.html`);
const pictures = process.argv[3];
// The Claude app, where the page goes to its owner, shows only the first million bytes of a file.
assert(require('fs').statSync(page_).size < 950000, `the page is ${require('fs').statSync(page_).size} bytes: too near the million`);
(async () => {
  const browser = await chromium.launch();
  const context = await browser.newContext({viewport: {width: 448, height: 998}, deviceScaleFactor: 2, hasTouch: true, isMobile: true});
  const page = await context.newPage(), errors = [];
  page.on('pageerror', e => errors.push(e.message));
  page.on('console', m => m.type() === 'error' && errors.push(m.text()));
  page.on('dialog', d => d.accept());
  await page.goto('file://' + page_);
  const shot = async name => pictures && page.screenshot({path: `${pictures}/${name}.png`});
  const tap = async (code, wait) => { await page.locator(`button[data-code="${code}"]`).tap(); await page.waitForTimeout(wait); };
  await page.waitForTimeout(2500);
  assert(await page.isVisible('#view') && await page.isVisible('#panel') && !await page.isVisible('#screen'), 'a phone gets the big view');
  assert.match(await page.textContent('#panel'), /New game/);
  await shot('page-title');
  await tap(90, 5000);                                  // jump: start a new game
  assert.match(await page.textContent('#panel'), /Start Point/);
  for (let i = 0; i < 25; i++) await tap(90, 700);      // through the first words
  const place = () => page.evaluate(() => [...machine.mem.subarray(0x9000, 0xff00)].reduce((a, b) => (a * 31 + b) | 0, 0));
  await page.locator('button[data-code="26"]').dispatchEvent('pointerdown', {pointerId: 1});
  await page.waitForTimeout(600);
  await page.locator('button[data-code="26"]').dispatchEvent('pointerup', {pointerId: 1});
  await shot('page-play');
  await page.click('#shape');
  assert(await page.isVisible('#screen') && !await page.isVisible('#view'), 'the other shape');
  await shot('page-real');
  await page.click('#shape');

  // The end of chapter 1, by the recorded keys, then the page goes on to chapter 2 by itself.
  const {names} = buildOf(1);
  await page.evaluate(() => load(1));
  await page.waitForTimeout(300);
  const reached = await page.evaluate(({keys, names}) => {
    let before = 0, frames = 0;
    const until = () => { let n = 0; do machine.run(1); while (machine.cpu.pc !== names.scankeys && !wanted && !machine.left && n++ < 3e6); };
    machine.run(0.6 * cc8001.HZ); until();
    for (const key of keys) {
      if (wanted || machine.left) break;
      const now = key & ~0x400, fresh = now & ~before;
      before = now;
      machine.mem[names.caught] |= fresh & 255;
      machine.mem[names.lastkeys] = now & 255;
      if (names.jumpleft !== undefined) machine.mem[names.jumpleft] = 0;
      machine.mem[names.behind] = 0;
      machine.run(1); until(); frames++;
    }
    return {wanted, finished, frames, left: machine.left};
  }, {keys: keysOf(1), names});
  console.log('chapter 1 by its recording:', JSON.stringify(reached));
  assert.strictEqual(reached.wanted, 2, 'the recording finishes chapter 1 and the page wants the second tape');
  await page.waitForTimeout(2000);
  assert.match(await page.textContent('#tape'), /CAVE2/);
  assert.match(await page.textContent('#panel'), /Chapter 2|Egg Corridor/);   // its title, or it goes straight on
  await shot('page-chapter2');
  await page.reload();
  await page.waitForTimeout(2000);
  assert.match(await page.textContent('#tape'), /CAVE2/, 'it remembers the tape');
  assert.match(await page.textContent('#panel'), /New game/);
  // New game in chapter 2 starts with what chapter 1 left.
  await tap(90, 4000);
  await shot('page-chapter2-start');
  console.log('chapter 2 begins:', (await page.textContent('#panel')).replace(/\s+/g, ' ').slice(0, 90));
  await page.setViewportSize({width: 998, height: 448});
  await page.waitForTimeout(800);
  await shot('page-wide');
  await page.click('#chapters');
  await page.selectOption('#pick', '25');
  await page.click('#go');
  await page.waitForTimeout(2000);
  assert.match(await page.textContent('#tape'), /CAV10D/);
  await shot('page-last');
  // Where each way out of a tape leads. 9A has two: on to 9B, or past it to chapter 10.
  const leads = await page.evaluate(async () => {
    const found = {};
    for (const n of [1, 3, 20, 21]) {
      await load(n);
      const tape = tapes.get(n), watch = machine.watch;
      for (const way of ['onnxt', 'ontape']) {
        if (!tape[way]) continue;
        wanted = 0;
        watch.get(tape.onchapter)();
        watch.get(tape[way])();
        found[`${n} ${way}`] = wanted;
      }
      wanted = 0;
    }
    return found;
  });
  assert.deepStrictEqual(leads, {'1 ontape': 2, '3 onnxt': 4, '20 onnxt': 21, '20 ontape': 22, '21 ontape': 22});
  console.log('errors:', errors.length ? errors.join('; ') : 'none');
  assert(!errors.length);
  await browser.close();
})().catch(error => { console.error(error.message); process.exit(1); });
