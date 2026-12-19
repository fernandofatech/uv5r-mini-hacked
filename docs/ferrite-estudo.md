# Estudo do Ferrite para a Hacked Edition do UV-5R Mini

Data: 19/12/2026. Só leitura e estudo: nada foi compilado, gravado, enviado ou commitado.

Fontes lidas:

- `~/bf-mini/ref/ferrite` (código, Rust sobre Embassy, versão 0.9.x): `README.md`, `UI-RULES.md`, `DEVELOPING.md`,
  `AGENTS.md`, `TRADEMARKS.md`, `LICENSE.md`, `THIRD-PARTY-LICENSES.md`, `crates/`, `firmware/`, `fonts/`, `tools/`.
- `~/bf-mini/ref/ferrite-docs` (o manual, que o projeto chama de "a especificação"): capítulos 6, 7, 8, 11, 12, 13,
  14, 15, 16, 19, 21, 22, 31, 33, apêndices A e B, e as 57 capturas de `img/screens/`.
- O nosso firmware, `~/bf-mini/hx` (branch `hacked-br`, v0.2.2): `src/ui/`, `src/app/app.c`, `src/radio/`,
  `features.mk`, `AGENTS.md`, `docs/LAYOUT.md`, `docs/RE-NOTES.md`, `docs/HOME-APPS.md`, `docs/MAKE-APPS.md`.

Medidas do nosso build atual (`build/fw`, 19/12 01:55): `system-nrfb.bin` tem **233.012 bytes** de 311.296, sobram
**78.284 bytes** de flash. `__bss_end` = `0x21B90`, limite `0x22000`: sobram **1.136 bytes** de RAM. A tela principal
guarda duas cópias de `UiMain_t` (`s_view` e `s_shown`, 224 bytes cada).

---

## 0. Regras que este plano respeita

1. **Licença.** O Ferrite é PolyForm Noncommercial 1.0.0. Nada de código Rust, tabela gerada, asset ou script deles
   entra no nosso repositório. O plano reimplementa em C, do zero, ideias, layout e comportamento. O manual deles é
   lido como descrição de comportamento, não copiado.
2. **Nome.** "Ferrite", "Ferrite Console", "Ferrite Pocket" e o logotipo são reservados (`TRADEMARKS.md`). Nossa
   build continua "Open-UV5R-Mini, Hacked Edition PU2TQF". No README pode constar "interface inspirada no Ferrite
   (ferritefw.dev)", que o próprio `TRADEMARKS.md` permite ("Talking about Ferrite is welcome"). Nada de logotipo, nada
   de "Ferrite Mono Tight" como nome de fonte.
3. **Fontes.** Ver a tabela da seção 2.6: JetBrains Mono, Barlow Semi Condensed e Atkinson Hyperlegible são SIL OFL
   1.1, sem nome reservado: podemos rasterizar a JetBrains Mono nós mesmos, com crédito e a licença OFL em
   `docs/THIRD-PARTY.md`. A "Ferrite Mono Tight" é derivada da JetBrains Mono por um script deles (`tools/tighten.py`,
   PolyForm): fazemos o nosso próprio aperto, com outro nome.
4. **Transmissão.** Continua travada em 144-148 e 430-440 MHz (`REGION=4`, `ENABLE_TX_UNLOCK=0`, `src/radio/txlock.c`,
   `src/radio/txguard.c`). O "Extend TX" do Ferrite (MENU 0 8 8 4) **não** será feito. Tudo que transmite sozinho (CW
   ID, beacon, tom de fim) passa pelo mesmo guarda e só sai dentro dessas faixas.
5. **Texto em português do Brasil**, como na v0.2.
6. O `AGENTS.md` do Ferrite pede que quem mexe no Ferrite mande a correção para eles em vez de manter fork. Não se
   aplica: não estamos derivando do Ferrite, só estudando a interface.

---

## 1. O que é o Ferrite

Firmware livre (código aberto, uso não comercial) para o **Radtel RT-950 Pro**: MCU AT32F403A (Cortex-M4F, 120 MHz,
96 KB de RAM), **dois BK4829** (VHF e UHF), um **SI4732** (AM/SSB/FM broadcast e HF), tela **ST7789 240 x 320 em
retrato**, GPS, Bluetooth BLE, flash SPI W25Q. Há uma segunda plataforma, o RM-08 (móvel, 320 x 240 paisagem). Versão
0.9, primeira pública. Escrito em Rust no Embassy (async, sem RTOS tradicional).

### 1.1 Organização do código

| Caminho | O que é |
| --- | --- |
| `firmware/src/main.rs` | partida: estado seguro (TX desligado antes de tudo), tabela de vetores, três executores, as tarefas |
| `firmware/src/board/rt950.rs`, `rm08.rs` | pinos e estado seguro de cada rádio |
| `firmware/src/tasks/*.rs` | as tarefas: `input`, `dsp`, `ui`, `link`, `gps`, `aprs`, `decode`, `sstv`, `acars`, `restore` |
| `firmware/src/tasks/radio/*.rs` | a tarefa de rádio: `mod`, `cmd`, `tick`, `tune`, `tx`, `scope`, `bcast`, `hf`, `crossband`, `counter`, `dtmf`, `same`, `pager`, `beep`, `shadow` |
| `firmware/src/chan.rs`, `bus.rs` | o barramento de mensagens entre tarefas (tipos em `ferrite_core::msg`) |
| `crates/ferrite-core/src/` | lógica pura testada no PC: `watch.rs` (vigia), `scan.rs`, `rxsleep.rs` (economia), `clocktree.rs` (clock dinâmico), `txplan.rs`, `txseq.rs`, `permit.rs`, `tonesearch.rs`, `vox.rs`, `softsq.rs`, `battery.rs`, `layout.rs` (mapa da flash), `model.rs` (tamanho da tela) |
| `crates/ferrite-store/src/` | a flash SPI: `settings.rs`, `records.rs`, `scratch.rs`, `store.rs`, `logs.rs` |
| `crates/ferrite-ui/src/` | desenho: `theme.rs` (temas), `gfx.rs` (tokens de cor), `widgets.rs` (barra de status, crachá do slot, chips, S-meter, linhas de lista, dica, toast), `canvas.rs` (desenho em faixas), `font4.rs` (fontes de 4 bits), `fonts.rs`, `assets.rs` (gerado) |
| `crates/ferrite-app/src/` | máquina de estados da interface: `uistate.rs`, `keys.rs`, `slot.rs`, `slotctl.rs`, `settings.rs`, `lpm.rs` (modo de baixo consumo), `lights.rs`, `chanscan.rs`, e `screens/*.rs` (uma tela por arquivo: `home/`, `quick.rs`, `qmenu.rs`, `qgrid.rs`, `edit.rs`, `transmit.rs`, `status.rs`, `scope.rs`, `zones.rs`, `tones.rs`, `xb.rs`, `lowpower.rs`, `setup.rs`, `confirm.rs`, `help.rs`, ...) |
| `drivers/` | BK4829, SI4732, ST7789, W25Q, teclado, NMEA |
| `digimodes/` | AFSK, FX.25, APRS, POCSAG, SSTV, DSC e o DSP deles |
| `sim/`, `sim-web/` | o rádio no PC (janela clicável, PNG de cada tela, WebAssembly), com o código real do firmware |
| `tools/` | empacotamento `.ffw` assinado, `mkassets.py` (gera as fontes), `tighten.py`, testes de bancada |

### 1.2 Tarefas e o caminho rádio, varredura e interface

Cada peça de hardware tem **uma única tarefa dona**; as outras mandam comandos e os donos anunciam eventos num
barramento (`DEVELOPING.md`, "Tasks"):

| Tarefa | Roda em | É dona de |
| --- | --- | --- |
| Input sampler | interrupção, a mais alta | botão giratório e amostragem das teclas |
| DSP | interrupção | decodificadores, áudio de entrada (ADC1) e saída (DAC1) |
| Radio | interrupção | os dois BK4829, o SI4732, os pinos de RF, o PA |
| UI | thread | a tela e o significado das teclas; roda também o lado APRS e decodificadores |
| Storage | thread | flash SPI (escreve só nas faixas do Ferrite) |
| Link | thread | cabo e Bluetooth: protocolo, terminal, KISS |
| GPS | thread | GPS, posição e hora |

Pontos de projeto que valem copiar como ideia:

- **A UI nunca espera a tarefa de rádio** (MODE-6). Fila de 8 no rádio, a UI guarda o excesso na sua (32), em ordem,
  e funde comandos repetidos do mesmo tipo (frequência, ajuste) enquanto nada fica entre eles. Transmitir e soltar
  nunca são fundidos nem passados à frente.
- **Um conciliador de modos** (MODE-1/2): o modo exclusivo desejado (scope, busca de tom, frequencímetro, FM, HF,
  crossband) sai do estado, não de eventos. Depois de cada tecla, passo ou tick: para o modo atual, inicia o
  desejado. Telas nunca ligam ou desligam modos por conta própria.
- **Arrendamento** (MODE-3): um modo em execução precisa ser confirmado pela UI a cada 0,5 s; sem confirmação por 1,5 s
  o rádio volta ao normal sozinho.
- **O tick do rádio dá passos**, nada de esperas longas dentro de um comando (MODE-7): DTMF, seek, sequências de TX
  andam um passo por tick.
- **Vigia** (`crates/ferrite-core/src/watch.rs`): com dois chips, slots no mesmo chip revezam: 150 ms no ativo, 70 ms
  em cada vigiado, 100 ms no slot prioritário (APRS); um slot com squelch aberto fica com o chip, e mais 2 s depois de
  fechar. O áudio do ativo vem primeiro; um vigiado só toca com o ativo calado. **O slot ativo nunca muda sozinho.**
  Pausa por 30 s depois de transmitir.

### 1.3 Armazenamento

`crates/ferrite-store`: flash SPI com **mapa fixo, sem sistema de arquivos**. Cabeçalho com versão; ajustes em **duas
cópias A/B** (grava sobre a mais velha); canal, zona e faixa predefinida cada um num endereço fixo (apagado = vazio);
regravar um setor já escrito passa por um **setor de rascunho**, então um corte de energia deixa o setor velho ou o
novo, nunca meio. Grava 2 a 2,5 s depois da última mudança. Nunca escreve a calibração (`0x00F000-0x00FFFF`) nem a
área de atualização (`0x300000+`). Na RAM só um byte de zona por canal (1.000 bytes).

### 1.4 Energia

- **Battery Save** (`rxsleep.rs`): níveis 1, 2, 3 = receptor 300/500, 180/700, 180/800 ms ligado/desligado. Qualquer
  atividade segura o receptor ligado 10 s, depois 300/300 ms por 30 min antes do ciclo do nível.
- **Clock dinâmico** (PWR-26): o núcleo cai de 120 para 24 MHz em repouso e volta em uma tecla; consumo parado
  19 mA contra 64 mA do firmware de fábrica.
- **Low Power Mode** (PWR-24, MENU 0 7 7 2): só o slot ativo, vigia, varredura, APRS, GPS e Bluetooth desligados,
  backlight até 25 %, redesenho 1 vez por segundo, núcleo a 24 MHz. Entra sozinho abaixo de 20 % (Auto). Tem tela
  inicial própria, **âmbar**: faixa âmbar em cima (LOW POWER, relógio, bateria) e embaixo (dicas em preto), laterais
  âmbar de 4 px, o slot ativo sozinho no preto, S-meter e "Ouvido há 2 s · S8".

---

## 2. A interface em detalhe

### 2.1 Grade da tela (RT-950 Pro, 240 x 320)

- Barra de status: linhas 0-19 (a linha divisória é a 19).
- Conteúdo: 20-299.
- Barra de dicas: as 20 linhas de baixo (300-319), com uma linha divisória em cima.
- Nada desenha fora da sua área; nenhum texto é cortado sem querer (o simulador reprova).
- Redesenha só o que mudou, desenhando em **faixas de 240 x 8 px na pilha** (`canvas.rs`), para que cada pixel seja
  escrito uma vez e a tela nunca pisque entre camadas.

### 2.2 Telas

**Home, layout Vigia (padrão; captura HomeA).** Os três slots A, B e C sempre empilhados nessa ordem; o ativo é o
grande, os outros são cartões compactos; A/B/C só muda qual é grande, no próprio lugar (HOME-11). Cartão grande 124 px,
compactos 67 px, 6 px entre eles, 5 px livres abaixo da barra e acima das dicas (HOME-12).

- Cartão grande: crachá do slot (A azul, B âmbar, C violeta; cheio no ativo, contornado nos outros), "VFO · VHF" ou
  "012 · Repetidoras" (canal: número curto e a zona; VFO: a faixa), etiqueta de estado à direita ("RX" contornado em
  verde, "idle", "Muted" em âmbar, "TX" em vermelho), a **frequência grande** em dígitos de 46 px com as duas últimas
  casas menores e apagadas ("146.520" + "00"), a fileira de **chips em posições fixas** (modo x15 l36, tom x54 l57,
  desvio x114 l57, potência colada à direita x176 l50; chip desligado deixa o espaço vazio, nada anda), e o
  **S-meter de 20 segmentos** (8 px de largura, passo 10 px, 8 px de altura) com "S6" no fim e marca de pico
  (segmento vazio com risca âmbar, 2 s).
- Canal com nome: o nome vem primeiro, em fonte de 26 px (ou 22 px se não couber), e a frequência pequena embaixo
  (HOME-4.3).
- Cartão compacto: crachá, cabeçalho, estado; nome em 22 px à esquerda e frequência pequena à direita; linha de
  modo/tom; em varredura, "4 hits" e "last 120.500".
- Borda do cartão: azul no ativo, verde quando recebe, vermelha em TX de dados, tracejada quando o slot está desligado.
- Potência "No TX" em âmbar quando o PTT nunca transmitiria ali (HOME-4.2).
- Dicas: "SLOT A·B·C   # Pause   ◀▶ Band".

**Home, layout Single + scope (HomeB).** Um slot com uma grade de ajustes (Mode, Tone, Power, Step, Offset, Squelch),
S-meter com escala, uma tira de espectro embaixo (varre em volta da frequência ativa, para quando se gira o botão,
volta 0,5 s depois, olha a própria frequência a cada 8 pontos) e os outros slots em uma linha cada.

**Home, layout Watch + activity (HomeC).** Três cartões iguais, cada um com barrinhas da atividade do último minuto na
cor do slot.

**Editar no lugar (HomeEdit, HomeEditCh).** Segurar ABC: o slot vira uma **grade** de células "rótulo/valor"; VFO 9
ajustes (Mode, RX tone, Tone, Offset, Power, Step, Squelch, Busy lock, Reverse), canal mais zona, nome e frequência e
12 ajustes. Setas escolhem, botão giratório muda, aplica na hora, "\* Undo" por 5 s, sai com BACK, ABC ou 8 s parado.
Barra de status "EDIT A", etiqueta "EDIT" azul.

**Toast (Toast).** Uma linha sobre a barra de dicas por 3 s, fundo TOAST, nunca cobre a frequência.

**Popup de atalho.** Segurar um dígito: um quadro no meio diz o nome do recurso e o novo valor por 1,2 s.

**Menu rápido (segurar \*).** Caixa 176 x 116 sobre a home: "Knob Brightness 7", "PTT A Reverse off", "PTT B
Night/day off", "PF1 GPS on", "PF2 Bluetooth off". Fecha com BACK, \*, qualquer tecla ou 5 s. PTT nunca transmite com
ela aberta.

**Quick settings (MenuQuick).** MENU na home: barra "Quick", linha do slot ("A VFO · VHF 146.520 00 FM-N"), nove
linhas numeradas com o valor à direita e um ponto âmbar quando o valor não é o padrão, a linha 0 "Advanced settings
\>", e uma **caixa de ajuda** com a frase do item e o caminho ("Audio opens above this level. Home: SIDE1 + knob.
MENU 1").

**Mais / More (MenuTop).** MENU 0: linha "Recent", depois os nove grupos com um resumo do estado à direita ("A+B+C ·
scan", "21 used", "9 sats", "Dark", "Ready", "v0.1.0") e a caixa de ajuda com o caminho "MENU 0 1".

**Grupo (MenuGroup).** Ex.: MENU 0 5 APRS, nove linhas e a caixa de ajuda com "MENU 0 5 2".

**Editor de valor (MenuEdit).** OK num item: o valor grande no meio com setas, a régua 0-9 com os níveis acesos em
azul, "Signal now" (barra do sinal ao vivo com a linha azul do limiar) e "Noise S7 · audio opens past the blue line,
live"; as outras linhas continuam abaixo. Dicas "Knob Change · OK Keep · BACK Undo".

**Status (StatusPage, MENU 0 0).** Uma linha por estado: Transmit Ready, Region, Extend TX, Inbox, Scan, Watch, Jobs,
Beacon, Battery Save, GPS, Broadcast, Clock, Bluetooth, Battery, Battery levels; OK abre o ajuste da linha.

**Transmitir (Transmit, TransmitNight, TransmitDay).** Barra "TX"; cartão com faixa vermelha "TRANSMIT 0:02", crachá
e "VFO · VHF", "RX 146.520" à direita, frequência de TX grande, chips (modo, o tom enviado em vermelho, potência à
direita), "Mic" com medidor de 14 segmentos, "TOT" com barra e "of 2:00", "Battery under load 7.9 V"; os outros slots
apagados com "paused". Dica "PTT Release to stop".

**TX recusado (TxRefused).** Cartão "Can't transmit" com faixa vermelha, o motivo por extenso ("419.900 MHz is outside
the 70 cm band in Canada (430-450)") e o caminho que resolve num chip azul ("MENU 0 8 9 Extend TX"). OK vai lá, BACK
fecha.

**Scope (Scope, ScopeListen).** Barras azuis, picos acima do gatilho em vermelho, o marcador em âmbar com triângulo,
linha tracejada vermelha do gatilho, escala de frequências, duas faixas de cascata, caixa do marcador ("Marker
146.845 00 S9 / Strongest 146.845"), "60 bars · 25k · 1.0 ms".

**Zonas (Zones).** Lista de zonas com contagem, "Nearby" com distância, etiquetas "B" e "SCAN", lista dos canais da
zona com rumo e distância.

**Repetidora crossband (XbRunning).** "PASSING A → B 0:05", dois cartões IN/OUT, barra de timeout, histograma de 30
min, passagens, ciclo de trabalho, próximo ID.

**Partida (BootA).** Logotipo, versão, indicativo, barra "Self-test 5 of 6". **Setup** em 8 páginas (boas-vindas,
região, indicativo, dono, hora, visual, bateria, resumo), "OK Next · BACK Previous · # Skip".

Outras telas existentes: alerta, mensagens e estações APRS, GPS, satélites, SSTV, ACARS, HF, FM broadcast, busca de
tom, frequencímetro, log de eventos, PIN, teste de teclas, sobre/autoteste, confirmação de apagar, entrada de texto T9.

### 2.3 Teclas por tela (RT-950 Pro)

Um mapa fixo, nenhuma tecla reprogramável. Curto = solto antes de 700 ms; longo = 700 ms. ▲▼ e o botão repetem 10 por
segundo depois de 400 ms.

| Tecla | Home, curto | Home, longo | Combinação | Listas e ajustes |
| --- | --- | --- | --- | --- |
| MENU/OK | Quick settings | More (menu completo) | segurada ao ligar: reset | abre o item; confirma |
| BACK | sobe um nível | home, de qualquer lugar | | sobe; cancela edição |
| ▲▼ | passo de frequência ou canal | repete | SIDE2: 1 MHz ou 10 canais; SIDE1: squelch | move a seleção |
| ◀▶ | canal: zona; VFO: faixa | repete | | igual ao botão (muda valor) |
| Botão giratório | sintonia | | SIDE1: squelch; SIDE2: passo grande; menu rápido: brilho | muda o valor |
| ABC | próximo slot A→B→C | editar no lugar | | sai da edição |
| V/M | VFO ↔ canal | lista de zonas | | |
| SIDE1 | toque: monitor travado | segurar: monitor | + botão: squelch | |
| SIDE2 | varredura liga/desliga | frequencímetro | + botão: passo grande; PTT+SIDE2: 1750 Hz | |
| \* | slot normal / mudo; \* \* em 1 s: desligado; varrendo: pula | menu rápido | | ponto decimal; desfaz por 5 s |
| # | ajuda rápida; pausa a vigia se um vigiado recebe | trava de teclas | | volta ao padrão |
| 0-9 | entrada de frequência ou canal | atalho | | pula ao item numerado |
| PTT A / PTT B | A: slot ativo; B: slot B | | + SIDE2: 1750; + dígitos: DTMF ao vivo | guarda, vai à home, transmite |

**Dígito segurado na home (atalho na hora, popup diz o nome):** 0 canal home · 1 band scope · 2 potência (baixa,
média, alta) · 3 squelch (editor) · 4 vigia liga/desliga · 5 tons (seletor) · 6 próximo passo (VFO) · 7 desvio
(simplex, +, -, split) · 8 valor do desvio (digitado) · 9 copiar (VFO → canal, canal → VFO com confirmação).

**Trava (segurar #):** trava o teclado; dentro de 3 s, \* trava tudo (até PTT, cadeado vermelho) e 0 trava tudo menos
PTT.

**Em listas e ajustes:** ▲▼ movem, o botão (ou ◀▶) muda o valor ao vivo, OK abre o editor maior, # volta ao padrão, \*
desfaz por 5 s, BACK volta um nível, PTT guarda e transmite.

**Varrendo:** \* pula o achado nesta varredura, # marca Skip no canal, ▲▼ mudam a direção, dígitos somam zonas, SIDE2
para, PTT transmite no achado.

**Scope:** ◀▶ marcador, botão o centro, OK sintoniza o marcador, # centra no mais forte, SIDE1/SIDE2 escutam marcador
ou o mais forte, \* modo, 1 barras, 3 passo, ▲▼ escala, 2/5 zoom, 9 escala automática, dígito segurado: gatilho.

### 2.4 Os menus com a numeração completa

Quick settings (MENU): sempre estas nove linhas, para o slot ativo.

| Caminho | Item | Valores | Padrão |
| --- | --- | --- | --- |
| MENU 1 | Squelch | 0-9 | 4 |
| MENU 2 | TX power | baixa, média, alta | baixa |
| MENU 3 | Mode | FM, NFM, AM | por região |
| MENU 4 | Tones | RX e TX: off, CTCSS (50), DCS (104, N ou I) | off |
| MENU 5 | Offset | simplex, +, -, split; valor em kHz | da faixa (600 kHz em 2 m, 5 MHz em 70 cm) |
| MENU 6 | Step | 10 Hz a 100 kHz | por região |
| MENU 7 | Watch | off, A+B, A+B+C | A+B |
| MENU 8 | Channel | VFO: salvar como canal; canal: editar | |
| MENU 9 | Battery Save | off, 1, 2, 3 | 1 |
| MENU 0 | More | o menu completo | |
| MENU 0 0 | Status | a página de estados | |

Regras do menu: no máximo 9 itens por lista, uma tela cada, terceiro nível no máximo (MENU-3); grupos nomeados pelo que
se faz, nunca por chip (MENU-4); dígitos sempre escolhem e um caminho digitado rápido cai no mesmo lugar (MENU-5); um
número significa a mesma coisa em todo lugar (MENU-6); item que não se aplica aparece cinza, não some; itens novos no
fim do grupo. A última linha de um grupo, "Advanced", guarda o que quase ninguém deve mudar.

**0 1 Watch and scan:** 0 1 1 Watch · 0 1 2 Resume (1-10 s, queda de portadora, para no achado) · 0 1 3 Priority check
(off, 1-5 s) · 0 1 4 Range presets (até 16: nome, início, fim, passo, modo, retomada, 48 pulos) · 0 1 5 Skip list ·
0 1 6 Advanced: 0 1 6 1 Pause time, 0 1 6 2 Direction, 0 1 6 3 Scan inputs, 0 1 6 4 Return to.

**0 2 Channels:** 0 2 1 Browse (zonas, todos, por faixa, recentes, próximos; editar, renomear, mover, renumerar,
copiar para slot, pular, apagar) · 0 2 2 Add repeater · 0 2 3 Zones · 0 2 4 Channel shows (nome, número, frequência) ·
0 2 5 Local zone (off, 10-80 km) · 0 2 6 FM broadcast: 0 2 6 1 FM step, 0 2 6 2 FM AGC, 0 2 6 3 Radio monitor,
0 2 6 4 Sleep timer.

**0 3 Tools:** 0 3 1 Band scope (0 3 1 1 barras, 0 3 1 2 passo, 0 3 1 3 velocidade, 0 3 1 4 gatilho, 0 3 1 5 linha de
cascata, 0 3 1 6 abrir) · 0 3 2 Frequency counter · 0 3 3 HF mode · 0 3 4 Crossband repeater · 0 3 5 Tone search ·
0 3 6 Satellites · 0 3 7 SSTV · 0 3 8 ACARS.

**0 4 Decoders and alerts:** 0 4 1 Event log · 0 4 2 POCSAG · 0 4 3 DTMF decode · 0 4 4 Popups · 0 4 5 1 SAME ·
0 4 5 2 Location codes.

**0 5 APRS:** 0 5 1 Heard · 0 5 2 Messages · 0 5 3 APRS mode (off, Tracker, On, KISS, Pager) · 0 5 4 APRS frequency ·
0 5 5 My station (1 SSID, 2 símbolo, 3 comentário, 4 fonte da posição, 5 posição fixa, 6 ambiguidade, 7 Mic-E) ·
0 5 6 Beacon (1 modo, 2 depois de voz, 3 potência, 4 telemetria, 5 taxa do texto) · 0 5 7 Digipeat (1 liga, 2 apelidos,
3 espera) · 0 5 8 KISS port · 0 5 9 Advanced (1 path, 2 path próprio, 3 TX delay, 4 desvio, 5 FX.25, 6 mudo no APRS,
7 VHF compartilhado, 8 log de decodificação, 9 resposta automática).

**0 6 GPS and time:** 0 6 1 GPS (off, Auto, On) · 0 6 2 Position · 0 6 3 Coordinates · 0 6 4 Units · 0 6 5 Time zone ·
0 6 6 Clock · 0 6 7 Waypoints · 0 6 8 GPS off during · 0 6 9 Fixed position.

**0 7 Display, sound, power:** 0 7 1 1 Theme (Dark, Daylight, Night red, Cyberpunk, Colour) · 0 7 1 2 Colour (Phosphor,
Amber, Aurora, Ice, Plasma, Neon, Xenon, Sodium, Radium, Ultraviolet) · 0 7 2 Layout (Watch, Single + scope, Watch +
activity) · 0 7 3 1 S-meter (barras, dBm) · 0 7 3 2 Power-on text · 0 7 3 3 Boot screen · 0 7 3 4 Airband 8.33 ·
0 7 4 1 Backlight timeout · 0 7 4 2 Brightness 1-10 · 0 7 4 3 Backlight on TX · 0 7 4 4 Wake on · 0 7 4 5 Key light ·
0 7 4 6 Dim · 0 7 4 7 Dark after · 0 7 5 1 Key beep · 0 7 5 2 Beep volume · 0 7 5 3 Alert tones · 0 7 5 4 Arrival tone ·
0 7 5 5 Message sound · 0 7 5 6 Message volume · 0 7 5 7 Talk permit · 0 7 5 8 Permit volume · 0 7 5 9 RX noise gate ·
0 7 6 LEDs · 0 7 7 1 Battery Save · 0 7 7 2 Low Power Mode · 0 7 7 3 Auto below · 0 7 8 Auto power off · 0 7 9 Menu
timeout.

**0 8 Transmit:** 0 8 1 TX timeout (30-600 s) · 0 8 2 VOX (1 liga, 2 nível, 3 cauda) · 0 8 3 Mic gain (1 rádio, 2
microfone externo) · 0 8 4 End tone (off, beep, dois tons subindo, descendo, chirp, Quindar) · 0 8 5 DTMF (1 discador,
2 memórias, 3 velocidade, 4 sidetone, 5 atraso) · 0 8 6 Callsign and ID (1 indicativo, 2 CW ID: off, a cada 10 min, ao
soltar) · 0 8 7 Busy lockout default · 0 8 8 Advanced (1 nível do subtom, 2 eliminação de cauda, 3 fase, 4 Extend TX,
5 Dry TX, 6 passa-alta TX, 7 pré-ênfase, 8 passa-alta RX, 9 de-ênfase).

**0 9 System:** 0 9 1 Keys (1 auto lock, 2 teste de teclas, 3 atalhos, 4 PTT B) · 0 9 2 Connections (1 Bluetooth, 2
estado do link, 3 porta do cabo) · 0 9 3 PIN (1 PIN, 2 modo só canais, 3 trocar PIN) · 0 9 4 Region · 0 9 5 Squelch
(chip, software) · 0 9 6 SSB patch · 0 9 7 Setup (1 refazer setup, 2 reset) · 0 9 8 About, help, self-test · 0 9 9
Advanced (1 squelch avançado por faixa, 2 calibração, 3 clock do MCU, 4 log do cabo).

"Hold MENU" em outras telas abre as opções da tela (scope, FM, HF, APRS, listas de canais, log, GPS).

### 2.5 Cores (tokens em `crates/ferrite-ui/src/gfx.rs` e `theme.rs`)

Tema escuro (o padrão):

| Token | Hex | Uso |
| --- | --- | --- |
| BG | #050608 | fundo |
| SURFACE | #0B0D10 | fundo dos cartões |
| LINE | #2A2F36 | bordas, réguas, segmento vazio |
| TEXT | #F0F3F6 | texto, dígitos |
| SUB | #9AA3AE | texto secundário, rótulos |
| DIM | #5A616B | apagado, "00" da frequência |
| BLUE | #4DA3FF | destaque, slot A, cartão ativo, seleção |
| BLUE_FG | #08121F | texto sobre o azul |
| GREEN | #7CE38B | recepção, S-meter |
| AMBER | #F5C542 | atenção, slot B, pico, ponto de não padrão |
| RED | #E5484D | transmissão, erro |
| VIOLET | #B59CFF | slot C |
| FOCUS | #0F1B2A | fundo do item focado |
| TOAST | #1B2A3D | fundo do toast |

Slots: A = BLUE, B = AMBER, C = VIOLET (`widgets.rs`, `slot_colour`).

- **Daylight:** fundo #FFFFFF, superfície #EEF1F4, linha #B3BCC7, texto #0B0D10, secundário #3D4652, apagado #7A838E,
  azul #0057C2, verde #0E7A2A, âmbar #9A6700, vermelho #C21A1F, violeta #6A3FD1.
- **Night red:** só vermelho #F800 e preto. Fundos e cartões pretos; texto, dígitos, linhas e medidores em vermelho
  cheio; destaque cheio em vermelho com texto preto; preenchimento apagado (segmento vazio) vira contorno vermelho; o
  cartão ativo ganha borda de 2 px.
- **Cyberpunk:** fundo #0A0414, superfície #120826, linha #3A2466, texto #F2E9FF, frequência e destaque ciano #00F0FF,
  recepção e medidor magenta #FF2BD6, bateria e slot C amarelo #FFE600, vermelho #FF3B5C.
- **Colour:** uma cor sobre preto, como terminal monocromático, cada token num nível de brilho próprio; 10 cores:
  Phosphor #00FF00, Amber #FFB000, Aurora #00FFD0, Ice #00A0FF, Plasma #B850FF, Neon #FF00A0, Xenon #FFFFFF, Sodium
  #FF8400, Radium #C8FF00, Ultraviolet #FF00FF.
- **Low Power Mode:** cores fixas, faixas e laterais âmbar, miolo preto.

Regra de cor: cor só por exceção (âmbar atenção, vermelho crítico), e toda cor tem também uma forma ou uma palavra
(DISP-10, SBAR-12), para funcionar no night red.

### 2.6 Fontes e licenças

| Fonte | Onde o Ferrite usa | Tamanhos no RT-950 | Licença | Podemos usar? |
| --- | --- | --- | --- | --- |
| JetBrains Mono Regular/Bold | todo o texto | 12, 12 negrito, 14, 15 negrito; nomes 22 e 26 negrito (na flash SPI) | SIL OFL 1.1, sem nome reservado | **Sim**, rasterizada por nós, com o aviso OFL em `docs/THIRD-PARTY.md` |
| Ferrite Mono Tight Bold | dígitos da frequência | 17, 26, 28, 46, 58 | derivada da JetBrains Mono (logo OFL), mas o nome "Ferrite" é marca e o script `tighten.py` é PolyForm | **Não** o arquivo nem o nome. Fazemos o nosso aperto da JetBrains Mono Bold, com outro nome (ex.: "HX Digitos") |
| Barlow Semi Condensed SemiBold | a palavra FERRITE na partida | 40 | SIL OFL 1.1 | sim, se quisermos uma palavra "PU2TQF" condensada |
| Atkinson Hyperlegible | no repositório, não achei uso no firmware | | SIL OFL 1.1 | sim |

Formato deles: fontes de **4 bits por pixel** (16 níveis de antisserrilhado), as grandes com RLE, misturadas com a cor
do fundo na hora de desenhar, sem framebuffer.

### 2.7 Ícones e barra de status

Barra de 20 px, só estado do aparelho todo (SBAR-1):

- Esquerda, nesta ordem: nome da tela (fora da home, até 8 letras), cadeado (vermelho se o PTT também travou),
  `SCN`, `TW` (vigia de 3) ou `DW` (de 2), `VOX` âmbar, `SPK`, envelope com contagem (vermelho se é alerta), sino
  cortado.
- Meio: relógio `14:32` (`Z` em UTC); **sem fonte de hora, o indicativo ocupa o lugar do relógio**.
- Direita: `DRY` âmbar, satélite do GPS (contorno procurando, cheio com fix), Bluetooth (cinza ligado, azul
  conectado), bateria na borda direita: **a porcentagem escrita dentro de um contorno de 26 x 15**, verde acima de
  80 %, âmbar até 31 %, vermelha em 30 % ou menos, piscando no corte de TX; "--" nos primeiros 15 s.
- Nunca na barra: qual PTT transmite em qual slot, timeout, Battery Save, beacon, tarefas.

### 2.8 Resumo do UI-RULES.md

Regras duras:

1. Uma tecla significa a mesma coisa em todo lugar (BACK volta, segurar BACK vai à home, MENU é OK, segurar MENU abre
   as opções da tela, PTT transmite); nenhum ajuste muda o que uma tecla faz; teclas não se reprogramam.
2. Menus nunca mudam de forma: um número abre o mesmo item em todo modo; item que não se aplica fica cinza; novos no
   fim do grupo.
3. Listas iguais: botão e ▲▼ andam uma linha, a lista dá a volta; níveis (volume, brilho) param nas pontas.
4. Só ações destrutivas pedem confirmação, numa tela comum que diz o que vai e o que fica.
5. Nada se move sozinho: slot ativo, tela e seleção só mudam pela mão do usuário. Atividade aparece no cartão, num
   toast ou na caixa de entrada.
6. Barra de status curta.
7. Toast é uma linha, 3 s, sobre as dicas, nunca cobre a frequência.
8. Grade fixa (status 0-19, dicas nas 20 de baixo), nada fora da área, nenhum texto cortado sem querer.
9. Toda tela tem dicas, com as teclas que funcionam agora, como teclas ("BACK Back").
10. Fontes e cores vêm do kit (JetBrains Mono no texto, a Tight nos dígitos; cores por token, legíveis em todo tema).
11. Um nome para cada coisa, no rádio, no manual e no aplicativo.
12. Só transmite com PTT (as transmissões automáticas documentadas são a exceção); nenhum padrão novo enfraquece
    segurança.
13. Ajuste que um rádio não tem: mesmo número, cinza, com "só no outro rádio".

Orientações: menos toques para a tarefa comum (home, depois MENU, depois MENU 0); um jeito bom em vez de opção;
caminhos numéricos são a via rápida; segurar uma tecla e girar o botão para um nível; caber na tela sem rolar; telas
calmas, sem animação gratuita; estado mostrado onde se aplica; visual pode variar, comportamento não; palavras curtas e
simples, sem códigos internos.

---

## 3. Recursos do Ferrite e o que cabe no Mini

Legenda: **SISTEMA** = possível no firmware do sistema; **APP** = possível como app na flash externa (até 48 KB de
código, 1.536 bytes de RAM compartilhada, 16 KB de rascunho); **ADAPTADO** = possível com outra forma; **IMPOSSÍVEL**
= o hardware não deixa; **NÃO** = possível mas fora das nossas regras. Custos são estimativas de flash do sistema e
RAM fixa (`.bss`).

O hardware do Mini que manda em tudo: **um BK4819** (um receptor só: ouvir vários slots é revezar), tela **128 x 128**,
sem botão giratório (só o potenciômetro de volume), sem ◀▶, teclas MENU ▲ ▼ EXIT, V/M, A/B, LAMP, 0-9, \*, #, `=`
lateral, PTT-A e PTT-B, LED verde/vermelho, lanterna, BLE, receptor FM no próprio MCU (JieLi), sem GPS, sem relógio de
tempo real com bateria, 1,1 KB de RAM livre.

### 3.1 Tela e interação

| Recurso do Ferrite | Mini | Como | Flash | RAM |
| --- | --- | --- | --- | --- |
| Cartões por slot com crachá colorido, chips fixos, frequência grande com "00" menor | SISTEMA | reescrever `src/ui/screen_main.c` | 4-6 KB | 0 (mesmas cópias) |
| Fonte antisserrilhada de 4 bits para dígitos | SISTEMA | dígitos 0-9 . - e espaço, JetBrains Mono Bold apertada por nós, 20 px e 10 px, desenho direto com mistura fg/bg em 16 níveis | 2-3 KB | 32 B na pilha |
| Texto em minúsculas e com acento | SISTEMA | 32 minúsculas e ~24 acentuadas no 5x7 (Latin-1) | 0,4 KB | 0 |
| Nomes de canal em fonte maior | ADAPTADO | os slots de fonte da flash externa (`ui/userfont.c`) já existem; depois um formato de 4 bits | 0,5 KB | 0 |
| S-meter de 20 segmentos com pico | SISTEMA | `ui/smeter.c` dá o nível e o pico | 0,6 KB | 4 B |
| Barra de status no estilo (nome da tela, DW/TW, cadeado, VAR, indicativo no meio, BT, bateria % com cor) | SISTEMA | `ui/status.c` | 1 KB | 0 |
| Barra de dicas em toda tela | SISTEMA | a linha de baixo (`BOTTOM_Y`) vira dica; cada tela diz suas teclas | 1,5 KB (textos) | 0 |
| Toast de 3 s sobre as dicas | SISTEMA | já temos as notas na linha de baixo; só fundo TOAST e 3 s | 0,2 KB | 2 B |
| Popup do atalho (1,2 s) | SISTEMA | quadro no meio | 0,4 KB | 2 B |
| Temas Escuro, Dia, Noite vermelha, Cyber, Cor (10 cores) | SISTEMA | presets de tabela + regra do night red (contorno no lugar de preenchimento apagado, texto preto sobre vermelho) | 1,5 KB | 8 B (4 papéis novos) |
| Low Power Mode âmbar | ADAPTADO | tela âmbar, um slot, sem BT, backlight no mínimo, economia máxima; sem troca de clock do MCU | 2 KB | 2 B |
| Layout Vigia (padrão) | SISTEMA | ver mockup 5.1 | (acima) | |
| Layout Single + scope | ADAPTADO | um slot com grade de ajustes; a tira de espectro numa fase seguinte (varredura no mesmo BK4819, como o Ferrite já faz num chip só) | 3-4 KB | 60 B |
| Layout Vigia + atividade | SISTEMA | barras do último minuto, 2 bits por barra | 1,5 KB | 45 B |
| Editar no lugar (segurar A/B) | ADAPTADO | grade 3 x 3 que **casa com o teclado**: a tecla 1-9 escolhe a célula, ▲▼ mudam o valor | 3-4 KB | 4 B |
| Quick settings MENU 1-9, 0 | SISTEMA | reorganizar `SECTIONS` de `app/app.c` | 2 KB | 0 |
| Menu numerado MENU 0 g i, linha Recentes, caixa de ajuda | SISTEMA | | 3 KB | 4 B |
| Editor de valor grande com "sinal agora" | SISTEMA | para squelch e níveis | 1 KB | 0 |
| # volta ao padrão, \* desfaz por 5 s | SISTEMA | | 0,5 KB | 6 B |
| Página de Status (MENU 0 0) | SISTEMA | | 1,5 KB | 0 |
| Ajuda rápida no # | SISTEMA | `ui/screen_help.c` existe | 0,5 KB | 0 |
| Menu rápido (segurar \*) | ADAPTADO | PTT-A reverso, PTT-B noite/dia, `=` Bluetooth, LAMP lanterna, ▲▼ brilho | 1 KB | 1 B |
| Dígito segurado = atalho | SISTEMA | já existe (`key_fn`), trocar o mapa para o do Ferrite | 0,3 KB | 0 |
| Trava em três níveis (teclado, tudo menos PTT, tudo) | SISTEMA | já temos trava e LOCK PTT | 0,3 KB | 0 |
| Tela de transmissão com timer, mic, TOT | SISTEMA | | 1,5 KB | 0 |
| Tela de TX recusado com motivo e caminho | SISTEMA | os motivos já existem (`SEM TX: FORA DA FAIXA`); sem "Extend TX" | 0,8 KB | 0 |
| "SEM TX" âmbar no chip de potência | SISTEMA | o mesmo teste do PTT, só leitura | 0,2 KB | 0 |
| Partida com autoteste | ADAPTADO | nossa tela de boas-vindas mostra CALIB OK, flash, BK4819; logotipo nosso | 0,5 KB | 0 |
| Setup em páginas | APP | indicativo, tema, mostrador da bateria, layout | 0 | 0 |
| PIN, modo só canais | SISTEMA | | 1,5 KB | 2 B |
| Relógio no meio da barra | ADAPTADO | sem RTC: indicativo no lugar (regra SBAR-2 deles); hora acertada pelo celular via BLE ou pelo CT do RDS, contada pelo uptime | 0,8 KB | 4 B |

### 3.2 Rádio e varredura

| Recurso | Mini | Como | Flash | RAM |
| --- | --- | --- | --- | --- |
| Três slots A, B, C | ADAPTADO | um BK4819 revezando (ver 3.4) | 3 KB | ~150 B (precisa liberar antes) |
| Vigia com pausa (#) e pausa de 30 s depois de TX | ADAPTADO | `radio/dualwatch.c` generalizado | 1 KB | 4 B |
| Mudo e desligado por slot (\*) | SISTEMA | | 0,5 KB | 1 B |
| PTT-A no slot ativo, PTT-B no slot B | SISTEMA | hoje PTT-A é o lado A | 0,2 KB | 0 |
| Varredura de zona/faixa, retomada, pulos | já temos | SCAN MODE TIME/CARRIER/SEARCH, TEMP SKIP, FAIXA, VARRE FAIXA | | |
| Faixas predefinidas com pulos | já temos parcialmente | FAIXA; faltam pulos fixos por faixa | 1 KB | 0 |
| Checagem de prioridade | SISTEMA | | 1 KB | 2 B |
| Zonas e canais | já temos | `store/zones.c` | | |
| Distância e rumo ao canal, "Próximos" | IMPOSSÍVEL sem GPS; ADAPTADO com posição fixa digitada | pouco valor | | |
| Busca de tom | já temos | TONE SCAN | | |
| Dica de tom ("Ouvido 88.5" quando o tom cala a estação) | SISTEMA | detecção CTCSS/DCS do BK4819 com o squelch fechado pelo tom | 0,6 KB | 3 B |
| Frequencímetro | já temos | app FCOPY; restilizar | | |
| Band scope | já temos como app | SPECTRUM/WATERFALL; restilizar no estilo (barras azuis, picos vermelhos, marcador âmbar) | | |
| FM broadcast num slot | ADAPTADO | o receptor FM do MCU é separado do BK4819: dá para tocar FM e vigiar, e calar a FM quando chega chamada, como o Ferrite faz com o SI4732 | 2 KB | 10 B |
| Modo HF (SI4732, SSB com BFO) | ADAPTADO parcial | o BK4819 ouve 18-30 MHz com front-end ruim; já temos AM e USB. Sem SI4732, sem LW/MW | | |
| Squelch avançado por faixa | SISTEMA | | 1 KB | 0 |
| Battery Save em níveis | já temos | OFF, 1:1, 1:2, 1:4 | | |
| Clock dinâmico do MCU | IMPOSSÍVEL por enquanto | troca de clock do AC695N não estudada; o Bluetooth e o FM da JieLi dependem dele | | |

### 3.3 Transmissão (sempre dentro de 144-148 e 430-440 MHz)

| Recurso | Mini | Observação |
| --- | --- | --- |
| CTCSS e DCS (N e I), RX e TX separados | já temos | |
| Desvio +/- e **split** (TX numa frequência própria) | SISTEMA (split, 0,5 KB) | o guarda checa a frequência real de TX |
| Reverso, talkaround | já temos reverso; talkaround SISTEMA (0,2 KB) | |
| 1750 Hz | já temos (`=` segurado em TX) | o Ferrite usa PTT+SIDE2, que é o nosso PTT+`=` |
| VOX (nível, cauda) | já temos | `VOX` âmbar na barra é novo |
| Ganho de microfone | já temos | |
| TOT com aviso e barra | já temos o TOT; barra e aviso SISTEMA (0,3 KB) | |
| Tom de fim (beep, dois tons, chirp, Quindar) | SISTEMA (0,4 KB) | hoje ROGER liga/desliga |
| Talk permit (bipes locais ao apertar PTT) | SISTEMA (0,4 KB) | nunca vai ao ar |
| CW ID (a cada 10 min, ao soltar) | SISTEMA (0,6 KB) | `radio/morse.c` e `RADIO_CwKeyTx` existem; só dentro da faixa |
| DTMF: discador, memórias, velocidade | já temos parte (`dtmfseq.c`, PTT ID); memórias SISTEMA (1 KB, flash externa) | |
| Busy lockout, eliminação de cauda | já temos | nível e fase do subtom: SISTEMA (0,3 KB) |
| Dry TX (PA em zero) | SISTEMA (0,2 KB) | útil para testar sem RF |
| **Extend TX** | **NÃO** | regra do fork |
| Repetidora crossband | **IMPOSSÍVEL** | exige receber numa faixa enquanto transmite em outra: com um BK4819 só, é half-duplex. Um "papagaio" que grava e retransmite não cabe em 16 KB de rascunho com qualidade e transmitiria sem operador |
| APRS: beacon, mensagens, digipeater, KISS | APP (já existem `aprs`, `rns_tnc` no repositório de apps) | o digipeater e o beacon só dentro de 144-148 |

### 3.4 Como fazer três slots com um BK4819

O Ferrite reveza slots no mesmo chip com 150 ms no ativo e 70 ms em cada vigiado. Nosso `radio/dualwatch.c` faz A/B:
300 ms no ativo, 200 ms espiando, 40 ms descartados depois de cada troca (o RSSI e o squelch ainda mostram o lado
velho), 2 s de espera depois de um sinal.

Proposta para A+B+C: ciclo **A, B, A, C** com 250 ms no ativo e 120 ms em cada vigiado (40 ms de assentamento + 80 ms
olhando a portadora). Cada vigiado é olhado a cada 740 ms; um sinal ali segura o receptor até cair por 2 s, como hoje.
O áudio do ativo vem primeiro; o slot ativo nunca muda sozinho. Custo: um sinal curto num vigiado pode ser perdido;
o tom (CTCSS) leva ~200 ms para travar, por isso a espiada continua decidindo pela portadora e só depois abre pelo tom.
`TW` na barra quando são três, `DW` quando são dois. Com Battery Save ligado o ciclo fica mais lento (documentar).

### 3.5 Decodificadores, GPS e o resto

| Recurso | Mini | Observação |
| --- | --- | --- |
| GPS, posição, waypoints, hora pelo GPS | IMPOSSÍVEL | não há GPS. Posição fixa digitada e hora pelo celular (BLE) como substitutos |
| Satélites | APP (existe `sat`) | hora acertada à mão ou pelo celular |
| SSTV (recepção) | APP, incerto | precisa amostrar o áudio a ~11 kHz e desenhar 128 x 128; testar CPU |
| ACARS (131,550/131,725, AM, MSK 2400) | APP, incerto | o caminho de áudio do APRS existe (`radio/afsk.c`, `fskrx.c`) |
| POCSAG | APP (existe `pager-decoder`) | |
| DTMF decode | já temos | |
| SAME e alertas de tempo dos EUA/Canadá | IMPOSSÍVEL (não existe no Brasil) | |
| DSC marítimo (canal 70) | APP, incerto | FSK 1200 |
| Log de eventos e caixa de entrada com envelope | APP + 0,3 KB no sistema | log na flash externa, contagem na barra |
| Bluetooth com aplicativo de configuração | já temos | BLE, página web de controle remoto e ajustes |
| Terminal / CPS pelo cabo | já temos | CHIRP e o link remoto |
| Atualização pelo cabo | já temos | `tools/radio_update.py`, `uv5r_flasher.py` |

---

## 4. O que já temos e o que falta

| Área | Ferrite | Hacked Edition v0.2.2 | Diferença |
| --- | --- | --- | --- |
| Slots | A, B, C, empilhados, ativo grande | A e B em dois painéis iguais de 48 px | falta C, cartão grande/compacto |
| Frequência | dígitos 46 px antisserrilhados, "00" menor e apagado | 5x7 ampliado 2x ("146.52000" 9 caracteres) | fonte de dígitos nova |
| Chips | modo, tom, desvio, potência em posições fixas, contornados | pílulas cheias "FM" "W" "H" "+" "CT 88.5" "SQ3" | mudar para contorno e posições fixas |
| S-meter | 20 segmentos no cartão, pico âmbar, "S6" | 7 barras no painel e "S7" no topo | 20 segmentos + pico |
| Barra de status | nome da tela, DW/TW, cadeado, SCN, relógio no meio, GPS, BT, bateria % colorida | F, DW, S-meter, ícones lupa/lâmpada/aviso/cadeado, bateria | reorganizar; indicativo no meio |
| Dicas | toda tela, teclas como teclas | só notas na linha de baixo | dicas por tela |
| Toast | 3 s sobre as dicas | notas na linha de baixo | já é quase igual |
| Temas | 5 + 10 cores | 1 tema, cores trocáveis por app | presets e night red |
| Fonte | JetBrains Mono, maiúsculas e minúsculas | 5x7 só maiúsculas, sem acento | minúsculas e acentos |
| Menu | MENU 1-9 rápido, MENU 0 9 grupos, caminhos numéricos de 3-4 dígitos, Recentes | 7 seções, itens numerados em sequência (1-59) | reorganizar e numerar por caminho |
| Editor de valor | grande, régua, sinal ao vivo | valor grande amarelo embaixo | régua e sinal |
| Editar no lugar | grade com segurar ABC | não há | novo |
| Atalhos | dígito segurado, mapa fixo, popup | dígito segurado ou F+dígito, mapa do UV-K5 | trocar mapa, popup, tirar o F |
| Teclas | mapa fixo | BUTTON MAP reprogramável | decidir (seção 5.2) |
| Varredura | zonas, faixas, retomada, prioridade, 3 tipos de pulo | zonas, FAIXA, VARRE FAIXA, retomada, TEMP SKIP | prioridade |
| TX | tela própria com timer, mic, TOT, bateria sob carga | medidor de mic na linha de baixo | tela de TX |
| TX recusado | tela com motivo e caminho | texto na linha de baixo | tela |
| Status | página MENU 0 0 | INFO SISTEMA (app) | página |
| Scope | tela com marcador, gatilho, cascata | apps SPECTRUM e WATERFALL | restilizar |
| FM broadcast | num slot, cala com chamada | app RADIO FM | modo slot |
| Energia | Battery Save, Low Power âmbar, clock dinâmico | BAT SAVE, SLEEP, CHG SLEEP | tela âmbar |
| Partida | logotipo, autoteste | PU2TQF, faixas, Quinta de Beethoven e V em CW | autoteste |
| Idioma | inglês canadense | português | mantemos português |

---

## 5. Plano por fases

Ordem: primeiro o que mais muda o visual com menos risco, depois teclas e menus (mudam hábito), depois três slots
(mexe no rádio e na RAM), depois layouts e ferramentas. Cada fase cabe com folga nos 78 KB livres; a RAM é o aperto.

### 5.0 Regras de engenharia para todas as fases

- Nenhum byte de `.bss` novo sem liberar antes. Candidatos a liberar (medidos com `llvm-nm -S`):
  - `UiSide_t` mais enxuto: `tone[14]` vira código de 16 bits + tipo, `since[5]` vira segundos em 16 bits,
    `band[5]` vira índice de 8 bits, `mode[9]` vira ponteiro. Economia ~23 B por lado, x 2 lados x 2 cópias = ~92 B.
  - `s_rds_shown` (272 B) só é usado com a tela de FM: pode morar no `gScratch` enquanto ela está aberta.
- Os testes do guarda de TX (`tests/txguard_host.py`) continuam passando sem mudança em `src/radio/txlock.c` e
  `src/radio/txguard.c`.
- Cada tela nova ganha prévia em `tests/ui_preview.py` e texto conferido por `tests/hx_text_emu.mjs`.
- Nomes de menu continuam em inglês por dentro (o link e a página web acham por eles); só o desenho é traduzido
  (`ui/lang.c`). O número de caminho novo é só apresentação.
- Fontes geradas por um script nosso (`tools/mkfont4.py`) a partir do TTF da JetBrains Mono, com o OFL ao lado em
  `assets/fonts/`; o C gerado é commitado, como os ícones.

### 5.1 v0.3 "Cara nova" (visual, sem mudar teclas)

Escopo:

1. **Tokens de cor e temas.** `THEME_COUNT` de 10 para 14 (SURFACE, VIOLET, FOCUS, TOAST; registro versão 4, as
   versões 1-3 continuam lidas). Presets: Escuro (valores próximos aos do Ferrite, ajustados por nós), Dia, Noite
   vermelha, Cyber e Cor (10 tons). Night red com a regra do contorno e do texto preto sobre vermelho.
   Arquivos: `src/ui/theme.h`, `src/ui/theme.c`, `src/app/remset.c` (o link de tema), app `theme` (avisar).
2. **Fontes.** Minúsculas e acentos no 5x7 (`src/ui/font.c`, `font.h`, `src/ui/helper.c` lê Latin-1). Novo
   `src/ui/font4.c` / `font4.h`: dígitos antisserrilhados 20 px (avanço 13) e 10 px (avanço 7). Gerador
   `tools/mkfont4.py`. Licença em `docs/THIRD-PARTY.md`.
3. **Home Vigia com dois slots** (A grande, B compacto; C entra na v0.5 no espaço reservado). Cartões com borda,
   crachá, cabeçalho "VFO · 2M" ou "012 · Zona", estado à direita, frequência grande com "00" menor, chips fixos,
   S-meter de 20 segmentos com pico, "SEM TX" âmbar fora de 144-148/430-440.
   Arquivos: `src/ui/screen_main.c`, `src/ui/screen_main.h` (`UiSide_t` enxuto), `src/app/app.c` (`main_view`).
4. **S-meter**: `src/ui/smeter.c` passa a dar também o nível em segmentos (0-20) e o pico com 2 s de retenção;
   `tests/smeter_host.py`.
5. **Barra de status** no estilo: esquerda DW, cadeado, VAR, VOX; meio o indicativo; direita BT e bateria com a
   porcentagem dentro do contorno, cor pelo nível. `src/ui/status.c`, `status.h`.
6. **Barra de dicas e toast**: a linha de baixo vira dica por tela; notas viram toast de 3 s com fundo TOAST.
7. **Tela de transmissão** e **tela de TX recusado** (motivo por extenso, sem caminho de "Extend").
8. **Popup do atalho** para o dígito segurado, com o mapa do Ferrite (0 canal home, 1 espectro, 2 potência, 3
   squelch, 4 vigia, 5 tons, 6 passo, 7 desvio, 8 valor do desvio, 9 copiar). O F do # continua até a v0.4.

Custo estimado: 12-16 KB de flash; RAM líquida perto de zero (o `UiSide_t` enxuto paga os 8 B do tema e os ~10 B de
pico, toast e popup).

### 5.2 v0.4 "Menus e teclas"

1. **Quick settings** em MENU: 1 Squelch, 2 Potência, 3 Modo, 4 Tons, 5 Desvio, 6 Passo, 7 Vigia, 8 Canal, 9
   Economia, 0 Mais. Ponto âmbar quando o valor não é o padrão; ajuda numa linha.
2. **Mais (MENU 0 ou segurar MENU)** com Recentes e os nove grupos na numeração do Ferrite, para quem conhece um
   conhecer o outro: 0 1 Vigia e varredura, 0 2 Canais, 0 3 Ferramentas (0 3 1 Espectro, 0 3 2 Frequencímetro, 0 3 3
   HF em cinza "só BK4819 18-30 MHz", 0 3 4 Crossband em cinza "precisa de dois receptores", 0 3 5 Busca de tom, 0 3 6
   Satélites, 0 3 7 SSTV, 0 3 8 ACARS, 0 3 9 **Apps**), 0 4 Decodificadores, 0 5 APRS, 0 6 Hora e posição (sem GPS:
   acerto manual ou pelo celular, posição fixa, locator), 0 7 Tela, som e energia, 0 8 Transmissão (sem Extend TX:
   0 8 8 4 fica cinza com "travado no Brasil"), 0 9 Sistema (0 9 2 Bluetooth, 0 9 9 Avançado com BUTTON MAP, TX LOCK,
   REGION ocultos como hoje).
3. **Editor de valor** grande com régua e "sinal agora" para squelch; # volta ao padrão; \* desfaz por 5 s.
4. **Página de Status** (MENU 0 0): TX pronto ou por que não, região BR, vigia, varredura, economia, Bluetooth,
   bateria, trava.
5. **Mapa de teclas fixo, adaptado ao Mini:**

| Tecla do Mini | Curto | Longo | Equivale no Ferrite |
| --- | --- | --- | --- |
| MENU | quick settings / OK | Mais | MENU |
| EXIT | volta | home de qualquer lugar | BACK |
| ▲▼ | passo; em listas move; em editor muda | repete | ▲▼ e o botão |
| A/B | próximo slot | editar no lugar | ABC |
| V/M | VFO ↔ canal | lista de zonas (canal) ou de faixas (VFO) | V/M; e substitui o ◀▶ |
| `=` (lateral) | varredura | monitor enquanto segura | SIDE2 curto, SIDE1 segurado |
| `=` + ▲▼ | squelch | | SIDE1 + botão (confirmar no rádio se `=` e a matriz leem juntos) |
| PTT + `=` | 1750 Hz | | PTT + SIDE2 |
| LAMP | lanterna | | (o RT-950 não tem) |
| \* | mudo / \* \* desligado; varrendo: pula; entrada: ponto | menu rápido | \* |
| # | ajuda; pausa vigia se um vigiado recebe | trava de teclas | # |
| 0-9 | entrada | atalho com popup | 0-9 |
| PTT-A | TX no slot ativo | | PTT A |
| PTT-B | TX no slot B | | PTT B |

   Some o F (# tocado), a trava sai do \* segurado para o # segurado, a varredura sai do # segurado para o `=`. O
   BUTTON MAP fica só em 0 9 9 (avançado) para quem vem do upstream; a interface não o anuncia.
6. Arquivos: `src/app/app.c` (`SECTIONS`, `key_main`, `key_fn`, `key_menu`, `key_event`), `src/ui/screen_menu.c`,
   `src/ui/screen_help.c`, novo `src/ui/screen_status.c`, `src/ui/lang.c`, `src/app/remset.c` (ids iguais).

Custo: 8-10 KB de flash; RAM ~10 B (Recentes 4, desfazer 6).

### 5.3 v0.5 "Três slots"

1. Slot C guardado no nosso registro da flash externa (como os bytes de `gStock.ext`), cor violeta.
2. Vigia A+B / A+B+C com o ciclo A, B, A, C (seção 3.4), `TW`/`DW`, pausa no #, pausa de 30 s depois de TX.
   Arquivos: `src/radio/dualwatch.c` e `.h` (vira vigia de N slots), `src/app/app.c`.
3. Cartões compactos B e C; mudo e desligado por slot no \*; borda verde quando o vigiado recebe.
4. **Editar no lugar** (segurar A/B): grade 3 x 3 casada com o teclado.
5. Dica de tom "Ouvido 88.5" no cartão; MENU 4 oferece usar.
6. Menu rápido (segurar \*).

Custo: 6-8 KB de flash; RAM ~150 B (só depois do enxugamento da v0.3 e de mover `s_rds_shown`).

### 5.4 v0.6 "Layouts e transmissão"

Layout Único + espectro (tira de 56 barras no mesmo BK4819, parando ao sintonizar), layout Vigia + atividade, tela
âmbar de Low Power, tom de fim com variantes, talk permit, CW ID, split, checagem de prioridade, memórias DTMF, Dry TX,
FM broadcast como slot (FM do MCU tocando e calando com chamada). Restilizar os apps SPECTRUM, WATERFALL e FCOPY no
visual novo (repositório de apps). Custo: 10-14 KB de flash; RAM ~110 B.

### 5.5 v0.7 em diante (apps)

Setup em páginas, log de eventos com envelope, APRS no visual novo, testes de SSTV e ACARS, satélites com hora pelo
celular, acerto de hora pelo BLE ou pelo CT do RDS.

### 5.6 Mockups em 128 x 128

Grade comum: barra de status y 0-10 (11 px, linha LINE em y 10); conteúdo y 11-117; barra de dicas y 118-127 com
linha em y 118 e texto 5x7 em y 120. Texto 5x7 em células de 6 x 8 (21 caracteres por linha). Coordenadas em pixels,
x da esquerda, y de cima. Na figura, cada linha de texto é uma faixa de pixels e as colunas não estão em escala.

#### Mockup 1: home, layout Vigia (A ativo)

```
 y
  0 +--------------------------------------------+
  1 | DW [L] VAR      PU2TQF          BT [ 84 ]> |  status: DW x2, cadeado x16, VAR x26,
 10 +--------------------------------------------+  indicativo centrado x46-81, BT x96, bateria x104-126
 13 | +----------------------------------------+ |  cartão A: x1-126, y13-60, borda BLUE (verde se RX)
 15 | | [A] VFO · 2M                RX   S7    | |  crachá 9x9 x4,y15 cheio; texto x16,y16 SUB;
    | |                                        | |  "RX" contornado x92-107, "S7" x110,y16
 25 | |  146.520 00                            | |  dígitos 20 px x5-82,y25-44 TEXT; "00" 10 px x85-98
    | |                                        | |  alinhado pela base (y35-44), DIM
 46 | | [FM] [T 88.5] [-600K]        [BAIXA]   | |  chips y46-54: modo x4 l15, tom x21 l33,
    | |                                        | |  desvio x56 l33, potência x90 l33 (direita 122)
 56 | | ########.|..........                   | |  S-meter y56-58: 20 seg 5 px, passo 6, x4-122;
 60 | +----------------------------------------+ |  aceso GREEN, vazio LINE, pico com risca AMBER
 63 | +----------------------------------------+ |  cartão B: y63-87, borda LINE
 65 | | (B) 012 · Repetidoras       livre      | |  crachá contornado AMBER x4,y65; estado x96
 76 | | Clube Rpt              439.500         | |  nome 5x7 (ou fonte de nome) x4,y77; freq 10 px x80
 87 | +----------------------------------------+ |
 90 | +----------------------------------------+ |  cartão C: y90-114 (v0.5; na v0.3 fica vazio
 92 | | (C) VAR · Aviação           RX         | |  ou com B em tamanho grande)
103 | | 120.200 00              4 achados      | |
114 | +----------------------------------------+ |
118 +--------------------------------------------+
120 | A/B Edita   # Ajuda    V/M Faixa           |  dicas: tecla em TEXT, rótulo em SUB
127 +--------------------------------------------+
```

Cálculo da largura da frequência: 6 dígitos x 13 + ponto 4 = 82 px (x5-86 com a folga), "00" 2 x 7 = 14 px, total
~100 px de 122. No canal com nome, o nome vai no lugar dos dígitos (fonte de nome de até 14 px de altura) e a
frequência em 10 px embaixo, no y 40.

#### Mockup 2: quick settings (MENU)

```
 y
  0 +--------------------------------------------+
  1 | Rápido                           BT [ 84 ]>|  nome da tela x2
 10 +--------------------------------------------+
 12 | [A] VFO · 2M  146.520 00              FM   |  linha do slot y12-20, SUB; valores TEXT
 21 |--------------------------------------------|  linha LINE
 22 | 1 Squelch                               4  |  linhas de 9 px, y22,31,40,...,103
 31 | 2 Potência                          Baixa  |  linha selecionada: fundo BLUE, texto BLUE_FG
 40 | 3 Modo                                 FM  |
 49 | 4 Tons  .                          T 88.5  |  "." = ponto âmbar de valor fora do padrão x40
 58 | 5 Desvio .                          -600k  |
 67 | 6 Passo                           12,5k    |
 76 | 7 Vigia .                             A+B  |
 85 | 8 Canal                      Salvar canal  |
 94 | 9 Economia                            1:4  |
103 | 0 Mais                                  >  |
112 |                                            |
118 +--------------------------------------------+
120 | ▲▼ Move   MENU Abre   EXIT Volta           |
127 +--------------------------------------------+
```

A frase de ajuda do Ferrite (caixa) não cabe junto com dez linhas: vira toast de 3 s quando se para numa linha, ou
fica no editor de valor.

#### Mockup 3: editor de valor (MENU 1, MENU)

```
 y
  0 +--------------------------------------------+
  1 | Squelch                          BT [ 84 ]>|
 10 +--------------------------------------------+
 13 | +----------------------------------------+ |  caixa y13-80, borda BLUE
 15 | | 1 Squelch      padrão 4 · este VFO     | |  y15 TEXT e SUB
 26 | |             <    4    >                | |  valor em dígitos 20 px x56-68, setas x44 e x78
 49 | | = = = = = - - - - -                    | |  régua 10 traços x6-121, acesos BLUE, y49-50
 53 | | 0 1 2 3 4 5 6 7 8 9                    | |  números 5x7 y53, SUB
 63 | | Sinal agora                            | |  y63 SUB
 72 | | [##########|.........]                 | |  barra do sinal y72-76, linha azul do limiar
 80 | +----------------------------------------+ |
 84 | 2 Potência                          Baixa  |  as linhas seguintes continuam visíveis
 93 | 3 Modo                                 FM  |
102 | 4 Tons                             T 88.5  |
118 +--------------------------------------------+
120 | ▲▼ Muda   MENU Guarda   EXIT Desfaz        |
127 +--------------------------------------------+
```

#### Mockup 4: transmitindo

```
 y
  0 +--------------------------------------------+
  1 | TX                               BT [ 84 ]>|  "TX" em RED
 10 +--------------------------------------------+
 13 | +----------------------------------------+ |  cartão y13-86, borda RED
 14 | |TRANSMITINDO                      0:02  | |  faixa cheia RED y14-23, texto BLUE_FG ou branco
 26 | | [A] VFO · 2M            RX 146.520     | |  y26
 36 | |  145.920 00                            | |  dígitos 20 px y36-55 TEXT (frequência de TX)
 58 | | [FM] [T 88.5]                [BAIXA]   | |  tom em RED (o que está saindo), y58-66
 69 | | Mic ########....                       | |  12 segmentos x28-100, verde/âmbar/vermelho, y69-73
 77 | | TOT [#.........]  de 2:00              | |  barra x28-80, y77-80; "de 2:00" x84
 86 | +----------------------------------------+ |
 90 | (B) 439.500 · Clube Rpt     pausado        |  outros slots em uma linha, DIM, y90 e y100
100 | (C) 120.200 · Aviação       pausado        |
118 +--------------------------------------------+
120 | PTT Solte para parar                       |
127 +--------------------------------------------+
```

Recusado (substitui o cartão, mesmas coordenadas): faixa RED "NÃO TRANSMITE"; corpo em 5x7 com quebra de linha:
"450,000 MHz está fora das faixas de radioamador do Brasil (144-148 e 430-440 MHz)."; dicas "EXIT Fecha". Sem
caminho de liberar: não existe.

#### Mockup 5: editar no lugar (segurar A/B), grade casada com o teclado

```
 y
  0 +--------------------------------------------+
  1 | EDIT A                           BT [ 84 ]>|
 10 +--------------------------------------------+
 12 | [A] VFO · 2M  146.520 00          [EDIT]   |  dígitos 10 px; "EDIT" contornado BLUE x98-123
 24 | +------------+ +------------+ +----------+ |  células 40 x 22: x2, x44, x86; y24, 48, 72
 25 | |1 Modo      | |2 Tom RX    | |3 Tom TX  | |  rótulo SUB com o número da tecla
 34 | |  FM        | |  Off       | |  T 88.5  | |  valor TEXT; célula focada com fundo FOCUS e
 48 | +------------+ +------------+ +----------+ |  borda BLUE
 49 | |4 Desvio    | |5 Potência  | |6 Passo   | |
 58 | |  -600k     | |  Baixa     | |  12,5k   | |
 72 | +------------+ +------------+ +----------+ |
 73 | |7 Squelch   | |8 Ocupado   | |9 Reverso | |
 82 | |  4         | |  Off       | |  Off     | |
 96 | +------------+ +------------+ +----------+ |
 99 | (B) 439.500 · Clube Rpt · livre            |  y99 e y108, uma linha cada
108 | (C) 120.200 · Aviação · 4 achados          |
118 +--------------------------------------------+
120 | 1-9 Escolhe  ▲▼ Muda  EXIT Ok              |
127 +--------------------------------------------+
```

A tecla 1-9 escolhe a célula na mesma posição do teclado do rádio; ▲▼ mudam o valor na hora; \* desfaz por 5 s; EXIT,
A/B ou 8 s parado saem; PTT guarda e transmite. Num canal, uma segunda página (A/B curto dentro da edição, ou 0) traz
nome, zona, número, pular, só RX, canal home.

---

## 6. Riscos

1. **RAM.** 1.136 bytes livres. O terceiro slot e os layouts pedem ~260 B ao todo. Sem enxugar `UiSide_t` e tirar
   `s_rds_shown` do `.bss`, a v0.5 não cabe. Medir `__bss_end` a cada commit.
2. **Pilha e velocidade da tela.** O desenho antisserrilhado é por pixel (`ST7735S_PushPixel`) com mistura de cor. Com
   o SPI por DMA é rápido; no modo bit-banged (quando o DMA falha no autoteste) uma frequência grande inteira pode
   levar dezenas de ms. Medir no rádio e redesenhar só os dígitos que mudaram.
3. **Legibilidade em 1,44".** 5x7 é o mínimo; a escala do Ferrite reduzida para 128 px não comporta a caixa de
   ajuda, a terceira linha do cartão compacto nem o histograma da crossband. Cortes conscientes documentados nos
   mockups.
4. **Hábito e upstream.** Trocar o F, a trava e a varredura de tecla quebra o costume de quem usa o Open-UV5R-Mini e a
   documentação deles; os apps que leem `BUTTON MAP` ou contam com o F precisam continuar funcionando. Fusões futuras
   com o upstream ficam mais trabalhosas em `app.c` e `screen_main.c`.
5. **Registro de tema.** Passar de 10 para 14 cores muda o registro em `0xB000` e a interface `SYS_FEATURE_THEME`; o
   app `theme` e a página web precisam da versão nova, e a versão velha tem de continuar lida.
6. **Vigia com um receptor.** Com A+B+C, cada vigiado é olhado a cada ~0,75 s: transmissões curtas e o início de
   chamadas podem ser perdidos, e a economia de bateria piora. Precisa de medição no rádio (tempos acima são proposta).
7. **Combinação `=` + ▲▼.** O `=` é tecla direta e ▲▼ estão na matriz; ler as duas juntas precisa ser confirmado no
   rádio (teste de teclas). Se não funcionar, squelch fica só no MENU 1 e no atalho 3.
8. **Licença e marca.** Qualquer cópia literal (tabela de cores gerada, arquivo de fonte "Ferrite Mono Tight", textos
   do manual, capturas) contamina o repositório com PolyForm e com a marca. Regra prática: ninguém cola nada do
   `ref/ferrite`; capturas do Ferrite não entram no nosso repo; valores de cor usados como referência são ajustados
   pelos nossos testes de contraste em `ui/theme.c`.
9. **Fontes.** A JetBrains Mono é OFL: o arquivo gerado precisa levar o aviso e não pode ser vendido sozinho; nome
   da variante apertada é nosso. Acentos exigem tratar UTF-8 ou Latin-1 em `UI_PrintString` sem quebrar o texto de
   apps e nomes de canal vindos do CHIRP.
10. **Transmissão.** Nenhuma fase toca em `txlock.c`/`txguard.c`. Recursos que transmitem sozinhos (CW ID, beacon,
    tom de fim, DTMF) só por esses guardas; o "Extend TX" não entra; o chip "SEM TX" só lê o resultado do guarda.
11. **Teste.** O Ferrite tem simulador e testes de jornada por tela. Nós temos `tests/ui_preview.py` e o emulador; cada
    tela nova precisa da prévia e de conferência no rádio pelo cabo antes de ir para o README como "testado".
