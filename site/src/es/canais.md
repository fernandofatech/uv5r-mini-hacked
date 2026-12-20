---
title: Editor de canales
description: Abre la copia del asistente del UV-5R Mini, edita los canales en una tabla, importa y exporta CSV de CHIRP y graba de vuelta por el cable.
nav: ferramentas
head: <script type="module" src="js/editor-canais-mini.js"></script>
banner: mini
kicker: Canales en el navegador
wide: true
---
# Editor de canales <span class="selo beta">beta</span>

Abre la copia que guardó el [asistente desde el navegador](instalar-navegador.html) (el archivo `.json`), lee el radio por el cable K1 o empieza desde un CSV de CHIRP. Edita la tabla y graba de vuelta: solo los bloques que cambiaron van al radio, y cada uno se lee de vuelta y se comprueba.

> [!AVISO]
> **Beta.** La grabación usa el mismo código del asistente, que aún no se probó en un radio. Antes de grabar, ten una copia reciente. Leer, editar y exportar no tocan el radio.

> [!NOTA]
> Transmisión solo en **144-148** y **430-440 MHz**. Un canal que transmitiría fuera de eso pasa a **solo recepción**, con un aviso en la fila. El firmware aplica el mismo bloqueo en el radio. El editor verifica con la tabla de Brasil; en el radio vale la región elegida en MENU 0 9 8.

<div id="ed-sem-serial" class="aviso nota" hidden><p>Este navegador no habla con el cable: puedes abrir, editar y exportar, pero para leer o grabar usa Chrome o Edge en un ordenador.</p></div>

<div class="ed-barra"><label class="botao principal">Abrir copia o CSV<input type="file" id="ed-abrir" accept=".json,.csv,application/json,text/csv"></label><button type="button" class="botao" id="ed-ler">Leer el radio</button><button type="button" class="botao" id="ed-novo">Canal nuevo</button><button type="button" class="botao" id="ed-csv" disabled>Exportar CSV de CHIRP</button><button type="button" class="botao" id="ed-salvar" disabled>Guardar copia editada (.json)</button></div>
<p class="msg" id="ed-msg" aria-live="polite"></p>
<div class="ed-resumo" id="ed-resumo"></div>
<div class="tabela ed-tabela"><table><thead><tr><th>#</th><th>Nombre</th><th>RX (MHz)</th><th>Desplaz.</th><th>Desplaz. o TX</th><th>Tono</th><th>Modo</th><th>Potencia</th><th>Barre</th><th>Zona</th><th>Aviso</th><th></th></tr></thead><tbody id="ed-linhas"></tbody></table></div>
<label class="marca-check"><input type="checkbox" id="ed-ok"> <span>Tengo una copia reciente de este radio y entiendo que la grabación desde el navegador aún no se probó en un radio.</span></label>
<div class="ed-barra"><button type="button" class="botao principal" id="ed-gravar" disabled>Grabar en el radio</button></div>

## Cómo funciona {#como-funciona}

- La copia `.json` del asistente trae la memoria entera; el editor cambia solo los campos de la tabla y mantiene el resto de cada canal (paso, señalización, opciones de la Hacked Edition).
- Para grabar, el editor lee el radio de nuevo y comprueba que es igual a la copia. Si cambió, se detiene y pide leer el radio y editar desde ahí.
- Graba solo los bloques de 64 bytes que cambiaron (canales y zonas) en una sesión, y lee cada uno de vuelta en otra.
- Los canales borrados salen también de las zonas; los nuevos van al primer lugar libre.
- Para enviar al radio una lista importada (CSV o repetidoras), abre antes la copia o lee el radio, y luego importa: los canales nuevos entran en los lugares libres.

## Formatos {#formatos}

| Archivo | Abre | Guarda |
| --- | --- | --- |
| Copia del asistente (`.json`) | sí | sí, con los cambios |
| CSV de CHIRP | sí (añade) | sí |
| Imagen de CHIRP (`.img`) | no: exporta un CSV en CHIRP | no |
| Lista de [repetidoras](repetidoras.html) | sí (desde el botón de esa página) | |
