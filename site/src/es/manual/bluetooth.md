---
title: Bluetooth
description: Bluetooth de bajo consumo en la Hacked Edition del UV-5R Mini: búsqueda de dispositivos, baliza, enlace serie, CHIRP sin cable, emparejamiento con código y control remoto.
group: Funciones
order: 23
---
# Bluetooth

El UV-5R Mini tiene Bluetooth de bajo consumo (BLE). Todo está en **MENU 0 5** (BLUETOOTH).

| Ítem | Qué hace |
| --- | --- |
| BLUETOOTH | enciende o apaga el enlace que queda siempre disponible para dispositivos emparejados |
| BUSCA BLE (búsqueda BLE) | lista los dispositivos BLE alrededor, del más fuerte al más débil. MENU muestra detalles, 1 alterna búsqueda activa y pasiva, 0 borra |
| BT BEACON | el radio se vuelve una baliza: 1 nombre, 2 iBeacon, 3 Eddystone URL. MENU enciende y apaga, <kbd>▲</kbd> <kbd>▼</kbd> cambian el intervalo |
| BT SERIAL | una terminal en el enlace serie BLE. MENU escribe una línea |
| BT CHIRP | CHIRP sin cable, con `tools/ble_serial.py` en la computadora |
| INFO BT | el estado del Bluetooth |
| FIND HUB | experimental, apagado por defecto |

## Emparejar

1. Abra **BT SERIAL** o **BT CHIRP** y presione <kbd>5</kbd>: el modo de emparejamiento queda abierto durante 60 s (`PAIRING ON 59S`).
2. En la computadora o el celular, busque el radio y pida emparejar.
3. El radio muestra `KEY 123456` (su número). Ingrese ese número en el otro dispositivo.
4. Listo: `PAIRED, ENCRYPTED`. De ahí en adelante se reconecta solo, incluso después de apagarlo.

Por defecto solo los dispositivos emparejados usan el enlace serie, instalan apps o programan por Bluetooth. Para olvidar un dispositivo, quite el radio de la lista de ese dispositivo.

## El enlace que queda

Con **BLUETOOTH** encendido, un dispositivo emparejado encuentra el radio en cualquier momento, sin nombre en el aire y con una dirección que cambia cada 15 minutos. Al encender, el radio pasa 2 minutos aceptando emparejamiento con el código en la pantalla principal. Se apaga solo mientras suena la radio FM.

Una app que enciende el Bluetooth para sí misma (como REPETIDORAS) no cambia ese ajuste: apaga el enlace 5 minutos después de quedar inactivo.

## Qué se puede hacer por Bluetooth

- controlar el radio desde la [página remota](../ferramenta/remote.html#remote) (ver la pantalla y presionar teclas);
- instalar y actualizar apps y el sistema (con la confirmación en el MENU del radio);
- programar canales con CHIRP mediante `tools/ble_serial.py`.

Probado en un radio con una computadora Windows. Con celular todavía no se probó.
