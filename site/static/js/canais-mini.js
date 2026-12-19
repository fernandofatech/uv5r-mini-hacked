// canais-mini.js: o UV-5R Mini no editor de canais. Converte entre o registro do rádio (decodificado pelo cps.js da
// ferramenta, web/lib/cps.js) e a linha do editor (canais-core.js). Sem página nem cabo: o Node testa
// (site/tests/canais-mini.test.mjs). O cps.js entra como parâmetro: no site ele fica em ferramenta/lib/, nos testes
// em web/lib/.
import { txOf, emptyRow } from './canais-core.js';

export function makeMini(cps) {
  const { TONE_CTCSS, TONE_DCS_N, TONE_DCS_I, toneKind, toneCode, ctcssFromHz, DCS } = cps;
  const octal = c => String((c >> 6) & 7) + ((c >> 3) & 7) + (c & 7);
  const hz = t => (t / 10);
  const dcsValue = (code, inv) => {
    const i = DCS.indexOf(parseInt(code, 8));
    return i < 0 ? 0 : i + 1 + (inv ? DCS.length : 0);
  };

  // registro -> linha
  function toRow(slot, ch, zonas = []) {
    const tx = toneKind(ch.txTone), rx = toneKind(ch.rxTone);
    const r = emptyRow({ loc: slot + 1, slot, slotLabel: String(slot + 1).padStart(3, '0'), name: ch.name, freq: ch.rx,
      mode: ch.hasExt && ch.mod === 2 ? 'AM' : ch.hasExt && ch.mod === 3 ? 'USB' : ch.narrow ? 'NFM' : 'FM',
      power: ch.lowPower ? 'Low' : 'High', skip: !ch.scan, zone: zonas.join(', '), ch });
    if (ch.tx === 0) r.duplex = 'off';
    else if (ch.tx !== ch.rx) {
      const cross = (ch.tx >= 40000000) !== (ch.rx >= 40000000);
      if (cross) { r.duplex = 'split'; r.offset = ch.tx; } else { r.duplex = ch.tx > ch.rx ? '+' : '-'; r.offset = Math.abs(ch.tx - ch.rx); }
    }
    const dcs = k => k === TONE_DCS_N || k === TONE_DCS_I;
    if (tx === TONE_CTCSS && !rx) { r.tone = 'Tone'; r.rtone = hz(ch.txTone); }
    else if (tx === TONE_CTCSS && rx === TONE_CTCSS && ch.txTone === ch.rxTone) { r.tone = 'TSQL'; r.ctone = hz(ch.txTone); }
    else if (dcs(tx) && dcs(rx) && toneCode(ch.txTone) === toneCode(ch.rxTone)) {
      r.tone = 'DTCS'; r.dtcs = octal(toneCode(ch.txTone));
      r.pol = (tx === TONE_DCS_I ? 'R' : 'N') + (rx === TONE_DCS_I ? 'R' : 'N');
    } else if (tx || rx) r.tone = 'Cross';             // combinação que o editor não mostra: fica como está
    return r;
  }

  // linha -> registro (por cima do que o rádio tinha: o que o editor não mostra não muda)
  function fromRow(r) {
    const ch = r.ch ? { ...r.ch } : cps.newChannel();
    ch.rx = r.freq;
    ch.tx = txOf(r);
    ch.name = String(r.name || '').slice(0, 12);
    ch.lowPower = r.power === 'Low';
    ch.scan = !r.skip;
    ch.narrow = r.mode === 'NFM';
    const ext = r.mode === 'AM' ? 2 : r.mode === 'USB' ? 3 : 0;
    if (ext || ch.hasExt) {
      if (!ch.hasExt) { ch.hasExt = true; ch.mode = 0; ch.modeIdx = 0; ch.step = 4; ch.squelch = 0; }
      ch.mod = ext || (ch.mod === 2 || ch.mod === 3 ? 0 : ch.mod);
    }
    if (!r.ch || r.toneDirty) {
      if (r.tone === 'Tone') { ch.txTone = ctcssFromHz(r.rtone); ch.rxTone = 0; }
      else if (r.tone === 'TSQL') { ch.txTone = ch.rxTone = ctcssFromHz(r.ctone); }
      else if (r.tone === 'DTCS') {
        const pol = r.pol || 'NN';
        ch.txTone = dcsValue(r.dtcs, pol[0] === 'R'); ch.rxTone = dcsValue(r.dtcs, pol[1] === 'R');
      } else if (r.tone === '') { ch.txTone = 0; ch.rxTone = 0; }
    }
    return ch;
  }

  // backup do assistente (JSON) -> linhas e o codeplug de base
  function open(bytes) {
    let obj;
    try { obj = JSON.parse(new TextDecoder().decode(bytes)); } catch { throw new Error('not-backup'); }
    if (!obj || obj.format !== cps.BACKUP_FORMAT) throw new Error('not-backup');
    const base = cps.fromBackup(obj);
    return { rows: rowsOf(base), base };
  }

  function rowsOf(cp) {
    const zs = cps.zonesOf(cp), idx = cps.zoneIndex(cp);
    return cps.channelList(cp).map(({ slot, ch }) => toRow(slot, ch, (idx.get(slot) || []).map(z => zs[z].name)));
  }

  // as linhas por cima de uma cópia da base: canal apagado sai (e sai das zonas), novo vai para o primeiro lugar livre
  function apply(rows, base) {
    const cp = cps.cloneCodeplug(base);
    const ficam = new Set(rows.filter(r => r.slot != null).map(r => r.slot));
    for (const { slot } of cps.channelList(base)) if (!ficam.has(slot)) cps.clearChannel(cp, slot);
    let semLugar = 0;
    for (const r of rows) {
      if (r.slot != null) { cps.setChannel(cp, r.slot, fromRow(r)); continue; }
      const at = cps.firstFreeSlot(cp);
      if (at < 0) { semLugar++; continue; }
      cps.setChannel(cp, at, fromRow(r));
    }
    if (semLugar) throw new Error('full');
    return cp;
  }

  return { toRow, fromRow, open, rowsOf, apply, limits: { rxMin: cps.FREQ_MIN, rxMax: cps.FREQ_MAX, nameMax: 12, count: cps.CHANNEL_COUNT } };
}

