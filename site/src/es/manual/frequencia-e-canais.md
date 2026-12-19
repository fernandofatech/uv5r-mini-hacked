---
title: Frecuencia y canales
description: Cómo ingresar frecuencias, alternar entre VFO y canal, guardar, nombrar y borrar canales en la Hacked Edition del UV-5R Mini.
group: Uso diario
order: 11
---
# Frecuencia y canales

## VFO y canal

Cada lado está en el **VFO** (frecuencia libre) o en un **canal** (memoria). <kbd>V/M</kbd> alterna. El radio guarda hasta **999 canales**, los mismos que CHIRP lee y graba.

## Ingresar una frecuencia

En el VFO, ingrese seis cifras: MHz y después kHz. `146520` va a 146,520 MHz, `439500` a 439,500 MHz.

Para más o menos decimales, use <kbd>*</kbd> como coma después de una a cuatro cifras de MHz y confirme con <kbd>MENU</kbd>: `1296*5` y MENU va a 1296,500 MHz.

<figure><img class="tela" src="../img/telas/v04_dicas_digitando.png" alt="Frecuencia en ingreso, 145.5 con guiones" width="240"><figcaption>Ingresando: las cifras que faltan aparecen como guiones</figcaption></figure>

<kbd>EXIT</kbd> borra lo ingresado. <kbd>▲</kbd> <kbd>▼</kbd> avanzan con el paso elegido (mantenga <kbd>6</kbd> para cambiar el paso, o MENU 6).

**Rango de recepción:** 18 a 660 MHz y 840 a 1300 MHz, lo que cubre el chip BK4819. Por encima de 660 MHz solo se escuchan señales fuertes. Las frecuencias a partir de 1000 MHz no se pueden guardar en un canal.

## Elegir un canal

En modo canal, ingrese el número con tres cifras (`012`) o use <kbd>▲</kbd> <kbd>▼</kbd>, que saltan los canales vacíos.

## Guardar el VFO en un canal

1. Ajuste el VFO como quiera: frecuencia, tonos, desplazamiento, potencia, ancho de banda.
2. Mantenga <kbd>V/M</kbd> (o MENU 8, SALVAR CANAL).
3. Elija el número con <kbd>▲</kbd> <kbd>▼</kbd> o ingresándolo. La pantalla dice `NOVO` (nuevo) para un canal vacío y `USADO` para uno que va a ser reemplazado.
4. <kbd>MENU</kbd> graba.

## Poner nombre

**MENU 0 2 4** (`NOME`, nombre) en el canal. Escriba como en un celular antiguo (vea [Teclas](teclas.html#digitando-texto)) y <kbd>MENU</kbd> graba.

Para que la pantalla muestre el nombre, el número o la frecuencia de cada lado: **MENU 0 2 8** (`MOSTRAR A COMO`) y **MENU 0 2 9** (`MOSTRAR B COMO`).

## Copiar un canal al VFO

Mantenga <kbd>V/M</kbd> estando en un canal (o MENU 0 3 6). El VFO recibe la frecuencia y los tonos del canal y usted puede modificarlos a gusto sin estropear la memoria.

## Borrar

**MENU 0 2 6** (`APAGAR`, borrar) borra el canal en el que usted está, después de confirmar con <kbd>MENU</kbd>.

## Zonas

Los canales se pueden agrupar en hasta 24 zonas, armadas en la computadora (CHIRP o la [página de canales de la herramienta](../ferramenta/remote.html)). **MENU 0 1 8** (`ZONA`) elige la zona en uso; la pantalla del canal muestra la zona al lado del número.

## Organizar en la computadora

Es mucho más rápido armar la lista de canales en la computadora. Vea [Computadora y CHIRP](computador.html).
