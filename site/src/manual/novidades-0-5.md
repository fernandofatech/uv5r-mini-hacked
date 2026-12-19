---
title: Novidades da 0.5
description: O que a Hacked Edition 0.5 do UV-5R Mini acrescenta: lado C e vigia tripla, canal prioritário, varredura por lista, espectro mini, bateria, CW ID, TAREFAS e idioma.
group: Uso diário
order: 16
---
# Novidades da 0.5 <span class="selo teste">0.5</span>

> [!AVISO]
> A 0.5 foi testada no computador e no emulador, **ainda não num rádio**. Se você quer o que já passou num rádio, fique na 0.3.1. Dá para experimentar tudo no [simulador](../simulador.html).

Tudo o que a 0.5 acrescenta, com o caminho no menu. A trava de transmissão, os canais e os ajustes do seu rádio não mudam; um rádio que vem da 0.4 começa com o padrão, que se comporta como a 0.4.

## Lado C e vigia tripla {#vigia}

**MENU 7 é a VIGIA.** O lado C é um terceiro VFO ou canal só para escutar. Na escuta tripla o rádio olha **A, B, A, C** (250 ms no lado ativo, 120 ms em cada um dos outros). As teclas e o PTT agem em A e B.

- **MENU 7 5** `C = ATIVO`: copia o lado ativo para o C.
- **MENU 7 6** `TROCA C`: troca o C com o lado ativo. É assim que se edita o C ou se transmite nele.
- Um lado pode ficar **mudo** (vigiado: um sinal só aparece como `C: SINAL`, sem parar nele) ou desligado.
- Segurar <kbd>4</kbd> continua ligando e desligando a escuta.

<div class="telas"><figure><img class="tela" src="../img/telas/v05_vigia.png" alt="Menu VIGIA com os três lados" width="240"><figcaption>MENU 7: VIGIA</figcaption></figure><figure><img class="tela" src="../img/telas/v05_principal_3_lados.png" alt="Tela principal com os lados A, B e C" width="240"><figcaption>Três lados na tela</figcaption></figure></div>

## Canal prioritário {#prioritario}

**MENU 7 7**: <kbd>MENU</kbd> nele grava o canal atual como prioritário; ◀ ▶ escolhem outro. Durante a escuta ou a varredura o rádio olha esse canal a cada **2, 3, 5, 10 ou 15 s** (**MENU 7 8**) e fica nele enquanto houver sinal. Qualquer tecla ou o PTT encerram.

## Varredura por lista e achados {#lista}

**MENU 0 1 9** escolhe o que a varredura percorre: só a **zona** do lado, só os canais **marcados para a varredura**, ou **todos**. Enquanto varre, o lugar do outro cartão mostra os últimos quatro achados (`ACHADOS 2`): frequência ou canal, e quantas vezes parou ali.

<div class="telas"><figure><img class="tela" src="../img/telas/v05_varredura_achados.png" alt="Varredura com a lista de achados" width="240"><figcaption>ACHADOS</figcaption></figure></div>

## Espectro mini {#espectro}

**MENU 0 7 1 7** (LAYOUT): 30 barras em volta da frequência no lugar do outro cartão. Só aparece sem escuta dupla ou tripla, sem varredura e sem nada sendo recebido.

<div class="telas"><figure><img class="tela" src="../img/telas/v05_espectro_mini.png" alt="Espectro mini na tela principal" width="240"><figcaption>Espectro mini</figcaption></figure></div>

## Bateria e tela eco {#bateria}

A porcentagem da bateria não pula mais: ela só muda depois de a leitura ficar 2 pontos longe por **10 s** (30 s para subir, 10 s no carregador).

**MENU 0 7 1 8** liga a **tela eco**: moldura âmbar e a tela principal redesenhada no máximo duas vezes por segundo. Ela liga sozinha abaixo de **20 %** de bateria.

<div class="telas"><figure><img class="tela" src="../img/telas/v05_tela_eco.png" alt="Tela eco com moldura âmbar" width="240"><figcaption>Tela eco</figcaption></figure></div>

## CW ID {#cw-id}

**MENU 0 8 9**: o seu indicativo em Morse, a 20 palavras por minuto, depois de soltar o PTT, a cada **5 a 30 min**.

- Vem **vazio**: com o indicativo vazio **nada é enviado**.
- Só sai **dentro de 144-148 e 430-440 MHz**, pelo mesmo caminho e com a mesma trava de transmissão do PTT.

<div class="telas"><figure><img class="tela" src="../img/telas/v05_cw_id.png" alt="Página CW ID com o indicativo vazio" width="240"><figcaption>MENU 0 8 9</figcaption></figure><figure><img class="tela" src="../img/telas/v05_cw_id_intervalo.png" alt="Intervalo do CW ID" width="240"><figcaption>Intervalo</figcaption></figure></div>

## TAREFAS: CPU e ESPERA {#tarefas}

**MENU 0 9 4**: a tela de tarefas mostrava a CPU em 99 % porque contava o tempo parado esperando os circuitos do rádio. Agora são dois números: `CPU x%` (trabalho de verdade) e `ESPERA y%` (esperas). Os nomes dos apps saem no idioma escolhido.

<div class="telas"><figure><img class="tela" src="../img/telas/v05_tarefas_execucao.png" alt="Tela TAREFAS com CPU e ESPERA" width="240"><figcaption>TAREFAS</figcaption></figure></div>

## Idioma {#idioma}

**MENU 0 9 7** (IDIOMA / LANGUAGE): **português** (o padrão, também para quem atualiza), **inglês** ou **espanhol**. Muda menus, ajuda, dicas, avisos, os motivos de o PTT não transmitir, os ajustes rápidos, os grupos do MAIS e os nomes dos apps. A fonte ganhou Ñ, ¡ e ¿.

<div class="telas"><figure><img class="tela" src="../img/telas/v05_menu_english.png" alt="Menu em inglês" width="240"><figcaption>English</figcaption></figure><figure><img class="tela" src="../img/telas/v05_idioma_espanol.png" alt="Página de idioma em espanhol" width="240"><figcaption>Español</figcaption></figure></div>

## Tabela de caminhos {#caminhos}

| Caminho | O que é |
| --- | --- |
| MENU 7 | VIGIA: um lado, dois na tela, escuta dupla, escuta tripla |
| MENU 7 5 | C = ATIVO |
| MENU 7 6 | TROCA C |
| MENU 7 7 | canal prioritário |
| MENU 7 8 | intervalo do prioritário (2 a 15 s) |
| MENU 0 1 9 | lista da varredura: zona, marcados, todos |
| MENU 0 7 1 7 | LAYOUT: espectro mini |
| MENU 0 7 1 8 | tela eco |
| MENU 0 8 9 | CW ID: indicativo e intervalo |
| MENU 0 9 4 | TAREFAS |
| MENU 0 9 7 | idioma |
