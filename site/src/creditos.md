---
title: Créditos e como contribuir
description: Quem fez a Hacked Edition do UV-5R Mini, os projetos em que ela se apoia, as licenças e como ajudar com testes e relatos.
nav: creditos
banner: duo
kicker: Quem faz
---
# Créditos e como contribuir

## Sobre o autor

A **Hacked Edition** é feita por **Fernando Moretes, PU2TQF**, radioamador e arquiteto de soluções. Ela é uma camada em português, com a trava de transmissão brasileira, por cima do trabalho de muita gente, listada abaixo. Outros projetos dele estão em [Outros projetos](projetos.html).

## Sobre quem este firmware se apoia

| Projeto | O que veio dele | Licença |
| --- | --- | --- |
| [Open UV-5R Mini](https://github.com/MegaTheLEGEND/Open-UV5R-Mini), de MegaTheLEGEND e colaboradores | o firmware inteiro por baixo: rádio, apps, Bluetooth, atualização por partes, a ferramenta web | MIT com Commons Clause e condição de crédito |
| [UV-5R-Mini-Apps](https://github.com/MegaTheLEGEND/UV-5R-Mini-Apps) | a prateleira de apps da comunidade | a de cada app |
| [MM9PDY](https://github.com/pskillen/mm9pdy-firmware) (Patrick Skillen) | os patches que põem o carregador de atualização no firmware de fábrica de cada um | termos dos patches: cópia sem modificação, com o aviso |
| [JieLi fw-AC63_BT_SDK](https://github.com/Jieli-Tech/fw-AC63_BT_SDK) | bibliotecas do receptor de FM e do Bluetooth, sem modificação | Apache-2.0 (vai junto na release como `LICENSE.jieli`) |
| [JetBrains Mono](https://github.com/JetBrains/JetBrainsMono) | os dígitos grandes da frequência, redesenhados como "HX Digitos" | SIL Open Font License 1.1 |
| [Inter](https://github.com/rsms/inter) e [JetBrains Mono](https://github.com/JetBrains/JetBrainsMono) | as fontes deste site, recortadas para os caracteres usados (textos da licença em [fonts/](fonts/OFL-Inter.txt)) | SIL Open Font License 1.1 |
| [pi32v2-llvm](https://github.com/jvitkauskas/pi32v2-llvm) | o compilador que roda no navegador na ferramenta | Apache-2.0 com exceções LLVM |

Aprendidos sem copiar código: o firmware APRS do TA1JS e o firmware do egzumer para o UV-K5 (registros do BK4819), e o protocolo do Bitchat.

**Ferrite** ([ferritefw.dev](https://ferritefw.dev)): o layout em cartões da tela principal, o esquema de teclas da 0.4 e a organização deste site foram inspirados nele. Nenhum código, imagem, fonte ou texto dele é usado.

## Licença

O firmware segue a licença do projeto original: **MIT com Commons Clause** e condição de crédito. Pode usar, mudar e compartilhar, inclusive numa empresa; **não pode vender** nem cobrar por um produto ou serviço cujo valor venha dele. Quem distribuir precisa dar crédito ao Open UV-5R Mini com link para o repositório original. O texto completo está no [LICENSE.md](https://github.com/fernandofatech/uv5r-mini-hacked/blob/hacked-br/LICENSE.md).

Nenhum arquivo da Baofeng é distribuído aqui: nem o firmware de fábrica, nem o carregador. O arquivo gravável é montado no seu computador com o seu próprio firmware de fábrica.

Baofeng é marca do seu dono. Este projeto não tem relação com a Baofeng.

## Como ajudar

**Teste a 0.4 e conte.** O mais útil agora é alguém com um UV-5R Mini rodando a 0.4 e contando o que aconteceu, num [relato no GitHub](https://github.com/fernandofatech/uv5r-mini-hacked/issues) com:

- tipo do rádio e versão de fábrica (segure <kbd>8</kbd> ao ligar com o firmware original), ou o SOBRE (MENU 0 9 6);
- a versão da Hacked Edition;
- o que você fez, tecla por tecla, o que esperava e o que viu;
- uma foto da tela, se puder.

**Código.** O repositório é [fernandofatech/uv5r-mini-hacked](https://github.com/fernandofatech/uv5r-mini-hacked), ramo `hacked-br`. Mudanças que valem para todo mundo (não só para o Brasil) fazem mais sentido no [projeto original](https://github.com/MegaTheLEGEND/Open-UV5R-Mini).

**Este site.** Fica em `site/` no mesmo repositório: Markdown em `site/src/`, gerado por `site/gen.py`. Erros de texto podem ir num relato ou num pull request.
