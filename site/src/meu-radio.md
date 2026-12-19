---
title: Qual é o meu rádio?
description: Como saber se o seu UV-5R Mini é NRF ou NRFB, qual firmware de fábrica ele tem e qual caminho de instalação serve para ele.
nav: ferramentas
head: <script type="module" src="js/meu-radio.js"></script>
banner: mini
kicker: Antes de gravar
---
# Qual é o meu rádio?

O UV-5R Mini existe em mais de um tipo por dentro, com a mesma cara por fora. O arquivo de um tipo **nunca** pode ir no outro. Leva um minuto para descobrir.

## Passo a passo {#passo-a-passo}

1. Desligue o rádio.
2. Segure a tecla **8** e ligue. Por cerca de um segundo a tela mostra **5RMINI NRF** ou **5RMINI NRFB**.
3. Ligue de novo normalmente e abra MENU › Radio Info (no firmware de fábrica): anote a linha **Hardware** (precisa ser **V1.7**) e a linha **Firmware** (por exemplo V0.05).

<figure class="figura"><svg viewBox="0 0 520 300" role="img" aria-label="Ilustração: a tela do Mini mostra 5RMINI NRFB enquanto a tecla 8 é segurada."><rect x="150" y="20" width="220" height="270" rx="26" fill="#1c2430" stroke="#3a4656" stroke-width="3"/><rect x="180" y="50" width="160" height="110" rx="8" fill="#0b1118" stroke="#4b5a6c"/><text x="260" y="95" text-anchor="middle" font-family="monospace" font-size="18" fill="#7fd1ff">5RMINI</text><text x="260" y="125" text-anchor="middle" font-family="monospace" font-size="18" fill="#7fd1ff">NRFB</text><g fill="#2b3644" stroke="#4b5a6c"><rect x="180" y="175" width="34" height="26" rx="6"/><rect x="222" y="175" width="34" height="26" rx="6"/><rect x="264" y="175" width="34" height="26" rx="6"/><rect x="306" y="175" width="34" height="26" rx="6"/><rect x="180" y="210" width="34" height="26" rx="6"/><rect x="222" y="210" width="34" height="26" rx="6"/><rect x="264" y="210" width="34" height="26" rx="6"/><rect x="306" y="210" width="34" height="26" rx="6"/><rect x="180" y="245" width="34" height="26" rx="6"/><rect x="264" y="245" width="34" height="26" rx="6"/><rect x="306" y="245" width="34" height="26" rx="6"/></g><rect x="222" y="245" width="34" height="26" rx="6" fill="#2b9bff" stroke="#7fd1ff"/><text x="239" y="263" text-anchor="middle" font-family="sans-serif" font-size="14" fill="#fff">8</text><text x="410" y="258" font-family="sans-serif" font-size="14" fill="#9fb0c2">segure 8 ao ligar</text><path d="M404 254h-130" stroke="#9fb0c2" stroke-dasharray="4 4"/></svg><figcaption>Ilustração, não é foto. A tela mostra o tipo por um segundo.</figcaption></figure>

## O que cada resultado quer dizer {#resultados}

| A tela mostra | Firmware de fábrica | O que fazer |
| --- | --- | --- |
| 5RMINI NRFB, Hardware V1.7 | V0.05 | [assistente](instalar-navegador.html) ou [Python](instalar.html#pelo-computador-com-python) com o tipo **NRFB V0.05** (o tipo dos testes no rádio) |
| 5RMINI NRFB, Hardware V1.7 | V0.04 | o mesmo, com o tipo **NRFB V0.04** (suportado nesta versão; não testado num rádio aqui) |
| 5RMINI NRF, Hardware V1.7 | V0.27 | a [ferramenta completa](ferramenta/) do projeto original, que cobre o NRF V0.27; não testado aqui |
| Hardware V1.0 ou outra coisa | | não é coberto aqui: veja o projeto original |

> [!PERIGO]
> Um NRFB V0.05 que recebe o arquivo da V0.04 apaga o próprio firmware e não liga mais. Confira duas vezes.

## Ajuda para decidir {#decidir}

<form class="decide" id="decide"><fieldset><legend>O que a tela mostrou segurando 8?</legend><label><input type="radio" name="tipo" value="nrfb"> 5RMINI NRFB</label><label><input type="radio" name="tipo" value="nrf"> 5RMINI NRF</label><label><input type="radio" name="tipo" value="outro"> Outra coisa ou nada</label></fieldset><fieldset><legend>Qual firmware de fábrica?</legend><label><input type="radio" name="fw" value="v05"> V0.05</label><label><input type="radio" name="fw" value="v04"> V0.04</label><label><input type="radio" name="fw" value="v27"> V0.27</label><label><input type="radio" name="fw" value="outro"> Outro</label></fieldset><output id="decide-r" aria-live="polite"></output><div hidden id="decide-respostas"><div data-r="nrfb|v05" hidden>Use o tipo <strong>NRFB V0.05</strong> no <a href="instalar-navegador.html">assistente</a>. É o tipo em que a Hacked Edition foi testada num rádio.</div><div data-r="nrfb|v04" hidden>Use o tipo <strong>NRFB V0.04</strong> no <a href="instalar-navegador.html">assistente</a>. Funciona nesta versão, mas não foi testado num rádio aqui.</div><div data-r="nrf|v27" hidden>Use a <a href="ferramenta/">ferramenta completa</a>, que cobre o <strong>NRF V0.27</strong>. Não foi testado num rádio aqui.</div><div data-r="*" hidden>Pare aqui: esta combinação não é coberta. Confira de novo (Hardware precisa ser V1.7) ou veja o projeto original antes de gravar qualquer coisa.</div></div></form>
