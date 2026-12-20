---
title: Estado de las pruebas
description: Lo que se probó en un UV-5R Mini de verdad en cada versión de la Hacked Edition, lo que solo pasó el emulador y el estado del CI.
nav: versoes
banner: mini
kicker: Transparencia
---
# Estado de las pruebas

Lo que cada versión ya pasó. "En un radio" quiere decir un UV-5R Mini **NRFB V0.05, Hardware V1.7**, grabado por el cable K1 con Python. Los otros tipos no se probaron aquí.

| Versión | Cómo se probó |
| --- | --- |
| 0.6 | probada en el ordenador y en el emulador; aún no en un radio |
| 0.1, 0.2, 0.2.1, 0.3, 0.3.1, 0.5 | <span class="selo ok">sí, en un radio</span> |
| 0.2.2, 0.4, 0.4.1 | <span class="selo ok">probado en un radio</span> |

## Herramientas del sitio {#ferramentas}

| Herramienta | Estado |
| --- | --- |
| Asistente desde el navegador (copia, instalar, volver) | <span class="selo ok">probado en un radio</span> |
| Editor de canales: leer, editar, exportar | probado en el ordenador (pruebas en Node) |
| Editor de canales: grabar en el radio | <span class="selo ok">probado en un radio</span> (el mismo código del asistente) |
| Simulador | el firmware 0.5 de verdad, sin radio |

## CI {#ci}

Cada envío a la rama `hacked-br` compila el firmware y ejecuta las pruebas de ordenador (bloqueo de transmisión, teclas, textos en los tres idiomas). Los sellos de abajo vienen directo de GitHub Actions.

<div class="selos-ci"><a href="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/hx-ci.yml"><img src="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/hx-ci.yml/badge.svg?branch=hacked-br" alt="HX CI" width="120" height="20" loading="lazy"></a><a href="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/build.yml"><img src="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/build.yml/badge.svg?branch=hacked-br" alt="Build" width="120" height="20" loading="lazy"></a><a href="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/guard.yml"><img src="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/guard.yml/badge.svg?branch=hacked-br" alt="Guard" width="120" height="20" loading="lazy"></a><a href="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/pages.yml"><img src="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/pages.yml/badge.svg?branch=hacked-br" alt="Pages" width="120" height="20" loading="lazy"></a></div>

¿Encontraste un problema en un radio de verdad? Abre un [issue](https://github.com/fernandofatech/uv5r-mini-hacked/issues) con el tipo del radio (mantén 8 al encender) y la versión.
