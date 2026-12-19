// Simulador do UV-5R Mini Hacked Edition: o código do firmware (src/app, src/ui, src/radio, src/store) compilado
// para WebAssembly por site/tools/build_sim.py, com site/sim/sim_hw.c no lugar do hardware. Não há rádio nenhum:
// o receptor só devolve ruído e o PTT mostra a tela de transmissão sem transmitir nada.
const HX = window.HX_T || {};
const T = (k, ...a) => String(HX[k] != null ? HX[k] : k).replace(/\{(\d)\}/g, (_, i) => a[+i]);
const SITE = new URL('../', import.meta.url).href;

// códigos de tecla do firmware (src/driver/keyboard.h)
export const KEY = {
  '=': 0, VM: 2, AB: 3, LAMP: 4, MENU: 5, UP: 6, DOWN: 7, EXIT: 8,
  1: 9, 2: 10, 3: 11, '*': 12, 4: 13, 5: 14, 6: 15, 0: 16, 7: 17, 8: 18, 9: 19, '#': 20,
};
// teclado do computador -> tecla do rádio (como emu/ui_sim.py)
const TECLADO = {
  ArrowUp: 'UP', ArrowDown: 'DOWN', Enter: 'MENU', Escape: 'EXIT', Backspace: 'EXIT', a: 'AB', A: 'AB',
  v: 'VM', V: 'VM', l: 'LAMP', L: 'LAMP', '=': '=', '*': '*', '#': '#',
};
for (const d of '0123456789') TECLADO[d] = d;

const raiz = document.getElementById('sim');
const tela = document.getElementById('sim-tela');
const ctx = tela && tela.getContext('2d');
const estado = document.getElementById('sim-estado');
let modulo = null, x = null, img = null, quadros = -1, ultimo = 0, rodando = false, ocupado = false;

function diz(t, tipo = '') { if (estado) { estado.textContent = t; estado.className = 'msg' + (tipo ? ' ' + tipo : ''); } }

async function carrega() {
  const r = await fetch(SITE + 'sim/mini.wasm');
  if (!r.ok) throw new Error('mini.wasm: HTTP ' + r.status);
  modulo = await WebAssembly.compile(await r.arrayBuffer());
}

// Toda função de hardware que sim_hw.c não tem volta como importação; a resposta é sempre 0 (nada acontece).
function liga() {
  const env = {};
  for (const i of WebAssembly.Module.imports(modulo)) if (i.kind === 'function') env[i.name] = () => 0;
  x = new WebAssembly.Instance(modulo, { env }).exports;
  x.sim_init();
  img = ctx.createImageData(128, 128);
  quadros = -1;
}

function desenha() {
  const n = x.sim_frames();
  if (n === quadros) return;
  quadros = n;
  const fb = new Uint16Array(x.memory.buffer, x.sim_fb(), 128 * 128), d = img.data;
  const apagada = x.sim_dark();
  for (let i = 0, o = 0; i < fb.length; i++, o += 4) {
    const c = fb[i];
    d[o] = ((c >> 11) << 3) | (c >> 13); d[o + 1] = (((c >> 5) & 63) << 2) | ((c >> 9) & 3); d[o + 2] = ((c & 31) << 3) | ((c >> 2) & 7);
    d[o + 3] = 255;
  }
  ctx.putImageData(img, 0, 0);
  tela.classList.toggle('apagada', !!apagada);
}

function quadro(agora) {
  if (!rodando) return;
  const dt = Math.min(100, Math.max(0, agora - (ultimo || agora)));
  ultimo = agora;
  if (dt) x.sim_run(Math.round(dt));
  desenha();
  requestAnimationFrame(quadro);
}

const espera = ms => new Promise(r => setTimeout(r, ms));
function botaoDa(nome) { return raiz.querySelector(`[data-tecla="${CSS.escape(String(nome))}"]`); }
function aperta(nome, sim) {
  if (!x) return;
  x.sim_key(sim ? KEY[nome] : -1);
  const b = botaoDa(nome);
  if (b) b.classList.toggle('apertada', sim);
}

// uma sequência de teclas, como a pessoa faria: aperta, solta, espera a tela
async function sequencia(teclas) {
  if (ocupado) return;
  ocupado = true;
  try {
    for (const t of teclas) {
      const [nome, ms] = String(t).split(':');
      aperta(nome, true); await espera(+ms || 160);
      aperta(nome, false); await espera(320);
    }
  } finally { ocupado = false; }
}

// a primeira vez que liga, o firmware pede a região: grava BR (MENU) e volta para a tela principal
async function primeiraVez() {
  for (const t of ['MENU', 'EXIT', 'EXIT', 'EXIT', 'EXIT', 'EXIT', 'EXIT', 'EXIT']) {
    x.sim_key(KEY[t]); x.sim_run(160); x.sim_key(-1); x.sim_run(400);
  }
}

async function inicia() {
  if (!raiz || !ctx) return;
  diz(T('sim.loading'));
  try {
    await carrega();
    liga();
    await primeiraVez();
  } catch (e) {
    diz(T('sim.failed', e.message || e), 'ruim');
    raiz.classList.add('sim-falhou');
    return;
  }
  diz(T('sim.ready'), 'bom');
  raiz.classList.add('sim-pronto');
  rodando = true; ultimo = 0;
  requestAnimationFrame(quadro);

  // teclas da imagem e do painel: segurar funciona como no rádio
  for (const b of raiz.querySelectorAll('[data-tecla]')) {
    const nome = b.dataset.tecla;
    const solta = () => { if (b.classList.contains('apertada')) aperta(nome, false); };
    b.addEventListener('pointerdown', e => { e.preventDefault(); b.setPointerCapture?.(e.pointerId); aperta(nome, true); });
    b.addEventListener('pointerup', solta);
    b.addEventListener('pointercancel', solta);
    b.addEventListener('lostpointercapture', solta);
    b.addEventListener('keydown', e => { if ((e.key === ' ' || e.key === 'Enter') && !e.repeat) { e.preventDefault(); aperta(nome, true); } });
    b.addEventListener('keyup', e => { if (e.key === ' ' || e.key === 'Enter') { e.preventDefault(); aperta(nome, false); } });
    b.addEventListener('contextmenu', e => e.preventDefault());
  }
  const ptt = raiz.querySelectorAll('[data-ptt]');
  for (const b of ptt) {
    const fim = () => { x.sim_ptt(0); b.classList.remove('apertada'); };
    b.addEventListener('pointerdown', e => { e.preventDefault(); b.setPointerCapture?.(e.pointerId); x.sim_ptt(1); b.classList.add('apertada'); });
    b.addEventListener('pointerup', fim);
    b.addEventListener('pointercancel', fim);
    b.addEventListener('lostpointercapture', fim);
    b.addEventListener('contextmenu', e => e.preventDefault());
  }
  // teclado do computador, só com o simulador em foco (a página usa / para a busca)
  const area = document.getElementById('sim-area');
  area.addEventListener('keydown', e => {
    const nome = TECLADO[e.key];
    if (e.key === ' ') { e.preventDefault(); if (!e.repeat) x.sim_ptt(1); return; }
    if (!nome || e.ctrlKey || e.metaKey || e.altKey) return;
    e.preventDefault();
    if (!e.repeat) aperta(nome, true);
  });
  area.addEventListener('keyup', e => {
    if (e.key === ' ') { x.sim_ptt(0); return; }
    const nome = TECLADO[e.key];
    if (nome) aperta(nome, false);
  });
  area.addEventListener('blur', () => { x.sim_key(-1); x.sim_ptt(0); });

  // atalhos: voltam para a tela principal e digitam o caminho
  for (const b of document.querySelectorAll('[data-seq]')) {
    b.addEventListener('click', async () => {
      await sequencia(['EXIT', 'EXIT', 'EXIT', 'EXIT', 'EXIT', ...b.dataset.seq.split(' ').filter(Boolean)]);
      area.focus({ preventScroll: true });
    });
  }
  document.getElementById('sim-religa')?.addEventListener('click', async () => {
    rodando = false;
    liga();
    await primeiraVez();
    rodando = true; ultimo = 0;
    requestAnimationFrame(quadro);
    diz(T('sim.restarted'), 'bom');
  });
  // aba escondida: para de rodar (economiza bateria) e volta de onde estava
  document.addEventListener('visibilitychange', () => {
    if (document.hidden) { rodando = false; x.sim_key(-1); x.sim_ptt(0); }
    else if (!rodando) { rodando = true; ultimo = 0; requestAnimationFrame(quadro); }
  });
}

inicia();
