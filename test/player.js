// The page without the game's data, as a player meets it: choose a zip of the game, play, and go to a
// later chapter, whose tape is then made too.
//     node test/player.js PAGE ZIP PYODIDE_FOLDER [PICTURES]      (the Pyodide the page names, from npm)
const {chromium} = require('playwright');
const assert = require('assert');
const path = require('path');
const fs = require('fs');
const [page_, zip, pyodide, pictures] = process.argv.slice(2);
(async () => {
  const browser = await chromium.launch();
  const context = await browser.newContext({viewport: {width: 448, height: 998}, deviceScaleFactor: 2, hasTouch: true, isMobile: true});
  await context.route('https://cdn.jsdelivr.net/pyodide/**', route => {
    const file = path.join(pyodide, path.basename(new URL(route.request().url()).pathname));
    const type = {'.js': 'application/javascript', '.wasm': 'application/wasm', '.json': 'application/json'}[path.extname(file)];
    route.fulfill({body: fs.readFileSync(file), contentType: type || 'application/octet-stream', headers: {'access-control-allow-origin': '*'}});
  });
  const page = await context.newPage(), errors = [];
  page.on('pageerror', e => errors.push(e.message));
  const shot = async name => pictures && page.screenshot({path: `${pictures}/${name}.png`});
  const tap = async (code, wait) => { await page.locator(`button[data-code="${code}"]`).tap(); await page.waitForTimeout(wait); };
  const running = () => page.waitForFunction(() => !document.querySelector('#game').hidden && machine && !loading
    || /did not|does not|Japanese/.test(document.querySelector('#progress').textContent + document.querySelector('#busy').textContent), null, {timeout: 900000});
  const failed = async () => page.evaluate(() => document.querySelector('#progress').textContent + ' ' + document.querySelector('#busy').textContent);
  await page.goto('file://' + path.resolve(page_));
  assert(await page.isVisible('#load'), 'it asks for the game first');
  await shot('ask');
  await page.setInputFiles('#file', {name: 'other.zip', mimeType: 'application/zip', buffer: Buffer.from('504b0506' + '00'.repeat(18), 'hex')});
  await page.waitForFunction(() => /does not hold|did not work/.test(document.querySelector('#progress').textContent), null, {timeout: 300000});
  console.log('a wrong zip:', await page.textContent('#progress'));
  let from = Date.now();
  await page.setInputFiles('#file', zip);
  await running();
  assert(await page.isVisible('#game'), 'it did not convert: ' + await failed());
  console.log('tape 1 made in', ((Date.now() - from) / 1000).toFixed(1), 's');
  await page.waitForTimeout(2500);
  await tap(90, 5000);
  assert.match(await page.textContent('#panel'), /Start Point/, await failed());
  await shot('player-play');
  for (const n of [3, 12]) {
    from = Date.now();
    await page.click('#chapters');
    await page.selectOption('#pick', String(n));
    await page.click('#go');
    await page.waitForFunction(n => number === n && !loading || /did not load/.test(document.querySelector('#busy').textContent), n, {timeout: 900000});
    assert.strictEqual(await page.evaluate(() => number), n, await failed());
    console.log(`tape ${n} made in`, ((Date.now() - from) / 1000).toFixed(1), 's');
    await page.waitForTimeout(2500);
    assert.match(await page.textContent('#panel'), /New game/);
  }
  from = Date.now();
  await page.reload();
  await page.waitForTimeout(2500);
  assert(await page.isVisible('#game') && !await page.isVisible('#load'), 'it remembers');
  console.log('after a reload it starts at once; errors:', errors.length ? errors.join('; ') : 'none');
  assert(!errors.length);
  await browser.close();
})().catch(error => { console.error(error.message); process.exit(1); });
