---
title: Transmit
description: The UV-5R Mini Hacked Edition transmit lock (144-148 and 430-440 MHz), repeaters and auto offset, tones, power, VOX, time-out and the transmit screen.
group: Everyday use
order: 14
---
# Transmit

## The lock

The radio only transmits on the amateur bands of the region chosen. From the factory the region is Brazil: **144 to 148 MHz** and **430 to 440 MHz**. The lock checks the frequency the transmission actually goes out on: with the repeater offset, with reverse, with a separate TX frequency on the channel. It also applies to CW, tones, DTMF, APRS and any app.

Outside Brazil? The lock is the same everywhere: you are responsible for following your own country's rules and your license privileges.

Outside these bands the PTT is refused and the screen explains why while PTT is held and for 3 s more:

<div class="telas">
<figure><img class="tela" src="../img/telas/v03_recusado.png" alt="450.000 MHz is outside the Brazilian amateur bands"><figcaption>Out of band</figcaption></figure>
<figure><img class="tela" src="../img/telas/v03_recusado_bateria.png" alt="Battery below 5 percent, charge the radio to transmit"><figcaption>Battery below 5 %</figcaption></figure>
<figure><img class="tela" src="../img/telas/v03_recusado_tot.png" alt="Maximum transmit time reached"><figcaption>Time-out</figcaption></figure>
</div>

Other reasons for refusal: busy channel with busy channel lockout on (`SEM TX: OCUPADO`, no TX: busy), an update in progress, a frequency without power calibration, and channels marked receive only.

> [!NOTA]
> To transmit on amateur bands in Brazil you need the operator certificate and the callsign issued by Anatel. Use your callsign in your contacts.

### Amateur region {#regiao}

Since 0.6, **MENU 0 9 8 (`REGIAO`, region)** picks which table of amateur bands the lock uses. The lock stays: the radio still transmits only inside amateur bands, only the table changes. Receive stays open in all of them.

| Region | Transmits on |
| --- | --- |
| `BRASIL` (factory default) | 144-148 and 430-440 MHz |
| `R1 EUROPA/AFRICA` (Region 1, Europe/Africa) | 144-146 and 430-440 MHz |
| `R2 AMERICAS` (Region 2, the Americas) | 144-148 and 420-450 MHz |
| `R3 ASIA/OCEANIA` (Region 3, Asia/Oceania) | 144-148 and 430-440 MHz |

To change it: **MENU 0 9 8**, <kbd>▲</kbd>/<kbd>▼</kbd> to the region and **MENU**. The radio shows `OPERE SO DENTRO DA SUA LICENCA` (operate only within your licence; in English screens `OPERATE ONLY WITHIN YOUR LICENCE`): **MENU** again confirms, **EXIT** gives up and keeps the old region. The region is saved and also applies to CW, tones, APRS and any app.

50-54 MHz and 222-225 MHz are amateur bands in some places too, but this radio has no transmit path there, so no region enables them. No region, menu or password enables transmitting outside amateur bands.

**Everyone operates within their own licence.** The region only says which amateur bands the radio accepts; your licence decides what you may use.

## The transmit screen

<div class="telas">
<figure><img class="tela" src="../img/telas/v03_tx.png" alt="TRANSMITINDO screen with time, microphone and TOT"><figcaption>Transmitting</figcaption></figure>
<figure><img class="tela" src="../img/telas/v03_tx_tot.png" alt="Transmitting with the last seconds of the TOT in red"><figcaption>Last seconds in red</figcaption></figure>
<figure><img class="tela" src="../img/telas/v03_tx_1750.png" alt="Transmitting the 1750 Hz tone"><figcaption>1750 Hz tone</figcaption></figure>
</div>

It shows how long you have been on the air, the mic level (**MENU 0 8 6** turns the meter on or off) and the time-out bar (`de 2:00`, of 2:00). With PTT held, hold <kbd>=</kbd> to send the 1750 Hz tone that opens some repeaters.

## Repeaters {#repetidoras}

**DESVIO AUTO** (auto offset, **MENU 5 3**) suggests the offset for the Brazilian band plan when you type a frequency on the VFO:

| Repeater output | Suggested offset |
| --- | --- |
| 146.000 to 146.995 MHz | -600 kHz |
| 147.000 to 147.400 MHz | +600 kHz |
| 438 to 440 MHz | -5 MHz |
| others | simplex |

It is only a suggestion: the lock checks the frequency again on PTT. Brazilian repeaters do not use a single tone, so the radio does not set a tone on its own. Use tone search (hold <kbd>*</kbd>) while the repeater is talking.

Manual settings in **MENU 5**: 1 direction (+, - or none), 2 offset, 3 auto offset, 4 reverse. **Hold 8** for reverse: listen to the repeater input, useful to know whether the other station is within direct range.

## Tones

**Hold 5** or **MENU 4**: receive tone (the squelch only opens with it), transmit tone, tone search and where to store the tone found. Both accept CTCSS (50 tones) and DCS (normal and inverted).

## Power

**Hold 2** toggles high and low (**MENU 2**). The values come from your radio's factory calibration.

## VOX

**Hold 7** turns it on and off. Level and delay at **MENU 0 8 2 2** and **0 8 2 3**. Not yet tested on a radio.

## Time-out

**MENU 0 8 1**: after this time the transmission stops on its own. In the last seconds the bar turns red and the red LED blinks.

## Roger, PTT ID and tail

**MENU 0 8 4** turns on the end-of-transmission beep. **MENU 0 8 5 1** sends your DTMF code at the start, at the end or both. **MENU 0 8 8** sets the squelch tail elimination.
