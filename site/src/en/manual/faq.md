---
title: FAQ
description: Common questions about the UV-5R Mini Hacked Edition: license, transmitting, warranty, other models, CHIRP and how to help.
group: Reference
order: 32
---
# FAQ

Since v0.5 the radio's screens can be shown in Portuguese (the default), English or Spanish: MENU 0 9 7. This manual gives the English meaning of the screen text in parentheses.

## Can transmit be unlocked on other bands?

No. The lock is part of the firmware and there is no menu, password or trick to turn it off. Since 0.6 you can pick the **amateur region** (MENU 0 9 8: Brazil, the default, or Region 1, 2 or 3), but every region transmits only on amateur bands; only the table changes. See [the region](transmitir.html#regiao). Everyone operates within their own licence.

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

## Has 0.6 been tested on a radio? {#v06-segura}

Yes. 0.6 and 0.6.1 were tested on a real radio on 21/12/2026: the lock of every region at its edges, the licence warning, the main screen, the whole menu, the apps, scanning, the languages, the themes and the patch update. 0.6.1 fixes the two details that test found. See the [test status](../status.html).

## How do I change the screen language? {#idioma}

**MENU 0 9 7** (IDIOMA / LANGUAGE): Portuguese, English or Spanish. Portuguese is the default, also for a radio that is updated.

## Can CW ID transmit when I do not want it to? {#cw-id}

No. It comes with an empty call sign, and while it is empty nothing is sent. With a call sign set (**MENU 0 8 9**), it only goes out after you release PTT, at the chosen interval and only inside 144-148 and 430-440 MHz.
