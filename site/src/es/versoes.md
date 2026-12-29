---
title: Versiones
description: Historial de versiones de la Hacked Edition del UV-5R Mini, de la 0.1 a la 0.7, con lo que cambió y lo que se probó en un radio de verdad.
nav: versoes
banner: duo
kicker: Historial
layout: timeline
---
# Versiones

Los archivos de cada versión están en la [página de versiones de GitHub](https://github.com/fernandofatech/uv5r-mini-hacked/releases). Todas transmiten solo en bandas de radioaficionado. Hasta la 0.5 la región era fija en Brasil (144-148 y 430-440 MHz); desde la 0.6 se puede elegir la región de radioaficionado, con Brasil por defecto. Cada uno opera dentro de su propia licencia. ¿Fuera de Brasil? El bloqueo es el mismo en todas partes: usted es responsable de cumplir las reglas de su país y los privilegios de su licencia.

| Versión | Fecha | Nombre | ¿Probada en un radio? |
| --- | --- | --- | --- |
| [0.7](#v0-7) | 29/12/2026 | Radio FM nueva y base 1.0.28 | <span class="selo ok">probado en un radio</span> |
| [0.6.1](#v0-6-1) | 21/12/2026 | Correcciones de la 0.6 | <span class="selo ok">probado en un radio</span> |
| [0.6](#v0-6) | 20/12/2026 | Región de radioaficionado | <span class="selo ok">probado en un radio (dentro de la 0.6.1)</span> |
| [0.5](#v0-5) | 19/12/2026 | Tres lados y tres idiomas | <span class="selo ok">probado en un radio</span> |
| [0.4.1](#v0-4-1) | 19/12/2026 | Firmware neutro | <span class="selo ok">probado en un radio (dentro de la 0.5)</span> |
| [0.4](#v0-4) | 19/12/2026 | Teclas nuevas | <span class="selo ok">probado en un radio (dentro de la 0.5)</span> |
| [0.3.1](#v0-3-1) | 19/12/2026 | Correcciones de la 0.3 | <span class="selo ok">sí</span> |
| [0.3](#v0-3) | 19/12/2026 | Nueva apariencia | <span class="selo ok">sí</span> |
| [0.2.2](#v0-2-2) | 19/12/2026 | Textos | <span class="selo ok">probado en un radio (dentro de la 0.5)</span> |
| [0.2.1](#v0-2-1) | 19/12/2026 | Correcciones de la 0.2 | <span class="selo ok">sí, pantalla por pantalla</span> |
| [0.2](#v0-2) | 18/12/2026 | Portugués | <span class="selo ok">sí</span> |
| [0.1](#v0-1) | 18/12/2026 | Base segura | <span class="selo ok">sí</span> |

Todas las pruebas en un radio se hicieron en un único UV-5R Mini NRFB V0.05, Hardware 1.7.

## 0.7: radio FM nueva y base 1.0.28 {#v0-7}

Probada **en un radio real** el 29/12/2026, por el cable y sin transmitir. Reúne todo lo que el [Open-UV5R-Mini](https://github.com/MegaTheLEGEND/Open-UV5R-Mini) trajo hasta la 1.0.28 y conserva lo nuestro: la pantalla, el menú, los tres idiomas y el bloqueo de transmisión, que no cambió en nada.

- **Radio FM con 9 memorias** y pantalla nueva: <kbd>MENU</kbd> abre las memorias, <kbd>=</kbd> guarda, <kbd>0</kbd> dos veces borra y <kbd>V/M</kbd> pasa a la siguiente. Menos ruido en estaciones débiles y sin chasquidos con la escucha dual activa.
- **Límites de barrido:** BARRE DESDE y BARRE HASTA, al final de MENU 0 1.
- **Paso de 8,33 kHz** para la banda aérea, y el canal se puede digitar por su nombre, como 127.105.
- **Luz de la pantalla** también en 30 s, 1, 2 y 5 minutos. Con la pantalla apagada, la primera tecla solo la enciende.
- **Modo seguro:** encienda con <kbd>EXIT</kbd> presionado para entrar sin recibir ni transmitir, si algo impide que el radio inicie.
- **Batería:** gasta menos en reposo, y el porcentaje sigue la curva de la batería de litio.
- **BUSCA TONO** puede ir a un botón, en TECLAS.

Corregido:

- Un dígito DTMF falso al abrirse el silenciador.
- Los ajustes se recuperan si falta energía en medio de una grabación.
- VOX cortaba el tono final y el PTT ID.
- Una app recién instalada podía desaparecer al reiniciar, y actualizar una app ahora conserva sus datos.
- La cuenta del barrido tenía uno de más.

Lo que se revisó en el radio:

La grabación por el cable, la versión en ACERCA DE, los menús (también BARRE DESDE y BARRE HASTA), la apertura de la radio FM y de sus 9 memorias, el bloqueo de Brasil, la calibración y los 972 canales, iguales a los de antes.

Aún sin revisar en el radio: el sonido de la FM, el VOX y el modo seguro. Si la pregunta de la actualización no aparece en la pantalla, apague y encienda el radio e intente de nuevo. El porcentaje de la batería puede aparecer menor que en la versión anterior: cambió el cálculo, la batería es la misma.

Canales y ajustes pasan la actualización.

Archivo: `uv5r-mini-hacked-edition-v0.7-nrfb.bin` (radios NRFB V0.04 y V0.05), en la [versión hx-v0.7](https://github.com/fernandofatech/uv5r-mini-hacked/releases/tag/hx-v0.7).

## 0.6.1: correcciones de la 0.6 {#v0-6-1}

Probada **en un radio real** el 21/12/2026, por el cable y sin transmitir. Corrige los dos detalles que encontró la prueba de la 0.6 en el radio:

- La ayuda de la pantalla principal ya no corta "ESCUTA DUPLA/TRIPLA" en portugués y en español.
- La lista de TEMA (MENU 0 7 1 3) ahora da la vuelta en las dos puntas.

Lo que se revisó en el radio:

- Región y bloqueo de TX en los bordes: BRASIL permite 144-148 y 430-440 MHz y rechaza 148,025, 429,975, 440,025 y 445; R2 permite 420-450; R1 corta por encima de 146. El aviso de licencia aparece en los tres idiomas y la región sigue igual después de apagar el radio.
- Pantalla principal, VFO, canal, lados A y B, vigilancia triple y S-meter.
- Todos los ítems del menú y las 27 apps.
- Ayuda, barrido en VFO y en canal, los tres idiomas y los cinco temas.
- Actualización por parche de la 0.5 a la 0.6 y de la 0.6 a la 0.6.1.

Canales y ajustes pasan la actualización.

Archivo: `uv5r-mini-hacked-edition-v0.6.1-nrfb.bin` (radios NRFB V0.04 y V0.05), en la [versión hx-v0.6.1](https://github.com/fernandofatech/uv5r-mini-hacked/releases/tag/hx-v0.6.1).

## 0.6: región de radioaficionado {#v0-6}

Probada en el ordenador, en el emulador y **en un radio real**. La prueba en el radio encontró dos detalles, corregidos en la [0.6.1](#v0-6-1). Canales y ajustes pasan la actualización; un radio que viene de la 0.5 queda en Brasil.

- **REGIÓN** (MENU 0 9 8): `BRASIL` (por defecto, 144-148 y 430-440 MHz), `R1 EUROPA/AFRICA` (144-146 y 430-440), `R2 AMERICAS` (144-148 y 420-450), `R3 ASIA/OCEANIA` (144-148 y 430-440).
- El bloqueo no se quita: el TX sigue solo en bandas de radioaficionado, solo cambia la tabla. La recepción sigue libre.
- Cambiarla pide confirmación: `OPERE SO DENTRO DA SUA LICENCA`; MENU confirma, EXIT desiste. Ni las apps ni el enlace del PC cambian la región.
- El motivo de rechazo del PTT ahora habla de "la región elegida".
- Pruebas: el bloqueo en cada región (dentro acepta, fuera rechaza, bordes y un barrido de 18 a 1300 MHz) y el menú de la región en el emulador.

Todo explicado en [Novedades de la 0.6](manual/novidades-0-6.html) y en [Transmitir](manual/transmitir.html#regiao).

Archivo: `uv5r-mini-hacked-edition-v0.6.0-nrfb.bin` (radios NRFB V0.04 y V0.05), en la [versión hx-v0.6.0](https://github.com/fernandofatech/uv5r-mini-hacked/releases/tag/hx-v0.6.0).

## 0.5: tres lados y tres idiomas {#v0-5}

Probada en el ordenador, en el emulador y **en un radio real**. El bloqueo de transmisión, la confirmación física en MENU del actualizador y los canales y ajustes del radio no cambian; un radio que viene de la 0.4 empieza con los valores por defecto, que se comportan como la 0.4.

- **Lado C y vigilancia triple** (MENU 7): el radio mira A, B, A, C. `C = ATIVO` (MENU 7 5) y `TROCA C` (MENU 7 6).
- **Canal prioritario** (MENU 7 7, intervalo de 2 a 15 s en MENU 7 8).
- **Barrido por lista** (MENU 0 1 9) y los últimos hallazgos en pantalla (`ACHADOS`).
- **Espectro mini** (MENU 0 7 1 7) y **pantalla eco** (MENU 0 7 1 8, automática por debajo del 20 %); el porcentaje de batería ya no salta.
- **CW ID** (MENU 0 8 9): vacío por defecto, no se envía nada; solo dentro de 144-148 y 430-440 MHz.
- **TAREFAS** (tareas) separa `CPU` de `ESPERA`.
- **Portugués, inglés y español** (MENU 0 9 7). El portugués sigue por defecto.

Todo explicado en [Novedades de la 0.5](manual/novidades-0-5.html); pruébalo en el [simulador](simulador.html).

Archivo: `uv5r-mini-hacked-edition-v0.5.0-nrfb.bin` (radios NRFB V0.04 y V0.05), en la [versión hx-v0.5.0](https://github.com/fernandofatech/uv5r-mini-hacked/releases/tag/hx-v0.5.0).

## 0.4.1: firmware neutro {#v0-4-1}

La imagen es igual para todos: nada dentro de ella pertenece a una estación.

- **Pantalla de inicio:** `HACKED` grande con `HX EDITION`, las bandas y la versión. Póngale un nombre al radio en **MENU 0 9 2** (su indicativo, por ejemplo) y aparece grande en su lugar.
- **Barra superior:** el nombre que usted le dio, o `HACKED` mientras el radio tenga el nombre que inventó la primera vez.
- **`SOBRE`** (Acerca de): `HACKED EDITION` y el crédito al autor en líneas propias.
- Ningún indicativo, ubicación, lista de canales ni repetidoras viene en el firmware. Los canales y ajustes siguen siendo los de su radio.

Archivo: `uv5r-mini-hacked-edition-v0.4.1-nrfb.bin` (radios NRFB V0.04 y V0.05).

## 0.4: teclas nuevas {#v0-4}

Cambia las teclas y el menú. El bloqueo y el registro de ajustes son los mismos: canales, ajustes y `MAPA DE BOTÕES` (mapa de botones) sobreviven a la actualización.

- **Sin la tecla F.** Dígitos mantenidos: 1 espectro, 2 potencia, 3 squelch, 4 doble escucha, 5 tonos, 6 paso, 7 VOX, 8 reverso, 9 monitor, 0 radio FM. <kbd>*</kbd> mantenida es la búsqueda de tono, <kbd>V/M</kbd> mantenida copia el canal al VFO (en el VFO: guardar canal), <kbd>A/B</kbd> mantenida abre los ajustes rápidos.
- **MENU son los ajustes rápidos** del lado activo, un dígito cada uno. **MENU 0 es `MAIS`** (Más), el menú completo en nueve grupos, con rutas fijas.
- <kbd>=</kbd> escanea (mantenida: monitor), <kbd>#</kbd> mantenida bloquea las teclas, <kbd>#</kbd> con un toque es la ayuda.
- Dentro de una app no cambia nada.
- Pruebas en la computadora verifican que ninguna tecla haga dos cosas en la misma pantalla, que todo lo que hacía la F siga siendo accesible y que todo ítem del menú viejo esté en el nuevo.

## 0.3.1: correcciones de la prueba de la 0.3 {#v0-3-1}

- El Bluetooth queda como usted lo dejó: una app que enciende el enlace lo usa para sí y lo apaga 5 minutos después de quedar inactivo.
- <kbd>#</kbd> llega a las apps (calculadora, referencia de radioaficionado y otras); mantenida es la F.
- `SALVO` (Guardado) solo aparece cuando se grabó algo.
- Ayuda con `SETAS MAIS EXIT VOLTA` y líneas que no se cortan.
- Nombres y títulos de las apps en portugués y grupos revisados.
- El porcentaje de batería dentro del ícono de pila en todas las pantallas.

Probada en el radio: menú completo, 26 apps, escaneo y S-meter.

## 0.3: nueva apariencia {#v0-3}

Solo lo visual; ninguna tecla nueva.

- Pantalla principal en tarjetas, frecuencia en dígitos limpios de 20 píxeles, chips de modo, tono, desplazamiento y potencia en lugar fijo, `SEM TX` (sin TX) en ámbar fuera de las bandas.
- S-meter de 20 segmentos con marca de pico.
- Barra superior con el nombre del radio y la batería en color; barra de sugerencias abajo.
- Pantalla de transmisión (tiempo, micrófono, TOT) y rechazo explicado por extenso.
- Cuadro de atajos con el valor nuevo.
- Minúsculas y acentos en la fuente; dígitos "HX Digitos" hechos a partir de JetBrains Mono.
- Temas: Oscuro, Día, Noche, Cyber y diez tonos de un color.

El diseño en tarjetas está inspirado en Ferrite (ferritefw.dev); no se usa ningún código ni arte de él.

## 0.2.2: textos {#v0-2-2}

Correcciones de texto encontradas recorriendo pantalla por pantalla la 0.2.1: títulos que tocaban el texto de la derecha, la versión visible en `SOBRE`, valores del menú, ayuda que cabe en la pantalla, mensajes que no tapan otros.

## 0.2.1: correcciones de la 0.2 {#v0-2-1}

- S-meter estable: muestra el lado que de verdad recibe, retiene 1,5 s y queda en blanco en doble escucha o escaneo sin señal.
- `INFO SISTEMA` legible y en portugués.
- El resto de las pantallas en portugués.
- Apps del catálogo a la memoria externa por el cable.

## 0.2: portugués {#v0-2}

- Pantallas, menús, ayuda y rechazos en portugués.
- Apariencia más oscura y legible al sol, acento azul.
- S-meter y batería en porcentaje en la barra superior.
- La banda de cada lado en la pantalla principal (2M, 70CM, AER, MAR, WX, PMR...).
- Pantalla de inicio con la Quinta de Beethoven y una V en CW.
- **`DESVIO AUTO`** (desplazamiento automático) para repetidoras brasileñas.
- **`FAIXA`** y **`VARRE FAIXA`** (banda y escanear banda) en el escaneo.
- Apps por grupo.

## 0.1: base segura {#v0-1}

- Transmisión solo en 144-148 y 430-440 MHz: región fija en Brasil, sin modo desbloqueado y sin servicios locales.
- Sin transmisor de FM comercial.
- Las apps pasan por el mismo bloqueo, verificado en la frecuencia real de salida.
- Pruebas en la computadora que verifican todo eso.

Base: Open UV-5R Mini 1.0.26.
