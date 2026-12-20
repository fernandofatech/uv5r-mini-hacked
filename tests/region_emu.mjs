// Hacked Edition 0.6: the amateur region (MENU 0 9, REGIAO) on the built image in the emulator. The row is shown
// without the hidden menu, starts on BRASIL, the arrows only pick, MENU shows the warning "OPERE SO DENTRO / DA SUA
// LICENCA", EXIT on it keeps the old region and MENU on it sets the new one. The bands of each region are checked on
// the PC (tests/txguard_host.py).
//   node tests/region_emu.mjs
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
  end() { this.p.stdin.write('QUIT\n'); this.p.kill(); }
}

const v = r => r.menu.split('|')[0];
const r = new Emu();
await r.cmd('ping');
await r.wait(1000);
await r.key('MENU');
await r.key('0');
await r.key('9');
for (let i = 0; i < 12 && !['BRASIL', 'R1 EUROPA/AFRICA', 'R2 AMERICAS', 'R3 ASIA/OCEANIA'].includes(v(r)); i++)
  await r.key('DOWN');
check(v(r) === 'BRASIL', 'SISTEMA shows REGIAO without the hidden menu, on BRASIL', r.menu);
await r.key('MENU');
await r.key('UP');
check(v(r) === 'R1 EUROPA/AFRICA', 'UP picks Region 1', r.menu);
await r.key('UP');
check(v(r) === 'R2 AMERICAS', 'UP again picks Region 2', r.menu);
await r.key('MENU');
check(r.menu === 'OPERE SO DENTRO|DA SUA LICENCA', 'MENU shows the warning', r.menu);
await r.key('EXIT');
check(v(r) === 'BRASIL', 'EXIT on the warning keeps BRASIL', r.menu);
await r.key('MENU');
await r.key('DOWN');
check(v(r) === 'R3 ASIA/OCEANIA', 'DOWN from BRASIL picks Region 3', r.menu);
await r.key('DOWN');
await r.key('DOWN');
check(v(r) === 'R1 EUROPA/AFRICA', 'and round to Region 1', r.menu);
await r.key('MENU');
check(r.menu === 'OPERE SO DENTRO|DA SUA LICENCA', 'the warning again', r.menu);
await r.key('MENU');
check(v(r) === 'R1 EUROPA/AFRICA', 'MENU on the warning sets Region 1', r.menu);
await r.key('MENU');
await r.key('MENU');
check(v(r) === 'R1 EUROPA/AFRICA', 'the same region again: no warning, nothing changes', r.menu);
await r.key('MENU');
await r.key('DOWN');
await r.key('MENU');
await r.key('MENU');
check(v(r) === 'BRASIL', 'back to BRASIL through the warning', r.menu);
r.end();
console.log(bad ? `${bad} FAILED` : 'region_emu: all passed');
process.exit(bad ? 1 : 0);
