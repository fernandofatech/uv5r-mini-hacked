---
title: Editor de canais
description: Abra o backup do assistente do UV-5R Mini, edite os canais numa tabela, importe e exporte CSV do CHIRP e grave de volta pelo cabo.
nav: ferramentas
head: <script type="module" src="js/editor-canais-mini.js"></script>
banner: mini
kicker: Canais no navegador
wide: true
---
# Editor de canais <span class="selo beta">beta</span>

Abra o backup que o [assistente pelo navegador](instalar-navegador.html) salvou (o arquivo `.json`), ou leia o rádio pelo cabo K1, ou comece de um CSV do CHIRP. Edite na tabela e grave de volta: só os blocos que mudaram vão para o rádio, e cada um é lido de volta e conferido.

> [!AVISO]
> **Beta.** A gravação usa o mesmo código do assistente, que ainda não foi testado num rádio. Antes de gravar, tenha um backup recente. Ler, editar e exportar não mexem no rádio.

> [!NOTA]
> Transmissão só em **144-148** e **430-440 MHz**. Um canal que transmitiria fora disso vira **só recepção**, com um aviso na linha. O firmware faz a mesma trava no rádio. O editor confere pela tabela do Brasil; no rádio vale a região escolhida em MENU 0 9 8.

<div id="ed-sem-serial" class="aviso nota" hidden><p>Este navegador não fala com o cabo: dá para abrir, editar e exportar, mas para ler ou gravar use o Chrome ou o Edge num computador.</p></div>

<div class="ed-barra"><label class="botao principal">Abrir backup ou CSV<input type="file" id="ed-abrir" accept=".json,.csv,application/json,text/csv"></label><button type="button" class="botao" id="ed-ler">Ler o rádio</button><button type="button" class="botao" id="ed-novo">Canal novo</button><button type="button" class="botao" id="ed-csv" disabled>Exportar CSV do CHIRP</button><button type="button" class="botao" id="ed-salvar" disabled>Salvar backup editado (.json)</button></div>
<p class="msg" id="ed-msg" aria-live="polite"></p>
<div class="ed-resumo" id="ed-resumo"></div>
<div class="tabela ed-tabela"><table><thead><tr><th>#</th><th>Nome</th><th>RX (MHz)</th><th>Desvio</th><th>Desvio ou TX</th><th>Tom</th><th>Modo</th><th>Potência</th><th>Varre</th><th>Zona</th><th>Aviso</th><th></th></tr></thead><tbody id="ed-linhas"></tbody></table></div>
<label class="marca-check"><input type="checkbox" id="ed-ok"> <span>Tenho um backup recente deste rádio e entendo que a gravação pelo navegador ainda não foi testada num rádio.</span></label>
<div class="ed-barra"><button type="button" class="botao principal" id="ed-gravar" disabled>Gravar no rádio</button></div>

## Como funciona {#como-funciona}

- O backup `.json` do assistente traz a memória inteira; o editor muda só os campos da tabela e mantém o resto de cada canal (passo, sinalização, opções da Hacked Edition).
- Para gravar, o editor lê o rádio de novo e confere que ele está igual ao backup. Se mudou, ele para e pede para ler o rádio e editar a partir dele.
- Grava só os blocos de 64 bytes que mudaram (canais e zonas), numa sessão, e lê cada um de volta numa outra.
- Canais apagados saem também das zonas; canais novos vão para o primeiro lugar livre.
- Para mandar ao rádio uma lista importada (CSV ou repetidoras), abra antes o backup ou leia o rádio, e depois importe: os canais novos entram nos lugares livres.

## Formatos {#formatos}

| Arquivo | Abre | Salva |
| --- | --- | --- |
| Backup do assistente (`.json`) | sim | sim, com as edições |
| CSV do CHIRP | sim (acrescenta) | sim |
| Imagem do CHIRP (`.img`) | não: exporte um CSV no CHIRP | não |
| Lista de [repetidoras](repetidoras.html) | sim (pelo botão da página) | |
