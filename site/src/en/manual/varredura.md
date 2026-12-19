---
title: Scan
description: VFO and channel scanning, band selection (airband, 2 m, marine, 70 cm and others), scanning inside a band, skips and zones on the UV-5R Mini Hacked Edition.
group: Everyday use
order: 13
---
# Scan

## Start and stop

Tap <kbd>=</kbd>. The top bar gets the magnifier and the card says `VARRENDO` (scanning). Tap <kbd>=</kbd> again to stop where it is, or <kbd>EXIT</kbd> to stop and return to where it started. Also at **MENU 0 1 2**.

- **On the VFO** the radio steps through the scan band one step at a time.
- **In channel mode** it goes through the channels marked for scanning (**MENU 0 1 7** marks or unmarks the current channel) and, if a zone is selected, only through that zone's channels.

<div class="telas">
<figure><img class="tela" src="../img/telas/v04_dicas_varrendo.png" alt="Scan in progress on the VFO"><figcaption>Scanning on the VFO</figcaption></figure>
<figure><img class="tela" src="../img/telas/v03_varredura.png" alt="Channel scan stopped on a named channel"><figcaption>Channel scan</figcaption></figure>
</div>

## While scanning

| Key | Does |
| --- | --- |
| <kbd>▲</kbd> <kbd>▼</kbd> | continue and choose the direction |
| <kbd>0</kbd> | skips what is playing now |
| <kbd>1</kbd> | clears all skips |
| <kbd>=</kbd> | stops here |
| <kbd>EXIT</kbd> | stops and returns to the start |

## When to stop and when to resume

**MENU 0 1 3** (`MODO DE VARREDURA`, scan mode):

| Mode | Behavior |
| --- | --- |
| Time | stops on a signal and resumes after 5 s, signal or not |
| Carrier | stops on a signal and resumes 2 s after it drops |
| Search | stops on the first signal and stays |

**MENU 0 1 6** (`TEMPO DE PULO`, skip time) sets how long what you skipped with <kbd>0</kbd> stays out: until the radio is turned off, or 5, 10 or 15 minutes.

## Bands

**MENU 0 1 4** (`FAIXA`, band) moves the VFO to the start of a band with the right mode and step already set. The table lists the bands heard in Brazil:

| Band | From | To | Mode | Transmits? |
| --- | --- | --- | --- | --- |
| PX (CB) | 26.965 | 27.405 | AM | no |
| 10 m | 28.000 | 29.700 | USB | no (the radio does not transmit on HF) |
| 6 m | 50 | 54 | FM | no |
| FM broadcast | 76 | 108 | wide FM | no |
| Air navigation | 108 | 117.975 | AM | no |
| VHF airband | 118 | 136.975 | AM | no |
| Weather satellites | 137 | 138 | FM | no |
| 2 m satellites | 145.8 | 146 | narrow FM | **yes** |
| 2 m | 144 | 148 | narrow FM | **yes** |
| Marine | 156 | 162.025 | FM | no |
| NOAA | 162.400 | 162.550 | FM | no |
| VHF services | 148 | 174 | narrow FM | no |
| Military airband | 225 | 399.975 | AM | no |
| Radiosondes | 400 | 406 | FM | no |
| 70 cm satellites | 435 | 438 | narrow FM | **yes** |
| 70 cm | 430 | 440 | narrow FM | **yes** |
| PMR446 | 446.000 | 446.200 | narrow FM | no |
| FRS/GMRS | 462.550 | 467.725 | narrow FM | no |
| UHF services | 406 | 470 | narrow FM | no |
| 23 cm | 1240 | 1300 | FM | no (strong signals only) |

Values in MHz. The band the VFO is in appears on the card (`2M`, `70CM`, `AER`, `MAR`, `WX`, `PMR`...).

## Scanning only inside the band

With **MENU 0 1 5** (`VARRE FAIXA`, scan band) on, a VFO scan stays inside the band where it started. Example: go to 118 MHz with `FAIXA` › VHF airband, turn on `VARRE FAIXA` and tap <kbd>=</kbd>: the radio only goes through the airband.

## Tone search

To find the CTCSS or DCS tone a station uses: on the VFO, hold <kbd>*</kbd> while it transmits (or MENU 4 3). **MENU 4 4** decides whether the tone found goes to RX, TX or both.

## Tips

- Squelch set too high makes the scan skip over weak signals; too low makes it stop on noise. Start at 3.
- To listen to both sides without scanning, use [dual watch](escuta-dupla.html).
- The `ESPECTRO` (spectrum) app (hold <kbd>1</kbd>) shows the activity around the frequency all at once.
