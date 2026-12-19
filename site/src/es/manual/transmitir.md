---
title: Transmitir
description: El bloqueo de transmisión de la Hacked Edition del UV-5R Mini (144-148 y 430-440 MHz), repetidoras y desplazamiento automático, tonos, potencia, VOX, tiempo límite y la pantalla de transmisión.
group: Uso diario
order: 14
---
# Transmitir

## El bloqueo

El radio solo transmite en **144 a 148 MHz** y **430 a 440 MHz**, las bandas de radioaficionado de Brasil que cubre. El bloqueo verifica la frecuencia en la que la transmisión sale de verdad: con el desplazamiento de la repetidora, con el reverso, con el canal de TX separado. Vale también para CW, tonos, DTMF, APRS y para cualquier app.

¿Fuera de Brasil? El bloqueo es el mismo en todas partes: usted es responsable de cumplir las reglas de su país y los privilegios de su licencia.

Fuera de esas bandas el PTT se rechaza y la pantalla explica el motivo mientras el PTT esté presionado y 3 s más:

<div class="telas">
<figure><img class="tela" src="../img/telas/v03_recusado.png" alt="450,000 MHz está fuera de las bandas de radioaficionado de Brasil"><figcaption>Fuera de la banda</figcaption></figure>
<figure><img class="tela" src="../img/telas/v03_recusado_bateria.png" alt="Batería por debajo del 5 por ciento, cargue el radio para transmitir"><figcaption>Batería por debajo del 5 %</figcaption></figure>
<figure><img class="tela" src="../img/telas/v03_recusado_tot.png" alt="Se acabó el tiempo máximo de transmisión"><figcaption>Tiempo límite</figcaption></figure>
</div>

Otros motivos de rechazo: canal ocupado con el bloqueo de ocupado encendido (`SEM TX: OCUPADO`), actualización en curso, frecuencia sin calibración de potencia y canales marcados como solo recepción.

> [!NOTA]
> Para transmitir en radioaficionado usted necesita el certificado de operador y el indicativo de Anatel. Use su indicativo en los contactos.

## La pantalla de transmisión

<div class="telas">
<figure><img class="tela" src="../img/telas/v03_tx.png" alt="Pantalla TRANSMITINDO con tiempo, micrófono y TOT"><figcaption>Transmitiendo</figcaption></figure>
<figure><img class="tela" src="../img/telas/v03_tx_tot.png" alt="Transmitiendo con los últimos segundos del TOT en rojo"><figcaption>Últimos segundos en rojo</figcaption></figure>
<figure><img class="tela" src="../img/telas/v03_tx_1750.png" alt="Transmitiendo el tono de 1750 Hz"><figcaption>Tono de 1750 Hz</figcaption></figure>
</div>

Muestra cuánto tiempo lleva usted en el aire, el nivel del micrófono (**MENU 0 8 6** enciende o apaga el medidor) y la barra del tiempo límite (`de 2:00`). Con el PTT presionado, mantenga <kbd>=</kbd> para enviar el tono de 1750 Hz que abre algunas repetidoras.

## Repetidoras {#repetidoras}

El **DESVIO AUTO** (desplazamiento automático, **MENU 5 3**) propone el desplazamiento de la banda brasileña cuando usted ingresa una frecuencia en el VFO:

| Salida de la repetidora | Desplazamiento propuesto |
| --- | --- |
| 146,000 a 146,995 MHz | -600 kHz |
| 147,000 a 147,400 MHz | +600 kHz |
| 438 a 440 MHz | -5 MHz |
| otras | simplex |

Es solo una propuesta: el bloqueo vuelve a verificar la frecuencia en el PTT. Las repetidoras brasileñas no usan un tono único, así que el radio no pone tono por su cuenta. Use la búsqueda de tono (mantenga <kbd>*</kbd>) mientras la repetidora transmite.

Ajustes manuales en **MENU 5**: 1 dirección (+, - o ninguna), 2 offset, 3 desplazamiento automático, 4 reverso. **Mantenga 8** para el reverso: escuchar la entrada de la repetidora, útil para saber si la otra estación está a su alcance directo.

## Tonos

**Mantenga 5** o **MENU 4**: tono de recepción (el squelch solo abre con él), tono de transmisión, búsqueda de tono y dónde grabar el tono encontrado. Los dos aceptan CTCSS (50 tonos) y DCS (normal e invertido).

## Potencia

**Mantenga 2** alterna alta y baja (**MENU 2**). Los valores vienen de la calibración de fábrica de su radio.

## VOX

**Mantenga 7** enciende y apaga. Nivel y retardo en **MENU 0 8 2 2** y **0 8 2 3**. Todavía no probado en un radio.

## Tiempo límite

**MENU 0 8 1**: después de ese tiempo la transmisión se detiene sola. En los últimos segundos la barra se pone roja y el LED rojo parpadea.

## Roger, PTT ID y cola

**MENU 0 8 4** enciende el bip de fin de transmisión. **MENU 0 8 5 1** envía su código DTMF al comienzo, al final o en ambos. **MENU 0 8 8** ajusta la eliminación de cola.
