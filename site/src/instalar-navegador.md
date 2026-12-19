---
title: Instalar pelo navegador
description: Assistente passo a passo para fazer o backup, instalar a Hacked Edition, atualizar e voltar ao firmware de fábrica do UV-5R Mini direto no navegador, pelo cabo K1.
nav: instalar
head: <script type="module" src="js/instalar-mini.js"></script>
---
# Instalar pelo navegador <span class="selo beta">beta</span>

Este assistente faz tudo no seu navegador, pelo cabo K1, sem instalar programa nenhum. Nada é enviado para servidor: o firmware de fábrica é baixado direto da pasta pública onde ele já está, montado com o nosso firmware no seu computador e gravado pelo cabo.

> [!AVISO]
> **Beta.** O código que conversa com o rádio é o mesmo do gravador do projeto original, já usado em rádios reais, mas este assistente ainda não foi testado de ponta a ponta. No **NRFB V0.05**, um gravador pelo navegador já deixou um rádio com a tela preta ([issue 51 do projeto original](https://github.com/MegaTheLEGEND/Open-UV5R-Mini/issues/51)); por isso aqui ele usa a velocidade mais lenta (9600) com o carregador. Se você prefere o caminho mais testado, use o [Python](instalar.html#pelo-computador-com-python).

<div id="sem-serial" class="aviso perigo" hidden><p class="aviso-tit">Este navegador não fala com o cabo</p><p>Use o <strong>Chrome</strong> ou o <strong>Edge</strong> num computador (Windows, macOS ou Linux). Celular e Firefox não têm Web Serial.</p></div>

<p>Você vai precisar de: um UV-5R Mini com <strong>Hardware V1.7</strong>, o <strong>cabo K1</strong> (a USB-C do rádio só carrega), a bateria carregada e uns 15 minutos. Feche o CHIRP e outras abas que usem o cabo.</p>

<ol class="passos">
<li class="passo" id="passo-backup" data-estado="aberto">
<h2>Backup dos canais e ajustes</h2>
<p>Ligue o rádio normalmente (sem segurar tecla), na tela principal, com o cabo encaixado. O assistente lê a memória de canais, os VFOs, os ajustes, o DTMF e as zonas, do mesmo jeito que o CHIRP, e salva dois arquivos no seu computador: <code>.json</code> (cópia exata, serve para restaurar) e <code>.csv</code> (planilha no formato do CHIRP).</p>
<div class="linha"><button class="botao principal" id="b-ler">Ler o rádio e salvar o backup</button><span class="msg" id="m-ler"></span></div>
<progress id="p-ler" value="0" max="1" hidden></progress>
<p><strong>Confirme o backup:</strong> escolha aqui o arquivo <code>.json</code> que acabou de ser salvo. O passo 2 só abre quando o arquivo confere com o que foi lido do rádio.</p>
<div class="linha"><input type="file" id="f-confere" accept=".json,application/json"><span class="msg" id="m-confere"></span></div>
<details><summary>Não deu para ler pelo navegador?</summary>
<p>Faça o backup com o CHIRP (Rádio › Baixar do rádio, modelo Baofeng UV-5R Mini) e salve o arquivo <code>.img</code>. Depois escolha esse arquivo aqui:</p>
<div class="linha"><input type="file" id="f-chirp" accept=".img"><span class="msg" id="m-chirp"></span></div>
</details>
<p class="pequeno">A calibração do rádio fica numa área da memória que nem a leitura nem a gravação pelo cabo tocam. Ela continua no rádio.</p>
</li>

<li class="passo" id="passo-instalar" data-estado="bloqueado">
<h2>Instalar a Hacked Edition</h2>
<fieldset id="fs-instalar" disabled style="border:0;padding:0;margin:0">
<p><label>Tipo do rádio (segure 8 ao ligar para ver):
<select id="s-tipo">
<option value="">Escolha</option>
<option value="nrfb05">5RMINI NRFB, firmware de fábrica V0.05 (testado)</option>
<option value="nrfb">5RMINI NRFB, firmware de fábrica V0.04</option>
<option value="nrf">5RMINI NRF, firmware de fábrica V0.27</option>
</select></label></p>
<p><label>Versão: <select id="s-versao"><option value="">Carregando a lista...</option></select></label></p>
<div class="linha"><button class="botao" id="b-preparar">Baixar e montar o arquivo</button><span class="msg" id="m-preparar"></span></div>
<progress id="p-preparar" value="0" max="1" hidden></progress>
<details><summary>O download do firmware de fábrica falhou?</summary>
<p>Baixe você mesmo o arquivo do seu tipo (por exemplo <code>stock-nrfb-v0.05-hw1.7.ufw</code>) da <a href="https://github.com/MegaTheLEGEND/Open-UV5R-Mini#which-radio" rel="noopener" target="_blank">pasta indicada pelo projeto original</a> e escolha aqui. Ele é conferido pelo SHA-256 do mesmo jeito.</p>
<input type="file" id="f-stock" accept=".ufw">
</details>
<ul id="l-checks" class="pequeno"></ul>
<label class="marca-check"><input type="checkbox" id="c-risco"> <span>Entendo que gravar firmware pode deixar o rádio sem funcionar, que faço isso por minha conta, e que este firmware só transmite em 144-148 e 430-440 MHz.</span></label>
<label class="marca-check"><input type="checkbox" id="c-tipo"> <span>Conferi o tipo do rádio segurando 8 ao ligar, e ele é o que escolhi acima.</span></label>
<p><strong>Agora o modo de atualização:</strong> desligue o rádio, segure <strong>PTT-A</strong> e <kbd>=</kbd>, ligue e solte quando aparecer <code>UPDATE...</code>. Então clique em Gravar e escolha a porta do cabo.</p>
<div class="linha"><button class="botao principal" id="b-gravar" disabled>Gravar</button><button class="botao" id="b-cancelar" hidden>Parar</button><span class="msg" id="m-gravar"></span></div>
<progress id="p-gravar" value="0" max="1" hidden></progress>
<pre class="log" id="log-gravar" hidden></pre>
<p class="pequeno">Se parar no meio: deixe o cabo, tire e recoloque a bateria, ligue sem segurar nenhuma tecla (a tela fica apagada) e clique em Gravar de novo com o mesmo arquivo. O carregador continua de onde parou.</p>
</fieldset>
</li>

<li class="passo" id="passo-atualizar" data-estado="aberto">
<h2>Atualizar depois</h2>
<p>Com a Hacked Edition no rádio, as próximas versões entram por partes, sem o modo de atualização, pela <a href="ferramenta/remote.html#apps">página de apps e sistema</a> (cabo ou Bluetooth). Ela mostra o que mudou e pede a confirmação no rádio.</p>
<p><strong>Nada é gravado até você apertar a tecla MENU física do rádio</strong> na tela <code>UPDATE AVAILABLE</code>. Teclas enviadas pelo cabo ou pelo Bluetooth não contam. Bateria com 20 % ou mais, e sem transmitir durante a atualização.</p>
</li>

<li class="passo" id="passo-voltar" data-estado="aberto">
<h2>Restaurar ou voltar ao original</h2>
<h3>Restaurar canais e ajustes</h3>
<p>Com o rádio ligado na tela principal (não no modo de atualização), escolha o seu backup <code>.json</code>. O assistente lê o rádio, grava só os blocos que mudaram e confere cada um lendo de volta.</p>
<div class="linha"><input type="file" id="f-restaurar" accept=".json,application/json"><button class="botao" id="b-restaurar" disabled>Restaurar no rádio</button><span class="msg" id="m-restaurar"></span></div>
<progress id="p-restaurar" value="0" max="1" hidden></progress>
<h3>Voltar ao firmware de fábrica</h3>
<p>Monta o firmware de fábrica do seu tipo com o carregador do MM9PDY e grava pelo mesmo modo de atualização. Canais, ajustes e calibração ficam como estão.</p>
<p><label>Tipo do rádio: <select id="s-tipo-volta"><option value="">Escolha</option><option value="nrfb05">NRFB V0.05</option><option value="nrfb">NRFB V0.04</option><option value="nrf">NRF V0.27</option></select></label></p>
<label class="marca-check"><input type="checkbox" id="c-volta"> <span>Entendo o risco e conferi o tipo do rádio.</span></label>
<p>Desligue, segure <strong>PTT-A</strong> e <kbd>=</kbd>, ligue, solte em <code>UPDATE...</code> e clique:</p>
<div class="linha"><button class="botao" id="b-volta" disabled>Gravar o firmware de fábrica</button><span class="msg" id="m-volta"></span></div>
<progress id="p-volta" value="0" max="1" hidden></progress>
<pre class="log" id="log-volta" hidden></pre>
</li>
</ol>

## Perguntas rápidas

**O que é enviado para a internet?** Nada do seu rádio. A página só baixa: o nosso firmware (deste site), o firmware de fábrica (da pasta pública do MEGA, decifrado no navegador com a chave do link) e o patch do MM9PDY (cópia sem alteração neste site).

**Por que não tem um arquivo pronto para baixar e gravar?** O arquivo que vai para o rádio leva o carregador e partes do firmware da Baofeng, que não podem ser redistribuídos. Por isso ele é montado na hora, no seu computador, a partir dos arquivos que você mesmo baixa.

**Qual porta escolher?** A do cabo: costuma aparecer como USB Serial, CH340, CP210x ou Prolific.

O gravador completo do projeto original, com compilação no navegador e escolha de apps, continua em [ferramenta/flash.html](ferramenta/flash.html) (em inglês).
