---
title: FAQ
description: Common questions about the UV-5R Mini Hacked Edition: license, transmitting, warranty, other models, CHIRP and how to help.
group: Reference
order: 32
---
# FAQ

The radio's menus are in Portuguese for now. A language setting (Portuguese, English, Spanish) is coming in v0.5. This manual gives the English meaning of the screen text in parentheses.

## Can transmit be unlocked on other bands?

No. The lock is part of the firmware and there is no menu, password or trick to turn it off. It is a safety choice: this firmware is for radio amateurs in Brazil. Outside Brazil? The lock is the same everywhere: you are responsible for following your own country's rules and your license privileges.

## Do I need a license?

To listen, no. To transmit on 144-148 and 430-440 MHz in Brazil you need the amateur station operator certificate and the callsign issued by Anatel.

## Does it work on the regular UV-5R, the UV-K5 or the UV-5R Mini with Hardware V1.0?

No. It is only for the **UV-5R Mini with Hardware V1.7** (types NRF and NRFB). The hardware inside the others is different.

## Will I void the warranty?

Probably. Changing the firmware is at your own risk.

## Will I lose my channels?

No: flashing does not touch the channel memory. Make a backup anyway.

## Can I go back to the factory firmware?

Yes, over the same cable, with the factory firmware and MM9PDY's loader. See [Install](../instalar.html#voltar-ao-firmware-de-fabrica).

## Does CHIRP still work?

Yes, with the Baofeng UV-5R Mini driver, over the cable or over Bluetooth.

## Is 0.4 safe?

The new keys passed every test on the computer but have not been used on a radio yet. The transmit lock is the same as in 0.3.1, which was tested. If you prefer the tested path, stay on 0.3.1 for now.

## Is it free? Can I sell it?

It is free. The original project's license (MIT with Commons Clause) does not allow selling the firmware or a product whose value comes from it, and it asks for credit to Open UV-5R Mini.

## How can I help?

Test it and tell what happened in a [report on GitHub](https://github.com/fernandofatech/uv5r-mini-hacked/issues): model, type (NRF or NRFB), version and the steps. See [Credits](../creditos.html).
