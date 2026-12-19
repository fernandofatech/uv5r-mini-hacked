---
title: Bluetooth
description: Bluetooth de baixo consumo na Hacked Edition do UV-5R Mini: busca de aparelhos, farol, link serial, CHIRP sem cabo, pareamento com código e controle remoto.
group: Recursos
order: 23
---
# Bluetooth

O UV-5R Mini tem Bluetooth de baixo consumo (BLE). Tudo fica em **MENU 0 5** (BLUETOOTH).

| Item | O que faz |
| --- | --- |
| BLUETOOTH | liga ou desliga o link que fica sempre disponível para aparelhos pareados |
| BUSCA BLE | lista os aparelhos BLE em volta, do mais forte para o mais fraco. MENU mostra detalhes, 1 alterna busca ativa e passiva, 0 limpa |
| BT BEACON | o rádio vira um farol: 1 nome, 2 iBeacon, 3 Eddystone URL. MENU liga e desliga, <kbd>▲</kbd> <kbd>▼</kbd> mudam o intervalo |
| BT SERIAL | um terminal no link serial BLE. MENU digita uma linha |
| BT CHIRP | o CHIRP sem cabo, pelo `tools/ble_serial.py` no computador |
| INFO BT | o estado do Bluetooth |
| FIND HUB | experimental, desligado por padrão |

## Parear

1. Abra **BT SERIAL** ou **BT CHIRP** e aperte <kbd>5</kbd>: o modo de pareamento fica aberto por 60 s (`PAIRING ON 59S`).
2. No computador ou celular, procure o rádio e peça para parear.
3. O rádio mostra `KEY 123456` (o seu número). Digite esse número no outro aparelho.
4. Pronto: `PAIRED, ENCRYPTED`. Daí em diante ele reconecta sozinho, mesmo depois de desligar.

Por padrão só aparelhos pareados usam o link serial, instalam apps ou programam pelo Bluetooth. Para esquecer um aparelho, remova o rádio da lista dele.

## O link que fica

Com **BLUETOOTH** ligado, um aparelho pareado acha o rádio a qualquer momento, sem nome no ar e com endereço que muda a cada 15 minutos. Ao ligar, o rádio fica 2 minutos aceitando pareamento com o código na tela principal. Desliga sozinho enquanto o rádio FM toca.

Um app que liga o Bluetooth para si (como REPETIDORAS) não muda esse ajuste: ele desliga o link 5 minutos depois de ficar parado.

## O que dá para fazer pelo Bluetooth

- controlar o rádio pela [página remota](../ferramenta/remote.html#remote) (ver a tela e apertar teclas);
- instalar e atualizar apps e o sistema (com a confirmação no MENU do rádio);
- programar canais com o CHIRP pelo `tools/ble_serial.py`.

Testado num rádio com um computador Windows. Com celular ainda não foi testado.
