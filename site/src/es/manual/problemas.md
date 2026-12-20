---
title: Problemas
description: Qué hacer cuando el UV-5R Mini con la Hacked Edition no transmite, no graba, no enciende, no aparece en la computadora o el Bluetooth no conecta.
group: Referencia
order: 31
---
# Problemas

## Transmisión

| Qué pasa | Por qué y qué hacer |
| --- | --- |
| `NAO TRANSMITE` (no transmite) y una frase sobre las bandas | la frecuencia (ya con el desplazamiento) está fuera de las bandas de radioaficionado de la región elegida (Brasil de fábrica: 144-148 y 430-440 MHz). Revise el desplazamiento en MENU 5 y la región en MENU 0 9 8 |
| `SEM TX` en la tarjeta | el mismo motivo, avisado antes de que usted presione el PTT |
| `SEM TX: BATERIA FRACA` | batería por debajo del 5 %: cárguela |
| `SEM TX: OCUPADO` | el bloqueo de canal ocupado (MENU 0 8 7) está encendido y hay señal |
| La repetidora no abre | falta el tono: mantenga 5, o mantenga <kbd>*</kbd> mientras ella transmite para encontrar el tono. Algunas piden 1750 Hz: mantenga <kbd>=</kbd> mientras transmite |
| Se corta en medio de la conversación | tiempo límite (MENU 0 8 1) |
| SOBRE y 1 no muestra calibración OK | no transmita. Sin calibración el radio rechaza la transmisión |

## Recepción

| Qué pasa | Qué hacer |
| --- | --- |
| Solo ruido | squelch demasiado bajo: mantenga 3 y súbalo |
| No abre nada | squelch alto o tono de RX encendido (MENU 4 1) |
| S-meter fijo en S9 sin señal | el cable de programación en el conector K1 puede traer ruido: quite el cable |
| Banda aérea distorsionada | MENU 3 en AUTO o AM, y MENU 0 9 5 (corrección de AM) encendida |
| El escaneo no se detiene | squelch demasiado alto o el modo Búsqueda no elegido |

## Teclas

| Qué pasa | Qué hacer |
| --- | --- |
| `TRAVADO: SEGURE #` | las teclas están bloqueadas: mantenga <kbd>#</kbd> |
| Un dígito se volvió atajo sin querer | el atajo solo vale después de 0,7 s; ingrese más rápido |
| <kbd>=</kbd> o A/B hacen otra cosa | el MAPA DE BOTÕES (MENU 0 9 1 3) tiene una acción elegida |
| ¿Dónde está la tecla F? | no existe en la 0.4: vea la tabla "de dónde vino cada cosa" en [Teclas](teclas.html) |

## Computadora y grabación

| Qué pasa | Qué hacer |
| --- | --- |
| El puerto no aparece | el cable K1 necesita el driver (CH340, CP210x o Prolific). El USB-C del radio no sirve |
| "Failed to open port" | otro programa tiene el puerto: CHIRP, monitor, otra pestaña |
| El radio no responde al respaldo | tiene que estar encendido normalmente, en la pantalla principal, no en `UPDATE...` |
| La grabación se detuvo en el medio | saque y vuelva a poner la batería, encienda sin teclas y grabe de nuevo el mismo archivo |
| `UPDATE AVAILABLE` no aparece | el radio estaba en un menú: vuelva a la pantalla principal |
| Enciende y se cuelga | PTT-A y <kbd>=</kbd> al encender y grabación completa |
| Pantalla negra y nada responde | solo la ruta de rescate del proyecto original, con el radio abierto |

## Bluetooth

| Qué pasa | Qué hacer |
| --- | --- |
| No encuentra el radio | encienda MENU 0 5, BLUETOOTH. La radio FM apaga el Bluetooth mientras suena |
| Pide código y no lo acepta | abra BT SERIAL, presione 5 e ingrese el número que aparece en el radio |
| Emparejado con una versión antigua | quite el radio en la computadora o el celular y vuelva a emparejar |

## Se reinició solo

La línea de abajo dice `RESTARTED` o `CRASH` con un código. Después de dos reinicios seguidos el radio enciende en modo seguro, sin pantalla de inicio, sin FM en el VFO y sin Bluetooth automático. Anote el código y [abra un reporte](https://github.com/fernandofatech/uv5r-mini-hacked/issues).
