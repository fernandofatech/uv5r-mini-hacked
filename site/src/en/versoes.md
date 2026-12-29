---
title: Versions
description: Version history of the UV-5R Mini Hacked Edition, from 0.1 to 0.7, with what changed and what was tested on a real radio.
nav: versoes
banner: duo
kicker: History
layout: timeline
---
# Versions

The files for each version are on the [GitHub releases page](https://github.com/fernandofatech/uv5r-mini-hacked/releases). All of them transmit only on amateur bands. Up to 0.5 the region was fixed to Brazil (144-148 and 430-440 MHz); since 0.6 you can pick the amateur region, with Brazil as the default. Everyone operates within their own licence.

| Version | Date | Name | Tested on a radio? |
| --- | --- | --- | --- |
| [0.7](#v0-7) | 29/12/2026 | New FM radio and base 1.0.28 | <span class="selo ok">tested on a radio</span> |
| [0.6.1](#v0-6-1) | 21/12/2026 | Fixes for 0.6 | <span class="selo ok">tested on a radio</span> |
| [0.6](#v0-6) | 20/12/2026 | Amateur region | <span class="selo ok">tested on a radio (within 0.6.1)</span> |
| [0.5](#v0-5) | 19/12/2026 | Three slots and three languages | <span class="selo ok">tested on a radio</span> |
| [0.4.1](#v0-4-1) | 19/12/2026 | Neutral firmware | <span class="selo ok">tested on a radio (as part of 0.5)</span> |
| [0.4](#v0-4) | 19/12/2026 | New keys | <span class="selo ok">tested on a radio (as part of 0.5)</span> |
| [0.3.1](#v0-3-1) | 19/12/2026 | 0.3 fixes | <span class="selo ok">yes</span> |
| [0.3](#v0-3) | 19/12/2026 | New look | <span class="selo ok">yes</span> |
| [0.2.2](#v0-2-2) | 19/12/2026 | Texts | <span class="selo ok">tested on a radio (as part of 0.5)</span> |
| [0.2.1](#v0-2-1) | 19/12/2026 | 0.2 fixes | <span class="selo ok">yes, screen by screen</span> |
| [0.2](#v0-2) | 18/12/2026 | Portuguese | <span class="selo ok">yes</span> |
| [0.1](#v0-1) | 18/12/2026 | Safe base | <span class="selo ok">yes</span> |

All on-radio tests were done on a single UV-5R Mini NRFB V0.05, Hardware 1.7.

## 0.7: new FM radio and base 1.0.28 {#v0-7}

Tested **on a real radio** on 29/12/2026, over the cable and without transmitting. It joins everything [Open-UV5R-Mini](https://github.com/MegaTheLEGEND/Open-UV5R-Mini) brought up to 1.0.28 and keeps what is ours: the screen, the menu, the three languages and the transmit lock, which did not change at all.

- **FM radio with 9 presets** and a new screen: <kbd>MENU</kbd> opens the presets, <kbd>=</kbd> saves, <kbd>0</kbd> twice deletes and <kbd>V/M</kbd> goes to the next one. Less hiss on weak stations and no pops with dual watch on.
- **Scan limits:** SCAN FROM and SCAN TO, at the end of MENU 0 1.
- **8.33 kHz step** for the airband, and a channel can be typed by its name, like 127.105.
- **Screen light** also for 30 s, 1, 2 and 5 minutes. With the screen dark, the first key only lights it.
- **Safe mode:** switch on holding <kbd>EXIT</kbd> to start with no receive and no transmit, if something keeps the radio from starting.
- **Battery:** uses less when idle, and the percentage follows a lithium battery curve.
- **TONE SCAN** can go on a button, in BUTTONS.

Fixed:

- A false DTMF digit when the squelch opened.
- Settings are recovered after a power cut in the middle of a save.
- VOX cut the roger beep and the PTT ID.
- A newly installed app could be missing after a restart, and updating an app now keeps its data.
- The scan count was one too many.

What was checked on the radio:

The install over the cable, the version in ABOUT, the menus (SCAN FROM and SCAN TO included), opening the FM radio and its 9 presets, the Brazil lock, the calibration and the 972 channels, the same as before.

Not checked on the radio yet: the FM sound, VOX and safe mode. If the update question does not show on the screen, switch the radio off and on and try again. The battery percentage may read lower than in the previous version: the calculation changed, the battery is the same.

Channels and settings survive the update.

File: `uv5r-mini-hacked-edition-v0.7-nrfb.bin` (NRFB radios V0.04 and V0.05), in [release hx-v0.7](https://github.com/fernandofatech/uv5r-mini-hacked/releases/tag/hx-v0.7).

## 0.6.1: fixes for 0.6 {#v0-6-1}

Tested **on a real radio** on 21/12/2026, over the cable and without transmitting. It fixes the two details found when 0.6 was tested on the radio:

- The help on the main screen no longer cuts "ESCUTA DUPLA/TRIPLA" in Portuguese and Spanish.
- The THEME list (MENU 0 7 1 3) now wraps around at both ends.

What was checked on the radio:

- Region and TX lock at the edges: BRASIL allows 144-148 and 430-440 MHz and refuses 148.025, 429.975, 440.025 and 445; R2 allows 420-450; R1 stops above 146. The licence warning shows in all three languages and the region stays the same after the radio is turned off.
- Main screen, VFO, channel, slots A and B, triple watch and S-meter.
- Every menu item and the 27 apps.
- Help, scan in VFO and in channel mode, the three languages and the five themes.
- Patch update from 0.5 to 0.6 and from 0.6 to 0.6.1.

Channels and settings survive the update.

File: `uv5r-mini-hacked-edition-v0.6.1-nrfb.bin` (NRFB radios V0.04 and V0.05), in [release hx-v0.6.1](https://github.com/fernandofatech/uv5r-mini-hacked/releases/tag/hx-v0.6.1).

## 0.6: amateur region {#v0-6}

Tested on the computer, in the emulator and **on a real radio**. The radio test found two details, fixed in [0.6.1](#v0-6-1). Channels and settings survive the update; a radio coming from 0.5 stays on Brazil.

- **REGION** (MENU 0 9 8): `BRASIL` (default, 144-148 and 430-440 MHz), `R1 EUROPA/AFRICA` (144-146 and 430-440), `R2 AMERICAS` (144-148 and 420-450), `R3 ASIA/OCEANIA` (144-148 and 430-440).
- The lock stays: TX is still only on amateur bands, only the table changes. Receive stays open.
- Changing it asks to confirm: `OPERE SO DENTRO DA SUA LICENCA` (operate only within your licence); MENU confirms, EXIT gives up. Neither apps nor the PC link can change the region.
- The PTT refusal text now speaks of "the region chosen".
- Tests: the lock in every region (inside accepted, outside refused, edges and a sweep from 18 to 1300 MHz) and the region menu in the emulator.

All explained in [What is new in 0.6](manual/novidades-0-6.html) and in [Transmitting](manual/transmitir.html#regiao).

File: `uv5r-mini-hacked-edition-v0.6.0-nrfb.bin` (NRFB radios V0.04 and V0.05), in [release hx-v0.6.0](https://github.com/fernandofatech/uv5r-mini-hacked/releases/tag/hx-v0.6.0).

## 0.5: three slots and three languages {#v0-5}

Tested on the computer, in the emulator and **on a real radio**. The transmit lock, the updater's physical MENU confirmation and the channels and settings on the radio do not change; a radio coming from 0.4 starts with the defaults, which behave as 0.4 did.

- **Slot C and triple watch** (MENU 7): the radio looks at A, B, A, C. `C = ATIVO` (MENU 7 5) and `TROCA C` (MENU 7 6).
- **Priority channel** (MENU 7 7, interval 2 to 15 s in MENU 7 8).
- **Scan by list** (MENU 0 1 9) and the last hits on screen (`ACHADOS`).
- **Mini spectrum** (MENU 0 7 1 7) and **low power screen** (MENU 0 7 1 8, automatic under 20 %); the battery percentage no longer jumps.
- **CW ID** (MENU 0 8 9): empty by default, nothing is sent; only inside 144-148 and 430-440 MHz.
- **TAREFAS** (tasks) splits `CPU` from `ESPERA` (waits).
- **Portuguese, English and Spanish** (MENU 0 9 7). Portuguese stays the default.

All explained in [What is new in 0.5](manual/novidades-0-5.html); try it in the [simulator](simulador.html).

File: `uv5r-mini-hacked-edition-v0.5.0-nrfb.bin` (NRFB V0.04 and V0.05 radios), in [release hx-v0.5.0](https://github.com/fernandofatech/uv5r-mini-hacked/releases/tag/hx-v0.5.0).

## 0.4.1: neutral firmware {#v0-4-1}

The image is the same for everyone: nothing inside it belongs to any station.

- **Splash screen:** large `HACKED` with `HX EDITION`, the bands and the version. Give the radio a name in **MENU 0 9 2** (your callsign, for example) and it shows up large in its place.
- **Top bar:** the name you gave it, or `HACKED` while the radio still has the name it made up the first time.
- **`SOBRE` (About):** `HACKED EDITION` and the author credit on their own lines.
- No callsign, location, channel list or repeaters ship with the firmware. Channels and settings remain your radio's own.

File: `uv5r-mini-hacked-edition-v0.4.1-nrfb.bin` (NRFB V0.04 and V0.05 radios).

## 0.4: new keys {#v0-4}

Changes the keys and the menu. The lock and the settings layout are the same: channels, settings and `MAPA DE BOTÕES` (button map) survive the update.

- **No F key.** Held digits: 1 spectrum, 2 power, 3 squelch, 4 dual watch, 5 tones, 6 step, 7 VOX, 8 reverse, 9 monitor, 0 FM radio. Holding <kbd>*</kbd> is tone search, holding <kbd>V/M</kbd> copies the channel to the VFO (in VFO: save channel), holding <kbd>A/B</kbd> opens the quick settings.
- **MENU is the quick settings** for the active side, one digit each. **MENU 0 is `MAIS` (More)**, the whole menu in nine groups, with fixed paths.
- <kbd>=</kbd> scans (held: monitor), holding <kbd>#</kbd> locks the keys, tapping <kbd>#</kbd> is help.
- Nothing changes inside an app.
- Tests on the computer check that no key does two things on the same screen, that everything the F key did is still reachable, and that every item of the old menu is in the new one.

## 0.3.1: fixes from the 0.3 test {#v0-3-1}

- Bluetooth stays the way you left it: an app that turns the link on uses it for itself and turns it off after 5 minutes idle.
- <kbd>#</kbd> reaches the apps (calculator, amateur radio reference and others); held, it is F.
- `SALVO` (Saved) only appears when something was actually saved.
- Help with `SETAS MAIS EXIT VOLTA` (arrows more, EXIT back) and lines that do not wrap.
- App names and titles in Portuguese, and groups revised.
- Battery percentage inside the battery icon on every screen.

Tested on the radio: the whole menu, 26 apps, scanning and S-meter.

## 0.3: new look {#v0-3}

Visuals only; no new keys.

- Card-style main screen, frequency in clean 20-pixel digits, chips for mode, tone, offset and power in fixed places, `SEM TX` (no TX) in amber outside the bands.
- 20-segment S-meter with peak marker.
- Top bar with the radio's name and a colored battery; hint bar at the bottom.
- Transmit screen (time, microphone, TOT) and refusals explained in full.
- Shortcut box with the new value.
- Lowercase letters and accents in the font; "HX Digitos" digits made from JetBrains Mono.
- Themes: Dark, Day, Night, Cyber and ten shades of one color.

The card layout is inspired by Ferrite (ferritefw.dev); none of its code or artwork is used.

## 0.2.2: texts {#v0-2-2}

Text fixes found by going screen by screen on 0.2.1: titles that touched the text on the right, the version visible in `SOBRE` (About), menu values, help that fits the screen, messages that do not cover others.

## 0.2.1: 0.2 fixes {#v0-2-1}

- Stable S-meter: shows the side that is actually receiving, holds for 1.5 s and stays blank during dual watch or scanning with no signal.
- `INFO SISTEMA` (System info) readable and in Portuguese.
- The rest of the screens in Portuguese.
- Shelf apps to external memory over the cable.

## 0.2: Portuguese {#v0-2}

- Screens, menus, help and refusals in Portuguese.
- Darker look, readable in the sun, blue accent.
- S-meter and battery percentage in the top bar.
- The band for each side on the main screen (2M, 70CM, AER, MAR, WX, PMR...).
- Splash screen with Beethoven's Fifth and a V in CW.
- **`DESVIO AUTO`** (auto offset) for Brazilian repeaters.
- **`FAIXA`** (band) and **`VARRE FAIXA`** (band scan) in scanning.
- Apps by group.

## 0.1: safe base {#v0-1}

- Transmit only on 144-148 and 430-440 MHz: region fixed to Brazil, no unlocked mode and no local services.
- No commercial FM transmitter.
- Apps go through the same lock, checked against the real output frequency.
- Tests on the computer that check all of this.

Base: Open UV-5R Mini 1.0.26.
