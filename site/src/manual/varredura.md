---
title: Varredura
description: Varredura de VFO e de canais, escolha de faixa (aviação, 2 m, marítimo, 70 cm e outras), varredura dentro da faixa, pulos e zonas na Hacked Edition do UV-5R Mini.
group: Uso diário
order: 13
---
# Varredura

## Ligar e desligar

Toque <kbd>=</kbd>. A barra de cima ganha a lupa e o cartão diz `VARRENDO`. Toque <kbd>=</kbd> de novo para parar onde está, ou <kbd>EXIT</kbd> para parar e voltar para onde começou. Também em **MENU 0 1 2**.

- **No VFO** o rádio anda de passo em passo dentro da faixa de varredura.
- **No modo canal** ele passa pelos canais marcados para varredura (**MENU 0 1 7** marca ou desmarca o canal atual) e, se uma zona estiver escolhida, só pelos canais dela.

<div class="telas">
<figure><img class="tela" src="../img/telas/v04_dicas_varrendo.png" alt="Varredura em andamento no VFO"><figcaption>Varrendo no VFO</figcaption></figure>
<figure><img class="tela" src="../img/telas/v03_varredura.png" alt="Varredura de canais parada num canal com nome"><figcaption>Varredura de canais</figcaption></figure>
</div>

## Enquanto varre

| Tecla | Faz |
| --- | --- |
| <kbd>▲</kbd> <kbd>▼</kbd> | seguem e escolhem a direção |
| <kbd>0</kbd> | pula o que está tocando agora |
| <kbd>1</kbd> | limpa todos os pulos |
| <kbd>=</kbd> | para aqui |
| <kbd>EXIT</kbd> | para e volta ao começo |

## Quando parar e quando seguir

**MENU 0 1 3** (MODO DE VARREDURA):

| Modo | Comportamento |
| --- | --- |
| Tempo | para no sinal e segue depois de 5 s, com ou sem sinal |
| Portadora | para no sinal e segue 2 s depois que ele some |
| Busca | para no primeiro sinal e fica |

**MENU 0 1 6** (TEMPO DE PULO) diz por quanto tempo o que você pulou com <kbd>0</kbd> fica de fora: até desligar o rádio, ou 5, 10 ou 15 minutos.

## Faixas

**MENU 0 1 4** (FAIXA) leva o VFO para o começo de uma faixa já com o modo e o passo certos. A tabela é a das faixas ouvidas no Brasil:

| Faixa | De | Até | Modo | Transmite? |
| --- | --- | --- | --- | --- |
| PX (CB) | 26,965 | 27,405 | AM | não |
| 10 m | 28,000 | 29,700 | USB | não (o rádio não transmite em HF) |
| 6 m | 50 | 54 | FM | não |
| Rádio FM | 76 | 108 | FM larga | não |
| Navegação aérea | 108 | 117,975 | AM | não |
| Aérea VHF | 118 | 136,975 | AM | não |
| Satélites meteorológicos | 137 | 138 | FM | não |
| Satélites 2 m | 145,8 | 146 | FM estreita | **sim** |
| 2 m | 144 | 148 | FM estreita | **sim** |
| Marítimo | 156 | 162,025 | FM | não |
| NOAA | 162,400 | 162,550 | FM | não |
| Serviços VHF | 148 | 174 | FM estreita | não |
| Aérea militar | 225 | 399,975 | AM | não |
| Radiossondas | 400 | 406 | FM | não |
| Satélites 70 cm | 435 | 438 | FM estreita | **sim** |
| 70 cm | 430 | 440 | FM estreita | **sim** |
| PMR446 | 446,000 | 446,200 | FM estreita | não |
| FRS/GMRS | 462,550 | 467,725 | FM estreita | não |
| Serviços UHF | 406 | 470 | FM estreita | não |
| 23 cm | 1240 | 1300 | FM | não (só sinais fortes) |

Valores em MHz. A faixa em que o VFO está aparece no cartão (`2M`, `70CM`, `AER`, `MAR`, `WX`, `PMR`...).

## Varrer só dentro da faixa

Com **MENU 0 1 5** (VARRE FAIXA) ligado, uma varredura de VFO fica presa na faixa em que começou. Exemplo: vá para 118 MHz com FAIXA › Aérea VHF, ligue VARRE FAIXA e toque <kbd>=</kbd>: o rádio só passa pela aviação.

## Busca de tom

Para descobrir o tom CTCSS ou DCS que uma estação usa: no VFO, segure <kbd>*</kbd> enquanto ela transmite (ou MENU 4 3). **MENU 4 4** decide se o tom achado vai para o RX, o TX ou os dois.

## Dicas

- Silenciador alto demais faz a varredura passar por cima de sinais fracos; baixo demais faz ela parar no ruído. Comece no 3.
- Para ouvir os dois lados sem varrer, use a [escuta dupla](escuta-dupla.html).
- O app ESPECTRO (segure <kbd>1</kbd>) mostra a atividade em volta da frequência de uma vez só.
