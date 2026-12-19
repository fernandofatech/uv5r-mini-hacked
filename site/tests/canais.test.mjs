// node --test site/tests/*.test.mjs   (da raiz do repositório)
// O núcleo do editor de canais (canais-core.js) e o adaptador do UV-5R Mini (canais-mini.js) contra o cps.js da
// ferramenta (web/lib/cps.js), sem rádio.
import { test } from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import * as core from '../static/js/canais-core.js';
import * as cps from '../../web/lib/cps.js';
import { makeMini } from '../static/js/canais-mini.js';

const CSV = `Location,Name,Frequency,Duplex,Offset,Tone,rToneFreq,cToneFreq,DtcsCode,DtcsPolarity,Mode,TStep,Skip,Power,Comment
1,SIMPLEX,146.520000,,0.000000,,88.5,88.5,023,NN,FM,5.00,,5.0W,
2,"RPT, A",147.000000,+,0.600000,Tone,100.0,88.5,023,NN,NFM,12.50,,1.0W,x
3,RPT70,439.500000,-,5.000000,TSQL,88.5,123.0,023,NN,FM,12.50,S,High,
4,DCS,145.300000,,0,DTCS,88.5,88.5,754,NN,FM,5,,,
5,GMRS,462.562500,,0,,88.5,88.5,023,NN,FM,12.5,,,
6,BAD,abc,,0,,,,,,,,,,
`;

test('parseMhz e mhzText', () => {
  assert.equal(core.parseMhz('146.52'), 14652000);
  assert.equal(core.parseMhz('146,520 MHz'), 14652000);
  assert.equal(core.parseMhz('462.5625'), 46256250);
  assert.equal(core.parseMhz('x'), 0);
  assert.equal(core.mhzText(14652000), '146.520');
  assert.equal(core.mhzText(46256250), '462.5625');
});

test('CSV do CHIRP: lê, ignora linha ruim, volta igual', () => {
  const rows = core.chirpToRows(CSV);
  assert.equal(rows.length, 5);
  assert.equal(rows[1].name, 'RPT, A');
  assert.equal(rows[1].duplex, '+');
  assert.equal(rows[1].offset, 60000);
  assert.equal(rows[1].tone, 'Tone');
  assert.equal(rows[1].rtone, 100);
  assert.equal(rows[1].power, 'Low');
  assert.equal(rows[2].skip, true);
  assert.equal(rows[2].ctone, 123);
  assert.equal(rows[3].dtcs, '754');
  const back = core.chirpToRows(core.rowsToChirp(rows));
  assert.deepEqual(back.map(r => [r.name, r.freq, r.duplex, r.offset, r.tone, r.rtone, r.ctone, r.dtcs, r.mode, r.power, r.skip]),
    rows.map(r => [r.name, r.freq, r.duplex, r.offset, r.tone, r.rtone, r.ctone, r.dtcs, r.mode, r.power, r.skip]));
  assert.throws(() => core.chirpToRows('a,b\n1,2'), /not-chirp/);
});

test('TX só em 144-148 e 430-440: o resto vira só recepção', () => {
  const rows = core.chirpToRows(CSV);
  assert.equal(core.txOf(rows[1]), 14760000);
  assert.equal(core.txOf(rows[2]), 43450000);
  assert.equal(core.inTxBand(14400000), true);
  assert.equal(core.inTxBand(14800000), true);
  assert.equal(core.inTxBand(14800001), false);
  assert.equal(core.inTxBand(42990000), false);
  const n = core.enforceTx(rows);
  assert.equal(n, 1);                       // o GMRS
  assert.equal(rows[4].duplex, 'off');
  assert.equal(rows[4].forced, true);
  assert.deepEqual(core.checkRow(rows[4]).notas, ['rx-only']);
  // repetidora cujo TX sai da faixa (147,9 + 0,6 = 148,5)
  const r = core.emptyRow({ freq: 14790000, duplex: '+', offset: 60000 });
  assert.deepEqual(core.checkRow(r).notas, ['tx-out']);
  assert.equal(core.enforceTx([r]), 1);
  assert.equal(core.txOf(r), 0);
  // nome longo e fora da recepção
  assert.deepEqual(core.checkRow(core.emptyRow({ freq: 100, name: 'X'.repeat(13) })).erros, ['rx-range', 'name-long']);
});

test('repetidoras: arquivo publicado, filtro e linha do editor', () => {
  const d = JSON.parse(readFileSync(new URL('../static/dados/repetidoras-br.json', import.meta.url)));
  assert.ok(d.repetidoras.length > 500);
  for (const p of d.repetidoras) {
    assert.ok(['2m', '70cm'].includes(p.f));
    assert.ok(core.inTxBand(Math.round(p.s * 1e5)), 'saída fora da faixa: ' + p.s);
    assert.ok(/^[A-Z]{2}$/.test(p.uf));
  }
  const sp = core.filterRepeaters(d.repetidoras, { uf: 'SP', faixa: '2m' });
  assert.ok(sp.length > 0 && sp.every(p => p.uf === 'SP' && p.f === '2m'));
  const r = core.repeaterRow({ s: 147.36, e: 147.96, m: 'São José', uf: 'SP', i: '' });
  assert.equal(r.freq, 14736000);
  assert.equal(r.duplex, '+');
  assert.equal(r.offset, 60000);
  assert.equal(r.name, 'RPT SAO JOSE');
  const csv = readFileSync(new URL('../static/dados/repetidoras-br.csv', import.meta.url), 'utf8');
  assert.equal(core.chirpToRows(csv).length, d.repetidoras.length);
});

test('Mini: registro -> linha -> registro mantém os bytes', () => {
  const mini = makeMini(cps);
  const cp = cps.blankCodeplug();
  const chans = [
    cps.newChannel({ rx: 14652000, tx: 14652000, name: 'SIMPLEX', scan: true }),
    cps.newChannel({ rx: 14700000, tx: 14760000, txTone: 1000, name: 'RPT', lowPower: true, narrow: true }),
    cps.newChannel({ rx: 43950000, tx: 43450000, txTone: 1230, rxTone: 1230, name: 'RPT70', scan: false }),
    cps.newChannel({ rx: 12150000, tx: 0, name: 'AIR', hasExt: true, mod: 2, step: 3 }),
    cps.newChannel({ rx: 14530000, tx: 14530000, txTone: 5, rxTone: 5 + cps.DCS.length, name: 'DCS' }),
  ];
  chans.forEach((c, i) => cps.setChannel(cp, i * 3, c));
  const rows = mini.rowsOf(cp);
  assert.equal(rows.length, 5);
  assert.deepEqual(rows.map(r => r.tone), ['', 'Tone', 'TSQL', '', 'DTCS']);
  assert.equal(rows[1].duplex, '+');
  assert.equal(rows[1].mode, 'NFM');
  assert.equal(rows[1].power, 'Low');
  assert.equal(rows[2].duplex, '-');
  assert.equal(rows[2].skip, true);
  assert.equal(rows[3].duplex, 'off');
  assert.equal(rows[3].mode, 'AM');
  assert.equal(rows[4].pol, 'NR');
  // nada mudou: o codeplug sai idêntico
  const igual = mini.apply(rows, cp);
  assert.ok(cps.sameCodeplug(igual, cp));
  assert.equal(cps.changedBlocks(cp, igual).length, 0);
  // muda nome e tom de um, apaga outro, acrescenta um novo
  rows[0].name = 'NOVO NOME';
  rows[1].tone = 'TSQL'; rows[1].ctone = 88.5; rows[1].toneDirty = true;
  rows.splice(3, 1);
  rows.push(core.emptyRow({ freq: 43350000, name: 'NOVO 70' }));
  const ed = mini.apply(rows, cp);
  assert.equal(cps.getChannel(ed, 0).name, 'NOVO NOME');
  assert.equal(cps.getChannel(ed, 3).txTone, 885);
  assert.equal(cps.getChannel(ed, 3).rxTone, 885);
  assert.equal(cps.getChannel(ed, 9), null);
  assert.equal(cps.getChannel(ed, 1).name, 'NOVO 70');   // o primeiro lugar livre
  // o resto do registro de 32 bytes (byte 12, sinalização) continua igual
  assert.equal(cps.channelAt(ed, 3)[12], cps.channelAt(cp, 3)[12]);
  // só blocos de canais mudam
  assert.ok(cps.changedBlocks(cp, ed).every(b => b.area === 'channels'));
});

test('Mini: backup do assistente abre e fica igual', () => {
  const mini = makeMini(cps);
  const cp = cps.blankCodeplug();
  cps.setChannel(cp, 0, cps.newChannel({ rx: 14552000, tx: 14552000, name: 'A' }));
  const bytes = new TextEncoder().encode(JSON.stringify(cps.toBackup(cp, 'teste')));
  const { rows, base } = mini.open(bytes);
  assert.equal(rows.length, 1);
  assert.ok(cps.sameCodeplug(base, cp));
  assert.throws(() => mini.open(new TextEncoder().encode('{"x":1}')), /not-backup/);
});
