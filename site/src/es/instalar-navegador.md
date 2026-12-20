---
title: Instalar desde el navegador
description: Asistente paso a paso para hacer el respaldo, instalar la Hacked Edition, actualizar y volver al firmware de fábrica del UV-5R Mini directamente en el navegador, con el cable K1.
nav: instalar
head: <script type="module" src="js/instalar-mini.js"></script>
banner: mini
kicker: Asistente en el navegador
---
# Instalar desde el navegador <span class="selo beta">beta</span>

Este asistente hace todo en su navegador, por el cable K1, sin instalar ningún programa. No se envía nada a ningún servidor: el firmware de fábrica se descarga directamente de la carpeta pública donde ya está, se arma con nuestro firmware en su computadora y se graba por el cable.

> [!AVISO]
> **Beta.** El código que se comunica con el radio es el mismo del grabador del proyecto original, ya usado en radios reales, pero este asistente todavía no se probó de punta a punta. En el **NRFB V0.05**, un grabador desde el navegador ya dejó un radio con la pantalla negra ([issue 51 del proyecto original](https://github.com/MegaTheLEGEND/Open-UV5R-Mini/issues/51)); por eso aquí usa la velocidad más lenta (9600) con el cargador. Si prefiere el camino más probado, use [Python](instalar.html#pelo-computador-com-python).

<div id="sem-serial" class="aviso perigo" hidden><p class="aviso-tit">Este navegador no se comunica con el cable</p><p>Use <strong>Chrome</strong> o <strong>Edge</strong> en una computadora (Windows, macOS o Linux). El celular y Firefox no tienen Web Serial.</p></div>

<div id="suporte" class="suporte" hidden></div>

<ul class="precisa" aria-label="Va a necesitar">
<li><svg class="ic" viewBox="0 0 24 24" aria-hidden="true" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><rect x="5" y="8" width="14" height="14" rx="2"/><path d="M9 8V2M9 13h6M9 17h6"/></svg><span>UV-5R Mini con <strong>Hardware V1.7</strong></span></li>
<li><svg class="ic" viewBox="0 0 24 24" aria-hidden="true" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M12 2v14M8 6l4-4 4 4M7 12v2a2 2 0 0 0 2 2h6a2 2 0 0 0 2-2v-2"/><circle cx="12" cy="19" r="2.5"/></svg><span><strong>Cable K1</strong> (el USB-C solo carga)</span></li>
<li><svg class="ic" viewBox="0 0 24 24" aria-hidden="true" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><rect x="2" y="7" width="18" height="10" rx="2"/><path d="M22 11v2M6 10v4M10 10v4"/></svg><span>Batería cargada</span></li>
<li><svg class="ic" viewBox="0 0 24 24" aria-hidden="true" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="10"/><path d="M12 6v6l4 2"/></svg><span>Unos 15 minutos, CHIRP cerrado</span></li>
</ul>

<ol class="passos">
<li class="passo" id="passo-backup" data-estado="aberto">
<h2>Respaldo de canales y ajustes</h2>
<p>Encienda el radio normalmente (sin mantener ninguna tecla), en la pantalla principal, con el cable conectado. El asistente lee la memoria de canales, los VFO, los ajustes, el DTMF y las zonas, igual que CHIRP, y guarda dos archivos en su computadora: <code>.json</code> (copia exacta, sirve para restaurar) y <code>.csv</code> (planilla en el formato de CHIRP).</p>
<div class="linha"><button class="botao principal" id="b-ler">Leer el radio y guardar el respaldo</button><span class="msg" id="m-ler"></span></div>
<progress id="p-ler" value="0" max="1" hidden></progress>
<p><strong>Confirme el respaldo:</strong> elija aquí el archivo <code>.json</code> que acaba de guardarse. El paso 2 solo se habilita cuando el archivo coincide con lo que se leyó del radio.</p>
<div class="linha"><input type="file" id="f-confere" accept=".json,application/json"><span class="msg" id="m-confere"></span></div>
<details><summary>¿No se pudo leer desde el navegador?</summary>
<p>Haga el respaldo con CHIRP (Radio › Descargar desde el radio, modelo Baofeng UV-5R Mini) y guarde el archivo <code>.img</code>. Después elija ese archivo aquí:</p>
<div class="linha"><input type="file" id="f-chirp" accept=".img"><span class="msg" id="m-chirp"></span></div>
</details>
<p class="pequeno">La calibración del radio está en un área de la memoria que ni la lectura ni la grabación por el cable tocan. Sigue en el radio.</p>
</li>

<li class="passo" id="passo-instalar" data-estado="bloqueado">
<h2>Instalar la Hacked Edition</h2>
<fieldset id="fs-instalar" disabled style="border:0;padding:0;margin:0">
<p><label>Tipo de radio (mantenga 8 al encender para verlo):
<select id="s-tipo">
<option value="">Elija</option>
<option value="nrfb05">5RMINI NRFB, firmware de fábrica V0.05 (probado)</option>
<option value="nrfb">5RMINI NRFB, firmware de fábrica V0.04</option>
<option value="nrf">5RMINI NRF, firmware de fábrica V0.27</option>
</select></label></p>
<p><label>Versión: <select id="s-versao"><option value="">Cargando la lista...</option></select></label></p>
<div class="linha"><button class="botao" id="b-preparar">Descargar y armar el archivo</button><span class="msg" id="m-preparar"></span></div>
<progress id="p-preparar" value="0" max="1" hidden></progress>
<details><summary>¿Falló la descarga del firmware de fábrica?</summary>
<p>Descargue usted mismo el archivo de su tipo (por ejemplo <code>stock-nrfb-v0.05-hw1.7.ufw</code>) de la <a href="https://github.com/MegaTheLEGEND/Open-UV5R-Mini#which-radio" rel="noopener" target="_blank">carpeta indicada por el proyecto original</a> y elíjalo aquí. Se verifica por SHA-256 de la misma forma.</p>
<input type="file" id="f-stock" accept=".ufw">
</details>
<ul id="l-checks" class="pequeno"></ul>
<label class="marca-check"><input type="checkbox" id="c-risco"> <span>Entiendo que grabar firmware puede dejar el radio sin funcionar, que lo hago bajo mi propia cuenta, y que este firmware solo transmite en bandas de radioaficionado (de fábrica, las de Brasil: 144-148 y 430-440 MHz), dentro de mi licencia.</span></label>
<label class="marca-check"><input type="checkbox" id="c-tipo"> <span>Verifiqué el tipo de radio manteniendo 8 al encender, y es el que elegí arriba.</span></label>
<p class="pequeno">¿Fuera de Brasil? El bloqueo es el mismo en todas partes: usted es responsable de cumplir las reglas de su país y los privilegios de su licencia.</p>
<div class="combo">
<svg viewBox="0 0 150 230" role="img" aria-label="Radio visto de frente: mantenga PTT-A y la tecla = en el costado izquierdo y gire la perilla de encendido arriba">
<rect x="58" y="2" width="7" height="44" rx="3" fill="#2a313b"/>
<rect x="30" y="40" width="96" height="182" rx="16" fill="#151a21" stroke="#3a434f" stroke-width="2"/>
<rect x="42" y="54" width="72" height="62" rx="5" fill="#05070a" stroke="#2a313b"/>
<rect x="48" y="62" width="60" height="8" rx="2" fill="#1d2836"/><text x="78" y="96" fill="#8fb3d9" font-family="monospace" font-size="11" text-anchor="middle">UPDATE...</text>
<g fill="#2a313b"><rect x="44" y="132" width="20" height="10" rx="3"/><rect x="68" y="132" width="20" height="10" rx="3"/><rect x="92" y="132" width="20" height="10" rx="3"/><rect x="44" y="150" width="20" height="10" rx="3"/><rect x="68" y="150" width="20" height="10" rx="3"/><rect x="92" y="150" width="20" height="10" rx="3"/><rect x="44" y="168" width="20" height="10" rx="3"/><rect x="68" y="168" width="20" height="10" rx="3"/><rect x="92" y="168" width="20" height="10" rx="3"/></g>
<g class="seg"><rect x="20" y="70" width="12" height="34" rx="4" fill="var(--acento)"/><text x="16" y="91" fill="var(--acento)" font-family="sans-serif" font-size="10" font-weight="700" text-anchor="end" transform="rotate(-90 16 91)" dx="20">PTT-A</text></g>
<rect x="21" y="110" width="10" height="24" rx="4" fill="#3a434f"/>
<g class="seg"><rect x="21" y="142" width="10" height="16" rx="4" fill="var(--acento)"/><text x="12" y="154" fill="var(--acento)" font-family="monospace" font-size="13" font-weight="700" text-anchor="middle">=</text></g>
<g><circle cx="108" cy="30" r="10" fill="#2a313b" stroke="var(--ok)" stroke-width="2"/><text x="132" y="22" fill="var(--ok)" font-family="sans-serif" font-size="9" font-weight="700" text-anchor="middle">encender</text></g>
</svg>
<div>
<p><strong>Ahora el modo de actualización:</strong></p>
<ol class="combo-passos">
<li>Apague el radio.</li>
<li>Mantenga presionadas <kbd>PTT-A</kbd> y <kbd>=</kbd> (la teclita del costado).</li>
<li>Encienda y suelte cuando aparezca <code>UPDATE...</code>.</li>
<li>Haga clic en <strong>Grabar</strong> y elija el puerto del cable.</li>
</ol>
</div>
</div>
<div class="linha"><button class="botao principal" id="b-gravar" disabled>Grabar</button><button class="botao" id="b-cancelar" hidden>Detener</button><span class="msg" id="m-gravar"></span></div>
<progress id="p-gravar" value="0" max="1" hidden></progress>
<pre class="log" id="log-gravar" hidden></pre>
<p class="pequeno">Si se detiene a la mitad: deje el cable, saque y vuelva a poner la batería, encienda sin mantener ninguna tecla (la pantalla queda apagada) y haga clic en Grabar de nuevo con el mismo archivo. El cargador continúa desde donde se detuvo.</p>
</fieldset>
</li>

<li class="passo" id="passo-atualizar" data-estado="aberto">
<h2>Actualizar después</h2>
<p>Con la Hacked Edition en el radio, las próximas versiones entran por partes, sin el modo de actualización, desde la <a href="ferramenta/remote.html#apps">página de apps y sistema</a> (cable o Bluetooth). Muestra lo que cambió y pide la confirmación en el radio.</p>
<p><strong>No se graba nada hasta que usted presione la tecla MENU física del radio</strong> en la pantalla <code>UPDATE AVAILABLE</code>. Las teclas enviadas por el cable o por Bluetooth no cuentan. Batería al 20 % o más, y sin transmitir durante la actualización.</p>
</li>

<li class="passo" id="passo-voltar" data-estado="aberto">
<h2>Restaurar o volver al original</h2>
<h3>Restaurar canales y ajustes</h3>
<p>Con el radio encendido en la pantalla principal (no en el modo de actualización), elija su respaldo <code>.json</code>. El asistente lee el radio, graba solo los bloques que cambiaron y verifica cada uno leyéndolo de vuelta.</p>
<div class="linha"><input type="file" id="f-restaurar" accept=".json,application/json"><button class="botao" id="b-restaurar" disabled>Restaurar en el radio</button><span class="msg" id="m-restaurar"></span></div>
<progress id="p-restaurar" value="0" max="1" hidden></progress>
<h3>Volver al firmware de fábrica</h3>
<p>Arma el firmware de fábrica de su tipo con el cargador de MM9PDY y lo graba por el mismo modo de actualización. Canales, ajustes y calibración quedan como están.</p>
<p><label>Tipo de radio: <select id="s-tipo-volta"><option value="">Elija</option><option value="nrfb05">NRFB V0.05</option><option value="nrfb">NRFB V0.04</option><option value="nrf">NRF V0.27</option></select></label></p>
<label class="marca-check"><input type="checkbox" id="c-volta"> <span>Entiendo el riesgo y verifiqué el tipo de radio.</span></label>
<p>Apague, mantenga <strong>PTT-A</strong> y <kbd>=</kbd>, encienda, suelte en <code>UPDATE...</code> y haga clic:</p>
<div class="linha"><button class="botao" id="b-volta" disabled>Grabar el firmware de fábrica</button><span class="msg" id="m-volta"></span></div>
<progress id="p-volta" value="0" max="1" hidden></progress>
<pre class="log" id="log-volta" hidden></pre>
</li>
</ol>

## Preguntas rápidas

**¿Qué se envía a internet?** Nada de su radio. La página solo descarga: nuestro firmware (de este sitio), el firmware de fábrica (de la carpeta pública de MEGA, descifrado en el navegador con la clave del enlace) y el parche de MM9PDY (copia sin cambios en este sitio).

**¿Por qué no hay un archivo listo para descargar y grabar?** El archivo que va al radio lleva el cargador y partes del firmware de Baofeng, que no se pueden redistribuir. Por eso se arma en el momento, en su computadora, a partir de los archivos que usted mismo descarga.

**¿Qué puerto elegir?** El del cable: suele aparecer como USB Serial, CH340, CP210x o Prolific.

El grabador completo del proyecto original, con compilación en el navegador y elección de apps, sigue en [ferramenta/flash.html](ferramenta/flash.html) (en inglés).
