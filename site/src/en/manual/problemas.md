---
title: Troubleshooting
description: What to do when the UV-5R Mini with the Hacked Edition does not transmit, does not flash, does not power on, does not show up on the computer or Bluetooth does not connect.
group: Reference
order: 31
---
# Troubleshooting

## Transmit

| What happens | Why, and what to do |
| --- | --- |
| `NAO TRANSMITE` (does not transmit) and a sentence about the bands | the frequency (offset included) is outside the amateur bands of the region chosen (Brazil by default: 144-148 and 430-440 MHz). Check the offset in MENU 5 and the region in MENU 0 9 8 |
| `SEM TX` (no TX) on the card | same reason, shown before you press PTT |
| `SEM TX: BATERIA FRACA` | battery below 5 %: charge it |
| `SEM TX: OCUPADO` | busy channel lockout (MENU 0 8 7) is on and there is a signal |
| The repeater does not open | the tone is missing: hold 5, or hold <kbd>*</kbd> while it is talking to find the tone. Some need 1750 Hz: hold <kbd>=</kbd> while transmitting |
| It cuts off mid-sentence | time-out (MENU 0 8 1) |
| `SOBRE` (about) and 1 does not show calibration OK | do not transmit. Without calibration the radio refuses to transmit |

## Receive

| What happens | What to do |
| --- | --- |
| Only noise | squelch too low: hold 3 and raise it |
| Nothing opens | squelch too high or RX tone on (MENU 4 1) |
| S-meter stuck at S9 with no signal | the programming cable in the K1 connector can bring in noise: unplug the cable |
| Airband sounds distorted | MENU 3 on AUTO or AM, and MENU 0 9 5 (AM correction) on |
| Scan does not stop | squelch too high, or Search mode not selected |

## Keys

| What happens | What to do |
| --- | --- |
| `TRAVADO: SEGURE #` | the keys are locked: hold <kbd>#</kbd> |
| A digit became a shortcut by accident | the shortcut only kicks in after 0.7 s; type faster |
| <kbd>=</kbd> or A/B do something else | the `MAPA DE BOTÕES` (button map, MENU 0 9 1 3) has an action set |
| Where is the F key? | it does not exist in 0.4: see the "where everything went" table in [Keys](teclas.html) |

## Computer and flashing

| What happens | What to do |
| --- | --- |
| The port does not show up | the K1 cable needs its driver (CH340, CP210x or Prolific). The radio's USB-C does not work for this |
| "Failed to open port" | another program has the port: CHIRP, monitor, another tab |
| The radio does not respond to the backup | it must be powered on normally, at the main screen, not in `UPDATE...` |
| Flashing stopped midway | take the battery out and back in, power on with no keys held and flash the same file again |
| `UPDATE AVAILABLE` does not appear | the radio was in a menu: go back to the main screen |
| Boots and freezes | PTT-A and <kbd>=</kbd> at power on, and a full flash |
| Black screen and nothing responds | only the original project's recovery route, with the radio opened |

## Bluetooth

| What happens | What to do |
| --- | --- |
| Cannot find the radio | turn on MENU 0 5, `BLUETOOTH`. The FM radio turns Bluetooth off while it plays |
| Asks for a code and does not accept it | open `BT SERIAL`, press 5 and type the number shown on the radio |
| Paired with an older version | remove the radio on the computer or phone and pair again |

## Restarted on its own

The bottom line says `RESTARTED` or `CRASH` with a code. After two restarts in a row the radio boots in safe mode, with no boot screen, no FM on the VFO and no automatic Bluetooth. Write down the code and [open a report](https://github.com/fernandofatech/uv5r-mini-hacked/issues).
