# Teclas da versão 0.4

A 0.4 troca o esquema de teclas: não existe mais a tecla F. O que ela fazia virou atalho de dígito segurado,
tecla segurada, a tecla `=` ou uma linha do menu, e o menu ganhou números fixos. O esquema é inspirado no do
Ferrite (ferritefw.dev), escrito de novo para este rádio; nenhum código nem arte dele é usado.

A trava de TX é a mesma da 0.3.1 (região BR, `ENABLE_TX_UNLOCK 0`, TXGUARD). A confirmação de atualização continua
pedindo a tecla MENU física. O registro de ajustes não mudou de formato: canais, ajustes e o MAPA DE BOTÕES
gravados continuam valendo depois da atualização, sem migração.

A tabela que o firmware usa está em `src/app/keymap.h`; `tests/keymap_host.py` confere que nenhuma tecla faz duas
coisas na mesma tela, que tudo que a F fazia continua alcançável e que todo item do menu antigo está no novo.

## Tela principal

| Tecla | Toque | Segurar |
| --- | --- | --- |
| MENU | Ajustes rápidos do lado ativo (MENU 1 a 9) | MAIS, o menu inteiro (o mesmo que MENU 0) |
| A/B | Troca o lado ativo | Ajustes rápidos (como MENU) |
| V/M | VFO / canal | No canal: copia o canal para o VFO. No VFO: SALVAR CANAL |
| `=` | Varredura liga/desliga | Monitor enquanto segura |
| `#` | Ajuda das teclas | Trava/destrava as teclas (1 s) |
| `*` | Largura (larga/estreita) | Busca de tom (só no VFO) |
| LAMP | Lanterna | Ajuda |
| 0-9 | Digita frequência ou número do canal | Atalho (0,7 s), tabela abaixo |
| ▲ ▼ | Frequência ou canal | |
| EXIT | Apaga o que foi digitado | |

Dígitos segurados (a caixa no meio da tela mostra o valor novo):

| Dígito | Faz |
| --- | --- |
| 1 | Abre ESPECTRO |
| 2 | Potência alta/baixa |
| 3 | Silenciador (abre o item já em edição; ▲ ▼ mudam) |
| 4 | Escuta dupla |
| 5 | Página TONS (RX, TX, busca de tom) |
| 6 | Próximo passo |
| 7 | VOX liga/desliga |
| 8 | Reverso (troca RX e TX do repetidor) |
| 9 | Monitor |
| 0 | Rádio FM |

O dígito segurado só vira atalho depois de 0,7 s; digitando um número devagar, os outros dígitos seguem sendo
digitados normalmente. Com algo já digitado, segurar um dígito só digita o dígito.

Varrendo: ▲ ▼ seguem na direção, 0 pula a frequência, 1 limpa os pulos, `=` para, EXIT volta para onde começou.

O MAPA DE BOTÕES (MENU 0 9 1 3) continua mandando: se `= PRESS`, `A/B HOLD`, `V/M HOLD` ou `MENU HOLD` tiverem uma
ação escolhida, ela vale no lugar da tabela acima. Sem escolha, o menu mostra `PADRAO` e vale a tabela.

## Menu

MENU abre AJUSTES do lado ativo. Um dígito escolhe e abre a linha; ▲ ▼ andam; MENU abre ou grava; EXIT volta um
nível (de AJUSTES volta para a tela principal). O canto do título mostra o caminho da linha selecionada, o mesmo
que se digita depois de MENU: `0821` é VOX em qualquer versão desta série.

AJUSTES (MENU):

| | |
| --- | --- |
| 1 | Silenciador |
| 2 | Potência TX |
| 3 | Modulação |
| 4 | TONS: 1 tom RX, 2 tom TX, 3 busca de tom, 4 gravar busca |
| 5 | DESVIO: 1 direção, 2 offset, 3 desvio automático, 4 reverso |
| 6 | Passo |
| 7 | VIGIA (0.5): 1 modo de escuta (VFO único, escuta única, dupla, tripla), 2 lado A, 3 lado B, 4 lado C (ligado, mudo, desligado), 5 C = ATIVO, 6 TROCA C, 7 canal prioritário, 8 prioridade a cada |
| 8 | Salvar canal |
| 9 | Economia de bateria |
| 0 | MAIS |

MAIS (MENU 0):

| | Grupo | Linhas |
| --- | --- | --- |
| 1 | VARREDURA | 1 modo de escuta, 2 varredura, 3 modo de varredura, 4 faixa, 5 varredura só na faixa, 6 tempo de pulo, 7 incluir na varredura, 8 zona, 9 lista da varredura (0.5: zona, marcados, todos) |
| 2 | CANAIS | 1 VFO/canal, 2 lado A/B, 3 frequência, 4 nome, 5 salvar, 6 apagar, 7 largura, 8 mostrar A como, 9 mostrar B como |
| 3 | UTILIDADES | 1 espectro, 2 cópia de frequência, 3 rádio FM, 4 busca de tom, 5 reverso, 6 canal p/ VFO, 7 monitor |
| 4 | ESCUTA | os apps de escuta instalados |
| 5 | BLUETOOTH | os ajustes e apps de Bluetooth |
| 6 | APPS | os apps instalados |
| 7 | TELA E SOM | 1 TELA (0.5: 7 disposição, cartões ou espectro; 8 tela eco), 2 SOM, 3 ENERGIA |
| 8 | TRANSMITIR | 1 tempo de TX, 2 VOX (1 VOX, 2 nível, 3 atraso), 3 ganho do microfone, 4 roger, 5 DTMF, 6 medidor do microfone, 7 trava de ocupado, 8 avançado, 9 CW ID (0.5: 1 indicativo, 2 intervalo) |
| 9 | SISTEMA | 1 TECLAS (1 trava automática, 2 trava de PTT, 3 MAPA DE BOTÕES, 4 teste de teclas quando existe), 2 nome do rádio, 3 app inicial, 4 tarefas, 5 correção AM, 6 sobre, 7 idioma (0.5: português, English, español) |

Os itens ocultos (região, trava de TX, instalação pelo PC, bateria) seguem só aparecendo quando o rádio liga com
`=` segurado, no fim de SISTEMA, como antes.

O link de ajustes pelo PC e os apps que abrem o menu continuam usando os mesmos números de item de antes: nada muda
para eles.

## Dentro de um app

Igual à 0.3.1: um toque em `#` é o `#` do app; segurar `#` liga e desliga a F, e F+▲ / F+▼ mandam `#` e `*`.
Como ali `#` segurado já é a F, a trava das teclas dentro de um app continua sendo `*` segurado. Com as teclas
travadas, `#` segurado destrava em qualquer tela, inclusive num app.

## De onde veio cada coisa

| Até a 0.3.1 | Na 0.4 |
| --- | --- |
| `#` (F) | Não existe mais fora dos apps; `#` tocado abre a ajuda |
| F 1 / segurar 1: passo | Segurar 6, ou MENU 6 |
| F 2 / segurar 2: lado A/B | A/B, ou MENU 0 2 2 |
| F 3 / segurar 3: VFO/canal | V/M, ou MENU 0 2 1 |
| F 4 / segurar 4: cópia de frequência | MENU 0 3 2 |
| F 5 / segurar 5: espectro | Segurar 1, ou MENU 0 3 1 |
| F 6 / segurar 6: potência | Segurar 2, ou MENU 2 |
| F 7: VOX | Segurar 7, ou MENU 0 8 2 1 |
| F 8 / segurar 8: escuta dupla | Segurar 4, ou MENU 7 |
| F 9 / segurar 9: monitor | Segurar 9, `=` segurado, ou MENU 0 3 7 |
| F 0 / segurar 0: rádio FM | Segurar 0, ou MENU 0 3 3 |
| F `*`: busca de tom | Segurar `*`, ou MENU 4 3 |
| F A/B: reverso | Segurar 8, ou MENU 5 4 |
| F V/M: canal para o VFO | Segurar V/M, ou MENU 0 3 6 |
| F ▲ ▼: silenciador | Segurar 3, ou MENU 1 |
| Segurar `#`: varredura | `=`, ou MENU 0 1 2 |
| Segurar `*`: trava das teclas | Segurar `#` (num app, segurar `*`) |
| Segurar A/B, V/M, MENU: o que o MAPA DE BOTÕES mandasse | Igual, quando há escolha; sem escolha, a tabela acima. MAPA em MENU 0 9 1 3 |
| MENU, digitar dois algarismos do item | MENU e o caminho fixo (um dígito por nível) |
| Aviso `TRAVADO: SEGURE *` | `TRAVADO: SEGURE #` |

## Monitor remoto

Os nomes de tecla do monitor pelo PC (`!0` a `!9`, `!*`, `!#`, `!MENU`, `!UP`, `!DOWN`, `!EXIT`, `!VM`, `!AB`,
`!LAMP`, `!EQ`) não mudaram; o que cada um faz segue a tabela acima. O monitor continua sem PTT.

## O que a 0.5 acrescenta

- **MENU 7 é a VIGIA.** O lado C é um terceiro VFO ou canal só para escutar: na escuta tripla o rádio olha A, B,
  A, C. As teclas e o PTT agem em A e B. `C = ATIVO` (MENU 7 5) copia o lado ativo para o C; `TROCA C` (MENU 7 6)
  troca o C com o lado ativo, que é como se edita o C ou se transmite nele. Um lado mudo é vigiado e só avisa
  (`C: SINAL`), sem parar nele. Segurar 4 continua ligando e desligando a escuta.
- **Canal prioritário** (MENU 7 7): MENU nele grava o canal atual; ◀ ▶ escolhem outro. Durante a escuta ou a
  varredura o rádio olha esse canal a cada 2, 3, 5, 10 ou 15 s (MENU 7 8) e fica nele enquanto houver sinal.
  Qualquer tecla ou o PTT encerram.
- **Varredura por lista** (MENU 0 1 9): só a zona do lado, só os canais marcados para a varredura, ou todos. A tela
  da varredura mostra os últimos achados no lugar do outro cartão (`ACHADOS 2`).
- **Espectro mini** (MENU 0 7 1 7): um espectro pequeno no lugar do outro cartão quando não há escuta nem
  varredura e nada está sendo recebido.
- **Tela eco** (MENU 0 7 1 8): moldura âmbar e menos redesenho; automática abaixo de 20 % de bateria.
- **CW ID** (MENU 0 8 9): o indicativo (vazio de fábrica: nada é enviado) e o intervalo. Sai em Morse ao soltar o
  PTT, só dentro de 144-148 e 430-440 MHz, pelo mesmo caminho de transmissão e com a mesma trava de TX.
- **Idioma** (MENU 0 9 7): português (o padrão, inclusive para quem atualiza), inglês ou espanhol. Muda menus,
  ajuda, dicas, avisos, os motivos de recusa do PTT e os nomes dos apps.

