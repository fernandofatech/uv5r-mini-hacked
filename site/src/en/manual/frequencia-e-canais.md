---
title: Frequency and channels
description: How to enter frequencies, switch between VFO and channel, and save, name and delete channels on the UV-5R Mini Hacked Edition.
group: Everyday use
order: 11
---
# Frequency and channels

## VFO and channel

Each side is either on the **VFO** (free frequency) or on a **channel** (memory). <kbd>V/M</kbd> switches. The radio holds up to **999 channels**, the same ones CHIRP reads and writes.

## Entering a frequency

On the VFO, type six digits: MHz and then kHz. `146520` goes to 146.520 MHz, `439500` to 439.500 MHz.

For more or fewer digits, use <kbd>*</kbd> as the decimal point after one to four MHz digits and confirm with <kbd>MENU</kbd>: `1296*5` and MENU goes to 1296.500 MHz.

<figure><img class="tela" src="../img/telas/v04_dicas_digitando.png" alt="Frequency being typed, 145.5 with dashes" width="240"><figcaption>Typing: the missing digits show as dashes</figcaption></figure>

<kbd>EXIT</kbd> clears what was typed. <kbd>▲</kbd> <kbd>▼</kbd> move by the selected step (hold <kbd>6</kbd> to change the step, or MENU 6).

**Receive range:** 18 to 660 MHz and 840 to 1300 MHz, what the BK4819 chip covers. Above 660 MHz only strong signals are heard. Frequencies from 1000 MHz up cannot be saved to a channel.

## Choosing a channel

In channel mode, type the number with three digits (`012`) or use <kbd>▲</kbd> <kbd>▼</kbd>, which skip empty channels.

## Saving the VFO to a channel

1. Set up the VFO the way you want: frequency, tones, offset, power, bandwidth.
2. Hold <kbd>V/M</kbd> (or MENU 8, `SALVAR CANAL`, save channel).
3. Pick the number with <kbd>▲</kbd> <kbd>▼</kbd> or by typing it. The screen says `NOVO` (new) for an empty channel and `USADO` (used) for one that will be overwritten.
4. <kbd>MENU</kbd> saves.

## Naming

**MENU 0 2 4** (`NOME`, name) on the channel. Type as on an old cell phone (see [Keys](teclas.html#digitando-texto)) and <kbd>MENU</kbd> saves.

To have the screen show the name, number or frequency for each side: **MENU 0 2 8** (`MOSTRAR A COMO`, show A as) and **MENU 0 2 9** (`MOSTRAR B COMO`, show B as).

## Copying a channel to the VFO

Hold <kbd>V/M</kbd> while on a channel (or MENU 0 3 6). The VFO gets the channel's frequency and tones, and you can change things freely without touching the memory.

## Deleting

**MENU 0 2 6** (`APAGAR`, delete) deletes the channel you are on, after you confirm with <kbd>MENU</kbd>.

## Zones

Channels can be grouped into up to 24 zones, set up on the computer (CHIRP or the [tool's channels page](../ferramenta/remote.html)). **MENU 0 1 8** (`ZONA`, zone) picks the zone in use; the channel screen shows the zone next to the number.

## Organizing on the computer

Building the channel list on the computer is much faster. See [Computer and CHIRP](computador.html).
