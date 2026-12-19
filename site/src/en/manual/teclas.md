---
title: Keys
description: Full key map of version 0.4 of the UV-5R Mini Hacked Edition: tap, hold, digit shortcuts, scanning, apps and where each function of the old F key went.
group: Everyday use
order: 10
---
# Keys

0.4 no longer has an F key. What it did became a held digit, a held key, the <kbd>=</kbd> key or a menu line. The layout is inspired by Ferrite's, rewritten for this radio.

## Main screen

| Key | Tap | Hold |
| --- | --- | --- |
| <kbd>MENU</kbd> | quick settings for the active side (MENU 1 to 9) | `MAIS` (more), the full menu (same as MENU 0) |
| <kbd>A/B</kbd> | switches the active side | quick settings (like MENU) |
| <kbd>V/M</kbd> | VFO or channel | on a channel: copies the channel to the VFO. On the VFO: `SALVAR CANAL` (save channel) |
| <kbd>=</kbd> | starts or stops scanning | monitor while held |
| <kbd>#</kbd> | key help | locks or unlocks the keys (1 s) |
| <kbd>*</kbd> | bandwidth (wide or narrow) | tone search (VFO only) |
| <kbd>LAMP</kbd> | flashlight | help |
| <kbd>0</kbd> to <kbd>9</kbd> | enter a frequency or channel number | shortcut (0.7 s), table below |
| <kbd>▲</kbd> <kbd>▼</kbd> | frequency or channel | |
| <kbd>EXIT</kbd> | clears what was typed | |

## Held digits

A box in the middle of the screen shows the new value, for example `Segure 2 · Potência · Alta` (Hold 2, Power, High).

| Digit | Does |
| --- | --- |
| <kbd>1</kbd> | opens `ESPECTRO` (spectrum) |
| <kbd>2</kbd> | high or low power |
| <kbd>3</kbd> | squelch (opens the item already in edit mode; <kbd>▲</kbd> <kbd>▼</kbd> change it) |
| <kbd>4</kbd> | dual watch |
| <kbd>5</kbd> | `TONS` page (RX, TX, tone search) |
| <kbd>6</kbd> | next step size |
| <kbd>7</kbd> | VOX on or off |
| <kbd>8</kbd> | reverse (swaps the repeater's RX and TX) |
| <kbd>9</kbd> | monitor |
| <kbd>0</kbd> | FM radio |

<div class="telas">
<figure><img class="tela" src="../img/telas/v04_atalho_2_potencia.png" alt="Hold 2 box, high power"><figcaption>Hold 2: power</figcaption></figure>
<figure><img class="tela" src="../img/telas/v04_atalho_4_escuta.png" alt="Hold 4 box, dual watch on"><figcaption>Hold 4: dual watch</figcaption></figure>
<figure><img class="tela" src="../img/telas/v04_atalho_6_passo.png" alt="Hold 6 box, 12.5 kHz step"><figcaption>Hold 6: step</figcaption></figure>
<figure><img class="tela" src="../img/telas/v04_atalho_7_vox.png" alt="Hold 7 box, VOX on"><figcaption>Hold 7: VOX</figcaption></figure>
<figure><img class="tela" src="../img/telas/v04_atalho_8_reverso.png" alt="Hold 8 box, reverse on"><figcaption>Hold 8: reverse</figcaption></figure>
<figure><img class="tela" src="../img/telas/v04_atalho_9_monitor.png" alt="Hold 9 box, monitor on"><figcaption>Hold 9: monitor</figcaption></figure>
</div>

A digit only becomes a shortcut after 0.7 s. If you type a number slowly, the other digits are still entered normally. With something already typed, holding a digit just enters the digit.

## While scanning

| Key | Does |
| --- | --- |
| <kbd>▲</kbd> <kbd>▼</kbd> | continue in that direction (and change direction) |
| <kbd>0</kbd> | skips the frequency or channel where it stopped |
| <kbd>1</kbd> | clears the skips |
| <kbd>=</kbd> | stops scanning where it is |
| <kbd>EXIT</kbd> | stops and returns to where it started |

## Locked keys

Hold <kbd>#</kbd> for 1 second. The top bar shows the padlock and the hint bar says `# Segure p/ destravar` (hold # to unlock). PTT still works, unless `TRAVA DE PTT` (PTT lock, MENU 0 9 1 2) is on. Auto lock is at MENU 0 9 1 1.

<figure><img class="tela" src="../img/telas/v04_dicas_travado.png" alt="Main screen with the keys locked" width="240"><figcaption>Keys locked</figcaption></figure>

## In the menu

<kbd>MENU</kbd> opens `AJUSTES` (settings) for the active side. A digit picks and opens the line, <kbd>▲</kbd> <kbd>▼</kbd> move, <kbd>MENU</kbd> opens or saves, <kbd>EXIT</kbd> goes back one level. Details in [Menu](menu.html).

## Inside an app

Same as 0.3.1: a tap on <kbd>#</kbd> is the app's <kbd>#</kbd> (for example, clear on the calculator). Holding <kbd>#</kbd> toggles the app's F, and F+<kbd>▲</kbd> / F+<kbd>▼</kbd> send <kbd>#</kbd> and <kbd>*</kbd>. Inside an app the key lock is a held <kbd>*</kbd>. With the keys locked, a held <kbd>#</kbd> unlocks on any screen. Hold <kbd>LAMP</kbd> to see the app's keys.

<figure><img class="tela" src="../img/telas/v04_ajuda_app.png" alt="Key help inside the CALCULADORA app" width="240"><figcaption>Help inside an app</figcaption></figure>

## Typing text

Channel names and other text fields use the keypad like an old cell phone:

| Key | In a text field |
| --- | --- |
| <kbd>2</kbd> to <kbd>9</kbd> | letters (2 = A B C 2, 7 = P Q R S 7, 9 = W X Y Z 9). Press again within 1 s for the next one |
| <kbd>0</kbd> | space, then 0 |
| <kbd>1</kbd> | symbols `. - / , ? ! ' + # * ( )`, then 1 |
| <kbd>#</kbd> | switches between letters and numbers (`ABC` or `123`) |
| <kbd>*</kbd> | deletes the last character |
| <kbd>▲</kbd> <kbd>▼</kbd> | change the last character |
| <kbd>MENU</kbd> | done (saves) |
| <kbd>EXIT</kbd> | cancels |

## The MAPA DE BOTÕES (button map)

In **MENU 0 9 1 3** you choose what <kbd>=</kbd> does (tap, double tap and hold), the flashlight key, and held <kbd>A/B</kbd>, <kbd>V/M</kbd> and <kbd>MENU</kbd>. When an action is set there, it replaces what the tables above say. With nothing set, the line shows `PADRAO` (default).

## Where everything went (for 0.3.1 users)

| Up to 0.3.1 | In 0.4 |
| --- | --- |
| <kbd>#</kbd> (F) | no longer exists outside apps; a tapped <kbd>#</kbd> opens the help |
| F 1 / hold 1: step | hold 6, or MENU 6 |
| F 2 / hold 2: side A/B | A/B, or MENU 0 2 2 |
| F 3 / hold 3: VFO/channel | V/M, or MENU 0 2 1 |
| F 4 / hold 4: frequency copy | MENU 0 3 2 |
| F 5 / hold 5: spectrum | hold 1, or MENU 0 3 1 |
| F 6 / hold 6: power | hold 2, or MENU 2 |
| F 7: VOX | hold 7, or MENU 0 8 2 1 |
| F 8 / hold 8: dual watch | hold 4, or MENU 7 |
| F 9 / hold 9: monitor | hold 9, held <kbd>=</kbd>, or MENU 0 3 7 |
| F 0 / hold 0: FM radio | hold 0, or MENU 0 3 3 |
| F <kbd>*</kbd>: tone search | hold <kbd>*</kbd>, or MENU 4 3 |
| F A/B: reverse | hold 8, or MENU 5 4 |
| F V/M: channel to VFO | hold V/M, or MENU 0 3 6 |
| F ▲ ▼: squelch | hold 3, or MENU 1 |
| hold <kbd>#</kbd>: scan | <kbd>=</kbd>, or MENU 0 1 2 |
| hold <kbd>*</kbd>: key lock | hold <kbd>#</kbd> (in an app, hold <kbd>*</kbd>) |
| MENU and the item's two digits | MENU and the fixed path, one digit per level |
| message `TRAVADO: SEGURE *` | `TRAVADO: SEGURE #` (locked: hold #) |

## From the computer

The remote monitor over the cable uses the same key names as before (`!0` to `!9`, `!*`, `!#`, `!MENU`, `!UP`, `!DOWN`, `!EXIT`, `!VM`, `!AB`, `!LAMP`, `!EQ`), with the effect shown in the tables above. The monitor has no PTT.
