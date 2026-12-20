---
title: Channel editor
description: Open the UV-5R Mini installer backup, edit the channels in a table, import and export CHIRP CSV and write back over the cable.
nav: ferramentas
head: <script type="module" src="js/editor-canais-mini.js"></script>
banner: mini
kicker: Channels in the browser
wide: true
---
# Channel editor <span class="selo beta">beta</span>

Open the backup the [browser installer](instalar-navegador.html) saved (the `.json` file), or read the radio over the K1 cable, or start from a CHIRP CSV. Edit the table and write back: only the blocks that changed go to the radio, and each one is read back and checked.

> [!AVISO]
> **Beta.** Writing uses the same code as the installer, which has not been tested on a radio yet. Have a recent backup before writing. Reading, editing and exporting do not touch the radio.

> [!NOTA]
> Transmit only on **144-148** and **430-440 MHz**. A channel that would transmit outside them becomes **receive only**, with a note on the row. The firmware enforces the same lock on the radio. The editor checks against the Brazilian table; on the radio the region chosen in MENU 0 9 8 applies.

<div id="ed-sem-serial" class="aviso nota" hidden><p>This browser cannot talk to the cable: you can open, edit and export, but to read or write use Chrome or Edge on a computer.</p></div>

<div class="ed-barra"><label class="botao principal">Open backup or CSV<input type="file" id="ed-abrir" accept=".json,.csv,application/json,text/csv"></label><button type="button" class="botao" id="ed-ler">Read the radio</button><button type="button" class="botao" id="ed-novo">New channel</button><button type="button" class="botao" id="ed-csv" disabled>Export CHIRP CSV</button><button type="button" class="botao" id="ed-salvar" disabled>Save edited backup (.json)</button></div>
<p class="msg" id="ed-msg" aria-live="polite"></p>
<div class="ed-resumo" id="ed-resumo"></div>
<div class="tabela ed-tabela"><table><thead><tr><th>#</th><th>Name</th><th>RX (MHz)</th><th>Duplex</th><th>Offset or TX</th><th>Tone</th><th>Mode</th><th>Power</th><th>Scan</th><th>Zone</th><th>Note</th><th></th></tr></thead><tbody id="ed-linhas"></tbody></table></div>
<label class="marca-check"><input type="checkbox" id="ed-ok"> <span>I have a recent backup of this radio and I understand that writing from the browser has not been tested on a radio yet.</span></label>
<div class="ed-barra"><button type="button" class="botao principal" id="ed-gravar" disabled>Write to the radio</button></div>

## How it works {#como-funciona}

- The installer `.json` backup holds the whole memory; the editor changes only the table fields and keeps the rest of each channel (step, signalling, Hacked Edition options).
- Before writing, the editor reads the radio again and checks it matches the backup. If it changed, it stops and asks you to read the radio and edit from that.
- It writes only the 64-byte blocks that changed (channels and zones) in one session and reads each one back in another.
- Deleted channels also leave their zones; new channels go to the first free slot.
- To send an imported list (CSV or repeaters) to the radio, open the backup or read the radio first, then import: the new channels go into the free slots.

## Formats {#formatos}

| File | Opens | Saves |
| --- | --- | --- |
| Installer backup (`.json`) | yes | yes, with the edits |
| CHIRP CSV | yes (adds) | yes |
| CHIRP image (`.img`) | no: export a CSV from CHIRP | no |
| [Repeater](repetidoras.html) list | yes (from that page's button) | |
