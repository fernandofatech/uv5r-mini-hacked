---
title: What is new in 0.5
description: What Hacked Edition 0.5 for the UV-5R Mini adds: slot C and triple watch, priority channel, scan by list, mini spectrum, battery, CW ID, TAREFAS and language.
group: Everyday use
order: 16
---
# What is new in 0.5 <span class="selo teste">0.5</span>

> [!AVISO]
> 0.5 was tested on the computer and in the emulator, **not on a radio yet**. If you want what already passed on a radio, stay on 0.3.1. You can try everything in the [simulator](../simulador.html).

Everything 0.5 adds, with its menu path. The transmit lock, the channels and the settings on your radio do not change; a radio coming from 0.4 starts with the defaults, which behave as 0.4 did.

## Slot C and triple watch {#vigia}

**MENU 7 is VIGIA (watch).** Slot C is a third VFO or channel just for listening. On triple watch the radio looks at **A, B, A, C** (250 ms on the active slot, 120 ms on each other one). Keys and PTT act on A and B.

- **MENU 7 5** `C = ATIVO`: copies the active slot into C.
- **MENU 7 6** `TROCA C`: swaps C with the active slot. This is how C is edited or used to transmit.
- A slot can be **muted** (watched: a signal only shows as `C: SINAL`, without stopping there) or turned off.
- Holding <kbd>4</kbd> still turns the watch on and off.

<div class="telas"><figure><img class="tela" src="../img/telas/v05_vigia.png" alt="VIGIA menu with the three slots" width="240"><figcaption>MENU 7: VIGIA</figcaption></figure><figure><img class="tela" src="../img/telas/v05_principal_3_lados.png" alt="Main screen with slots A, B and C" width="240"><figcaption>Three slots on screen</figcaption></figure></div>

## Priority channel {#prioritario}

**MENU 7 7**: <kbd>MENU</kbd> there stores the current channel as priority; ◀ ▶ pick another. While watching or scanning the radio checks that channel every **2, 3, 5, 10 or 15 s** (**MENU 7 8**) and stays there while there is a signal. Any key or PTT ends it.

## Scan by list and hits {#lista}

**MENU 0 1 9** picks what the scan goes through: only the slot's **zone**, only the channels **marked for scan**, or **all**. While scanning, the other card shows the last four stops (`ACHADOS 2`, hits): frequency or channel, and how many times it stopped there.

<div class="telas"><figure><img class="tela" src="../img/telas/v05_varredura_achados.png" alt="Scan with the hits list" width="240"><figcaption>ACHADOS (hits)</figcaption></figure></div>

## Mini spectrum {#espectro}

**MENU 0 7 1 7** (LAYOUT): 30 bars around the frequency in place of the other card. It only shows with no dual or triple watch, no scan and nothing being received.

<div class="telas"><figure><img class="tela" src="../img/telas/v05_espectro_mini.png" alt="Mini spectrum on the main screen" width="240"><figcaption>Mini spectrum</figcaption></figure></div>

## Battery and low power screen {#bateria}

The battery percentage no longer jumps: it only moves after the reading stays 2 points away for **10 s** (30 s to go up, 10 s on the charger).

**MENU 0 7 1 8** turns on the **low power screen**: an amber frame and the main screen redrawn twice a second at most. It turns on by itself under **20 %** battery.

<div class="telas"><figure><img class="tela" src="../img/telas/v05_tela_eco.png" alt="Low power screen with amber frame" width="240"><figcaption>Low power screen</figcaption></figure></div>

## CW ID {#cw-id}

**MENU 0 8 9**: your call sign in Morse, at 20 words per minute, after you release PTT, every **5 to 30 min**.

- It comes **empty**: with an empty call sign **nothing is sent**.
- It only goes out **inside 144-148 and 430-440 MHz**, through the same path and the same transmit lock as PTT.

<div class="telas"><figure><img class="tela" src="../img/telas/v05_cw_id.png" alt="CW ID page with an empty call sign" width="240"><figcaption>MENU 0 8 9</figcaption></figure><figure><img class="tela" src="../img/telas/v05_cw_id_intervalo.png" alt="CW ID interval" width="240"><figcaption>Interval</figcaption></figure></div>

## TAREFAS (tasks): CPU and ESPERA {#tarefas}

**MENU 0 9 4**: the tasks screen showed the CPU at 99 % because it counted the time spent waiting for the radio circuits. Now there are two numbers: `CPU x%` (real work) and `ESPERA y%` (waits). App names follow the chosen language.

<div class="telas"><figure><img class="tela" src="../img/telas/v05_tarefas_execucao.png" alt="TAREFAS screen with CPU and ESPERA" width="240"><figcaption>TAREFAS</figcaption></figure></div>

## Language {#idioma}

**MENU 0 9 7** (IDIOMA / LANGUAGE): **Portuguese** (the default, also for a radio that is updated), **English** or **Spanish**. It changes menus, help, hints, messages, the reasons PTT did not transmit, quick settings, the MAIS groups and app names. The font gained Ñ, ¡ and ¿.

<div class="telas"><figure><img class="tela" src="../img/telas/v05_menu_english.png" alt="Menu in English" width="240"><figcaption>English</figcaption></figure><figure><img class="tela" src="../img/telas/v05_idioma_espanol.png" alt="Language page in Spanish" width="240"><figcaption>Español</figcaption></figure></div>

## Path table {#caminhos}

| Path | What it is |
| --- | --- |
| MENU 7 | VIGIA: one slot, two on screen, dual watch, triple watch |
| MENU 7 5 | C = ATIVO (C = active) |
| MENU 7 6 | TROCA C (swap C) |
| MENU 7 7 | priority channel |
| MENU 7 8 | priority interval (2 to 15 s) |
| MENU 0 1 9 | scan list: zone, marked, all |
| MENU 0 7 1 7 | LAYOUT: mini spectrum |
| MENU 0 7 1 8 | low power screen |
| MENU 0 8 9 | CW ID: call sign and interval |
| MENU 0 9 4 | TAREFAS (tasks) |
| MENU 0 9 7 | language |
