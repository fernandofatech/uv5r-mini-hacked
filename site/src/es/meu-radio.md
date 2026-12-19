---
title: ¿Cuál es mi radio?
description: Cómo saber si tu UV-5R Mini es NRF o NRFB, qué firmware de fábrica tiene y qué camino de instalación le sirve.
nav: ferramentas
head: <script type="module" src="js/meu-radio.js"></script>
banner: mini
kicker: Antes de grabar
---
# ¿Cuál es mi radio?

El UV-5R Mini existe en más de un tipo por dentro, con el mismo aspecto por fuera. El archivo de un tipo **nunca** puede ir en el otro. Lleva un minuto descubrirlo.

## Paso a paso {#passo-a-passo}

1. Apaga el radio.
2. Mantén la tecla **8** y enciéndelo. Durante un segundo la pantalla muestra **5RMINI NRF** o **5RMINI NRFB**.
3. Enciéndelo de nuevo normalmente y abre MENU › Radio Info (en el firmware de fábrica): anota la línea **Hardware** (tiene que ser **V1.7**) y la línea **Firmware** (por ejemplo V0.05).

<figure class="figura"><svg viewBox="0 0 520 300" role="img" aria-label="Ilustración: la pantalla del Mini muestra 5RMINI NRFB mientras se mantiene la tecla 8."><rect x="150" y="20" width="220" height="270" rx="26" fill="#1c2430" stroke="#3a4656" stroke-width="3"/><rect x="180" y="50" width="160" height="110" rx="8" fill="#0b1118" stroke="#4b5a6c"/><text x="260" y="95" text-anchor="middle" font-family="monospace" font-size="18" fill="#7fd1ff">5RMINI</text><text x="260" y="125" text-anchor="middle" font-family="monospace" font-size="18" fill="#7fd1ff">NRFB</text><g fill="#2b3644" stroke="#4b5a6c"><rect x="180" y="175" width="34" height="26" rx="6"/><rect x="222" y="175" width="34" height="26" rx="6"/><rect x="264" y="175" width="34" height="26" rx="6"/><rect x="306" y="175" width="34" height="26" rx="6"/><rect x="180" y="210" width="34" height="26" rx="6"/><rect x="222" y="210" width="34" height="26" rx="6"/><rect x="264" y="210" width="34" height="26" rx="6"/><rect x="306" y="210" width="34" height="26" rx="6"/><rect x="180" y="245" width="34" height="26" rx="6"/><rect x="264" y="245" width="34" height="26" rx="6"/><rect x="306" y="245" width="34" height="26" rx="6"/></g><rect x="222" y="245" width="34" height="26" rx="6" fill="#2b9bff" stroke="#7fd1ff"/><text x="239" y="263" text-anchor="middle" font-family="sans-serif" font-size="14" fill="#fff">8</text><text x="410" y="258" font-family="sans-serif" font-size="14" fill="#9fb0c2">mantén 8 al encender</text><path d="M404 254h-130" stroke="#9fb0c2" stroke-dasharray="4 4"/></svg><figcaption>Ilustración, no es foto. La pantalla muestra el tipo durante un segundo.</figcaption></figure>

## Qué quiere decir cada resultado {#resultados}

| La pantalla muestra | Firmware de fábrica | Qué hacer |
| --- | --- | --- |
| 5RMINI NRFB, Hardware V1.7 | V0.05 | [asistente](instalar-navegador.html) o [Python](instalar.html#pelo-computador-com-python) con el tipo **NRFB V0.05** (el tipo de las pruebas en el radio) |
| 5RMINI NRFB, Hardware V1.7 | V0.04 | lo mismo, con el tipo **NRFB V0.04** (soportado en esta versión; no probado en un radio aquí) |
| 5RMINI NRF, Hardware V1.7 | V0.27 | la [herramienta completa](ferramenta/) del proyecto original, que cubre el NRF V0.27; no probado aquí |
| Hardware V1.0 u otra cosa | | no se cubre aquí: mira el proyecto original |

> [!PERIGO]
> Un NRFB V0.05 que recibe el archivo de la V0.04 borra su propio firmware y no enciende más. Compruébalo dos veces.

## Ayuda para decidir {#decidir}

<form class="decide" id="decide"><fieldset><legend>¿Qué mostró la pantalla manteniendo 8?</legend><label><input type="radio" name="tipo" value="nrfb"> 5RMINI NRFB</label><label><input type="radio" name="tipo" value="nrf"> 5RMINI NRF</label><label><input type="radio" name="tipo" value="outro"> Otra cosa o nada</label></fieldset><fieldset><legend>¿Qué firmware de fábrica?</legend><label><input type="radio" name="fw" value="v05"> V0.05</label><label><input type="radio" name="fw" value="v04"> V0.04</label><label><input type="radio" name="fw" value="v27"> V0.27</label><label><input type="radio" name="fw" value="outro"> Otro</label></fieldset><output id="decide-r" aria-live="polite"></output><div hidden id="decide-respostas"><div data-r="nrfb|v05" hidden>Usa el tipo <strong>NRFB V0.05</strong> en el <a href="instalar-navegador.html">asistente</a>. Es el tipo en que la Hacked Edition se probó en un radio.</div><div data-r="nrfb|v04" hidden>Usa el tipo <strong>NRFB V0.04</strong> en el <a href="instalar-navegador.html">asistente</a>. Funciona en esta versión, pero no se probó en un radio aquí.</div><div data-r="nrf|v27" hidden>Usa la <a href="ferramenta/">herramienta completa</a>, que cubre el <strong>NRF V0.27</strong>. No se probó en un radio aquí.</div><div data-r="*" hidden>Detente aquí: esta combinación no está cubierta. Compruébalo de nuevo (Hardware tiene que ser V1.7) o mira el proyecto original antes de grabar nada.</div></div></form>
