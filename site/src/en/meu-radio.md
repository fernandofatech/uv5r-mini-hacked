---
title: Which radio do I have?
description: How to tell whether your UV-5R Mini is an NRF or an NRFB, which stock firmware it has and which install path fits it.
nav: ferramentas
head: <script type="module" src="js/meu-radio.js"></script>
banner: mini
kicker: Before flashing
---
# Which radio do I have?

The UV-5R Mini comes in more than one type inside, with the same look outside. The file for one type must **never** go into the other. It takes a minute to find out.

## Step by step {#passo-a-passo}

1. Switch the radio off.
2. Hold key **8** and switch it on. For about a second the screen shows **5RMINI NRF** or **5RMINI NRFB**.
3. Switch it on again normally and open MENU › Radio Info (on the stock firmware): note the **Hardware** line (it must be **V1.7**) and the **Firmware** line (for example V0.05).

<figure class="figura"><svg viewBox="0 0 520 300" role="img" aria-label="Illustration: the Mini screen shows 5RMINI NRFB while key 8 is held."><rect x="150" y="20" width="220" height="270" rx="26" fill="#1c2430" stroke="#3a4656" stroke-width="3"/><rect x="180" y="50" width="160" height="110" rx="8" fill="#0b1118" stroke="#4b5a6c"/><text x="260" y="95" text-anchor="middle" font-family="monospace" font-size="18" fill="#7fd1ff">5RMINI</text><text x="260" y="125" text-anchor="middle" font-family="monospace" font-size="18" fill="#7fd1ff">NRFB</text><g fill="#2b3644" stroke="#4b5a6c"><rect x="180" y="175" width="34" height="26" rx="6"/><rect x="222" y="175" width="34" height="26" rx="6"/><rect x="264" y="175" width="34" height="26" rx="6"/><rect x="306" y="175" width="34" height="26" rx="6"/><rect x="180" y="210" width="34" height="26" rx="6"/><rect x="222" y="210" width="34" height="26" rx="6"/><rect x="264" y="210" width="34" height="26" rx="6"/><rect x="306" y="210" width="34" height="26" rx="6"/><rect x="180" y="245" width="34" height="26" rx="6"/><rect x="264" y="245" width="34" height="26" rx="6"/><rect x="306" y="245" width="34" height="26" rx="6"/></g><rect x="222" y="245" width="34" height="26" rx="6" fill="#2b9bff" stroke="#7fd1ff"/><text x="239" y="263" text-anchor="middle" font-family="sans-serif" font-size="14" fill="#fff">8</text><text x="410" y="258" font-family="sans-serif" font-size="14" fill="#9fb0c2">hold 8 at power-on</text><path d="M404 254h-130" stroke="#9fb0c2" stroke-dasharray="4 4"/></svg><figcaption>Illustration, not a photo. The screen shows the type for a second.</figcaption></figure>

## What each result means {#resultados}

| The screen shows | Stock firmware | What to do |
| --- | --- | --- |
| 5RMINI NRFB, Hardware V1.7 | V0.05 | [installer](instalar-navegador.html) or [Python](instalar.html#pelo-computador-com-python) with type **NRFB V0.05** (the type tested on a radio) |
| 5RMINI NRFB, Hardware V1.7 | V0.04 | the same, with type **NRFB V0.04** (supported in this release; not tested on a radio here) |
| 5RMINI NRF, Hardware V1.7 | V0.27 | the [full tool](ferramenta/) of the original project, which covers NRF V0.27; not tested here |
| Hardware V1.0 or anything else | | not covered here: see the original project |

> [!PERIGO]
> An NRFB V0.05 that gets the V0.04 file erases its own firmware and will not power on again. Check twice.

## Decision helper {#decidir}

<form class="decide" id="decide"><fieldset><legend>What did the screen show while holding 8?</legend><label><input type="radio" name="tipo" value="nrfb"> 5RMINI NRFB</label><label><input type="radio" name="tipo" value="nrf"> 5RMINI NRF</label><label><input type="radio" name="tipo" value="outro"> Something else or nothing</label></fieldset><fieldset><legend>Which stock firmware?</legend><label><input type="radio" name="fw" value="v05"> V0.05</label><label><input type="radio" name="fw" value="v04"> V0.04</label><label><input type="radio" name="fw" value="v27"> V0.27</label><label><input type="radio" name="fw" value="outro"> Other</label></fieldset><output id="decide-r" aria-live="polite"></output><div hidden id="decide-respostas"><div data-r="nrfb|v05" hidden>Use type <strong>NRFB V0.05</strong> in the <a href="instalar-navegador.html">installer</a>. It is the type the Hacked Edition was tested on with a real radio.</div><div data-r="nrfb|v04" hidden>Use type <strong>NRFB V0.04</strong> in the <a href="instalar-navegador.html">installer</a>. It works in this release but was not tested on a radio here.</div><div data-r="nrf|v27" hidden>Use the <a href="ferramenta/">full tool</a>, which covers <strong>NRF V0.27</strong>. Not tested on a radio here.</div><div data-r="*" hidden>Stop here: this combination is not covered. Check again (Hardware must be V1.7) or see the original project before flashing anything.</div></div></form>
