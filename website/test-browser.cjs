// Run with a local Playwright installation and a preview or live site URL.
const { chromium } = require('playwright');
const assert = require('node:assert/strict');
const root = process.argv[2] || 'http://127.0.0.1:8738';
const shots = process.argv[3];
(async () => {
  const browser = await chromium.launch({headless:true,executablePath:process.env.CHROMIUM_PATH});
  try {
    const page = await browser.newPage({viewport:{width:1366,height:910}});
    page.setDefaultTimeout(9000);
    const errors = [];
    page.on('pageerror', e=>errors.push(e.message));
    page.on('console', e=>{ if(e.type()==='error') errors.push(e.text()); });
    const checkWidth = async () => {
      for (const width of [1440,1080,851,768,390,320]) {
        await page.setViewportSize({width,height:895});
        await page.evaluate(()=>document.fonts.ready);
        assert(await page.evaluate(()=>document.documentElement.scrollWidth<=innerWidth),
               page.url()+' overflows at '+width);
      }
      await page.setViewportSize({width:1366,height:910});
    };
    const shot = async label => {
      if (shots) await page.screenshot({path:shots+'/'+label+'.png'});
    };
    await page.goto(root+'/');
    await checkWidth();
    const credit = async section => {
      const content = await section.innerText();
      assert(content.includes('Tom Maciejewski') && content.includes('tom@certXiv.org'));
      assert(content.includes('MIT License'));
    };
    await credit(page.locator('#prover'));
    await page.locator('#prover').scrollIntoViewIfNeeded();
    await shot('subsection');
    await page.locator('#prover a[href="/prover/#downloads"]').click();
    await page.waitForURL('**/prover/#downloads');
    await page.waitForSelector('#downloads');
    await credit(page.locator('#license'));
    await page.evaluate(()=>document.fonts.ready);
    await shot('downloads');
    const kits = page.locator('.kits');
    for (const name of ['baifai','BAIFAIProver']) {
      const repo = 'https://github.com/tommac/'+name;
      assert.equal(await kits.locator('a[href="'+repo+'"]').count(),1);
      assert.equal(await kits.locator('a[href="'+repo+'/archive/refs/heads/main.zip"]').count(),1);
      assert.match(await kits.innerText(), new RegExp('cd '+name+'-main'));
    }
    assert.equal(await page.locator('.downloads .snippet').count(),3);
    for (const box of await page.locator('.downloads .snippet').all()) {
      await box.locator('.copy').click();
      await box.getByText(/^(Copied|Selected)$/).waitFor();
    }
    await page.setViewportSize({width:390,height:844});
    await page.locator('#prover-kit').evaluate(el=>el.scrollIntoView());
    await shot('downloads-phone');
    await page.goto(root+'/');
    await page.setViewportSize({width:1366,height:910});
    await page.locator('main a[href="/prover/"]').first().click();
    await page.waitForURL('**/prover/');
    await page.waitForSelector('#presets button');
    assert.equal(await page.locator('#result').innerText(),'AC 02');
    await checkWidth();
    await shot('prover');
    await page.setViewportSize({width:390,height:844});
    await shot('phone');
    for (const [n,result] of [['0','00'],['127','7F'],['128','80 01'],['16384','80 80 01'],
      ['4294967295','FF FF FF FF 0F'],['-1','—'],['1e2','—'],['4294967296','—'],['','—']]) {
      await page.fill('#decimal',n);
      assert.equal(await page.locator('#result').innerText(),result);
      assert.equal(await page.locator('#problem').isVisible(),result==='—');
    }
    await page.getByRole('button',{name:'300',exact:true}).click();
    assert.equal(await page.locator('#result').innerText(),'AC 02');
    await page.click('#expand');
    assert.equal(await page.locator('#journal li:visible').count(),51);
    await shot('trace');
    const raw = await (await page.request.get(root+'/prover/trace.txt')).text();
    assert.equal((await page.locator('#journal li code').allTextContents()).join('\n')+'\n', raw);
    await page.click('#expand');
    assert.equal(await page.locator('#journal li:visible').count(),0);
    await page.click('#theme');
    await page.locator('a[href*="module=3"]').click();
    await page.waitForSelector('#title:not(:empty)');
    assert.equal(await page.locator('#title').innerText(),'selfhost.compile_wire_to_bf');
    await page.click('#key');
    await page.locator('#help summary').click();
    await credit(page.locator('#help'));
    assert((await page.locator('#help pre').innerText()).includes('Permission is hereby granted'));
    await page.keyboard.press('Escape');
    await checkWidth();
    await shot('compiler-dark');
    await page.locator('#facts button').first().click();
    assert.equal(await page.locator('#title').innerText(),'wire.parse_document');
    await page.click('header a[href="/prover/"]');
    await page.locator('a[href*="module=4"]').click();
    await page.waitForSelector('#title:not(:empty)');
    await page.click('#run');
    assert.equal(await page.locator('#title').innerText(),'bin.uleb128');
    await page.fill('#toolbar input','48');
    await page.press('#toolbar input','Enter');
    assert.match(await page.locator('.selected').innerText(),/X2@48/);
    await page.goto(root+'/docs/verification/');
    await page.locator('article a[href="/prover/"]').first().click();
    await page.locator('.install-link').click();
    await page.waitForURL('**/prover/#downloads');
    await page.click('#search-open');
    await page.fill('#query','download prover');
    await page.locator('#matches a[href="/prover/#downloads"]').first().click();
    await page.click('#search-open');
    await page.fill('#query','reader');
    await page.locator('#matches a[href="/prover/reader/"]').first().click();
    await page.waitForSelector('#title:not(:empty)');
    assert.equal(await page.locator('#title').innerText(),'math.factorial');
    await page.click('#run');
    await page.fill('#toolbar input','105');
    await page.press('#toolbar input','Enter');
    assert.match(await page.locator('.selected').innerText(),/5 × 24 gives 120/);
    assert.deepEqual(errors,[]);
    console.log('Passed widths, downloads, copy controls, encoding boundaries, all 51 rows, navigation, search, calculator and Reader.');
  } finally { await browser.close(); }
})().catch(e=>{console.error(e);process.exitCode=1});
