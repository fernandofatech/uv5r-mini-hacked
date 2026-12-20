---
title: Problemas
description: O que fazer quando o UV-5R Mini com a Hacked Edition não transmite, não grava, não liga, não aparece no computador ou o Bluetooth não conecta.
group: Referência
order: 31
---
# Problemas

## Transmissão

| O que acontece | Por quê e o que fazer |
| --- | --- |
| `NAO TRANSMITE` e uma frase sobre as faixas | a frequência (já com o desvio) está fora das faixas de radioamador da região escolhida (Brasil de fábrica: 144-148 e 430-440 MHz). Confira o desvio em MENU 5 e a região em MENU 0 9 8 |
| `SEM TX` no cartão | o mesmo motivo, avisado antes de você apertar o PTT |
| `SEM TX: BATERIA FRACA` | bateria abaixo de 5 %: carregue |
| `SEM TX: OCUPADO` | a trava de canal ocupado (MENU 0 8 7) está ligada e há sinal |
| A repetidora não abre | falta o tom: segure 5, ou segure <kbd>*</kbd> enquanto ela fala para achar o tom. Algumas pedem 1750 Hz: segure <kbd>=</kbd> transmitindo |
| Corta no meio da fala | tempo limite (MENU 0 8 1) |
| SOBRE e 1 não mostra calibração OK | não transmita. Sem calibração o rádio recusa a transmissão |

## Recepção

| O que acontece | O que fazer |
| --- | --- |
| Só ruído | silenciador baixo demais: segure 3 e suba |
| Nada abre | silenciador alto ou tom de RX ligado (MENU 4 1) |
| S-meter parado em S9 sem sinal | o cabo de programação no conector K1 pode trazer ruído: tire o cabo |
| Aviação distorcida | MENU 3 em AUTO ou AM, e MENU 0 9 5 (correção de AM) ligada |
| Varredura não para | silenciador alto demais ou o modo Busca não escolhido |

## Teclas

| O que acontece | O que fazer |
| --- | --- |
| `TRAVADO: SEGURE #` | as teclas estão travadas: segure <kbd>#</kbd> |
| Um dígito virou atalho sem querer | o atalho só vale depois de 0,7 s; digite mais rápido |
| <kbd>=</kbd> ou A/B fazem outra coisa | o MAPA DE BOTÕES (MENU 0 9 1 3) tem uma ação escolhida |
| Cadê a tecla F? | não existe na 0.4: veja a tabela "de onde veio cada coisa" em [Teclas](teclas.html) |

## Computador e gravação

| O que acontece | O que fazer |
| --- | --- |
| A porta não aparece | o cabo K1 precisa do driver (CH340, CP210x ou Prolific). A USB-C do rádio não serve |
| "Failed to open port" | outro programa tem a porta: CHIRP, monitor, outra aba |
| O rádio não responde ao backup | ele tem de estar ligado normalmente, na tela principal, não em `UPDATE...` |
| A gravação parou no meio | bateria fora e dentro, ligue sem teclas e grave de novo o mesmo arquivo |
| `UPDATE AVAILABLE` não aparece | o rádio estava num menu: volte à tela principal |
| Liga e trava | PTT-A e <kbd>=</kbd> ao ligar e gravação completa |
| Tela preta e nada responde | só a rota de resgate do projeto original, com o rádio aberto |

## Bluetooth

| O que acontece | O que fazer |
| --- | --- |
| Não acha o rádio | ligue MENU 0 5, BLUETOOTH. O rádio FM desliga o Bluetooth enquanto toca |
| Pede código e não aceita | abra BT SERIAL, aperte 5 e digite o número que aparece no rádio |
| Pareado com versão antiga | remova o rádio no computador ou celular e pareie de novo |

## Reiniciou sozinho

A linha de baixo diz `RESTARTED` ou `CRASH` com um código. Depois de duas reinicializações seguidas o rádio liga em modo seguro, sem abertura, sem FM no VFO e sem Bluetooth automático. Anote o código e [abra um relato](https://github.com/fernandofatech/uv5r-mini-hacked/issues).
