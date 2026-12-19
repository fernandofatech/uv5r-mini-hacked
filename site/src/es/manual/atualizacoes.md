---
title: Actualizaciones
description: Cómo actualizar la Hacked Edition del UV-5R Mini por partes, por cable o Bluetooth, y por qué el radio pide la tecla MENU física.
group: Funciones
order: 25
---
# Actualizaciones

## Primera instalación

La primera vez es siempre por el **modo de actualización** (PTT-A y <kbd>=</kbd> al encender). Vea [Instalar](../instalar.html).

## Después: por partes

Con la Hacked Edition ya en el radio, una versión nueva entra **por partes**: solo se envían los trozos que cambiaron, comprimidos, y el radio arma el sistema nuevo, lo verifica byte por byte y solo entonces lo cambia. Un corte de energía en el medio continúa en el próximo encendido.

1. Radio encendido en la **pantalla principal** (no en un menú), batería con **20 % o más**.
2. Abra la [página de apps y sistema](../ferramenta/remote.html#apps), conecte por cable o Bluetooth y mande actualizar. O `tools/radio_update.py all`.
3. El radio muestra `UPDATE AVAILABLE` con lo que cambió.
4. **Presione MENU en el propio radio.** Las teclas enviadas por cable o Bluetooth no cuentan: es a propósito, para que ningún programa grabe nada sin que usted tenga el radio en la mano.
5. El radio se reinicia en la versión nueva.

La pregunta desaparece a los 2 minutos si nadie responde. Durante la actualización el radio no transmite. El estante de apps pide un segundo MENU justo después del sistema.

## Qué se conserva

Canales, ajustes, zonas, tema, nombre del radio, MAPA DE BOTÕES (mapa de botones) y la calibración quedan como estaban.

## Si algo sale mal

`UPDATE FAILED` o un sistema que enciende y se cuelga: mantenga PTT-A y <kbd>=</kbd> al encender y haga la grabación completa. El modo de actualización nunca se sobrescribe con la actualización por partes.
