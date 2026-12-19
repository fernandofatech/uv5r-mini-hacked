// Assistente "Instalar pelo navegador" do UV-5R Mini Hacked Edition.
// Usa o código de protocolo do gravador do projeto (publicado em ferramenta/lib/): nada aqui fala com o rádio
// por conta própria. Passos: 1 backup (obrigatório, conferido), 2 instalar, 3 atualizar (na outra página),
// 4 restaurar canais ou voltar ao firmware de fábrica.
import { WebSerialLink, flashRadio, APP_BAUD } from '../ferramenta/lib/flasher.js';
import { KINDS, sha256, prepareImage, applyPatch, ufwcheck, checkImage, needsRescueWarning } from '../ferramenta/lib/ufw.js';
import { fetchStock, fetchPatch } from '../ferramenta/lib/fetchstock.js';
import {
  PROG_BAUD, readCodeplug, end, toBackup, fromBackup, csvFromCodeplug, changedBlocks, writeChanges, sameCodeplug,
} from '../ferramenta/lib/cps.js';

const $ = id => document.getElementById(id);
const TOOL = 'ferramenta/';
const LOADER_BAUD = 9600;   // o mais lento e seguro (tools/uv5r_flasher.py --loader-baud)
const st = { lido: null, backupOk: false, img: null, checks: null, crcs: null, app: null, manifesto: null, stockProprio: null };

function msg(id, t, tipo = '') { const e = $(id); e.textContent = t; e.className = 'msg' + (tipo ? ' ' + tipo : ''); }
function baixa(bytes, nome, tipo) {
  const a = document.createElement('a');
  a.href = URL.createObjectURL(new Blob([bytes], { type: tipo }));
  a.download = nome; document.body.append(a); a.click(); a.remove();
  setTimeout(() => URL.revokeObjectURL(a.href), 4000);
}
const agora = () => new Date().toISOString().slice(0, 16).replace(/[-:T]/g, '');
const lerArquivo = f => new Promise((ok, erro) => { const r = new FileReader(); r.onload = () => ok(new Uint8Array(r.result)); r.onerror = erro; r.readAsArrayBuffer(f); });

async function comCabo(baud, tarefa) {
  if (!('serial' in navigator)) throw new Error('Este navegador não tem Web Serial: use o Chrome ou o Edge num computador.');
  const porta = await navigator.serial.requestPort();
  const link = new WebSerialLink(porta);
  await link.open(baud);
  try { return await tarefa(link); } finally { await link.close(); }
}

function libera() {
  const p2 = $('passo-instalar');
  p2.dataset.estado = st.backupOk ? 'aberto' : 'bloqueado';
  $('fs-instalar').disabled = !st.backupOk;
  $('passo-backup').dataset.estado = st.backupOk ? 'feito' : 'aberto';
  const pode = st.backupOk && st.img && st.checks && st.checks.every(c => c[1]) && st.crcs && st.crcs.ok &&
    !needsRescueWarning(st.checks) && $('c-risco').checked && $('c-tipo').checked;
  $('b-gravar').disabled = !pode;
  $('b-volta').disabled = !($('s-tipo-volta').value && $('c-volta').checked);
}

/* ------------------------------------------------------------------ 1. backup */
$('b-ler').addEventListener('click', async () => {
  const p = $('p-ler'); p.hidden = false; p.value = 0;
  msg('m-ler', 'Escolha a porta do cabo...');
  try {
    const cp = await comCabo(PROG_BAUD, async link => {
      msg('m-ler', 'Lendo o rádio...');
      const c = await readCodeplug(link, { progress: v => { p.value = v; } });
      await end(link);
      return c;
    });
    st.lido = cp;
    const json = JSON.stringify(toBackup(cp, 'backup do assistente da Hacked Edition'), null, 1);
    baixa(new TextEncoder().encode(json), `uv5r-mini-backup-${agora()}.json`, 'application/json');
    baixa(new TextEncoder().encode(csvFromCodeplug(cp)), `uv5r-mini-canais-${agora()}.csv`, 'text/csv');
    msg('m-ler', 'Lido. Os dois arquivos foram baixados: agora confirme o .json abaixo.', 'bom');
  } catch (e) {
    msg('m-ler', 'Não deu: ' + e.message, 'ruim');
  }
});

$('f-confere').addEventListener('change', async ev => {
  const f = ev.target.files[0];
  if (!f) return;
  try {
    const cp = fromBackup(JSON.parse(new TextDecoder().decode(await lerArquivo(f))));
    if (!st.lido) throw new Error('leia o rádio primeiro (botão acima), depois escolha o arquivo salvo');
    if (!sameCodeplug(cp, st.lido)) throw new Error('este arquivo não é igual ao que foi lido agora do rádio');
    st.backupOk = true;
    msg('m-confere', 'Backup conferido. Pode seguir para o passo 2.', 'bom');
  } catch (e) {
    st.backupOk = false;
    msg('m-confere', e.message, 'ruim');
  }
  libera();
});

$('f-chirp').addEventListener('change', async ev => {
  const f = ev.target.files[0];
  if (!f) return;
  const b = await lerArquivo(f);
  if (b.length < 4096) { msg('m-chirp', 'Esse arquivo é pequeno demais para um backup do CHIRP.', 'ruim'); return; }
  st.backupOk = true;
  msg('m-chirp', `Backup do CHIRP aceito (${(b.length / 1024).toFixed(0)} KB). Guarde-o bem.`, 'bom');
  libera();
});

/* ------------------------------------------------------------------ 2. instalar */
async function carregaVersoes() {
  const s = $('s-versao');
  try {
    const r = await fetch('firmware/index.json', { cache: 'no-cache' });
    if (!r.ok) throw new Error(r.status);
    st.manifesto = await r.json();
    const rel = st.manifesto.releases || [];
    if (!rel.length) throw new Error('vazio');
    s.innerHTML = rel.map((v, i) => `<option value="${i}">${v.tag}${v.prerelease ? ' (em teste)' : ''}${i === 0 ? ' · a mais nova' : ''}</option>`).join('');
  } catch {
    s.innerHTML = '<option value="">Ainda não há versão publicada para gravar pelo navegador</option>';
  }
}

function arquivoDaVersao(tipo) {
  const v = st.manifesto && st.manifesto.releases[+$('s-versao').value];
  if (!v) return null;
  const quer = KINDS[tipo].goal === 'nrfb' ? 'nrfb' : 'nrf';
  const f = v.files.find(x => x.kind === quer);
  return f ? { v, f } : null;
}

async function baixaStock(tipo, prog) {
  if (st.stockProprio) {
    const s = await sha256(st.stockProprio);
    if (s !== KINDS[tipo].stockSha) throw new Error(`o arquivo escolhido não é o ${KINDS[tipo].stockFile} (SHA-256 diferente)`);
    return st.stockProprio;
  }
  return fetchStock(tipo, (g, t) => prog(g / (t || g)));
}

$('f-stock').addEventListener('change', async ev => {
  const f = ev.target.files[0];
  st.stockProprio = f ? await lerArquivo(f) : null;
});

$('b-preparar').addEventListener('click', async () => {
  st.img = null; st.checks = null; libera();
  const tipo = $('s-tipo').value, p = $('p-preparar');
  $('l-checks').textContent = '';
  if (!tipo) { msg('m-preparar', 'Escolha o tipo do rádio.', 'ruim'); return; }
  const esc = arquivoDaVersao(tipo);
  if (!esc) { msg('m-preparar', 'Não há arquivo desta versão para esse tipo de rádio.', 'ruim'); return; }
  p.hidden = false; p.value = 0;
  try {
    msg('m-preparar', `Baixando ${esc.f.name}...`);
    const r = await fetch(`firmware/${esc.v.tag}/${esc.f.name}`);
    if (!r.ok) throw new Error(`${esc.f.name}: ${r.status}`);
    const app = new Uint8Array(await r.arrayBuffer());
    if (await sha256(app) !== esc.f.sha256) throw new Error(`${esc.f.name} não confere com o SHA-256 publicado`);
    p.value = .1;
    msg('m-preparar', 'Baixando o firmware de fábrica (MEGA)...');
    const stock = await baixaStock(tipo, v => { p.value = .1 + .7 * v; });
    msg('m-preparar', 'Baixando o carregador do MM9PDY...');
    const patch = await fetchPatch(tipo, TOOL);
    p.value = .9;
    const { img, crcs, checks } = await prepareImage(stock, patch, app, tipo);
    Object.assign(st, { img, crcs, checks, app });
    p.value = 1;
    const linhas = [...crcs.res.map(([w, ok]) => [w, ok, '']), ...checks];
    $('l-checks').innerHTML = linhas.map(([w, ok, d]) => `<li>${ok ? '✓' : '✗'} ${w}${d ? ' · ' + d : ''}</li>`).join('');
    if (needsRescueWarning(checks)) msg('m-preparar', 'O modo de atualização deste arquivo não foi provado num rádio: gravação bloqueada.', 'ruim');
    else if (!checks.every(c => c[1]) || !crcs.ok) msg('m-preparar', 'Alguma conferência falhou: não grave.', 'ruim');
    else msg('m-preparar', `Pronto: ${img.length.toLocaleString('pt-BR')} bytes, todas as conferências OK.`, 'bom');
  } catch (e) {
    msg('m-preparar', 'Não deu: ' + e.message, 'ruim');
  }
  libera();
});
['c-risco', 'c-tipo', 'c-volta', 's-tipo-volta'].forEach(id => $(id).addEventListener('change', libera));
$('s-tipo').addEventListener('change', () => { st.img = null; $('l-checks').textContent = ''; libera(); });

let parar = false;
async function grava(img, ids) {
  const [bt, m, p, lg] = ids.map($);
  const log = t => { lg.hidden = false; lg.textContent += t + '\n'; lg.scrollTop = lg.scrollHeight; };
  lg.textContent = ''; p.hidden = false; p.value = 0; parar = false;
  bt.disabled = true; $('b-cancelar').hidden = ids[0] !== 'b-gravar';
  msg(m.id, 'Escolha a porta do cabo. O rádio tem de estar em UPDATE...');
  try {
    const [ok, texto] = await comCabo(APP_BAUD, link => flashRadio(link, img, {
      loaderBaud: LOADER_BAUD, log, progress: v => { p.value = v; }, cancelled: () => parar,
    }));
    msg(m.id, (ok ? 'Feito: ' : 'Não terminou: ') + texto, ok ? 'bom' : 'ruim');
  } catch (e) {
    msg(m.id, 'Parou: ' + e.message, 'ruim');
    if (/open/i.test(e.message)) log('Outra coisa está usando a porta do cabo (CHIRP, monitor serial, outra aba). Feche e tente de novo.');
  }
  $('b-cancelar').hidden = true;
  libera();
}
$('b-gravar').addEventListener('click', () => grava(st.img, ['b-gravar', 'm-gravar', 'p-gravar', 'log-gravar']));
$('b-cancelar').addEventListener('click', () => { parar = true; });

/* ------------------------------------------------------------------ 4. restaurar e voltar */
let backupRestaurar = null;
$('f-restaurar').addEventListener('change', async ev => {
  const f = ev.target.files[0];
  backupRestaurar = null; $('b-restaurar').disabled = true;
  if (!f) return;
  try {
    backupRestaurar = fromBackup(JSON.parse(new TextDecoder().decode(await lerArquivo(f))));
    $('b-restaurar').disabled = false;
    msg('m-restaurar', 'Backup lido. Clique para restaurar.', 'bom');
  } catch (e) { msg('m-restaurar', e.message, 'ruim'); }
});
$('b-restaurar').addEventListener('click', async () => {
  const p = $('p-restaurar'); p.hidden = false; p.value = 0;
  try {
    const n = await comCabo(PROG_BAUD, async link => {
      msg('m-restaurar', 'Lendo o rádio...');
      const radio = await readCodeplug(link, { progress: v => { p.value = v / 2; } });
      const mudancas = changedBlocks(radio, backupRestaurar);
      if (!mudancas.length) { await end(link); return 0; }
      msg('m-restaurar', `Gravando ${mudancas.length} blocos e conferindo...`);
      await writeChanges(link, mudancas, { progress: v => { p.value = .5 + v / 2; } });
      await end(link);
      return mudancas.length;
    });
    p.value = 1;
    msg('m-restaurar', n ? `Restaurado: ${n} blocos gravados e conferidos.` : 'O rádio já está igual ao backup.', 'bom');
  } catch (e) { msg('m-restaurar', 'Não deu: ' + e.message, 'ruim'); }
});

$('b-volta').addEventListener('click', async () => {
  const tipo = $('s-tipo-volta').value;
  try {
    msg('m-volta', 'Baixando o firmware de fábrica e o carregador...');
    const stock = await baixaStock(tipo, () => {});
    const patch = await fetchPatch(tipo, TOOL);
    const img = await applyPatch(patch, stock);
    const crcs = ufwcheck(img), checks = await checkImage(img, stock, tipo);
    if (!crcs.ok || !checks.every(c => c[1])) throw new Error('o arquivo montado não passou nas conferências');
    await grava(img, ['b-volta', 'm-volta', 'p-volta', 'log-volta']);
  } catch (e) { msg('m-volta', 'Não deu: ' + e.message, 'ruim'); }
});

if (!('serial' in navigator)) $('sem-serial').hidden = false;
carregaVersoes();
libera();
