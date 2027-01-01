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

  // Made for thumbs: all of it on one screen of any phone, a big jump, and arrows a thumb can slide between.
  const box = code => page.locator(`button[data-code="${code}"]`).boundingBox();
  for (const [width, height] of [[448, 870], [360, 640], [998, 390]]) {
    await page.setViewportSize({width, height});
    await page.waitForTimeout(300);
    const over = await page.evaluate(() => [document.documentElement.scrollHeight - innerHeight, document.documentElement.scrollWidth - innerWidth]);
    assert(over[0] <= 0 && over[1] <= 0, `at ${width} x ${height} the page is ${over} pixels too big`);
    const jump = await box(90), pause = await box(80), view_ = await page.locator('#view').boundingBox();
    assert(jump.width >= 72 && jump.width > pause.height * 1.5, `at ${width} x ${height} jump is big: ${jump.width}`);
    assert(view_.height >= height * 0.28, `at ${width} x ${height} the picture keeps its size: ${view_.height}`);
    for (const code of [26, 25, 28, 10, 90, 88, 67, 80, 77, 65, 83, 86]) {
      const b = await box(code);
      assert(b.x >= 0 && b.y >= 0 && b.x + b.width <= width && b.y + b.height <= height, `at ${width} x ${height} button ${code} is on the screen`);
    }
  }
  await page.setViewportSize({width: 448, height: 870});
  const middle = async code => { const b = await box(code); return [b.x + b.width / 2, b.y + b.height / 2]; };
  const down_ = () => page.evaluate(() => [...document.querySelectorAll('.pad button.held')].map(b => +b.dataset.code).join());
  await page.mouse.move(...await middle(26)); await page.mouse.down();
  assert.strictEqual(await down_(), '26', 'the left arrow is down');
  await page.mouse.move(...await middle(25), {steps: 8});
  assert.strictEqual(await down_(), '25', 'and sliding to the right arrow changes to it');
  await page.mouse.up();
  assert.strictEqual(await down_(), '', 'lifting lets go');
  // The same with fingers, two of them at once: one slides across the arrows while the other holds jump.
  const fingers = await context.newCDPSession(page);
  const touch = async (type, ...points) => { await fingers.send('Input.dispatchTouchEvent', {type, touchPoints: await Promise.all(points.map(async ([id, code]) => { const [x, y] = await middle(code); return {id, x, y}; }))}); await page.waitForTimeout(100); };
  await touch('touchStart', [1, 26]);
  await touch('touchStart', [1, 26], [2, 90]);
  assert.strictEqual(await down_(), '26,90', 'an arrow and jump together');
  await touch('touchMove', [1, 25], [2, 90]);
  assert.strictEqual(await down_(), '25,90', 'the first finger slides, the second holds');
  await touch('touchEnd');
  assert.strictEqual(await down_(), '', 'all let go');
  const other = async () => { const real = await page.isVisible('#view'); await page.click('#chapters'); await page.click(real ? '#shape-real' : '#shape-big'); await page.click('#close'); await page.waitForTimeout(200); };
  await other();
  assert(await page.isVisible('#screen') && !await page.isVisible('#view'), 'the other shape');
  await shot('page-real');
  await other();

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
  // Erasing the saves stands out, and asks first.
  await page.reload();
  await page.waitForTimeout(2000);
  const saved = () => page.evaluate(() => { keep(); return machine.mem[0xff10]; });
  await page.evaluate(() => { machine.mem[0xff10] = 7; keep(); });
  await page.click('#chapters');
  const colourOf = id => page.locator(id).evaluate(e => getComputedStyle(e).backgroundColor);
  assert.notStrictEqual(await colourOf('#erase'), await colourOf('#go'), 'erasing does not look like the other buttons');
  await page.click('#erase');
  assert(await page.isVisible('#sure'), 'it asks first');
  assert.match((await page.textContent('#sure')).replace(/\s+/g, ' '), /Are you sure\? This will erase ALL saves and is not reversible\./);
  assert.strictEqual(await page.evaluate(() => document.activeElement.id), 'no', 'and "no" is what is ready to be pressed');
  await page.click('#no');
  assert(!await page.isVisible('#sure') && await page.isVisible('#erase'), 'no: back to the menu');
  assert.strictEqual(await saved(), 7, 'and nothing is lost');
  await page.click('#erase');
  await page.click('#yes');
  await page.waitForTimeout(1500);
  assert(!await page.isVisible('#sure') && !await page.isVisible('#erase'), 'yes: back to the game');
  assert.strictEqual(await saved(), 0, 'the saves are gone');
  assert.match(await page.textContent('#tape'), /CAVE1/, 'and it begins again');
  // The way back is not one grey button among others.
  await page.click('#chapters');
  const backs = await page.evaluate(() => ['close', 'go', 'shape-real', 'pad-stick'].map(id => getComputedStyle(document.getElementById(id)).backgroundColor));
  assert(!backs.slice(1).includes(backs[0]), 'its colour is its own');
  await page.click('#x');
  assert(!await page.isVisible('#menu'), 'and there is a cross in the corner too');

  // The arrows can be changed for a joystick, by a button beside them or in the menu, and the page remembers.
  const holding = () => page.evaluate(() => [...held].sort((a, b) => a - b).join());
  await page.click('#swap');
  assert(await page.isVisible('.stick') && !await page.isVisible('.dpad'), 'a joystick instead');
  const base = await page.locator('.stick').boundingBox(), cx = base.x + base.width / 2, cy = base.y + base.height / 2, r = base.width / 2;
  const finger = async (type, x, y) => { await fingers.send('Input.dispatchTouchEvent', {type, touchPoints: type === 'touchEnd' ? [] : [{id: 5, x: cx + x * r, y: cy + y * r}]}); await page.waitForTimeout(100); };
  await finger('touchStart', 0, 0);
  assert.strictEqual(await holding(), '', 'in the middle it does nothing');
  await finger('touchMove', .7, 0);
  assert.strictEqual(await holding(), '25', 'right');
  await finger('touchMove', .5, -.5);
  assert.strictEqual(await holding(), '25,28', 'up and right at once: walk and look up');
  await finger('touchMove', -.7, 0);
  assert.strictEqual(await holding(), '26', 'left');
  await finger('touchMove', 0, -2);
  assert.strictEqual(await holding(), '28', 'up, even past the rim');
  await finger('touchEnd');
  assert.strictEqual(await holding(), '', 'let go');
  await page.reload();
  await page.waitForTimeout(2000);
  assert(await page.isVisible('.stick'), 'it is remembered');
  await page.click('#chapters'); await page.click('#pad-arrows'); await page.click('#close');
  assert(await page.isVisible('.dpad') && !await page.isVisible('.stick'), 'and back to arrows from the menu');

  // A tap outside a popup closes it; one on its bare edge does not.
  const tapAt = async (x, y) => { await page.touchscreen.tap(x, y); await page.waitForTimeout(250); };
  const open = () => page.evaluate(() => ['menu', 'sure'].filter(id => document.getElementById(id).open).join());
  await page.click('#chapters');
  const edge = await page.locator('#menu').boundingBox();
  await tapAt(edge.x + 6, edge.y + 6);
  assert.strictEqual(await open(), 'menu', 'its edge is still the menu');
  await tapAt(5, 5);
  assert.strictEqual(await open(), '', 'outside it: back to the game');
  await page.evaluate(() => { machine.mem[0xff10] = 7; keep(); });
  await page.click('#chapters');
  await page.click('#erase');
  await tapAt(5, 5);
  assert.strictEqual(await open(), 'menu', 'outside the question means no, and the menu is still there');
  assert.strictEqual(await saved(), 7, 'nothing erased');
  await tapAt(5, 5);
  assert.strictEqual(await open(), '');
  console.log('errors:', errors.length ? errors.join('; ') : 'none');
  assert(!errors.length);
  await browser.close();
})().catch(error => { console.error(error.message); process.exit(1); });
