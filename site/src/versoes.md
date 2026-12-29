---
title: Versões
description: Histórico de versões da Hacked Edition do UV-5R Mini, da 0.1 à 0.7, com o que mudou e o que foi testado num rádio de verdade.
nav: versoes
banner: duo
kicker: Histórico
layout: timeline
---
# Versões

Os arquivos de cada versão ficam na [página de versões do GitHub](https://github.com/fernandofatech/uv5r-mini-hacked/releases). Todas transmitem só em faixas de radioamador. Até a 0.5 a região era fixa no Brasil (144-148 e 430-440 MHz); desde a 0.6 dá para escolher a região de radioamador, com o Brasil de padrão. Cada um opera dentro da própria licença.

| Versão | Data | Nome | Testada num rádio? |
| --- | --- | --- | --- |
| [0.7](#v0-7) | 29/12/2026 | Rádio FM novo e base 1.0.28 | <span class="selo ok">testado num rádio</span> |
| [0.6.1](#v0-6-1) | 21/12/2026 | Correções da 0.6 | <span class="selo ok">testado num rádio</span> |
| [0.6](#v0-6) | 20/12/2026 | Região de radioamador | <span class="selo ok">testado num rádio (dentro da 0.6.1)</span> |
| [0.5](#v0-5) | 19/12/2026 | Três lados e três idiomas | <span class="selo ok">testado num rádio</span> |
| [0.4.1](#v0-4-1) | 19/12/2026 | Firmware neutro | <span class="selo ok">testado num rádio (dentro da 0.5)</span> |
| [0.4](#v0-4) | 19/12/2026 | Teclas novas | <span class="selo ok">testado num rádio (dentro da 0.5)</span> |
| [0.3.1](#v0-3-1) | 19/12/2026 | Correções da 0.3 | <span class="selo ok">sim</span> |
| [0.3](#v0-3) | 19/12/2026 | Cara nova | <span class="selo ok">sim</span> |
| [0.2.2](#v0-2-2) | 19/12/2026 | Textos | <span class="selo ok">testado num rádio (dentro da 0.5)</span> |
| [0.2.1](#v0-2-1) | 19/12/2026 | Correções da 0.2 | <span class="selo ok">sim, tela por tela</span> |
| [0.2](#v0-2) | 18/12/2026 | Português | <span class="selo ok">sim</span> |
| [0.1](#v0-1) | 18/12/2026 | Base segura | <span class="selo ok">sim</span> |

Todos os testes num rádio foram feitos num único UV-5R Mini NRFB V0.05, Hardware 1.7.

## 0.7: rádio FM novo e base 1.0.28 {#v0-7}

Testada **num rádio de verdade** em 29/12/2026, pelo cabo e sem transmitir. Junta tudo o que o [Open-UV5R-Mini](https://github.com/MegaTheLEGEND/Open-UV5R-Mini) trouxe até a 1.0.28, sem perder o que é daqui: a tela, o menu, os três idiomas e a trava de transmissão, que não mudou nada.

- **Rádio FM com 9 memórias** e tela nova: <kbd>MENU</kbd> abre as memórias, <kbd>=</kbd> grava, <kbd>0</kbd> duas vezes apaga e <kbd>V/M</kbd> pula para a próxima. Menos chiado em estação fraca e sem estalos com a escuta dupla ligada.
- **Limites de varredura:** VARRE DESDE e VARRE ATÉ, no fim de MENU 0 1.
- **Passo de 8,33 kHz** para a faixa aérea, e o canal pode ser digitado pelo nome, como 127.105.
- **Luz da tela** também em 30 s, 1, 2 e 5 minutos. Com a tela apagada, o primeiro toque só acende.
- **Modo seguro:** ligue segurando <kbd>EXIT</kbd> para entrar sem receber nem transmitir, se algo impedir o rádio de iniciar.
- **Bateria:** gasta menos parado, e a porcentagem segue a curva da bateria de lítio.
- **BUSCA TOM** pode ir para um botão, em TECLAS.

Corrigido:

- Dígito DTMF falso quando o silenciador abre.
- Ajustes recuperados depois de faltar energia no meio de uma gravação.
- VOX cortava o bipe final e o PTT ID.
- App recém-instalado podia sumir ao religar, e a atualização de um app agora guarda os dados dele.
- A contagem da varredura vinha com um a mais.

O que foi conferido no rádio:

A gravação pelo cabo, a versão em SOBRE, os menus (inclusive VARRE DESDE e VARRE ATÉ), a abertura do rádio FM e das 9 memórias, a trava do Brasil, a calibração e os 972 canais, iguais aos de antes.

Ainda não conferido no rádio: o som do FM, o VOX e o modo seguro. Se a pergunta da atualização não aparecer na tela, desligue e ligue o rádio e tente de novo. A porcentagem da bateria pode aparecer menor do que na versão anterior: a conta mudou, a bateria é a mesma.

Canais e ajustes passam pela atualização.

Arquivo: `uv5r-mini-hacked-edition-v0.7-nrfb.bin` (rádios NRFB V0.04 e V0.05), na [versão hx-v0.7](https://github.com/fernandofatech/uv5r-mini-hacked/releases/tag/hx-v0.7).

## 0.6.1: correções da 0.6 {#v0-6-1}

Testada **num rádio de verdade** em 21/12/2026, pelo cabo e sem transmitir. Corrige os dois detalhes que o teste da 0.6 no rádio achou:

- A ajuda da tela principal não corta mais "ESCUTA DUPLA/TRIPLA" em português e espanhol.
- A lista de TEMA (MENU 0 7 1 3) agora dá a volta nas duas pontas.

O que foi conferido no rádio:

- Região e trava de TX nas bordas: BRASIL libera 144-148 e 430-440 MHz e recusa 148,025, 429,975, 440,025 e 445; R2 libera 420-450; R1 corta acima de 146. O aviso de licença aparece nos três idiomas e a região continua a mesma depois de desligar o rádio.
- Tela principal, VFO, canal, lados A e B, vigia tripla e S-meter.
- Todos os itens do menu e os 27 apps.
- Ajuda, varredura em VFO e em canal, os três idiomas e os cinco temas.
- Atualização por patch da 0.5 para a 0.6 e da 0.6 para a 0.6.1.

Canais e ajustes passam pela atualização.

Arquivo: `uv5r-mini-hacked-edition-v0.6.1-nrfb.bin` (rádios NRFB V0.04 e V0.05), na [versão hx-v0.6.1](https://github.com/fernandofatech/uv5r-mini-hacked/releases/tag/hx-v0.6.1).

## 0.6: região de radioamador {#v0-6}

Testada no computador, no emulador e **num rádio de verdade**. O teste no rádio achou dois detalhes, corrigidos na [0.6.1](#v0-6-1). Canais e ajustes passam pela atualização; um rádio que vem da 0.5 fica no Brasil.

- **REGIÃO** (MENU 0 9 8): BRASIL (padrão, 144-148 e 430-440 MHz), R1 EUROPA/AFRICA (144-146 e 430-440), R2 AMERICAS (144-148 e 420-450), R3 ASIA/OCEANIA (144-148 e 430-440).
- A trava não sai: o TX continua só em faixas de radioamador, só muda a tabela. A recepção continua livre.
- Trocar pede confirmação: `OPERE SO DENTRO DA SUA LICENCA`, MENU confirma e EXIT desiste. Nem os apps nem o link do PC trocam a região.
- O motivo de recusa do PTT agora fala da "região escolhida".
- Testes: a trava em cada região (dentro aceita, fora recusa, bordas e varredura de 18 a 1300 MHz) e o menu da região no emulador.

Tudo explicado em [Novidades da 0.6](manual/novidades-0-6.html) e em [Transmitir](manual/transmitir.html#regiao).

Arquivo: `uv5r-mini-hacked-edition-v0.6.0-nrfb.bin` (rádios NRFB V0.04 e V0.05), na [versão hx-v0.6.0](https://github.com/fernandofatech/uv5r-mini-hacked/releases/tag/hx-v0.6.0).

## 0.5: três lados e três idiomas {#v0-5}

Testada no computador, no emulador e **num rádio de verdade**. A trava de transmissão, a confirmação física no MENU do atualizador e os canais e ajustes do rádio não mudam; um rádio que vem da 0.4 começa com o padrão, que se comporta como a 0.4.

- **Lado C e vigia tripla** (MENU 7): o rádio olha A, B, A, C. `C = ATIVO` (MENU 7 5) e `TROCA C` (MENU 7 6).
- **Canal prioritário** (MENU 7 7, intervalo de 2 a 15 s em MENU 7 8).
- **Varredura por lista** (MENU 0 1 9) e os últimos achados na tela (`ACHADOS`).
- **Espectro mini** (MENU 0 7 1 7) e **tela eco** (MENU 0 7 1 8, automática abaixo de 20 %); a porcentagem da bateria não pula mais.
- **CW ID** (MENU 0 8 9): vazio de fábrica, nada é enviado; só dentro de 144-148 e 430-440 MHz.
- **TAREFAS** separa `CPU` de `ESPERA`.
- **Português, inglês e espanhol** (MENU 0 9 7). Português continua o padrão.

Tudo explicado em [Novidades da 0.5](manual/novidades-0-5.html); dá para experimentar no [simulador](simulador.html).

Arquivo: `uv5r-mini-hacked-edition-v0.5.0-nrfb.bin` (rádios NRFB V0.04 e V0.05), na [versão hx-v0.5.0](https://github.com/fernandofatech/uv5r-mini-hacked/releases/tag/hx-v0.5.0).

## 0.4.1: firmware neutro {#v0-4-1}

A imagem é igual para todo mundo: nada dentro dela pertence a uma estação.

- **Abertura:** `HACKED` grande com `HX EDITION`, as faixas e a versão. Dê um nome ao rádio em **MENU 0 9 2** (o seu indicativo, por exemplo) e ele aparece grande no lugar.
- **Barra de cima:** o nome que você deu, ou `HACKED` enquanto o rádio tiver o nome que ele inventou na primeira vez.
- **SOBRE:** `HACKED EDITION` e o crédito ao autor em linhas próprias.
- Nenhum indicativo, localização, lista de canais ou repetidoras vem no firmware. Canais e ajustes continuam os do seu rádio.

Arquivo: `uv5r-mini-hacked-edition-v0.4.1-nrfb.bin` (rádios NRFB V0.04 e V0.05).

## 0.4: teclas novas {#v0-4}

Muda as teclas e o menu. A trava e o registro de ajustes são os mesmos: canais, ajustes e MAPA DE BOTÕES sobrevivem à atualização.

- **Sem a tecla F.** Dígitos segurados: 1 espectro, 2 potência, 3 silenciador, 4 escuta dupla, 5 tons, 6 passo, 7 VOX, 8 reverso, 9 monitor, 0 rádio FM. <kbd>*</kbd> segurado é a busca de tom, <kbd>V/M</kbd> segurado copia o canal para o VFO (no VFO: salvar canal), <kbd>A/B</kbd> segurado abre os ajustes rápidos.
- **MENU são os ajustes rápidos** do lado ativo, um dígito cada. **MENU 0 é MAIS**, o menu inteiro em nove grupos, com caminhos fixos.
- <kbd>=</kbd> varre (segurado: monitor), <kbd>#</kbd> segurado trava as teclas, <kbd>#</kbd> tocado é a ajuda.
- Dentro de um app nada muda.
- Testes no computador conferem que nenhuma tecla faz duas coisas na mesma tela, que tudo o que a F fazia continua alcançável e que todo item do menu antigo está no novo.

## 0.3.1: correções do teste da 0.3 {#v0-3-1}

- O Bluetooth fica como você deixou: um app que liga o link usa ele para si e desliga 5 minutos depois de parado.
- <kbd>#</kbd> chega aos apps (calculadora, referência de radioamador e outros); segurado é a F.
- `SALVO` só aparece quando algo foi gravado.
- Ajuda com `SETAS MAIS EXIT VOLTA` e linhas que não quebram.
- Nomes e títulos dos apps em português e grupos revistos.
- A porcentagem da bateria dentro da pilha em todas as telas.

Testada no rádio: menu inteiro, 26 apps, varredura e S-meter.

## 0.3: cara nova {#v0-3}

Só o visual; nenhuma tecla nova.

- Tela principal em cartões, frequência em dígitos lisos de 20 pixels, chips de modo, tom, desvio e potência em lugar fixo, `SEM TX` em âmbar fora das faixas.
- S-meter de 20 segmentos com marca de pico.
- Barra de cima com o nome do rádio e a bateria colorida; barra de dicas embaixo.
- Tela de transmissão (tempo, microfone, TOT) e recusa explicada por extenso.
- Caixa dos atalhos com o valor novo.
- Letras minúsculas e acentos na fonte; dígitos "HX Digitos" feitos a partir da JetBrains Mono.
- Temas: Escuro, Dia, Noite, Cyber e dez tons de uma cor.

O layout em cartões é inspirado no Ferrite (ferritefw.dev); nenhum código nem arte dele é usado.

## 0.2.2: textos {#v0-2-2}

Correções de texto achadas passando tela por tela na 0.2.1: títulos que encostavam no texto da direita, a versão visível no SOBRE, valores do menu, ajuda que cabe na tela, mensagens que não cobrem outras.

## 0.2.1: correções da 0.2 {#v0-2-1}

- S-meter estável: mostra o lado que recebe de verdade, segura 1,5 s e fica em branco na escuta dupla ou varredura sem sinal.
- INFO SISTEMA legível e em português.
- O resto das telas em português.
- Apps da prateleira para a memória externa pelo cabo.

## 0.2: português {#v0-2}

- Telas, menus, ajuda e recusas em português.
- Visual mais escuro e legível no sol, acento azul.
- S-meter e bateria em porcentagem na barra de cima.
- A faixa de cada lado na tela principal (2M, 70CM, AER, MAR, WX, PMR...).
- Tela de abertura com a Quinta de Beethoven e um V em CW.
- **DESVIO AUTO** para repetidoras brasileiras.
- **FAIXA** e **VARRE FAIXA** na varredura.
- Apps por grupo.

## 0.1: base segura {#v0-1}

- Transmissão só em 144-148 e 430-440 MHz: região fixa no Brasil, sem modo destravado e sem serviços locais.
- Sem transmissor de FM comercial.
- Os apps passam pela mesma trava, conferida na frequência real de saída.
- Testes no computador que conferem tudo isso.

Base: Open UV-5R Mini 1.0.26.
