// Hacked Edition: menu values seen wrong on a radio (2026-12-19), read back from the built image in the emulator (the
// emulator's "#menu value|note" line, what UI_MenuDraw is given): TASK MANAGER's value, BAND showing the band the VFO
// is in, SAVE CH in Portuguese, ABOUT's row showing the edition's number. The top bar's corners are checked on the PC
// (tests/ui_preview.c).
//   node tests/hx_text_emu.mjs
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
  async item(n) { await this.key(n[0]); await this.key(n[1]); return this.menu.split('|')[0]; }
  end() { this.p.stdin.write('QUIT\n'); this.p.kill(); }
}

const r = new Emu();
await r.cmd('ping');
await r.wait(1000);
check((await r.state()).includes('freq 145.520 RX'), 'starts on the VFO at 145.520', await r.state());
await r.key('MENU');
check(await r.item('63') === 'APERTE MENU', 'TASK MANAGER says PRESS MENU', r.menu);
check(await r.item('25') === '2 M', 'BAND shows the band the VFO is in (2 M on 145.520)', r.menu);
await r.key('MENU');
await r.key('DOWN');
check(['SAT 2 M', 'SERVICOS VHF', 'MARITIMO', 'NOAA', 'SAT METEO'].includes(r.menu.split('|')[0]), 'BAND: the arrows start from that band', r.menu);
await r.key('EXIT');
const was = r.menu.split('|')[0];
await r.item('14');
await r.key('MENU');
check(/^\d+ (NOVO|USADO)$/.test(r.menu.split('|')[0]), 'SAVE CH in Portuguese', r.menu);
await r.key('EXIT');
await r.key('EXIT');
for (let i = 0; i < 8 && !r.menu.startsWith('0.2.2'); i++) await r.key('UP');
check(r.menu.startsWith('0.2.2|'), 'ABOUT\'s row shows the edition\'s number', r.menu);
r.end();
console.log(bad ? `${bad} FAILED` : 'hx_text_emu: all passed');
process.exit(bad ? 1 : 0);
