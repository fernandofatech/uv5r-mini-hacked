---
title: Instalar
description: Cómo grabar la Hacked Edition en el Baofeng UV-5R Mini con el cable K1, paso a paso, con respaldo previo y el camino de vuelta al firmware de fábrica.
nav: instalar
banner: mini
kicker: Instalación
---
# Instalar

> [!PERIGO]
> Grabar firmware puede dejar el radio sin funcionar. Usted lo hace bajo su propia cuenta y riesgo. Lea la página completa antes de empezar, haga el respaldo y tenga la batería cargada.

Hay dos caminos. Los dos usan el **cable K1 de dos pines** (el mismo del Baofeng UV-5R común). El puerto USB-C del Mini **solo carga la batería**: no sirve para grabar.

| Camino | Para quién | Situación |
| --- | --- | --- |
| [Desde el navegador](instalar-navegador.html) | quien quiere todo guiado, sin instalar nada | <span class="selo beta">beta</span> funciona en Chrome o Edge en una computadora |
| [Desde la computadora, con Python](#pelo-computador-com-python) | quien ya usa la terminal | el camino usado en las pruebas en el radio |

## Cuál es su radio {#qual-e-o-seu-radio}

El firmware está hecho para el UV-5R Mini que muestra **Hardware:V1.7** en MENU › Radio Info (en el firmware de fábrica). Existen dos tipos con ese hardware, y el archivo de uno **nunca** puede ir en el otro.

1. Apague el radio.
2. Mantenga presionada la tecla **8** y encienda. Durante cerca de un segundo aparece el tipo.
3. Anote lo que aparezca y la versión del firmware de fábrica (MENU › Radio Info, línea Firmware).

| El radio muestra | Firmware de fábrica | Tipo a elegir | Situación |
| --- | --- | --- | --- |
| 5RMINI NRFB | V0.05 | NRFB V0.05 | el tipo en que se probó la Hacked Edition |
| 5RMINI NRFB | V0.04 | NRFB V0.04 | funciona en el proyecto original; no probado aquí |
| 5RMINI NRF | V0.27 | NRF V0.27 | el tipo principal del proyecto original; no probado aquí |

> [!AVISO]
> Un radio NRFB V0.05 que recibe el archivo de la V0.04 borra su propio firmware y no enciende más. Verifique dos veces.

Los radios con Hardware V1.0 tienen un camino propio en el proyecto original y no se cubren aquí.

## Antes de grabar

1. **Cargue la batería.** Con menos del 20 % el radio rechaza las actualizaciones por partes, y una grabación interrumpida da trabajo.
2. **Haga el respaldo de canales y ajustes.** La forma más fácil es el [asistente del navegador](instalar-navegador.html#passo-backup), que lee todo por el cable y lo guarda en su computadora. CHIRP (driver Baofeng UV-5R Mini) también sirve: guarde el archivo `.img`.
3. **Sepa dónde está la calibración.** La calibración del radio (potencia y squelch de fábrica) está en la memoria externa, en un área que la grabación no toca. Aun así, la única copia es la que está en su radio. Quien quiera una copia completa de la memoria necesita abrir el radio y seguir la [ruta de rescate](https://github.com/MegaTheLEGEND/Open-UV5R-Mini/blob/main/docs/DUMP.md) del proyecto original.
4. **Cierre CHIRP** y cualquier otro programa que use el puerto del cable.

## Modo de actualización

Es el modo en que el radio acepta un firmware nuevo. Existe en el firmware de fábrica y sigue existiendo en la Hacked Edition.

1. Apague el radio y conecte bien el cable K1.
2. Mantenga presionadas **PTT-A** (el PTT de arriba) y la tecla **=** (la teclita del costado).
3. Encienda el radio y suelte las teclas cuando aparezca `UPDATE...`.

No toque el radio ni el cable hasta que se reinicie solo.

## Desde el navegador

El [asistente de instalación](instalar-navegador.html) hace, en orden: respaldo obligatorio, elección del tipo de radio, descarga del firmware de esta página, armado del archivo con su firmware de fábrica y grabación por el cable. No se envía nada a ningún servidor: todo corre en su navegador.

## Desde la computadora, con Python {#pelo-computador-com-python}

Necesita Python 3, el repositorio y tres archivos:

- el firmware de la Hacked Edition (`uv5r-mini-hacked-edition-v0.4.1-nrfb.bin`), de la [versión 0.4.1](https://github.com/fernandofatech/uv5r-mini-hacked/releases/tag/hx-v0.4.1);
- el firmware de fábrica de su tipo (`stock-nrfb-v0.05-hw1.7.ufw` en el caso del NRFB V0.05), de la [carpeta pública indicada por el proyecto original](https://github.com/MegaTheLEGEND/Open-UV5R-Mini#which-radio);
- el parche de vuelta al original de MM9PDY, de la carpeta [to-stock](https://github.com/pskillen/mm9pdy-firmware/tree/main/releases/baofeng-uv5rmini/to-stock).

Los dos últimos tienen código de Baofeng y por eso no están en este repositorio. El grabador verifica cada uno por SHA-256.

Guarde los dos archivos externos en `firmware/` y nuestro `.bin` en la carpeta del repositorio. Ejemplo para el NRFB V0.05:

```sh
git clone https://github.com/fernandofatech/uv5r-mini-hacked
cd uv5r-mini-hacked
pip3 install pyserial
# 1. o firmware de fábrica com o carregador do MM9PDY
python3 tools/ufwpatch.py apply firmware/uv5rmini-fw-to-stock-nrfb-v0.05-hw1.7-1.1.2.patch.json \
    firmware/stock-nrfb-v0.05-hw1.7.ufw -o base-nrfb05.ufw
# 2. o nosso firmware dentro dele, e a conferência
python3 tools/mkufw.py --base base-nrfb05.ufw --app uv5r-mini-hacked-edition-v0.4.1-nrfb.bin -o hacked-nrfb05.ufw
python3 tools/ufwcheck.py hacked-nrfb05.ufw --app uv5r-mini-hacked-edition-v0.4.1-nrfb.bin
# 3. a gravação (o programa pede o modo de atualização)
python3 -u tools/uv5r_flasher.py --cli --radio nrfb05 --loader-baud 9600 --port /dev/cu.usbserial-XXXX \
    --stock firmware/stock-nrfb-v0.05-hw1.7.ufw --firmware hacked-nrfb05.ufw
```

Cambie `/dev/cu.usbserial-XXXX` por el puerto de su cable (en Windows, algo como `COM5`). Ponga el radio en modo de actualización cuando el programa lo pida.

Si la grabación se detiene a la mitad: deje el cable, saque y vuelva a poner la batería, encienda **sin mantener ninguna tecla** (la pantalla queda apagada, el cargador está esperando) y ejecute el mismo comando de nuevo. Continúa desde donde se detuvo.

## Después de grabar

1. El radio se reinicia y muestra la pantalla de inicio de la Hacked Edition.
2. Abra **MENU 0 9 6** (`SOBRE`, Acerca de) y presione **1**: la línea de calibración tiene que decir `OK`. **No transmita** si no lo dice.
3. Revise los canales. Si algo desapareció, vuelva con el respaldo (paso 4 del asistente).
4. Lea el [mapa de teclas](manual/teclas.html): la 0.4 ya no tiene la tecla F.

## Actualizar después

Con la Hacked Edition ya en el radio, las próximas versiones entran **por partes, sin el modo de actualización**: solo se envía lo que cambió, por el cable o por Bluetooth, desde la [página de apps y sistema](ferramenta/remote.html#apps) o con `tools/radio_update.py`.

> [!NOTA]
> No se graba nada hasta que usted presione la **tecla MENU física del radio** en la pantalla `UPDATE AVAILABLE`. Las teclas enviadas por el cable o por Bluetooth no cuentan. La batería tiene que estar al 20 % o más, y el radio no transmite durante la actualización.

## Volver al firmware de fábrica

El mismo cable, el mismo modo de actualización, y en lugar de nuestro archivo va el firmware de fábrica con el cargador del parche de MM9PDY. El asistente del navegador tiene ese paso listo ([paso 4](instalar-navegador.html#passo-voltar)). Con Python:

```sh
python3 tools/uv5r_flasher.py --cli --radio nrfb05 --port /dev/cu.usbserial-XXXX \
    --stock firmware/stock-nrfb-v0.05-hw1.7.ufw \
    --firmware firmware/uv5rmini-fw-to-stock-nrfb-v0.05-hw1.7-1.1.2.patch.json
```

Canales, ajustes y calibración quedan como están.

## Descargas

La versión actual es la **[0.4.1](https://github.com/fernandofatech/uv5r-mini-hacked/releases/tag/hx-v0.4.1)**; las anteriores están en la [página de versiones](https://github.com/fernandofatech/uv5r-mini-hacked/releases). En cada una:

| Archivo | Qué es |
| --- | --- |
| `uv5r-mini-hacked-edition-v0.4.1-nrfb.bin` | el firmware de la Hacked Edition para radios NRFB (V0.04 y V0.05), solo con nuestro código y las bibliotecas Apache-2.0 de JieLi |
| `LICENSE.jieli` | la licencia de las bibliotecas de JieLi |
| `SHA256SUMS` | las sumas SHA-256 para verificar los archivos (`shasum -a 256 -c SHA256SUMS`) |

Los radios NRF V0.27 todavía no tienen archivo listo: use el [grabador completo de la herramienta](ferramenta/flash.html), que compila en el navegador.

El archivo `.ufw`, que es el que va al radio por el modo de actualización, se arma en el momento, en su computadora, juntando el `.bin` con **su** firmware de fábrica y el cargador de MM9PDY. No se publica porque lleva código de Baofeng. El asistente del navegador y `tools/mkufw.py` hacen ese armado solos.

## Problemas en la instalación

| Qué pasó | Qué hacer |
| --- | --- |
| "Failed to open port" o puerto ocupado | cierre CHIRP, monitores seriales y otras pestañas con la página del grabador |
| El radio no entra en `UPDATE...` | apáguelo, mantenga PTT-A y <kbd>=</kbd> antes de encender y suelte solo cuando la palabra esté en pantalla |
| Se detuvo a la mitad | saque y vuelva a poner la batería, encienda sin teclas y grabe de nuevo el mismo archivo |
| Enciende y se traba enseguida | mantenga PTT-A y <kbd>=</kbd> al encender: el modo de actualización viene antes que el resto del firmware |
| No enciende y PTT-A y <kbd>=</kbd> no muestran nada | solo la ruta de rescate del proyecto original, con el radio abierto |

Más casos en el [manual, en Problemas](manual/problemas.html).
