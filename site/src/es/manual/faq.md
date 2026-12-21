---
title: Preguntas frecuentes
description: Dudas comunes sobre la Hacked Edition del UV-5R Mini: licencia, transmisión, garantía, otros modelos, CHIRP y cómo ayudar.
group: Referencia
order: 32
---
# Preguntas frecuentes

Desde la v0.5 las pantallas del radio pueden estar en portugués (por defecto), inglés o español: MENU 0 9 7.

## ¿Se puede habilitar la transmisión en otras bandas?

No. El bloqueo es parte del firmware y no tiene menú, contraseña ni truco para desactivarlo. Desde la 0.6 se puede elegir la **región de radioaficionado** (MENU 0 9 8: Brasil, que es el valor de fábrica, o Región 1, 2 o 3), pero toda región transmite solo en bandas de radioaficionado; solo cambia la tabla. Vea [la región](transmitir.html#regiao). Cada uno opera dentro de su propia licencia.

¿Fuera de Brasil? El bloqueo es el mismo en todas partes: usted es responsable de cumplir las reglas de su país y los privilegios de su licencia.

## ¿Necesito licencia?

Para escuchar, no. Para transmitir en 144-148 y 430-440 MHz usted necesita el certificado de operador de estación de radioaficionado y el indicativo emitidos por Anatel.

## ¿Funciona en el UV-5R común, en el UV-K5 o en el UV-5R Mini con Hardware V1.0?

No. Es solo para el **UV-5R Mini con Hardware V1.7** (tipos NRF y NRFB). El hardware interno es otro en los demás.

## ¿Pierdo la garantía?

Probablemente. Cambiar el firmware es por su cuenta y riesgo.

## ¿Pierdo los canales?

No: la grabación no toca la memoria de canales. Aun así, haga el respaldo.

## ¿Puedo volver al firmware de fábrica?

Sí, con el mismo cable, con el firmware de fábrica y el cargador de MM9PDY. Vea [Instalar](../instalar.html#voltar-ao-firmware-de-fabrica).

## ¿CHIRP sigue funcionando?

Sí, con el driver Baofeng UV-5R Mini, por cable o por Bluetooth.

## ¿La 0.4 es segura?

Las teclas nuevas pasaron todas las pruebas en la computadora, pero todavía no se usaron en un radio. El bloqueo de transmisión es el mismo de la 0.3.1, que fue probada. Si prefiere el camino probado, quédese en la 0.3.1 por ahora.

## ¿Es gratis? ¿Puedo venderlo?

Es gratis. La licencia del proyecto original (MIT con Commons Clause) no permite vender el firmware ni un producto cuyo valor venga de él, y pide dar crédito a Open UV-5R Mini.

## ¿Cómo ayudo?

Pruebe y cuente qué pasó en un [reporte en GitHub](https://github.com/fernandofatech/uv5r-mini-hacked/issues): modelo, tipo (NRF o NRFB), versión y el paso a paso. Vea [Créditos](../creditos.html).

## ¿La 0.6 ya se probó en un radio? {#v06-segura}

Sí. La 0.6 y la 0.6.1 se probaron en un radio de verdad el 21/12/2026: el bloqueo de cada región en sus bordes, el aviso de licencia, la pantalla principal, todo el menú, las apps, el barrido, los idiomas, los temas y la actualización por parche. La 0.6.1 corrige los dos detalles que encontró esa prueba. Mira el [estado de las pruebas](../status.html).

## ¿Cómo cambio el idioma de las pantallas? {#idioma}

**MENU 0 9 7** (IDIOMA / LANGUAGE): portugués, inglés o español. Por defecto es portugués, también para quien actualiza.

## ¿El CW ID puede transmitir sin que yo quiera? {#cw-id}

No. Viene con el indicativo vacío, y vacío no se envía nada. Con el indicativo puesto (**MENU 0 8 9**), solo sale después de soltar el PTT, en el intervalo elegido y solo dentro de 144-148 y 430-440 MHz.
