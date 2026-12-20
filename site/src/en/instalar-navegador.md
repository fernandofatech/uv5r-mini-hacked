---
title: Install from the browser
description: Step-by-step wizard to back up, install the Hacked Edition, update, and go back to the UV-5R Mini stock firmware right in the browser, over the K1 cable.
nav: instalar
head: <script type="module" src="js/instalar-mini.js"></script>
banner: mini
kicker: Browser wizard
---
# Install from the browser <span class="selo beta">beta</span>

This wizard does everything in your browser, over the K1 cable, without installing any program. Nothing is sent to a server: the stock firmware is downloaded straight from the public folder where it already lives, combined with our firmware on your computer and flashed over the cable.

> [!AVISO]
> **Beta.** The code that talks to the radio is the same as the original project's flasher, already used on real radios, but this wizard has not been tested end to end yet. On the **NRFB V0.05**, a browser flasher has already left a radio with a black screen ([issue 51 of the original project](https://github.com/MegaTheLEGEND/Open-UV5R-Mini/issues/51)); that is why it uses the slowest speed (9600) with the loader here. If you prefer the most tested path, use [Python](instalar.html#pelo-computador-com-python).

<div id="sem-serial" class="aviso perigo" hidden><p class="aviso-tit">This browser cannot talk to the cable</p><p>Use <strong>Chrome</strong> or <strong>Edge</strong> on a computer (Windows, macOS or Linux). Phones and Firefox do not have Web Serial.</p></div>

<div id="suporte" class="suporte" hidden></div>

<ul class="precisa" aria-label="You will need">
<li><svg class="ic" viewBox="0 0 24 24" aria-hidden="true" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><rect x="5" y="8" width="14" height="14" rx="2"/><path d="M9 8V2M9 13h6M9 17h6"/></svg><span>UV-5R Mini with <strong>Hardware V1.7</strong></span></li>
<li><svg class="ic" viewBox="0 0 24 24" aria-hidden="true" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M12 2v14M8 6l4-4 4 4M7 12v2a2 2 0 0 0 2 2h6a2 2 0 0 0 2-2v-2"/><circle cx="12" cy="19" r="2.5"/></svg><span><strong>K1 cable</strong> (USB-C only charges)</span></li>
<li><svg class="ic" viewBox="0 0 24 24" aria-hidden="true" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><rect x="2" y="7" width="18" height="10" rx="2"/><path d="M22 11v2M6 10v4M10 10v4"/></svg><span>Charged battery</span></li>
<li><svg class="ic" viewBox="0 0 24 24" aria-hidden="true" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="10"/><path d="M12 6v6l4 2"/></svg><span>About 15 minutes, CHIRP closed</span></li>
</ul>

<ol class="passos">
<li class="passo" id="passo-backup" data-estado="aberto">
<h2>Back up channels and settings</h2>
<p>Power the radio on normally (without holding any key), on the main screen, with the cable plugged in. The wizard reads the channel memory, the VFOs, the settings, DTMF and zones, the same way CHIRP does, and saves two files on your computer: <code>.json</code> (exact copy, used for restoring) and <code>.csv</code> (spreadsheet in CHIRP format).</p>
<div class="linha"><button class="botao principal" id="b-ler">Read the radio and save the backup</button><span class="msg" id="m-ler"></span></div>
<progress id="p-ler" value="0" max="1" hidden></progress>
<p><strong>Confirm the backup:</strong> choose here the <code>.json</code> file you just saved. Step 2 only opens when the file matches what was read from the radio.</p>
<div class="linha"><input type="file" id="f-confere" accept=".json,application/json"><span class="msg" id="m-confere"></span></div>
<details><summary>Could not read from the browser?</summary>
<p>Make the backup with CHIRP (Radio › Download from radio, model Baofeng UV-5R Mini) and save the <code>.img</code> file. Then choose that file here:</p>
<div class="linha"><input type="file" id="f-chirp" accept=".img"><span class="msg" id="m-chirp"></span></div>
</details>
<p class="pequeno">The radio's calibration is in a memory area that neither reading nor flashing over the cable touches. It stays on the radio.</p>
</li>

<li class="passo" id="passo-instalar" data-estado="bloqueado">
<h2>Install the Hacked Edition</h2>
<fieldset id="fs-instalar" disabled style="border:0;padding:0;margin:0">
<p><label>Radio type (hold 8 while powering on to see it):
<select id="s-tipo">
<option value="">Choose</option>
<option value="nrfb05">5RMINI NRFB, stock firmware V0.05 (tested)</option>
<option value="nrfb">5RMINI NRFB, stock firmware V0.04</option>
<option value="nrf">5RMINI NRF, stock firmware V0.27</option>
</select></label></p>
<p><label>Version: <select id="s-versao"><option value="">Loading the list...</option></select></label></p>
<div class="linha"><button class="botao" id="b-preparar">Download and build the file</button><span class="msg" id="m-preparar"></span></div>
<progress id="p-preparar" value="0" max="1" hidden></progress>
<details><summary>Stock firmware download failed?</summary>
<p>Download the file for your type yourself (for example <code>stock-nrfb-v0.05-hw1.7.ufw</code>) from the <a href="https://github.com/MegaTheLEGEND/Open-UV5R-Mini#which-radio" rel="noopener" target="_blank">folder pointed to by the original project</a> and choose it here. It is checked by SHA-256 the same way.</p>
<input type="file" id="f-stock" accept=".ufw">
</details>
<ul id="l-checks" class="pequeno"></ul>
<label class="marca-check"><input type="checkbox" id="c-risco"> <span>I understand that flashing firmware can leave the radio not working, that I do it at my own risk, and that this firmware only transmits on amateur bands (from the factory, Brazil's: 144-148 and 430-440 MHz), within my licence.</span></label>
<p class="pequeno">Outside Brazil? The lock is the same everywhere: you are responsible for following your own country's rules and your license privileges.</p>
<label class="marca-check"><input type="checkbox" id="c-tipo"> <span>I checked the radio type by holding 8 while powering on, and it is the one I chose above.</span></label>
<div class="combo">
<svg viewBox="0 0 150 230" role="img" aria-label="Radio seen from the front: hold PTT-A and the = key on the left side and turn the power knob on top">
<rect x="58" y="2" width="7" height="44" rx="3" fill="#2a313b"/>
<rect x="30" y="40" width="96" height="182" rx="16" fill="#151a21" stroke="#3a434f" stroke-width="2"/>
<rect x="42" y="54" width="72" height="62" rx="5" fill="#05070a" stroke="#2a313b"/>
<rect x="48" y="62" width="60" height="8" rx="2" fill="#1d2836"/><text x="78" y="96" fill="#8fb3d9" font-family="monospace" font-size="11" text-anchor="middle">UPDATE...</text>
<g fill="#2a313b"><rect x="44" y="132" width="20" height="10" rx="3"/><rect x="68" y="132" width="20" height="10" rx="3"/><rect x="92" y="132" width="20" height="10" rx="3"/><rect x="44" y="150" width="20" height="10" rx="3"/><rect x="68" y="150" width="20" height="10" rx="3"/><rect x="92" y="150" width="20" height="10" rx="3"/><rect x="44" y="168" width="20" height="10" rx="3"/><rect x="68" y="168" width="20" height="10" rx="3"/><rect x="92" y="168" width="20" height="10" rx="3"/></g>
<g class="seg"><rect x="20" y="70" width="12" height="34" rx="4" fill="var(--acento)"/><text x="16" y="91" fill="var(--acento)" font-family="sans-serif" font-size="10" font-weight="700" text-anchor="end" transform="rotate(-90 16 91)" dx="20">PTT-A</text></g>
<rect x="21" y="110" width="10" height="24" rx="4" fill="#3a434f"/>
<g class="seg"><rect x="21" y="142" width="10" height="16" rx="4" fill="var(--acento)"/><text x="12" y="154" fill="var(--acento)" font-family="monospace" font-size="13" font-weight="700" text-anchor="middle">=</text></g>
<g><circle cx="108" cy="30" r="10" fill="#2a313b" stroke="var(--ok)" stroke-width="2"/><text x="132" y="22" fill="var(--ok)" font-family="sans-serif" font-size="9" font-weight="700" text-anchor="middle">power</text></g>
</svg>
<div>
<p><strong>Now update mode:</strong></p>
<ol class="combo-passos">
<li>Turn the radio off.</li>
<li>Hold <kbd>PTT-A</kbd> and <kbd>=</kbd> (the small side key).</li>
<li>Power on and release when <code>UPDATE...</code> appears.</li>
<li>Click <strong>Flash</strong> and choose the cable's port.</li>
</ol>
</div>
</div>
<div class="linha"><button class="botao principal" id="b-gravar" disabled>Flash</button><button class="botao" id="b-cancelar" hidden>Stop</button><span class="msg" id="m-gravar"></span></div>
<progress id="p-gravar" value="0" max="1" hidden></progress>
<pre class="log" id="log-gravar" hidden></pre>
<p class="pequeno">If it stops halfway: leave the cable in, take the battery out and put it back, power on without holding any key (the screen stays dark) and click Flash again with the same file. The loader picks up where it stopped.</p>
</fieldset>
</li>

<li class="passo" id="passo-atualizar" data-estado="aberto">
<h2>Updating later</h2>
<p>With the Hacked Edition on the radio, later versions go in parts, without update mode, through the <a href="ferramenta/remote.html#apps">apps and system page</a> (cable or Bluetooth). It shows what changed and asks for confirmation on the radio.</p>
<p><strong>Nothing is written until you press the radio's physical MENU key</strong> on the <code>UPDATE AVAILABLE</code> screen. Keys sent over the cable or Bluetooth do not count. Battery at 20% or more, and no transmitting during the update.</p>
</li>

<li class="passo" id="passo-voltar" data-estado="aberto">
<h2>Restore or go back to stock</h2>
<h3>Restore channels and settings</h3>
<p>With the radio on, on the main screen (not in update mode), choose your <code>.json</code> backup. The wizard reads the radio, writes only the blocks that changed and verifies each one by reading it back.</p>
<div class="linha"><input type="file" id="f-restaurar" accept=".json,application/json"><button class="botao" id="b-restaurar" disabled>Restore to the radio</button><span class="msg" id="m-restaurar"></span></div>
<progress id="p-restaurar" value="0" max="1" hidden></progress>
<h3>Back to stock firmware</h3>
<p>Builds the stock firmware for your type with MM9PDY's loader and flashes it through the same update mode. Channels, settings and calibration stay as they are.</p>
<p><label>Radio type: <select id="s-tipo-volta"><option value="">Choose</option><option value="nrfb05">NRFB V0.05</option><option value="nrfb">NRFB V0.04</option><option value="nrf">NRF V0.27</option></select></label></p>
<label class="marca-check"><input type="checkbox" id="c-volta"> <span>I understand the risk and I checked the radio type.</span></label>
<p>Turn it off, hold <strong>PTT-A</strong> and <kbd>=</kbd>, power on, release at <code>UPDATE...</code> and click:</p>
<div class="linha"><button class="botao" id="b-volta" disabled>Flash the stock firmware</button><span class="msg" id="m-volta"></span></div>
<progress id="p-volta" value="0" max="1" hidden></progress>
<pre class="log" id="log-volta" hidden></pre>
</li>
</ol>

## Quick questions

**What is sent to the internet?** Nothing from your radio. The page only downloads: our firmware (from this site), the stock firmware (from the public MEGA folder, decrypted in the browser with the key in the link) and MM9PDY's patch (an unmodified copy on this site).

**Why is there no ready-made file to download and flash?** The file that goes to the radio contains the loader and parts of Baofeng's firmware, which cannot be redistributed. That is why it is built on the spot, on your computer, from files you download yourself.

**Which port should I choose?** The cable's: it usually shows up as USB Serial, CH340, CP210x or Prolific.

The original project's full flasher, with in-browser compiling and app selection, is still at [ferramenta/flash.html](ferramenta/flash.html) (in English).
