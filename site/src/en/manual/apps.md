---
title: Apps
description: The UV-5R Mini Hacked Edition apps in five groups (radio, scan, listening, tools and system), what each one does and how to install others from the shelf.
group: Features
order: 21
---
# Apps

The apps live in **MENU 0 6** (`APPS`), in five groups. The tag on the right of each line says the group: `RAD` (radio), `VAR` (scan), `ESC` (listening), `FER` (tools), `SIS` (system). The listening apps also appear in **MENU 0 4** and the Bluetooth ones in **MENU 0 5**.

<div class="telas">
<figure><img class="tela" src="../img/telas/v031_apps.png" alt="App list with the group tags"><figcaption>The app list</figcaption></figure>
<figure><img class="tela" src="../img/telas/v031_titulo_espectro.png" alt="Title bar of the ESPECTRO+ app"><figcaption>Titles in Portuguese</figcaption></figure>
</div>

Inside any app, hold <kbd>LAMP</kbd> to see its keys. <kbd>EXIT</kbd> leaves. A tap on <kbd>#</kbd> is the app's <kbd>#</kbd>; holding <kbd>#</kbd> turns on the app's F.

## Radio (RAD)

| App | What it does |
| --- | --- |
| RADIO FM | FM broadcast with RDS ([details](radio-fm.html)) |
| CANAIS | channels: the channel list; MENU picks one |
| COPIA FREQ | frequency copy: reads the frequency and tone of a radio transmitting nearby and puts them on the VFO |
| MARITIMO | the marine channels, receive only |
| ZONAS | zones: picks and builds channel zones |

## Scan (VAR)

| App | What it does |
| --- | --- |
| ESPECTRO | spectrum: 64 steps around the VFO. Digits change the center, <kbd>*</kbd> <kbd>#</kbd> the step, <kbd>▲</kbd> <kbd>▼</kbd> move, <kbd>=</kbd> listens to the center, MENU goes to the peak |
| ESPECTRO+ | spectrum with more features |
| CASCATA | waterfall: the spectrum over time |
| LISTA FREQ | frequency list to scan |

## Listening (ESC)

| App | What it does |
| --- | --- |
| MEDIDOR | large signal meter: dBm, S units, peak (<kbd>#</kbd> clears), history and tick sound |
| OUVIDOS | heard: what was heard last, how long ago and for how long |
| METEOROLOGIA | the weather channels, with the strongest one highlighted |
| MORSE | reads and trains CW |
| APRS | receives packets and sends your beacon (only inside the TX bands) |
| SUB-GHZ | receives 433 MHz remote controls (receive only) |
| SAT, MPT 1327, MDC ID | satellites, trunked systems and MDC identification, when installed |

<div class="telas">
<figure><img class="tela" src="../img/telas/app_spectrum.png" alt="ESPECTRO app"><figcaption>ESPECTRO</figcaption></figure>
<figure><img class="tela" src="../img/telas/app_meter.png" alt="MEDIDOR app at -87 dBm"><figcaption>MEDIDOR</figcaption></figure>
<figure><img class="tela" src="../img/telas/app_heard.png" alt="OUVIDOS app with the list of what was heard"><figcaption>OUVIDOS</figcaption></figure>
<figure><img class="tela" src="../img/telas/app_weather.png" alt="METEOROLOGIA app"><figcaption>METEOROLOGIA</figcaption></figure>
<figure><img class="tela" src="../img/telas/app_morse.png" alt="MORSE app"><figcaption>MORSE</figcaption></figure>
<figure><img class="tela" src="../img/telas/app_channels.png" alt="CANAIS app"><figcaption>CANAIS</figcaption></figure>
</div>

## Tools (FER)

Calculator, stopwatch, metronome, ham radio reference, level, antenna and games (Snake and others). Apps without a group of their own land here.

## System (SIS)

| App | What it does |
| --- | --- |
| INFO SISTEMA | system info: battery, calibration (`CALIB OK`), memory, channels used, lock, uptime, version and build. Also from `SOBRE` (about) and <kbd>1</kbd> |
| TAREFAS | tasks: apps open in the background |
| FIND HUB | experimental, off by default |

<figure><img class="tela" src="../img/telas/app_sysinfo.png" alt="INFO SISTEMA screen" width="240"><figcaption>INFO SISTEMA</figcaption></figure>

## Installing other apps (the shelf)

Besides the ones that come with the firmware, the community of the original project maintains dozens of apps in the [UV-5R-Mini-Apps](https://github.com/MegaTheLEGEND/UV-5R-Mini-Apps) repository. They go into the radio's external memory, without reflashing the firmware:

1. Radio on, at the main screen, cable plugged in (or Bluetooth paired).
2. Open the [apps page](../ferramenta/remote.html#apps) in Chrome or Edge.
3. Connect, choose the apps and start the install.
4. Press **MENU on the radio** when it asks.

From the terminal, `tools/radio_update.py shelf` does the same. Every app goes through the same transmit lock: none of them can transmit outside the amateur bands of the region chosen, and no app can change the region.

## Startup app

**MENU 0 9 3** picks an app to be the radio's start screen (for example, `MEDIDOR` for fox hunting).
