---
title: Novedades de la 0.5
description: Lo que añade la Hacked Edition 0.5 del UV-5R Mini: lado C y vigilancia triple, canal prioritario, barrido por lista, espectro mini, batería, CW ID, TAREFAS e idioma.
group: Uso diario
order: 16
---
# Novedades de la 0.5 <span class="selo teste">0.5</span>

> [!AVISO]
> La 0.5 se probó en el ordenador y en el emulador, **aún no en un radio**. Si quieres lo que ya pasó en un radio, quédate en la 0.3.1. Puedes probarlo todo en el [simulador](../simulador.html).

Todo lo que añade la 0.5, con su camino en el menú. El bloqueo de transmisión, los canales y los ajustes de tu radio no cambian; un radio que viene de la 0.4 empieza con los valores por defecto, que se comportan como la 0.4.

## Lado C y vigilancia triple {#vigia}

**MENU 7 es VIGIA.** El lado C es un tercer VFO o canal solo para escuchar. En la vigilancia triple el radio mira **A, B, A, C** (250 ms en el lado activo, 120 ms en cada uno de los otros). Las teclas y el PTT actúan en A y B.

- **MENU 7 5** `C = ATIVO`: copia el lado activo al C.
- **MENU 7 6** `TROCA C`: intercambia el C con el lado activo. Así se edita el C o se transmite en él.
- Un lado puede quedar **mudo** (vigilado: una señal solo aparece como `C: SINAL`, sin detenerse) o apagado.
- Mantener <kbd>4</kbd> sigue encendiendo y apagando la escucha.

<div class="telas"><figure><img class="tela" src="../img/telas/v05_vigia.png" alt="Menú VIGIA con los tres lados" width="240"><figcaption>MENU 7: VIGIA</figcaption></figure><figure><img class="tela" src="../img/telas/v05_principal_3_lados.png" alt="Pantalla principal con los lados A, B y C" width="240"><figcaption>Tres lados en pantalla</figcaption></figure></div>

## Canal prioritario {#prioritario}

**MENU 7 7**: <kbd>MENU</kbd> ahí guarda el canal actual como prioritario; ◀ ▶ eligen otro. Durante la escucha o el barrido el radio mira ese canal cada **2, 3, 5, 10 o 15 s** (**MENU 7 8**) y se queda en él mientras haya señal. Cualquier tecla o el PTT lo terminan.

## Barrido por lista y hallazgos {#lista}

**MENU 0 1 9** elige qué recorre el barrido: solo la **zona** del lado, solo los canales **marcados para el barrido**, o **todos**. Mientras barre, la otra tarjeta muestra las últimas cuatro paradas (`ACHADOS 2`, hallazgos): frecuencia o canal, y cuántas veces paró ahí.

<div class="telas"><figure><img class="tela" src="../img/telas/v05_varredura_achados.png" alt="Barrido con la lista de hallazgos" width="240"><figcaption>ACHADOS (hallazgos)</figcaption></figure></div>

## Espectro mini {#espectro}

**MENU 0 7 1 7** (LAYOUT): 30 barras alrededor de la frecuencia en lugar de la otra tarjeta. Solo aparece sin escucha doble o triple, sin barrido y sin nada recibiéndose.

<div class="telas"><figure><img class="tela" src="../img/telas/v05_espectro_mini.png" alt="Espectro mini en la pantalla principal" width="240"><figcaption>Espectro mini</figcaption></figure></div>

## Batería y pantalla eco {#bateria}

El porcentaje de batería ya no salta: solo cambia después de que la lectura se quede 2 puntos lejos durante **10 s** (30 s para subir, 10 s en el cargador).

**MENU 0 7 1 8** enciende la **pantalla eco**: marco ámbar y la pantalla principal redibujada como mucho dos veces por segundo. Se enciende sola por debajo del **20 %** de batería.

<div class="telas"><figure><img class="tela" src="../img/telas/v05_tela_eco.png" alt="Pantalla eco con marco ámbar" width="240"><figcaption>Pantalla eco</figcaption></figure></div>

## CW ID {#cw-id}

**MENU 0 8 9**: tu indicativo en Morse, a 20 palabras por minuto, después de soltar el PTT, cada **5 a 30 min**.

- Viene **vacío**: con el indicativo vacío **no se envía nada**.
- Solo sale **dentro de 144-148 y 430-440 MHz**, por el mismo camino y con el mismo bloqueo de transmisión del PTT.

<div class="telas"><figure><img class="tela" src="../img/telas/v05_cw_id.png" alt="Página CW ID con el indicativo vacío" width="240"><figcaption>MENU 0 8 9</figcaption></figure><figure><img class="tela" src="../img/telas/v05_cw_id_intervalo.png" alt="Intervalo del CW ID" width="240"><figcaption>Intervalo</figcaption></figure></div>

## TAREFAS (tareas): CPU y ESPERA {#tarefas}

**MENU 0 9 4**: la pantalla de tareas mostraba la CPU al 99 % porque contaba el tiempo esperando a los circuitos del radio. Ahora son dos números: `CPU x%` (trabajo real) y `ESPERA y%` (esperas). Los nombres de las apps salen en el idioma elegido.

<div class="telas"><figure><img class="tela" src="../img/telas/v05_tarefas_execucao.png" alt="Pantalla TAREFAS con CPU y ESPERA" width="240"><figcaption>TAREFAS</figcaption></figure></div>

## Idioma {#idioma}

**MENU 0 9 7** (IDIOMA / LANGUAGE): **portugués** (por defecto, también para quien actualiza), **inglés** o **español**. Cambia menús, ayuda, pistas, avisos, los motivos por los que el PTT no transmitió, los ajustes rápidos, los grupos de MAIS y los nombres de las apps. La fuente ganó Ñ, ¡ y ¿.

<div class="telas"><figure><img class="tela" src="../img/telas/v05_menu_english.png" alt="Menú en inglés" width="240"><figcaption>English</figcaption></figure><figure><img class="tela" src="../img/telas/v05_idioma_espanol.png" alt="Página de idioma en español" width="240"><figcaption>Español</figcaption></figure></div>

## Tabla de caminos {#caminhos}

| Camino | Qué es |
| --- | --- |
| MENU 7 | VIGIA: un lado, dos en pantalla, escucha doble, escucha triple |
| MENU 7 5 | C = ATIVO (C = activo) |
| MENU 7 6 | TROCA C (intercambiar C) |
| MENU 7 7 | canal prioritario |
| MENU 7 8 | intervalo del prioritario (2 a 15 s) |
| MENU 0 1 9 | lista del barrido: zona, marcados, todos |
| MENU 0 7 1 7 | LAYOUT: espectro mini |
| MENU 0 7 1 8 | pantalla eco |
| MENU 0 8 9 | CW ID: indicativo e intervalo |
| MENU 0 9 4 | TAREFAS (tareas) |
| MENU 0 9 7 | idioma |
