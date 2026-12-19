---
title: Perguntas frequentes
description: Dúvidas comuns sobre a Hacked Edition do UV-5R Mini: licença, transmissão, garantia, outros modelos, CHIRP e como ajudar.
group: Referência
order: 32
---
# Perguntas frequentes

## Dá para liberar a transmissão em outras faixas?

Não. A trava faz parte do firmware e não tem menu, senha nem truque para desligar. É uma escolha de segurança: este firmware é para radioamadores no Brasil.

## Preciso de licença?

Para ouvir, não. Para transmitir em 144-148 e 430-440 MHz você precisa do certificado de operador de estação de radioamador e do indicativo emitidos pela Anatel.

## Funciona no UV-5R comum, no UV-K5 ou no UV-5R Mini com Hardware V1.0?

Não. É só para o **UV-5R Mini com Hardware V1.7** (tipos NRF e NRFB). O hardware de dentro é outro nos demais.

## Perco a garantia?

Provavelmente. Trocar o firmware é por sua conta e risco.

## Perco os canais?

Não: a gravação não mexe na memória de canais. Mesmo assim, faça o backup.

## Posso voltar ao firmware de fábrica?

Sim, pelo mesmo cabo, com o firmware de fábrica e o carregador do MM9PDY. Veja [Instalar](../instalar.html#voltar-ao-firmware-de-fabrica).

## O CHIRP continua funcionando?

Sim, com o driver Baofeng UV-5R Mini, pelo cabo ou pelo Bluetooth.

## A 0.4 é segura?

As teclas novas passaram em todos os testes no computador mas ainda não foram usadas num rádio. A trava de transmissão é a mesma da 0.3.1, que foi testada. Se prefere o caminho testado, fique na 0.3.1 por enquanto.

## É de graça? Posso vender?

É de graça. A licença do projeto original (MIT com Commons Clause) não deixa vender o firmware nem um produto cujo valor venha dele, e pede crédito ao Open UV-5R Mini.

## Como ajudo?

Teste e conte o que aconteceu num [relato no GitHub](https://github.com/fernandofatech/uv5r-mini-hacked/issues): modelo, tipo (NRF ou NRFB), versão e o passo a passo. Veja [Créditos](../creditos.html).

## A 0.5 já foi testada num rádio? {#v05-segura}

Ainda não. A 0.5 passou nos testes de computador (trava de transmissão, teclas e todos os textos nos três idiomas) e no emulador. O que já foi testado num rádio de verdade vai até a 0.3.1; veja o [status dos testes](../status.html). Dá para experimentar a 0.5 no [simulador](../simulador.html) sem gravar nada.

## Como mudo o idioma das telas? {#idioma}

**MENU 0 9 7** (IDIOMA / LANGUAGE): português, inglês ou espanhol. O padrão é português, também para quem atualiza.

## O CW ID pode transmitir sem eu querer? {#cw-id}

Não. Ele vem com o indicativo vazio, e vazio nada é enviado. Com o indicativo preenchido (**MENU 0 8 9**), ele só sai depois de você soltar o PTT, no intervalo escolhido e só dentro de 144-148 e 430-440 MHz.
