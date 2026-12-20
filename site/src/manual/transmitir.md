---
title: Transmitir
description: A trava de transmissão da Hacked Edition do UV-5R Mini (faixas de radioamador da região escolhida, Brasil de fábrica: 144-148 e 430-440 MHz), repetidoras e desvio automático, tons, potência, VOX, tempo limite e a tela de transmissão.
group: Uso diário
order: 14
---
# Transmitir

## A trava

O rádio só transmite nas faixas de radioamador da região escolhida. De fábrica a região é o Brasil: **144 a 148 MHz** e **430 a 440 MHz**. A trava confere a frequência em que a transmissão sai de verdade: com o desvio da repetidora, com o reverso, com o canal de TX separado. Ela vale também para CW, tons, DTMF, APRS e para qualquer app.

Fora dessas faixas o PTT é recusado e a tela explica o motivo enquanto o PTT estiver apertado e por mais 3 s:

<div class="telas">
<figure><img class="tela" src="../img/telas/v03_recusado.png" alt="450,000 MHz está fora das faixas de radioamador do Brasil"><figcaption>Fora da faixa</figcaption></figure>
<figure><img class="tela" src="../img/telas/v03_recusado_bateria.png" alt="Bateria abaixo de 5 por cento, carregue o rádio para transmitir"><figcaption>Bateria abaixo de 5 %</figcaption></figure>
<figure><img class="tela" src="../img/telas/v03_recusado_tot.png" alt="Acabou o tempo máximo de transmissão"><figcaption>Tempo limite</figcaption></figure>
</div>

Outros motivos de recusa: canal ocupado com a trava de ocupado ligada (`SEM TX: OCUPADO`), atualização em andamento, frequência sem calibração de potência e canais marcados como só recepção.

> [!NOTA]
> Para transmitir em radioamador você precisa do certificado de operador e do indicativo da Anatel. Use o seu indicativo nos contatos.

### Região de radioamador {#regiao}

Desde a 0.6, **MENU 0 9 8 (REGIÃO)** escolhe qual tabela de faixas de radioamador a trava usa. A trava não sai: o rádio continua transmitindo só dentro de faixas de radioamador, e só muda a tabela. A recepção continua livre em todas.

| Região | Transmite em |
| --- | --- |
| BRASIL (padrão de fábrica) | 144-148 e 430-440 MHz |
| R1 EUROPA/AFRICA | 144-146 e 430-440 MHz |
| R2 AMERICAS | 144-148 e 420-450 MHz |
| R3 ASIA/OCEANIA | 144-148 e 430-440 MHz |

Para trocar: **MENU 0 9 8**, <kbd>▲</kbd>/<kbd>▼</kbd> até a região e **MENU**. O rádio mostra `OPERE SO DENTRO DA SUA LICENCA`: **MENU** de novo confirma, **EXIT** desiste e fica a região de antes. A região fica gravada e vale também para CW, tons, APRS e qualquer app.

50-54 MHz e 222-225 MHz também são faixas de radioamador em alguns lugares, mas este rádio não tem caminho de transmissão nelas, então nenhuma região as libera. Não existe região, menu ou senha que libere transmissão fora de faixas de radioamador.

**Cada um opera dentro da própria licença.** A região só diz quais faixas de radioamador o rádio aceita; quem define o que você pode usar é a sua licença. No Brasil, isso é o certificado de operador e o indicativo da Anatel, e a sua classe.

## A tela de transmissão

<div class="telas">
<figure><img class="tela" src="../img/telas/v03_tx.png" alt="Tela TRANSMITINDO com tempo, microfone e TOT"><figcaption>Transmitindo</figcaption></figure>
<figure><img class="tela" src="../img/telas/v03_tx_tot.png" alt="Transmitindo com os últimos segundos do TOT em vermelho"><figcaption>Últimos segundos em vermelho</figcaption></figure>
<figure><img class="tela" src="../img/telas/v03_tx_1750.png" alt="Transmitindo o tom de 1750 Hz"><figcaption>Tom de 1750 Hz</figcaption></figure>
</div>

Mostra há quanto tempo você está no ar, o nível do microfone (**MENU 0 8 6** liga ou desliga o medidor) e a barra do tempo limite (`de 2:00`). Com o PTT apertado, segure <kbd>=</kbd> para mandar o tom de 1750 Hz que abre algumas repetidoras.

## Repetidoras {#repetidoras}

O **DESVIO AUTO** (**MENU 5 3**) propõe o desvio da faixa brasileira quando você digita uma frequência no VFO:

| Saída da repetidora | Desvio proposto |
| --- | --- |
| 146,000 a 146,995 MHz | -600 kHz |
| 147,000 a 147,400 MHz | +600 kHz |
| 438 a 440 MHz | -5 MHz |
| outras | simplex |

É só uma proposta: a trava confere de novo a frequência no PTT. Repetidoras brasileiras não usam um tom único, então o rádio não põe tom sozinho. Use a busca de tom (segure <kbd>*</kbd>) enquanto a repetidora fala.

Ajustes à mão em **MENU 5**: 1 direção (+, - ou nenhuma), 2 offset, 3 desvio automático, 4 reverso. **Segure 8** para o reverso: ouvir a entrada da repetidora, bom para saber se a outra estação está ao alcance direto.

## Tons

**Segure 5** ou **MENU 4**: tom de recepção (o silenciador só abre com ele), tom de transmissão, busca de tom e onde gravar o tom achado. Os dois aceitam CTCSS (50 tons) e DCS (normal e invertido).

## Potência

**Segure 2** alterna alta e baixa (**MENU 2**). Os valores vêm da calibração de fábrica do seu rádio.

## VOX

**Segure 7** liga e desliga. Nível e atraso em **MENU 0 8 2 2** e **0 8 2 3**. Ainda não testado num rádio.

## Tempo limite

**MENU 0 8 1**: depois desse tempo a transmissão para sozinha. Nos últimos segundos a barra fica vermelha e o LED vermelho pisca.

## Roger, PTT ID e cauda

**MENU 0 8 4** liga o bipe de fim de transmissão. **MENU 0 8 5 1** manda o seu código DTMF no começo, no fim ou nos dois. **MENU 0 8 8** ajusta a eliminação de cauda.
