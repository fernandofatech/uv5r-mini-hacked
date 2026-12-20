---
title: Apps
description: Las apps de la Hacked Edition del UV-5R Mini en cinco grupos (radio, escaneo, escucha, herramientas y sistema), qué hace cada una y cómo instalar otras desde el estante.
group: Funciones
order: 21
---
# Apps

Las apps están en **MENU 0 6** (APPS), en cinco grupos. La etiqueta a la derecha de cada línea indica el grupo: `RAD`, `VAR`, `ESC`, `FER`, `SIS`. Las apps de escucha también aparecen en **MENU 0 4** y las de Bluetooth en **MENU 0 5**.

<div class="telas">
<figure><img class="tela" src="../img/telas/v031_apps.png" alt="Lista de apps con las etiquetas de los grupos"><figcaption>La lista de apps</figcaption></figure>
<figure><img class="tela" src="../img/telas/v031_titulo_espectro.png" alt="Barra de título de la app ESPECTRO+"><figcaption>Títulos en portugués</figcaption></figure>
</div>

Dentro de cualquier app, mantenga <kbd>LAMP</kbd> para ver sus teclas. <kbd>EXIT</kbd> sale. Un toque en <kbd>#</kbd> es el <kbd>#</kbd> de la app; mantener <kbd>#</kbd> activa la F de la app.

## Radio (RAD)

| App | Qué hace |
| --- | --- |
| RADIO FM | FM comercial con RDS ([detalles](radio-fm.html)) |
| CANAIS (canales) | la lista de canales; MENU elige uno |
| COPIA FREQ (copia de frecuencia) | lee la frecuencia y el tono de un radio que transmite cerca y los pone en el VFO |
| MARITIMO (marino) | los canales de la banda marina, solo recepción |
| ZONAS | elige y arma zonas de canales |

## Escaneo (VAR)

| App | Qué hace |
| --- | --- |
| ESPECTRO | 64 pasos alrededor del VFO. Los dígitos cambian el centro, <kbd>*</kbd> <kbd>#</kbd> el paso, <kbd>▲</kbd> <kbd>▼</kbd> se mueven, <kbd>=</kbd> escucha el centro, MENU va al pico |
| ESPECTRO+ | espectro con más funciones |
| CASCATA (cascada) | el espectro a lo largo del tiempo |
| LISTA FREQ (lista de frecuencias) | lista de frecuencias para escanear |

## Escucha (ESC)

| App | Qué hace |
| --- | --- |
| MEDIDOR | medidor de señal grande: dBm, unidades S, pico (<kbd>#</kbd> borra), historial y sonido de tic |
| OUVIDOS (escuchados) | lo último que se escuchó, hace cuánto tiempo y durante cuánto tiempo |
| METEOROLOGIA | los canales del clima, con el más fuerte destacado |
| MORSE | lee y entrena CW |
| APRS | recibe paquetes y envía su baliza (solo dentro de las bandas de TX) |
| SUB-GHZ | recibe controles remotos de 433 MHz (solo recepción) |
| SAT, MPT 1327, MDC ID | satélites, sistemas troncalizados e identificación MDC, cuando están instaladas |

<div class="telas">
<figure><img class="tela" src="../img/telas/app_spectrum.png" alt="App ESPECTRO"><figcaption>ESPECTRO</figcaption></figure>
<figure><img class="tela" src="../img/telas/app_meter.png" alt="App MEDIDOR con -87 dBm"><figcaption>MEDIDOR</figcaption></figure>
<figure><img class="tela" src="../img/telas/app_heard.png" alt="App OUVIDOS con la lista de lo escuchado"><figcaption>OUVIDOS</figcaption></figure>
<figure><img class="tela" src="../img/telas/app_weather.png" alt="App METEOROLOGIA"><figcaption>METEOROLOGIA</figcaption></figure>
<figure><img class="tela" src="../img/telas/app_morse.png" alt="App MORSE"><figcaption>MORSE</figcaption></figure>
<figure><img class="tela" src="../img/telas/app_channels.png" alt="App CANAIS"><figcaption>CANAIS</figcaption></figure>
</div>

## Herramientas (FER)

Calculadora, cronómetro, metrónomo, referencia de radioaficionado, nivel, antena y juegos (Snake y otros). Las apps sin grupo propio caen aquí.

## Sistema (SIS)

| App | Qué hace |
| --- | --- |
| INFO SISTEMA | batería, calibración (`CALIB OK`), memoria, canales usados, bloqueo, tiempo encendido, versión y build. También en SOBRE y <kbd>1</kbd> |
| TAREFAS (tareas) | apps abiertas en segundo plano |
| FIND HUB | experimental, apagado por defecto |

<figure><img class="tela" src="../img/telas/app_sysinfo.png" alt="Pantalla INFO SISTEMA" width="240"><figcaption>INFO SISTEMA</figcaption></figure>

## Instalar otras apps (el estante)

Además de las que vienen en el firmware, la comunidad del proyecto original mantiene decenas de apps en el repositorio [UV-5R-Mini-Apps](https://github.com/MegaTheLEGEND/UV-5R-Mini-Apps). Se cargan en la memoria externa del radio, sin volver a grabar el firmware:

1. Radio encendido en la pantalla principal, cable conectado (o Bluetooth emparejado).
2. Abra la [página de apps](../ferramenta/remote.html#apps) en Chrome o en Edge.
3. Conecte, elija las apps y mande instalar.
4. Presione **MENU en el radio** cuando lo pida.

Desde la terminal, `tools/radio_update.py shelf` hace lo mismo. Toda app pasa por el mismo bloqueo de transmisión: ninguna puede transmitir fuera de las bandas de radioaficionado de la región elegida, y ninguna app puede cambiar la región.

## App inicial

**MENU 0 9 3** elige una app para que sea la pantalla de entrada del radio (por ejemplo, el MEDIDOR para quien hace cacería del zorro).
