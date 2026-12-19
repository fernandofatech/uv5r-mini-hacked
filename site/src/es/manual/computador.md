---
title: Computadora y CHIRP
description: Respaldo, CHIRP por cable y por Bluetooth, página de canales, control remoto e imagen de inicio del UV-5R Mini con la Hacked Edition.
group: Funciones
order: 24
---
# Computadora y CHIRP

Todo por el **cable K1** (el USB-C solo carga) o por Bluetooth emparejado. Cierre un programa antes de abrir otro: solo uno usa el puerto a la vez.

## Respaldo y restauración

El [asistente del navegador](../instalar-navegador.html#passo-backup) lee canales, VFOs, ajustes, DTMF y zonas y guarda un `.json` exacto y un `.csv` de CHIRP. El paso 4 del mismo asistente restaura el `.json`, grabando solo los bloques que cambiaron y verificando cada uno.

## CHIRP

El firmware habla el mismo protocolo que el driver **Baofeng UV-5R Mini** de CHIRP, a 115200 baudios, en cualquier pantalla. Radio encendido, cable conectado, CHIRP › Radio › Descargar desde el radio. Por Bluetooth, use `tools/ble_serial.py` como puente.

## Página de canales, apps y herramientas

La [herramienta del proyecto](../ferramenta/remote.html) (en inglés) tiene:

- **Remote:** la pantalla del radio en la computadora, con las teclas;
- **Channels:** editor de canales y zonas, importación de CSV de CHIRP;
- **Apps:** instalar, actualizar y quitar apps y el sistema;
- **Tools:** ajustes y la imagen de inicio.

El grabador completo, que compila el firmware en el navegador con las funciones que usted elija, está en [ferramenta/flash.html](../ferramenta/flash.html).

## Desde la terminal

| Comando | Para qué |
| --- | --- |
| `python3 tools/radiomon.py serve --port PORTA` | monitor remoto (pantalla, estado, teclas) |
| `python3 tools/radio_update.py all --port PORTA --image novo.bin --from atual.bin` | actualización por partes |
| `python3 tools/radio_update.py shelf --port PORTA` | apps del estante a la memoria externa |
| `python3 tools/uv5r_flasher.py --cli ...` | grabación completa por el modo de actualización |
