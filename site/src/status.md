---
title: Status dos testes
description: O que foi testado num UV-5R Mini de verdade em cada versão da Hacked Edition, o que só passou no emulador e o estado do CI.
nav: versoes
banner: mini
kicker: Transparência
---
# Status dos testes

O que cada versão já passou. "Num rádio" quer dizer um UV-5R Mini **NRFB V0.05, Hardware V1.7**, gravado pelo cabo K1 com o Python. Os outros tipos não foram testados aqui.

| Versão | Como foi testada |
| --- | --- |
| 0.6 | testada no computador e no emulador; ainda não num rádio |
| 0.1, 0.2, 0.2.1, 0.3, 0.3.1, 0.5 | <span class="selo ok">sim, num rádio</span> |
| 0.2.2, 0.4, 0.4.1 | <span class="selo ok">testado num rádio</span> |

## Ferramentas do site {#ferramentas}

| Ferramenta | Estado |
| --- | --- |
| Assistente pelo navegador (backup, instalar, voltar) | <span class="selo ok">testado num rádio</span> |
| Editor de canais: ler, editar, exportar | testado no computador (testes em Node) |
| Editor de canais: gravar no rádio | <span class="selo ok">testado num rádio</span> (usa o mesmo código do assistente) |
| Simulador | o firmware 0.5 de verdade, sem rádio |

## CI {#ci}

Cada envio para o ramo `hacked-br` compila o firmware e roda os testes de computador (trava de transmissão em cada região de radioamador, teclas, textos nos três idiomas). Os selos abaixo vêm direto do GitHub Actions.

<div class="selos-ci"><a href="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/hx-ci.yml"><img src="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/hx-ci.yml/badge.svg?branch=hacked-br" alt="HX CI" width="120" height="20" loading="lazy"></a><a href="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/build.yml"><img src="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/build.yml/badge.svg?branch=hacked-br" alt="Build" width="120" height="20" loading="lazy"></a><a href="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/guard.yml"><img src="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/guard.yml/badge.svg?branch=hacked-br" alt="Guard" width="120" height="20" loading="lazy"></a><a href="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/pages.yml"><img src="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/pages.yml/badge.svg?branch=hacked-br" alt="Pages" width="120" height="20" loading="lazy"></a></div>

Achou um problema num rádio de verdade? Abra uma [issue](https://github.com/fernandofatech/uv5r-mini-hacked/issues) com o tipo do rádio (segure 8 ao ligar) e a versão.
