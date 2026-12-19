---
title: Updates
description: How to update the UV-5R Mini Hacked Edition in parts, over the cable or Bluetooth, and why the radio asks for the physical MENU key.
group: Features
order: 25
---
# Updates

## First install

The first time is always through **update mode** (PTT-A and <kbd>=</kbd> at power on). See [Install](../instalar.html).

## After that: in parts

With the Hacked Edition already on the radio, a new version goes in **in parts**: only the pieces that changed are sent, compressed, and the radio assembles the new system, checks it byte by byte and only then switches. If power is lost midway, it continues at the next power on.

1. Radio on, at the **main screen** (not in a menu), battery at **20 % or more**.
2. Open the [apps and system page](../ferramenta/remote.html#apps), connect over the cable or Bluetooth and start the update. Or `tools/radio_update.py all`.
3. The radio shows `UPDATE AVAILABLE` with what changed.
4. **Press MENU on the radio itself.** Keys sent over the cable or Bluetooth do not count: this is on purpose, so that no program writes anything without the radio in your hand.
5. The radio restarts on the new version.

The question goes away after 2 minutes if nobody answers. The radio does not transmit during the update. The app shelf asks for a second MENU right after the system.

## What is kept

Channels, settings, zones, theme, radio name, `MAPA DE BOTÕES` (button map) and the calibration stay as they were.

## If it goes wrong

`UPDATE FAILED`, or a system that boots and freezes: hold PTT-A and <kbd>=</kbd> at power on and do a full flash. Update mode is never overwritten by an update in parts.
