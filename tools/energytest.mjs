// Energy knob sensitivity (usage: node tools/energytest.mjs play-it-cat/ui_chain.js [reference ui_chain.js]).
// Drives the module's own ui_chain.js the way the Move does (knob 3 of the MAIN page = CC 73, relative: 1 = one detent up, 127 = one down).
//   1.4:   one detent moved Energy 0.8   (25 detents = 20)
//   1.4.2: 20% less again: 0.64 per detent (25 detents = 16, 100 detents = 64); the default stays 50
// With a reference ui_chain.js (the 1.4.2 one) it also checks the Main page still steps exactly like it.
// 1.4.3: knob 3 is Energy on all four art pages too (steps, stops, popup strip, the other seven knobs inert).
import path from 'path'; import fs from 'fs'; import vm from 'vm';
const [file, ref] = process.argv.slice(2).map(f => path.resolve(f));
let fails = 0; const T = (c, m) => { if (!c) { fails++; console.log('FAIL ' + m); } };
async function load(f) {                    // a fresh sandbox per load (like tools/tagtest.mjs): no state is shared between runs
  const store = {}, prints = []; let now = 1e6;
  const sb = { print(x, y, s) { prints.push(String(s)); }, fill_rect() { }, draw_rect() { }, clear_screen() { }, text_width: (s) => String(s).length * 5, console,
    host_module_get_param: (k) => (k in store ? String(store[k]) : '0'), host_module_set_param: (k, v) => { store[k] = v; },
    shadow_component_trailing_menus: () => [], shadow_component_run_action: () => false, host_set_refresh_rate() { }, Date: { now: () => now } };
  const ctx = vm.createContext(sb); ctx.globalThis = ctx; vm.runInContext(fs.readFileSync(f, 'utf8'), ctx);
  const ui = ctx.chain_ui; ui.init();
  return { ui, store, prints, detents(n, dir, cc = 73) { for (let i = 0; i < n; i++) { now += 300; ui.onMidiMessageInternal([0xB0, cc, dir > 0 ? 1 : 127]); } now += 300; ui.tick(); }, jog(n) { for (let i = 0; i < n; i++) ui.onMidiMessageInternal([0xB0, 14, 1]); ui.tick(); },
    wait(ms) { now += ms; ui.tick(); }, touch(k) { ui.onMidiMessageInternal([0x90, k, 100]); ui.onMidiMessageInternal([0x80, k, 0]); ui.tick(); }, get e() { return +store.energy; } };
}
const src = fs.readFileSync(file, 'utf8'), P = JSON.parse(src.match(/var P_DEFS=(\[.*?\]);\n/s)[1]), PG = JSON.parse(src.match(/var PAGES=(\[.*?\]);\n/s)[1]);
const def = P.find(p => p.k === 'energy'); T(def && def.d === 50 && def.lo === 0 && def.hi === 100, 'Energy default must stay 50 (0-100)');
T(PG[0].k[2] === 'energy', 'Energy must be knob 3 of the MAIN page');
const run = async (f, n, dir, start = 50) => { const m = await load(f); m.store.energy = start; m.detents(n, dir); return m.e - start; };
const up25 = await run(file, 25, 1), up100 = await run(file, 100, 1, 0), dn25 = await run(file, 25, -1), one = await run(file, 1, 1);
T(Math.abs(up25 - 16) <= 1, `25 detents up moved Energy ${up25} (want 16)`);
T(Math.abs(up100 - 64) <= 1, `100 detents up moved Energy ${up100} (want 64)`);
T(Math.abs(dn25 + 16) <= 1, `25 detents down moved Energy ${dn25} (want -16)`);
T(one === 0, `a single detent must not move Energy yet (it collects 0.64 first), moved ${one}`);
{ const m = await load(file); m.store.energy = 99; m.detents(10, 1); T(m.e === 100, `Energy stops at 100 (${m.e})`); m.store.energy = 1; m.detents(10, -1); T(m.e === 0, `Energy stops at 0 (${m.e})`); }
{ const m = await load(file); m.store.energy = 50; let seen = []; for (let i = 0; i < 50; i++) { m.detents(1, 1); seen.push(m.e); } T(seen.every((v, i) => i === 0 || v >= seen[i - 1] && v - seen[i - 1] <= 1), 'Energy rises smoothly, never more than 1 per detent'); }
// ---- 1.4.3: the four art pages (the last four of the strip) hand knob 3 to Energy
const scn = PG.map((p, i) => [p, i]).filter(([p]) => p.scene);
T(scn.length === 4 && scn.every(([p]) => p.live && p.live[2] === 'energy' && p.live.filter(Boolean).length === 1), 'all four art pages must name knob 3 as Energy (and no other live knob)');
T(PG.every(p => p.scene || !p.live), 'only the art pages have a live knob');
let artLine = '';
for (const [p, idx] of scn) {
  const m = await load(file); m.store.energy = 50; m.jog(idx);
  m.detents(25, 1); const up = m.e - 50; m.detents(25, -1); const back = m.e - 50; m.store.energy = 99; m.detents(10, 1); const top = m.e; m.store.energy = 1; m.detents(10, -1); const bot = m.e; m.store.energy = 50;
  T(Math.abs(up - 16) <= 1, `${p.t}: 25 detents on knob 3 moved Energy ${up} (want 16)`);
  T(Math.abs(back) <= 1, `${p.t}: 25 detents back moved Energy ${back} from the start (want 0)`);
  T(top === 100 && bot === 0, `${p.t}: Energy stops at 100 / 0 (${top} / ${bot})`);
  const before = JSON.stringify(m.store); m.store.energy = 50;
  for (const cc of [71, 72, 74, 75, 76, 77, 78]) m.detents(10, 1, cc);
  T(JSON.stringify(m.store) === JSON.stringify(Object.assign({}, JSON.parse(before), { energy: 50 })), `${p.t}: the other seven knobs must do nothing on this page`);
  m.store.energy = 50; m.prints.length = 0; m.detents(5, 1);
  T(m.prints.includes('ENERGY') && m.prints.some(s => /^\d+%$/.test(s)), `${p.t}: turning knob 3 shows the name and the value in a strip (${m.prints.filter(s => /ENERGY|%/.test(s)).join(' ')})`);
  m.wait(2000); m.prints.length = 0; m.wait(100);
  T(!m.prints.includes('ENERGY'), `${p.t}: the strip goes away again after about a second`);
  m.prints.length = 0; m.touch(2); T(m.prints.includes('ENERGY'), `${p.t}: touching knob 3 shows the strip`);
  artLine = `art pages: knob 3 moves Energy ${up} per 25 detents on all 4, other knobs inert, value strip shown`;
}
// the Main page itself is unchanged
{ const m = await load(file); m.store.energy = 50; m.detents(25, 1); T(m.e - 50 === 16, 'Main page: Energy still moves 16 per 25 detents'); }
let line = `Energy knob: 25 detents move it ${up25} (100 detents ${up100}), default 50`;
if (artLine) line += '; ' + artLine;
if (ref) { const r25 = await run(ref, 25, 1); T(r25 === up25, `Main page: Energy steps differ from the reference build (${up25} vs ${r25} per 25 detents)`); line += `; the reference build moves ${r25} too (Main page unchanged)`; }
console.log(fails ? `ENERGY TESTS FAILED (${fails})` : line);
process.exit(fails ? 1 : 0);
