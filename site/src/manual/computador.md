---
title: Computador e CHIRP
description: Backup, CHIRP pelo cabo e pelo Bluetooth, página de canais, controle remoto e foto de abertura do UV-5R Mini com a Hacked Edition.
group: Recursos
order: 24
---
# Computador e CHIRP

Tudo pelo **cabo K1** (a USB-C só carrega) ou pelo Bluetooth pareado. Feche um programa antes de abrir outro: só um usa a porta de cada vez.

## Backup e restauração

O [assistente do navegador](../instalar-navegador.html#passo-backup) lê canais, VFOs, ajustes, DTMF e zonas e salva um `.json` exato e um `.csv` do CHIRP. O passo 4 do mesmo assistente restaura o `.json`, gravando só os blocos que mudaram e conferindo cada um.

## CHIRP

O firmware fala o mesmo protocolo do driver **Baofeng UV-5R Mini** do CHIRP, a 115200 bauds, em qualquer tela. Rádio ligado, cabo encaixado, CHIRP › Rádio › Baixar do rádio. Pelo Bluetooth, use `tools/ble_serial.py` como ponte.

## Página de canais, apps e ferramentas

A [ferramenta do projeto](../ferramenta/remote.html) (em inglês) tem:

- **Remote:** a tela do rádio no computador, com as teclas;
- **Channels:** editor de canais e zonas, importação de CSV do CHIRP;
- **Apps:** instalar, atualizar e remover apps e o sistema;
- **Tools:** ajustes e a imagem de abertura.

O gravador completo, que compila o firmware no navegador com os recursos que você escolher, está em [ferramenta/flash.html](../ferramenta/flash.html).

## Pelo terminal

| Comando | Para quê |
| --- | --- |
| `python3 tools/radiomon.py serve --port PORTA` | monitor remoto (tela, estado, teclas) |
| `python3 tools/radio_update.py all --port PORTA --image novo.bin --from atual.bin` | atualização por partes |
| `python3 tools/radio_update.py shelf --port PORTA` | apps da prateleira para a memória externa |
| `python3 tools/uv5r_flasher.py --cli ...` | gravação completa pelo modo de atualização |
