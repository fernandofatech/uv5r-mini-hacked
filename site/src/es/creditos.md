---
title: Créditos y cómo contribuir
description: Quién hizo la Hacked Edition del UV-5R Mini, los proyectos en los que se apoya, las licencias y cómo ayudar con pruebas y reportes.
nav: creditos
banner: duo
kicker: Quién lo hace
---
# Créditos y cómo contribuir

## Sobre el autor

La **Hacked Edition** la hace **Fernando Moretes, PU2TQF**, radioaficionado y arquitecto de soluciones. Es una capa en portugués, con el bloqueo de transmisión brasileño, sobre el trabajo de mucha gente, listada abajo. Otros proyectos suyos están en [Otros proyectos](projetos.html).

## En quién se apoya este firmware

| Proyecto | Qué vino de él | Licencia |
| --- | --- | --- |
| [Open UV-5R Mini](https://github.com/MegaTheLEGEND/Open-UV5R-Mini), de MegaTheLEGEND y colaboradores | todo el firmware de base: radio, apps, Bluetooth, actualización por partes, la herramienta web | MIT con Commons Clause y condición de crédito |
| [UV-5R-Mini-Apps](https://github.com/MegaTheLEGEND/UV-5R-Mini-Apps) | el catálogo de apps de la comunidad | la de cada app |
| [MM9PDY](https://github.com/pskillen/mm9pdy-firmware) (Patrick Skillen) | los parches que ponen el cargador de actualización en el firmware de fábrica de cada uno | términos de los parches: copia sin modificación, con el aviso |
| [JieLi fw-AC63_BT_SDK](https://github.com/Jieli-Tech/fw-AC63_BT_SDK) | bibliotecas del receptor de FM y del Bluetooth, sin modificación | Apache-2.0 (va junto en la release como `LICENSE.jieli`) |
| [JetBrains Mono](https://github.com/JetBrains/JetBrainsMono) | los dígitos grandes de la frecuencia, rediseñados como "HX Digitos" | SIL Open Font License 1.1 |
| [Inter](https://github.com/rsms/inter) y [JetBrains Mono](https://github.com/JetBrains/JetBrainsMono) | las fuentes de este sitio, recortadas a los caracteres usados (textos de la licencia en [fonts/](fonts/OFL-Inter.txt)) | SIL Open Font License 1.1 |
| [pi32v2-llvm](https://github.com/jvitkauskas/pi32v2-llvm) | el compilador que corre en el navegador en la herramienta | Apache-2.0 con excepciones LLVM |

Aprendidos sin copiar código: el firmware APRS de TA1JS y el firmware de egzumer para el UV-K5 (registros del BK4819), y el protocolo de Bitchat.

**Ferrite** ([ferritefw.dev](https://ferritefw.dev)): el diseño en tarjetas de la pantalla principal, el esquema de teclas de la 0.4 y la organización de este sitio se inspiraron en él. No se usa ningún código, imagen, fuente ni texto de él.

## Licencia

El firmware sigue la licencia del proyecto original: **MIT con Commons Clause** y condición de crédito. Puede usarlo, cambiarlo y compartirlo, incluso en una empresa; **no puede venderlo** ni cobrar por un producto o servicio cuyo valor venga de él. Quien lo distribuya debe dar crédito a Open UV-5R Mini con un enlace al repositorio original. El texto completo está en el [LICENSE.md](https://github.com/fernandofatech/uv5r-mini-hacked/blob/hacked-br/LICENSE.md).

Aquí no se distribuye ningún archivo de Baofeng: ni el firmware de fábrica, ni el cargador. El archivo grabable se arma en su computadora con su propio firmware de fábrica.

Baofeng es marca de su dueño. Este proyecto no tiene relación con Baofeng.

## Cómo ayudar

**Pruebe la 0.4 y cuéntenos.** Lo más útil ahora es que alguien con un UV-5R Mini use la 0.4 y cuente lo que pasó, en un [reporte en GitHub](https://github.com/fernandofatech/uv5r-mini-hacked/issues) con:

- tipo de radio y versión de fábrica (mantenga <kbd>8</kbd> al encender con el firmware original), o la pantalla `SOBRE` (MENU 0 9 6);
- la versión de la Hacked Edition;
- lo que hizo, tecla por tecla, lo que esperaba y lo que vio;
- una foto de la pantalla, si puede.

**Código.** El repositorio es [fernandofatech/uv5r-mini-hacked](https://github.com/fernandofatech/uv5r-mini-hacked), rama `hacked-br`. Los cambios que valen para todos (no solo para Brasil) tienen más sentido en el [proyecto original](https://github.com/MegaTheLEGEND/Open-UV5R-Mini).

**Este sitio.** Está en `site/` en el mismo repositorio: Markdown en `site/src/`, generado por `site/gen.py`. Los errores de texto pueden ir en un reporte o en un pull request.
