---
title: Computer and CHIRP
description: Backup, CHIRP over the cable and over Bluetooth, channels page, remote control and boot image for the UV-5R Mini with the Hacked Edition.
group: Features
order: 24
---
# Computer and CHIRP

Everything goes through the **K1 cable** (USB-C only charges) or paired Bluetooth. Close one program before opening another: only one can use the port at a time.

## Backup and restore

The [browser wizard](../instalar-navegador.html#passo-backup) reads channels, VFOs, settings, DTMF and zones and saves an exact `.json` and a CHIRP `.csv`. Step 4 of the same wizard restores the `.json`, writing only the blocks that changed and verifying each one.

## CHIRP

The firmware speaks the same protocol as CHIRP's **Baofeng UV-5R Mini** driver, at 115200 baud, on any screen. Radio on, cable plugged in, CHIRP › Radio › Download from radio. Over Bluetooth, use `tools/ble_serial.py` as a bridge.

## Channels, apps and tools page

The [project's tool](../ferramenta/remote.html) (in English) has:

- **Remote:** the radio's screen on the computer, with the keys;
- **Channels:** channel and zone editor, CHIRP CSV import;
- **Apps:** install, update and remove apps and the system;
- **Tools:** settings and the boot image.

The full flasher, which builds the firmware in the browser with the features you choose, is at [ferramenta/flash.html](../ferramenta/flash.html).

## From the terminal

| Command | What for |
| --- | --- |
| `python3 tools/radiomon.py serve --port PORTA` | remote monitor (screen, status, keys) |
| `python3 tools/radio_update.py all --port PORTA --image novo.bin --from atual.bin` | update in parts |
| `python3 tools/radio_update.py shelf --port PORTA` | shelf apps to the external memory |
| `python3 tools/uv5r_flasher.py --cli ...` | full flash through update mode |

`PORTA` is your serial port (for example `COM5` or `/dev/ttyUSB0`); `novo.bin` is the new image and `atual.bin` the one currently on the radio.
