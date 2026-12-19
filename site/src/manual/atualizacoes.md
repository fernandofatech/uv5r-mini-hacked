---
title: Atualizações
description: Como atualizar a Hacked Edition do UV-5R Mini por partes, pelo cabo ou Bluetooth, e por que o rádio pede a tecla MENU física.
group: Recursos
order: 25
---
# Atualizações

## Primeira instalação

A primeira vez é sempre pelo **modo de atualização** (PTT-A e <kbd>=</kbd> ao ligar). Veja [Instalar](../instalar.html).

## Depois: por partes

Com a Hacked Edition já no rádio, uma versão nova entra **por partes**: só os pedaços que mudaram são enviados, compactados, e o rádio monta o sistema novo, confere byte a byte e só então troca. Uma falta de energia no meio continua no próximo liga.

1. Rádio ligado na **tela principal** (não num menu), bateria com **20 % ou mais**.
2. Abra a [página de apps e sistema](../ferramenta/remote.html#apps), conecte pelo cabo ou Bluetooth e mande atualizar. Ou `tools/radio_update.py all`.
3. O rádio mostra `UPDATE AVAILABLE` com o que mudou.
4. **Aperte MENU no próprio rádio.** Teclas enviadas pelo cabo ou Bluetooth não contam: é de propósito, para que nenhum programa grave nada sem você estar com o rádio na mão.
5. O rádio reinicia na versão nova.

A pergunta some em 2 minutos se ninguém responder. Durante a atualização o rádio não transmite. A prateleira de apps pede um segundo MENU logo depois do sistema.

## O que é mantido

Canais, ajustes, zonas, tema, nome do rádio, MAPA DE BOTÕES e a calibração continuam como estavam.

## Se der errado

`UPDATE FAILED` ou um sistema que liga e trava: segure PTT-A e <kbd>=</kbd> ao ligar e faça a gravação completa. O modo de atualização nunca é sobrescrito pela atualização por partes.
