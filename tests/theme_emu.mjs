// Hacked Edition, after 0.6: THEME (MENU 0 7 1 3) on the built image in the emulator. The list goes round at both ends
// and steps over PROPRIO (the PC's own colors, only shown): on the radio (2026-12-21) DOWN on ESCURO and UP on
// ULTRAVIOLETA did nothing.
//   node tests/theme_emu.mjs
import { spawn } from 'node:child_process';
import { createInterface } from 'node:readline';
import { LineLink } from '../web/lib/remote.js';
import { PYTHON, ISA } from './python.mjs';

let bad = 0;
const check = (ok, what, got) => { bad += !ok; console.log((ok ? 'ok    ' : 'FAIL  ') + what + (ok ? '' : `  (got ${JSON.stringify(got)})`)); };

class Emu extends LineLink {
  constructor() {
    super();
    this.menu = '';
    this.p = spawn(PYTHON, ['emu/boot_chain.py', '--isa', ISA, '--serve'], { stdio: ['pipe', 'pipe', 'inherit'] });
    createInterface({ input: this.p.stdout }).on('line', l => {
      if (l.startsWith('#menu ')) this.menu = l.slice(6);
      else if (l !== '.' && l[0] !== '#') this.gotText(l + '\n');
    });
  }
  async write(b) { this.p.stdin.write(new TextDecoder().decode(b).replace(/\r\n/, '\n') + '\n\n'); }
  cmd(c) { return super.cmd(c, 300000); }
  async state() { return (await this.cmd('state'))[0]; }
  async up() { return Number(/up_ms (\d+)/.exec(await this.state())[1]); }
  async idle(n) { for (let i = 0; i < n; i++) await this.cmd('ping'); }
  async wait(ms) { const t = await this.up(); while (await this.up() - t < ms) await this.idle(10); }
  async key(k, ms = 70) { await this.cmd(`key ${k} ${ms}`); await this.wait(ms + 300); }
  // a new theme draws the whole screen again: the value line comes a moment later
  async step(k) { await this.key(k); await this.wait(1500); }
  end() { this.p.stdin.write('QUIT\n'); this.p.kill(); }
}

const v = r => r.menu.split('|')[0];
const r = new Emu();
await r.cmd('ping');
await r.wait(1000);
for (const k of ['MENU', '0', '7', '1', '3']) await r.key(k);
check(v(r) === 'ESCURO', 'MENU 0 7 1 3 opens THEME on ESCURO', r.menu);
await r.step('DOWN');
check(v(r) === 'ULTRAVIOLETA', 'DOWN on ESCURO goes round to ULTRAVIOLETA', r.menu);
await r.step('UP');
check(v(r) === 'ESCURO', 'UP on ULTRAVIOLETA goes round to ESCURO', r.menu);
await r.step('UP');
check(v(r) === 'DIA', 'UP again: DIA', r.menu);
await r.step('DOWN');
check(v(r) === 'ESCURO', 'DOWN: ESCURO', r.menu);
r.end();
console.log(bad ? `${bad} FAILED` : 'theme_emu: all passed');
process.exit(bad ? 1 : 0);
