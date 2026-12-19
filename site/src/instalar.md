---
title: Instalar
description: Como gravar a Hacked Edition no Baofeng UV-5R Mini com o cabo K1, passo a passo, com backup antes e o caminho de volta ao firmware de fábrica.
nav: instalar
banner: mini
kicker: Instalação
---
# Instalar

> [!PERIGO]
> Gravar firmware pode deixar o rádio sem funcionar. Você faz isso por sua conta e risco. Leia a página inteira antes de começar, faça o backup e tenha a bateria carregada.

Há dois caminhos. Os dois usam o **cabo K1 de dois pinos** (o mesmo do Baofeng UV-5R comum). A porta USB-C do Mini **só carrega a bateria**: ela não serve para gravar.

| Caminho | Para quem | Situação |
| --- | --- | --- |
| [Pelo navegador](instalar-navegador.html) | quem quer tudo guiado, sem instalar nada | <span class="selo beta">beta</span> funciona no Chrome ou no Edge de um computador |
| [Pelo computador, com Python](#pelo-computador-com-python) | quem já usa terminal | o caminho usado nos testes no rádio |

## Qual é o seu rádio {#qual-e-o-seu-radio}

O firmware é feito para o UV-5R Mini que mostra **Hardware:V1.7** em MENU › Radio Info (no firmware de fábrica). Existem dois tipos com esse hardware, e o arquivo de um **nunca** pode ir no outro.

1. Desligue o rádio.
2. Segure a tecla **8** e ligue. Por cerca de um segundo aparece o tipo.
3. Anote o que aparecer e a versão do firmware de fábrica (MENU › Radio Info, linha Firmware).

| O rádio mostra | Firmware de fábrica | Tipo para escolher | Situação |
| --- | --- | --- | --- |
| 5RMINI NRFB | V0.05 | NRFB V0.05 | o tipo em que a Hacked Edition foi testada |
| 5RMINI NRFB | V0.04 | NRFB V0.04 | funciona no projeto original; não testado aqui |
| 5RMINI NRF | V0.27 | NRF V0.27 | o tipo principal do projeto original; não testado aqui |

> [!AVISO]
> Um rádio NRFB V0.05 que recebe o arquivo da V0.04 apaga o próprio firmware e não liga mais. Confira duas vezes.

Rádios com Hardware V1.0 têm um caminho próprio no projeto original e não são cobertos aqui.

## Antes de gravar

1. **Carregue a bateria.** Com menos de 20 % o rádio recusa atualizações por partes, e uma gravação interrompida dá trabalho.
2. **Faça o backup dos canais e ajustes.** O jeito mais fácil é o [assistente do navegador](instalar-navegador.html#passo-backup), que lê tudo pelo cabo e salva no seu computador. O CHIRP (driver Baofeng UV-5R Mini) também serve: salve o arquivo `.img`.
3. **Saiba onde fica a calibração.** A calibração do rádio (potência e silenciador de fábrica) fica na memória externa, numa área que a gravação não toca. Mesmo assim, a única cópia dela é a que está no seu rádio. Quem quiser uma cópia completa da memória precisa abrir o rádio e seguir a [rota de resgate](https://github.com/MegaTheLEGEND/Open-UV5R-Mini/blob/main/docs/DUMP.md) do projeto original.
4. **Feche o CHIRP** e qualquer outro programa que use a porta do cabo.

## Modo de atualização

É o modo em que o rádio aceita um firmware novo. Ele existe no firmware de fábrica e continua existindo na Hacked Edition.

1. Desligue o rádio e encaixe bem o cabo K1.
2. Segure **PTT-A** (o PTT de cima) e a tecla **=** (a teclinha da lateral).
3. Ligue o rádio e solte as teclas quando aparecer `UPDATE...`.

Não mexa no rádio nem no cabo até ele reiniciar sozinho.

## Pelo navegador

O [assistente de instalação](instalar-navegador.html) faz, em ordem: backup obrigatório, escolha do tipo do rádio, download do firmware desta página, montagem do arquivo com o seu firmware de fábrica e gravação pelo cabo. Nada é enviado para servidor nenhum: tudo roda no seu navegador.

## Pelo computador, com Python {#pelo-computador-com-python}

Você precisa do Python 3, do repositório e de três arquivos:

- o firmware da Hacked Edition (`uv5r-mini-hacked-edition-v0.4.1-nrfb.bin`), da [versão 0.4.1](https://github.com/fernandofatech/uv5r-mini-hacked/releases/tag/hx-v0.4.1);
- o firmware de fábrica do seu tipo (`stock-nrfb-v0.05-hw1.7.ufw` no caso do NRFB V0.05), da [pasta pública indicada pelo projeto original](https://github.com/MegaTheLEGEND/Open-UV5R-Mini#which-radio);
- o patch de volta ao original do MM9PDY, da pasta [to-stock](https://github.com/pskillen/mm9pdy-firmware/tree/main/releases/baofeng-uv5rmini/to-stock).

Os dois últimos têm código da Baofeng e por isso não estão neste repositório. O gravador confere cada um pelo SHA-256.

Guarde os dois arquivos de fora em `firmware/` e o nosso `.bin` na pasta do repositório. Exemplo para o NRFB V0.05:

```sh
git clone https://github.com/fernandofatech/uv5r-mini-hacked
cd uv5r-mini-hacked
pip3 install pyserial
# 1. o firmware de fábrica com o carregador do MM9PDY
python3 tools/ufwpatch.py apply firmware/uv5rmini-fw-to-stock-nrfb-v0.05-hw1.7-1.1.2.patch.json \
    firmware/stock-nrfb-v0.05-hw1.7.ufw -o base-nrfb05.ufw
# 2. o nosso firmware dentro dele, e a conferência
python3 tools/mkufw.py --base base-nrfb05.ufw --app uv5r-mini-hacked-edition-v0.4.1-nrfb.bin -o hacked-nrfb05.ufw
python3 tools/ufwcheck.py hacked-nrfb05.ufw --app uv5r-mini-hacked-edition-v0.4.1-nrfb.bin
# 3. a gravação (o programa pede o modo de atualização)
python3 -u tools/uv5r_flasher.py --cli --radio nrfb05 --loader-baud 9600 --port /dev/cu.usbserial-XXXX \
    --stock firmware/stock-nrfb-v0.05-hw1.7.ufw --firmware hacked-nrfb05.ufw
```

Troque `/dev/cu.usbserial-XXXX` pela porta do seu cabo (no Windows, algo como `COM5`). Ponha o rádio no modo de atualização quando o programa pedir.

Se a gravação parar no meio: deixe o cabo, tire e recoloque a bateria, ligue **sem segurar nenhuma tecla** (a tela fica apagada, o carregador está esperando) e rode o mesmo comando de novo. Ele continua de onde parou.

## Depois de gravar

1. O rádio reinicia e mostra a tela de abertura da Hacked Edition.
2. Abra **MENU 0 9 6** (SOBRE) e aperte **1**: a linha de calibração tem de dizer `OK`. **Não transmita** se não disser.
3. Confira os canais. Se algo sumiu, volte com o backup (passo 4 do assistente).
4. Leia o [mapa das teclas](manual/teclas.html): a 0.4 não tem mais a tecla F.

## Atualizar depois

Com a Hacked Edition já no rádio, as próximas versões entram **por partes, sem o modo de atualização**: só o que mudou é enviado, pelo cabo ou por Bluetooth, pela [página de apps e sistema](ferramenta/remote.html#apps) ou por `tools/radio_update.py`.

> [!NOTA]
> Nada é gravado até você apertar a **tecla MENU física do rádio** na tela `UPDATE AVAILABLE`. Teclas enviadas pelo cabo ou pelo Bluetooth não valem. A bateria precisa estar com 20 % ou mais, e o rádio não transmite durante a atualização.

## Voltar ao firmware de fábrica

O mesmo cabo, o mesmo modo de atualização, e no lugar do nosso arquivo vai o firmware de fábrica com o carregador do patch do MM9PDY. O assistente do navegador tem esse passo pronto ([passo 4](instalar-navegador.html#passo-voltar)). Pelo Python:

```sh
python3 tools/uv5r_flasher.py --cli --radio nrfb05 --port /dev/cu.usbserial-XXXX \
    --stock firmware/stock-nrfb-v0.05-hw1.7.ufw \
    --firmware firmware/uv5rmini-fw-to-stock-nrfb-v0.05-hw1.7-1.1.2.patch.json
```

Canais, ajustes e calibração ficam como estão.

## Downloads

A versão atual é a **[0.4.1](https://github.com/fernandofatech/uv5r-mini-hacked/releases/tag/hx-v0.4.1)**; as anteriores ficam na [página de versões](https://github.com/fernandofatech/uv5r-mini-hacked/releases). Em cada uma:

| Arquivo | O que é |
| --- | --- |
| `uv5r-mini-hacked-edition-v0.4.1-nrfb.bin` | o firmware da Hacked Edition para rádios NRFB (V0.04 e V0.05), só com o nosso código e as bibliotecas Apache-2.0 da JieLi |
| `LICENSE.jieli` | a licença das bibliotecas da JieLi |
| `SHA256SUMS` | as somas SHA-256 para conferir os arquivos (`shasum -a 256 -c SHA256SUMS`) |

Rádios NRF V0.27 ainda não têm arquivo pronto: use o [gravador completo da ferramenta](ferramenta/flash.html), que compila no navegador.

O arquivo `.ufw`, que é o que vai para o rádio pelo modo de atualização, é montado na hora, no seu computador, juntando o `.bin` com o **seu** firmware de fábrica e o carregador do MM9PDY. Ele não é publicado porque leva código da Baofeng. O assistente do navegador e o `tools/mkufw.py` fazem essa montagem sozinhos.

## Problemas na instalação

| O que aconteceu | O que fazer |
| --- | --- |
| "Failed to open port" ou porta ocupada | feche o CHIRP, monitores seriais e outras abas com a página do gravador |
| O rádio não entra em `UPDATE...` | desligue, segure PTT-A e <kbd>=</kbd> antes de ligar e só solte com a palavra na tela |
| Parou no meio | bateria fora e dentro, ligue sem teclas e grave de novo o mesmo arquivo |
| Liga e trava logo depois | segure PTT-A e <kbd>=</kbd> ao ligar: o modo de atualização vem antes do resto do firmware |
| Não liga e PTT-A e <kbd>=</kbd> não mostram nada | só a rota de resgate do projeto original, com o rádio aberto |

Mais casos no [manual, em Problemas](manual/problemas.html).
