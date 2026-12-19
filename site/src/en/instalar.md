---
title: Install
description: How to flash the Hacked Edition onto the Baofeng UV-5R Mini with the K1 cable, step by step, with a backup first and the way back to stock firmware.
nav: instalar
banner: mini
kicker: Installation
---
# Install

> [!PERIGO]
> Flashing firmware can leave the radio not working. You do it at your own risk. Read the whole page before you start, make the backup and have the battery charged.

There are two ways. Both use the **two-pin K1 cable** (the same one as the regular Baofeng UV-5R). The Mini's USB-C port **only charges the battery**: it cannot be used for flashing.

| Way | For whom | Status |
| --- | --- | --- |
| [From the browser](instalar-navegador.html) | anyone who wants everything guided, without installing anything | <span class="selo beta">beta</span> works in Chrome or Edge on a computer |
| [From the computer, with Python](#pelo-computador-com-python) | anyone already comfortable with a terminal | the way used in the on-radio tests |

The firmware only transmits on 144-148 and 430-440 MHz. Outside Brazil? The lock is the same everywhere: you are responsible for following your own country's rules and your license privileges.

## Which radio do you have {#qual-e-o-seu-radio}

The firmware is made for the UV-5R Mini that shows **Hardware:V1.7** in MENU › Radio Info (on the stock firmware). There are two types with this hardware, and the file for one must **never** go on the other.

1. Turn the radio off.
2. Hold the **8** key and power on. The type shows for about one second.
3. Write down what appears and the stock firmware version (MENU › Radio Info, Firmware line).

| The radio shows | Stock firmware | Type to choose | Status |
| --- | --- | --- | --- |
| 5RMINI NRFB | V0.05 | NRFB V0.05 | the type the Hacked Edition was tested on |
| 5RMINI NRFB | V0.04 | NRFB V0.04 | works in the original project; not tested here |
| 5RMINI NRF | V0.27 | NRF V0.27 | the original project's main type; not tested here |

> [!AVISO]
> An NRFB V0.05 radio that receives the V0.04 file erases its own firmware and will not power on again. Check twice.

Radios with Hardware V1.0 have their own path in the original project and are not covered here.

## Before flashing

1. **Charge the battery.** Below 20% the radio refuses partial updates, and an interrupted flash is a hassle.
2. **Back up your channels and settings.** The easiest way is the [browser wizard](instalar-navegador.html#passo-backup), which reads everything over the cable and saves it on your computer. CHIRP (Baofeng UV-5R Mini driver) also works: save the `.img` file.
3. **Know where the calibration lives.** The radio's calibration (factory power and squelch) is in the external memory, in an area flashing does not touch. Even so, the only copy of it is the one on your radio. If you want a full copy of the memory, you have to open the radio and follow the original project's [rescue route](https://github.com/MegaTheLEGEND/Open-UV5R-Mini/blob/main/docs/DUMP.md).
4. **Close CHIRP** and any other program that uses the cable's port.

## Update mode

This is the mode in which the radio accepts new firmware. It exists in the stock firmware and is still there in the Hacked Edition.

1. Turn the radio off and plug the K1 cable in firmly.
2. Hold **PTT-A** (the upper PTT) and the **=** key (the small side key).
3. Power on and release the keys when `UPDATE...` appears.

Do not touch the radio or the cable until it restarts by itself.

## From the browser

The [install wizard](instalar-navegador.html) does, in order: a mandatory backup, choosing the radio type, downloading the firmware from this site, building the file with your stock firmware, and flashing over the cable. Nothing is sent to any server: everything runs in your browser.

## From the computer, with Python {#pelo-computador-com-python}

You need Python 3, the repository and three files:

- the Hacked Edition firmware (`uv5r-mini-hacked-edition-v0.4.1-nrfb.bin`), from [version 0.4.1](https://github.com/fernandofatech/uv5r-mini-hacked/releases/tag/hx-v0.4.1);
- the stock firmware for your type (`stock-nrfb-v0.05-hw1.7.ufw` for the NRFB V0.05), from the [public folder pointed to by the original project](https://github.com/MegaTheLEGEND/Open-UV5R-Mini#which-radio);
- MM9PDY's back-to-stock patch, from the [to-stock](https://github.com/pskillen/mm9pdy-firmware/tree/main/releases/baofeng-uv5rmini/to-stock) folder.

The last two contain Baofeng code, so they are not in this repository. The flasher checks each one by SHA-256.

Put the two outside files in `firmware/` and our `.bin` in the repository folder. Example for the NRFB V0.05:

```sh
git clone https://github.com/fernandofatech/uv5r-mini-hacked
cd uv5r-mini-hacked
pip3 install pyserial
# 1. o firmware de fábrica com o carregador do MM9PDY
python3 tools/ufwpatch.py apply firmware/uv5rmini-fw-to-stock-nrfb-v0.05-hw1.7-1.1.2.patch.json \
    firmware/stock-nrfb-v0.05-hw1.7.ufw -o base-nrfb05.ufw
# 2. o nosso firmware dentro dele, e a conferência
python3 tools/mkufw.py --base base-nrfb05.ufw --app uv5r-mini-hacked-edition-v0.4.1-nrfb.bin -o hacked-nrfb05.ufw
python3 tools/ufwcheck.py hacked-nrfb05.ufw --app uv5r-mini-hacked-edition-v0.4.1-nrfb.bin
# 3. a gravação (o programa pede o modo de atualização)
python3 -u tools/uv5r_flasher.py --cli --radio nrfb05 --loader-baud 9600 --port /dev/cu.usbserial-XXXX \
    --stock firmware/stock-nrfb-v0.05-hw1.7.ufw --firmware hacked-nrfb05.ufw
```

In the code above, step 1 applies MM9PDY's loader to the stock firmware, step 2 puts our firmware inside it and checks the result, and step 3 flashes it (the program asks for update mode).

Replace `/dev/cu.usbserial-XXXX` with your cable's port (on Windows, something like `COM5`). Put the radio in update mode when the program asks.

If flashing stops halfway: leave the cable in, take the battery out and put it back, power on **without holding any key** (the screen stays dark, the loader is waiting) and run the same command again. It picks up where it stopped.

## After flashing

1. The radio restarts and shows the Hacked Edition splash screen.
2. Open **MENU 0 9 6** (`SOBRE`, About) and press **1**: the calibration line must say `OK`. **Do not transmit** if it does not.
3. Check your channels. If something is missing, restore from the backup (step 4 of the wizard).
4. Read the [key map](manual/teclas.html): 0.4 no longer has the F key.

## Updating later

With the Hacked Edition already on the radio, later versions go in **in parts, without update mode**: only what changed is sent, over the cable or Bluetooth, through the [apps and system page](ferramenta/remote.html#apps) or with `tools/radio_update.py`.

> [!NOTA]
> Nothing is written until you press the radio's **physical MENU key** on the `UPDATE AVAILABLE` screen. Keys sent over the cable or Bluetooth do not count. The battery must be at 20% or more, and the radio does not transmit during the update.

## Back to stock firmware

Same cable, same update mode, and instead of our file you flash the stock firmware with the loader from MM9PDY's patch. The browser wizard has this step ready ([step 4](instalar-navegador.html#passo-voltar)). With Python:

```sh
python3 tools/uv5r_flasher.py --cli --radio nrfb05 --port /dev/cu.usbserial-XXXX \
    --stock firmware/stock-nrfb-v0.05-hw1.7.ufw \
    --firmware firmware/uv5rmini-fw-to-stock-nrfb-v0.05-hw1.7-1.1.2.patch.json
```

Channels, settings and calibration stay as they are.

## Downloads

The current version is **[0.4.1](https://github.com/fernandofatech/uv5r-mini-hacked/releases/tag/hx-v0.4.1)**; earlier ones are on the [releases page](https://github.com/fernandofatech/uv5r-mini-hacked/releases). Each one has:

| File | What it is |
| --- | --- |
| `uv5r-mini-hacked-edition-v0.4.1-nrfb.bin` | the Hacked Edition firmware for NRFB radios (V0.04 and V0.05), with only our code and JieLi's Apache-2.0 libraries |
| `LICENSE.jieli` | the license for JieLi's libraries |
| `SHA256SUMS` | SHA-256 sums to check the files (`shasum -a 256 -c SHA256SUMS`) |

NRF V0.27 radios do not have a ready-made file yet: use the [tool's full flasher](ferramenta/flash.html), which compiles in the browser.

The `.ufw` file, which is what goes to the radio through update mode, is built on the spot, on your computer, by combining the `.bin` with **your** stock firmware and MM9PDY's loader. It is not published because it contains Baofeng code. The browser wizard and `tools/mkufw.py` do this build by themselves.

## Installation problems

| What happened | What to do |
| --- | --- |
| "Failed to open port" or port busy | close CHIRP, serial monitors and other tabs with the flasher page |
| The radio does not enter `UPDATE...` | turn it off, hold PTT-A and <kbd>=</kbd> before powering on, and only release once the word is on screen |
| It stopped halfway | battery out and back in, power on with no keys and flash the same file again |
| It powers on and freezes right after | hold PTT-A and <kbd>=</kbd> while powering on: update mode comes before the rest of the firmware |
| It does not power on and PTT-A plus <kbd>=</kbd> show nothing | only the original project's rescue route, with the radio opened |

More cases in the [manual, under Problems](manual/problemas.html).
