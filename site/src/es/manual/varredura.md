---
title: Escaneo
description: Escaneo de VFO y de canales, elección de banda (aviación, 2 m, marina, 70 cm y otras), escaneo dentro de la banda, saltos y zonas en la Hacked Edition del UV-5R Mini.
group: Uso diario
order: 13
---
# Escaneo

## Encender y apagar

Toque <kbd>=</kbd>. La barra de arriba muestra la lupa y la tarjeta dice `VARRENDO` (escaneando). Toque <kbd>=</kbd> de nuevo para detenerse donde está, o <kbd>EXIT</kbd> para detenerse y volver a donde empezó. También en **MENU 0 1 2**.

- **En el VFO** el radio avanza paso a paso dentro del rango de escaneo.
- **En modo canal** pasa por los canales marcados para escaneo (**MENU 0 1 7** marca o desmarca el canal actual) y, si hay una zona elegida, solo por los canales de ella.

<div class="telas">
<figure><img class="tela" src="../img/telas/v04_dicas_varrendo.png" alt="Escaneo en curso en el VFO"><figcaption>Escaneando en el VFO</figcaption></figure>
<figure><img class="tela" src="../img/telas/v03_varredura.png" alt="Escaneo de canales detenido en un canal con nombre"><figcaption>Escaneo de canales</figcaption></figure>
</div>

## Mientras escanea

| Tecla | Hace |
| --- | --- |
| <kbd>▲</kbd> <kbd>▼</kbd> | siguen y eligen la dirección |
| <kbd>0</kbd> | salta lo que está sonando ahora |
| <kbd>1</kbd> | borra todos los saltos |
| <kbd>=</kbd> | se detiene aquí |
| <kbd>EXIT</kbd> | se detiene y vuelve al comienzo |

## Cuándo detenerse y cuándo seguir

**MENU 0 1 3** (`MODO DE VARREDURA`, modo de escaneo):

| Modo | Comportamiento |
| --- | --- |
| Tiempo | se detiene en la señal y sigue después de 5 s, con o sin señal |
| Portadora | se detiene en la señal y sigue 2 s después de que desaparece |
| Búsqueda | se detiene en la primera señal y se queda |

**MENU 0 1 6** (`TEMPO DE PULO`, tiempo de salto) indica cuánto tiempo queda afuera lo que usted saltó con <kbd>0</kbd>: hasta apagar el radio, o 5, 10 o 15 minutos.

## Bandas

**MENU 0 1 4** (`FAIXA`, banda) lleva el VFO al comienzo de una banda ya con el modo y el paso correctos. La tabla es la de las bandas que se escuchan en Brasil:

| Banda | Desde | Hasta | Modo | ¿Transmite? |
| --- | --- | --- | --- | --- |
| PX (CB) | 26,965 | 27,405 | AM | no |
| 10 m | 28,000 | 29,700 | USB | no (el radio no transmite en HF) |
| 6 m | 50 | 54 | FM | no |
| Radio FM | 76 | 108 | FM ancha | no |
| Radionavegación aérea | 108 | 117,975 | AM | no |
| Aérea VHF | 118 | 136,975 | AM | no |
| Satélites meteorológicos | 137 | 138 | FM | no |
| Satélites 2 m | 145,8 | 146 | FM angosta | **sí** |
| 2 m | 144 | 148 | FM angosta | **sí** |
| Marina | 156 | 162,025 | FM | no |
| NOAA | 162,400 | 162,550 | FM | no |
| Servicios VHF | 148 | 174 | FM angosta | no |
| Aérea militar | 225 | 399,975 | AM | no |
| Radiosondas | 400 | 406 | FM | no |
| Satélites 70 cm | 435 | 438 | FM angosta | **sí** |
| 70 cm | 430 | 440 | FM angosta | **sí** |
| PMR446 | 446,000 | 446,200 | FM angosta | no |
| FRS/GMRS | 462,550 | 467,725 | FM angosta | no |
| Servicios UHF | 406 | 470 | FM angosta | no |
| 23 cm | 1240 | 1300 | FM | no (solo señales fuertes) |

Valores en MHz. La banda en la que está el VFO aparece en la tarjeta (`2M`, `70CM`, `AER`, `MAR`, `WX`, `PMR`...).

## Escanear solo dentro de la banda

Con **MENU 0 1 5** (`VARRE FAIXA`, escanear banda) encendido, un escaneo de VFO queda limitado a la banda en la que empezó. Ejemplo: vaya a 118 MHz con FAIXA › Aérea VHF, encienda VARRE FAIXA y toque <kbd>=</kbd>: el radio solo pasa por la banda aérea.

## Búsqueda de tono

Para descubrir el tono CTCSS o DCS que usa una estación: en el VFO, mantenga <kbd>*</kbd> mientras ella transmite (o MENU 4 3). **MENU 4 4** decide si el tono encontrado va al RX, al TX o a ambos.

## Consejos

- Un squelch demasiado alto hace que el escaneo pase por encima de señales débiles; demasiado bajo hace que se detenga en el ruido. Empiece en 3.
- Para escuchar los dos lados sin escanear, use la [doble escucha](escuta-dupla.html).
- La app ESPECTRO (mantenga <kbd>1</kbd>) muestra de una sola vez la actividad alrededor de la frecuencia.
