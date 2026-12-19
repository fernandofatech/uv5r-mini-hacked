---
title: UV-5R Mini Hacked Edition
description: Firmware aberto em português para o Baofeng UV-5R Mini. Telas novas em cartões, teclas sem a F, menu numerado, varredura por faixa e transmissão só nas faixas de radioamador do Brasil.
nav: inicio
wide: yes
---
<section class="hero">
  <div>
    <p><span class="selo teste">Versão 0.4.1 em teste</span> <span class="selo ok">0.3.1 testada no rádio</span></p>
    <h1>O seu UV-5R Mini, em português e do jeito do radioamador brasileiro</h1>
    <p class="lead">A Hacked Edition é um firmware aberto para o Baofeng UV-5R Mini, feito sobre o Open UV-5R Mini. Telas novas, teclas mais simples, menu com números fixos e uma trava que só deixa transmitir em 144-148 e 430-440 MHz.</p>
    <div class="acoes">
      <a class="botao principal" href="instalar.html">Como instalar</a>
      <a class="botao" href="manual/index.html">Ler o manual</a>
      <a class="botao" href="https://github.com/fernandofatech/uv5r-mini-hacked/releases/tag/hx-v0.4.1" rel="noopener" target="_blank">Baixar</a>
    </div>
    <p class="pequeno">Para o UV-5R Mini com <strong>Hardware V1.7</strong>. Grave só com o cabo K1 de dois pinos: a porta USB-C do rádio só carrega a bateria.</p>
  </div>
  <figure class="hero-img">
    <img class="tela" src="img/telas/v04_dicas_vfo.png" width="380" height="380" alt="Tela principal da versão 0.4: lado A no VFO em 146.520 MHz, cartão grande com modo FM, tom 88.5 e potência alta; lado B no canal 12, repetidora em 439.500 MHz; barra de dicas embaixo.">
    <figcaption>Tela principal da 0.4, desenhada pelo próprio código do firmware.</figcaption>
  </figure>
</section>

<section class="faixa">
  <h2>O que ele traz</h2>
  <div class="destaques">
    <div class="destaque"><img src="img/telas/v04_dicas_canal.png" alt="Tela principal em modo canal, com os dois lados em cartões"><div><h3>Tela em cartões</h3><p>O lado em uso vira um cartão grande, com a frequência em dígitos lisos, os chips de modo, tom, desvio e potência sempre no mesmo lugar e um S-meter de 20 segmentos com marca de pico.</p></div></div>
    <div class="destaque"><img src="img/telas/v04_atalho_2_potencia.png" alt="Caixa do atalho Segure 2, potência alta"><div><h3>Sem tecla F</h3><p>Os atalhos agora são dígitos segurados: 1 espectro, 2 potência, 3 silenciador, 4 escuta dupla, 5 tons, 6 passo, 7 VOX, 8 reverso, 9 monitor, 0 rádio FM.</p></div></div>
    <div class="destaque"><img src="img/telas/v04_menu_ajustes.png" alt="Menu AJUSTES do lado A com itens numerados"><div><h3>Menu com números fixos</h3><p>MENU abre os ajustes rápidos do lado ativo. MENU 0 abre o menu inteiro em nove grupos. O caminho de cada item não muda: MENU 0 8 2 1 é sempre o VOX.</p></div></div>
    <div class="destaque"><img src="img/telas/v04_dicas_varrendo.png" alt="Tela principal durante a varredura"><div><h3>Varredura no <kbd>=</kbd></h3><p>Um toque na tecla <kbd>=</kbd> liga e desliga a varredura. Escolha a faixa (aviação, 2 m, marítimo, 70 cm e outras) e o VFO já vai com o modo e o passo certos.</p></div></div>
    <div class="destaque"><img src="img/telas/v03_tx.png" alt="Tela de transmissão com tempo, medidor de microfone e barra do tempo limite"><div><h3>Tela de transmissão</h3><p>Ao apertar o PTT você vê o tempo no ar, o nível do microfone e quanto falta para o tempo limite. Se o rádio não pode transmitir, ele diz o motivo por extenso.</p></div></div>
    <div class="destaque"><img src="img/telas/v03_home_noite.png" alt="Tela principal no tema Noite, todo em vermelho"><div><h3>Temas</h3><p>Escuro, Dia para o sol forte, Noite em vermelho para não ofuscar, Cyber e mais dez tons de uma cor só. Tudo em MENU 0 7 1.</p></div></div>
  </div>
</section>

<section class="faixa">
  <div class="nao-faz">
    <h2>O que ele NÃO faz, de propósito</h2>
    <p><strong>Ele não transmite fora das faixas de radioamador do Brasil.</strong> O PTT só funciona em <strong>144 a 148 MHz</strong> e <strong>430 a 440 MHz</strong>. Em qualquer outra frequência o rádio só escuta: aviação, marítimo, PMR446, FRS/GMRS e serviços.</p>
    <ul>
      <li>A região é fixa no Brasil. Não existe modo "destravado" nem menu escondido que libere outras faixas.</li>
      <li>O transmissor de FM comercial foi retirado do firmware.</li>
      <li>Nenhum app consegue ligar o transmissor por fora da trava. Toda transmissão (PTT, desvio de repetidora, CW, tons, APRS) é conferida na frequência em que sai de verdade.</li>
      <li>A recepção continua igual: tudo o que o rádio consegue ouvir, de 18 a 660 e de 840 a 1300 MHz.</li>
    </ul>
    <p>Isso é uma escolha de segurança e de legalidade. Transmitir em faixa de serviço (polícia, aviação, empresas) é crime e pode atrapalhar quem está salvando vidas. Para transmitir nas faixas de radioamador você precisa do certificado de operador (COER) e do indicativo emitidos pela Anatel.</p>
  </div>
</section>

<section class="faixa">
  <h2>Comece por aqui</h2>
  <div class="grade">
    <div class="cartao"><h3>1. Descubra o seu rádio</h3><p>Segure a tecla 8 ao ligar e veja se aparece 5RMINI NRF ou NRFB. Arquivo de um tipo nunca vai no outro.</p><a class="mais" href="instalar.html#qual-e-o-seu-radio">Ver como</a></div>
    <div class="cartao"><h3>2. Faça o backup</h3><p>Canais e ajustes saem pelo cabo, direto no navegador ou com o CHIRP. Guarde o arquivo antes de qualquer coisa.</p><a class="mais" href="instalar-navegador.html">Backup pelo navegador</a></div>
    <div class="cartao"><h3>3. Instale</h3><p>Cabo K1, rádio ligado em modo de atualização (PTT-A e <kbd>=</kbd>) e o gravador. Leva poucos minutos.</p><a class="mais" href="instalar.html">Passo a passo</a></div>
    <div class="cartao"><h3>4. Aprenda as teclas</h3><p>A 0.4 muda as teclas. O mapa completo, tela por tela, está no manual.</p><a class="mais" href="manual/teclas.html">Mapa das teclas</a></div>
  </div>
</section>

<section class="faixa">
  <h2>Mais telas</h2>
  <div class="telas">
    <figure><img class="tela" src="img/telas/v04_menu_mais.png" alt="Menu MAIS com os nove grupos"><figcaption>MENU 0: os nove grupos</figcaption></figure>
    <figure><img class="tela" src="img/telas/v03_recusado.png" alt="Tela explicando que 450,000 MHz está fora das faixas de radioamador do Brasil"><figcaption>PTT fora da faixa: o motivo por extenso</figcaption></figure>
    <figure><img class="tela" src="img/telas/app_spectrum.png" alt="App de espectro mostrando picos em torno de 145.520 MHz"><figcaption>ESPECTRO (segure 1)</figcaption></figure>
    <figure><img class="tela" src="img/telas/app_fm_rds.png" alt="Rádio FM em 101.5 MHz com dados de RDS"><figcaption>Rádio FM com RDS (segure 0)</figcaption></figure>
  </div>
  <p><a href="manual/telas.html">Ver todas as telas</a></p>
</section>
