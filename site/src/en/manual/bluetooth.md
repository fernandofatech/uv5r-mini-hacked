---
title: Bluetooth
description: Bluetooth Low Energy on the UV-5R Mini Hacked Edition: device search, beacon, serial link, cable-free CHIRP, pairing with a code and remote control.
group: Features
order: 23
---
# Bluetooth

The UV-5R Mini has Bluetooth Low Energy (BLE). Everything is in **MENU 0 5** (`BLUETOOTH`).

| Item | What it does |
| --- | --- |
| BLUETOOTH | turns on or off the link that stays available for paired devices |
| BUSCA BLE | BLE search: lists the BLE devices around, strongest first. MENU shows details, 1 toggles active and passive scanning, 0 clears |
| BT BEACON | the radio becomes a beacon: 1 name, 2 iBeacon, 3 Eddystone URL. MENU turns it on and off, <kbd>▲</kbd> <kbd>▼</kbd> change the interval |
| BT SERIAL | a terminal on the BLE serial link. MENU types a line |
| BT CHIRP | CHIRP without a cable, through `tools/ble_serial.py` on the computer |
| INFO BT | Bluetooth status |
| FIND HUB | experimental, off by default |

## Pairing

1. Open **BT SERIAL** or **BT CHIRP** and press <kbd>5</kbd>: pairing mode stays open for 60 s (`PAIRING ON 59S`).
2. On the computer or phone, look for the radio and ask to pair.
3. The radio shows `KEY 123456` (your number). Type that number on the other device.
4. Done: `PAIRED, ENCRYPTED`. From then on it reconnects on its own, even after being turned off.

By default only paired devices can use the serial link, install apps or program over Bluetooth. To forget a device, remove the radio from that device's list.

## The persistent link

With **BLUETOOTH** on, a paired device can find the radio at any time, with no name on the air and an address that changes every 15 minutes. When powered on, the radio accepts pairing with the code on the main screen for 2 minutes. It turns itself off while the FM radio is playing.

An app that turns Bluetooth on for itself (such as `REPETIDORAS`, repeaters) does not change this setting: it turns the link off after 5 minutes idle.

## What you can do over Bluetooth

- control the radio from the [remote page](../ferramenta/remote.html#remote) (see the screen and press keys);
- install and update apps and the system (with the confirmation on the radio's MENU);
- program channels with CHIRP through `tools/ble_serial.py`.

Tested on a radio with a Windows computer. Not yet tested with a phone.
