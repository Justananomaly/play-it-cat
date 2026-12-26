// Energy knob sensitivity (usage: node tools/energytest.mjs play-it-cat/ui_chain.js [reference ui_chain.js]).
// Drives the module's own ui_chain.js the way the Move does (knob 3 of the MAIN page = CC 73, relative: 1 = one detent up, 127 = one down).
//   1.4:   one detent moved Energy 0.8   (25 detents = 20)
//   1.4.2: 20% less again: 0.64 per detent (25 detents = 16, 100 detents = 64); the default stays 50
// With a reference ui_chain.js (the 1.4.1 one) it also checks the new knob is 0.8 x as fast as that one.
import path from 'path'; import fs from 'fs'; import vm from 'vm';
const [file, ref] = process.argv.slice(2).map(f => path.resolve(f));
let fails = 0; const T = (c, m) => { if (!c) { fails++; console.log('FAIL ' + m); } };
async function load(f) {                    // a fresh sandbox per load (like tools/tagtest.mjs): no state is shared between runs
  const store = {}; let now = 1e6;
  const sb = { print() { }, fill_rect() { }, draw_rect() { }, clear_screen() { }, text_width: (s) => String(s).length * 5, console,
    host_module_get_param: (k) => (k in store ? String(store[k]) : '0'), host_module_set_param: (k, v) => { store[k] = v; },
    shadow_component_trailing_menus: () => [], shadow_component_run_action: () => false, host_set_refresh_rate() { }, Date: { now: () => now } };
  const ctx = vm.createContext(sb); ctx.globalThis = ctx; vm.runInContext(fs.readFileSync(f, 'utf8'), ctx);
  const ui = ctx.chain_ui; ui.init();
  return { ui, store, detents(n, dir) { for (let i = 0; i < n; i++) { now += 300; ui.onMidiMessageInternal([0xB0, 73, dir > 0 ? 1 : 127]); } now += 300; ui.tick(); }, get e() { return +store.energy; } };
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
let line = `Energy knob: 25 detents move it ${up25} (100 detents ${up100}), default 50`;
if (ref) { const r25 = await run(ref, 25, 1); T(Math.abs(up25 / r25 - 0.8) < 0.07, `new knob is x${(up25 / r25).toFixed(2)} of the reference (want 0.80): ${up25} vs ${r25}`); line += `; the reference moves ${r25} (new = x${(up25 / r25).toFixed(2)} of it)`; }
console.log(fails ? `ENERGY TESTS FAILED (${fails})` : line);
process.exit(fails ? 1 : 0);
