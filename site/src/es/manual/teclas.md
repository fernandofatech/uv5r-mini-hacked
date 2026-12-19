---
title: Teclas
description: Mapa completo de las teclas de la versión 0.4 de la Hacked Edition del UV-5R Mini: tocar, mantener, atajos de dígito, escaneo, apps y de dónde vino cada función de la antigua tecla F.
group: Uso diario
order: 10
---
# Teclas

La 0.4 ya no tiene la tecla F. Lo que hacía pasó a ser un dígito mantenido, una tecla mantenida, la tecla <kbd>=</kbd> o una línea del menú. El esquema está inspirado en el de Ferrite, escrito de nuevo para este radio.

## Pantalla principal

| Tecla | Tocar | Mantener |
| --- | --- | --- |
| <kbd>MENU</kbd> | ajustes rápidos del lado activo (MENU 1 a 9) | MAIS (más), el menú completo (lo mismo que MENU 0) |
| <kbd>A/B</kbd> | cambia el lado activo | ajustes rápidos (como MENU) |
| <kbd>V/M</kbd> | VFO o canal | en canal: copia el canal al VFO. En VFO: SALVAR CANAL (guardar canal) |
| <kbd>=</kbd> | enciende o apaga el escaneo | monitor mientras se mantiene |
| <kbd>#</kbd> | ayuda de las teclas | bloquea o desbloquea las teclas (1 s) |
| <kbd>*</kbd> | ancho de banda (ancho o angosto) | búsqueda de tono (solo en el VFO) |
| <kbd>LAMP</kbd> | linterna | ayuda |
| <kbd>0</kbd> a <kbd>9</kbd> | ingresa frecuencia o número de canal | atajo (0,7 s), tabla abajo |
| <kbd>▲</kbd> <kbd>▼</kbd> | frecuencia o canal | |
| <kbd>EXIT</kbd> | borra lo ingresado | |

## Dígitos mantenidos

Una caja en el medio de la pantalla muestra el valor nuevo, por ejemplo `Segure 2 · Potência · Alta` (mantenga 2, potencia, alta).

| Dígito | Hace |
| --- | --- |
| <kbd>1</kbd> | abre el ESPECTRO |
| <kbd>2</kbd> | potencia alta o baja |
| <kbd>3</kbd> | squelch (abre el ítem ya en edición; <kbd>▲</kbd> <kbd>▼</kbd> cambian) |
| <kbd>4</kbd> | doble escucha |
| <kbd>5</kbd> | página TONS (tonos: RX, TX, búsqueda de tono) |
| <kbd>6</kbd> | paso siguiente |
| <kbd>7</kbd> | VOX enciende o apaga |
| <kbd>8</kbd> | reverso (intercambia RX y TX de la repetidora) |
| <kbd>9</kbd> | monitor |
| <kbd>0</kbd> | radio FM |

<div class="telas">
<figure><img class="tela" src="../img/telas/v04_atalho_2_potencia.png" alt="Caja Segure 2, potencia alta"><figcaption>Mantenga 2: potencia</figcaption></figure>
<figure><img class="tela" src="../img/telas/v04_atalho_4_escuta.png" alt="Caja Segure 4, doble escucha encendida"><figcaption>Mantenga 4: doble escucha</figcaption></figure>
<figure><img class="tela" src="../img/telas/v04_atalho_6_passo.png" alt="Caja Segure 6, paso de 12,5 kHz"><figcaption>Mantenga 6: paso</figcaption></figure>
<figure><img class="tela" src="../img/telas/v04_atalho_7_vox.png" alt="Caja Segure 7, VOX encendido"><figcaption>Mantenga 7: VOX</figcaption></figure>
<figure><img class="tela" src="../img/telas/v04_atalho_8_reverso.png" alt="Caja Segure 8, reverso activado"><figcaption>Mantenga 8: reverso</figcaption></figure>
<figure><img class="tela" src="../img/telas/v04_atalho_9_monitor.png" alt="Caja Segure 9, monitor encendido"><figcaption>Mantenga 9: monitor</figcaption></figure>
</div>

El dígito solo se vuelve atajo después de 0,7 s. Si ingresa un número despacio, los demás dígitos se siguen ingresando normalmente. Con algo ya ingresado, mantener un dígito solo ingresa el dígito.

## Escaneando

| Tecla | Hace |
| --- | --- |
| <kbd>▲</kbd> <kbd>▼</kbd> | siguen en esa dirección (y cambian la dirección) |
| <kbd>0</kbd> | salta la frecuencia o el canal donde se detuvo |
| <kbd>1</kbd> | borra los saltos |
| <kbd>=</kbd> | detiene el escaneo donde está |
| <kbd>EXIT</kbd> | detiene y vuelve a donde empezó |

## Teclas bloqueadas

Mantenga <kbd>#</kbd> durante 1 segundo. La barra de arriba muestra el candado y la de sugerencias dice `# Segure p/ destravar` (mantenga para desbloquear). El PTT sigue funcionando, a menos que TRAVA DE PTT (bloqueo de PTT, MENU 0 9 1 2) esté encendida. El bloqueo automático está en MENU 0 9 1 1.

<figure><img class="tela" src="../img/telas/v04_dicas_travado.png" alt="Pantalla principal con las teclas bloqueadas" width="240"><figcaption>Teclas bloqueadas</figcaption></figure>

## En el menú

<kbd>MENU</kbd> abre AJUSTES del lado activo. Un dígito elige y abre la línea, <kbd>▲</kbd> <kbd>▼</kbd> se mueven, <kbd>MENU</kbd> abre o graba, <kbd>EXIT</kbd> vuelve un nivel. Detalles en [Menú](menu.html).

## Dentro de una app

Igual que en la 0.3.1: un toque en <kbd>#</kbd> es el <kbd>#</kbd> de la app (por ejemplo, borrar en la calculadora). Mantener <kbd>#</kbd> enciende y apaga la F de la app, y F+<kbd>▲</kbd> / F+<kbd>▼</kbd> envían <kbd>#</kbd> y <kbd>*</kbd>. Dentro de una app el bloqueo de teclas es <kbd>*</kbd> mantenido. Con las teclas bloqueadas, <kbd>#</kbd> mantenido desbloquea en cualquier pantalla. Mantenga <kbd>LAMP</kbd> para ver las teclas de la app.

<figure><img class="tela" src="../img/telas/v04_ajuda_app.png" alt="Ayuda de teclas dentro de la app CALCULADORA" width="240"><figcaption>Ayuda dentro de una app</figcaption></figure>

## Escribiendo texto

Los nombres de canal y otros campos de texto usan el teclado como un celular antiguo:

| Tecla | En el campo de texto |
| --- | --- |
| <kbd>2</kbd> a <kbd>9</kbd> | letras (2 = A B C 2, 7 = P Q R S 7, 9 = W X Y Z 9). Presione de nuevo en hasta 1 s para la siguiente |
| <kbd>0</kbd> | espacio, después 0 |
| <kbd>1</kbd> | signos `. - / , ? ! ' + # * ( )`, después 1 |
| <kbd>#</kbd> | alterna letras y números (`ABC` o `123`) |
| <kbd>*</kbd> | borra el último carácter |
| <kbd>▲</kbd> <kbd>▼</kbd> | cambian el último carácter |
| <kbd>MENU</kbd> | listo (graba) |
| <kbd>EXIT</kbd> | cancela |

## El MAPA DE BOTÕES

En **MENU 0 9 1 3** usted elige qué hacen el <kbd>=</kbd> (toque, doble toque y mantenido), la linterna y <kbd>A/B</kbd>, <kbd>V/M</kbd> y <kbd>MENU</kbd> mantenidos. Cuando una acción está elegida ahí, vale en lugar de las tablas de arriba. Sin elección, la línea muestra `PADRAO` (predeterminado).

## De dónde vino cada cosa (para quien viene de la 0.3.1)

| Hasta la 0.3.1 | En la 0.4 |
| --- | --- |
| <kbd>#</kbd> (F) | ya no existe fuera de las apps; <kbd>#</kbd> tocado abre la ayuda |
| F 1 / mantener 1: paso | mantener 6, o MENU 6 |
| F 2 / mantener 2: lado A/B | A/B, o MENU 0 2 2 |
| F 3 / mantener 3: VFO/canal | V/M, o MENU 0 2 1 |
| F 4 / mantener 4: copia de frecuencia | MENU 0 3 2 |
| F 5 / mantener 5: espectro | mantener 1, o MENU 0 3 1 |
| F 6 / mantener 6: potencia | mantener 2, o MENU 2 |
| F 7: VOX | mantener 7, o MENU 0 8 2 1 |
| F 8 / mantener 8: doble escucha | mantener 4, o MENU 7 |
| F 9 / mantener 9: monitor | mantener 9, <kbd>=</kbd> mantenido, o MENU 0 3 7 |
| F 0 / mantener 0: radio FM | mantener 0, o MENU 0 3 3 |
| F <kbd>*</kbd>: búsqueda de tono | mantener <kbd>*</kbd>, o MENU 4 3 |
| F A/B: reverso | mantener 8, o MENU 5 4 |
| F V/M: canal al VFO | mantener V/M, o MENU 0 3 6 |
| F ▲ ▼: squelch | mantener 3, o MENU 1 |
| mantener <kbd>#</kbd>: escaneo | <kbd>=</kbd>, o MENU 0 1 2 |
| mantener <kbd>*</kbd>: bloqueo de teclas | mantener <kbd>#</kbd> (en una app, mantener <kbd>*</kbd>) |
| MENU y dos cifras del ítem | MENU y la ruta fija, un dígito por nivel |
| aviso `TRAVADO: SEGURE *` | `TRAVADO: SEGURE #` |

## Desde la computadora

El monitor remoto por el cable usa los mismos nombres de tecla de antes (`!0` a `!9`, `!*`, `!#`, `!MENU`, `!UP`, `!DOWN`, `!EXIT`, `!VM`, `!AB`, `!LAMP`, `!EQ`), con el efecto de las tablas de arriba. El monitor no tiene PTT.
