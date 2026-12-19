# Site da Hacked Edition

Fonte do site publicado em <https://mini.moretes.com/>. Markdown em `src/`, gerado por um
script em Python sem dependências (`gen.py`). Nada de framework, CDN ou build de JavaScript.

## Estrutura

| Caminho | O que é |
| --- | --- |
| `site.json` | nome, URL, cor de destaque, menu, crédito do rodapé, outros projetos e redes |
| `src/*.md` | páginas soltas (início, instalar, versões, vídeos, créditos, projetos, 404) |
| `src/manual/*.md` | o manual; `group` e `order` no cabeçalho montam a barra lateral |
| `src/img/` | telas (renderizadas pelo emulador do firmware), ícones e imagem de compartilhamento |
| `src/videos.json` | lista dos vídeos (veja abaixo) |
| `static/` | CSS e JavaScript, copiados para a raiz do site |
| `tools/firmware_index.py` | copia os `.bin` das releases para `/firmware/` e escreve `firmware/index.json` |
| `tools/check_links.py` | confere os links, numa pasta ou no site publicado |

## Gerar e conferir

```
python3 site/gen.py                       # gera em site/_site
python3 site/tools/check_links.py site/_site --ignora ferramenta/ --ignora media/
python3 -m http.server -d site/_site 8000
```

O gerador falha se achar o caractere travessão em qualquer página.

Endereços: todos os links e buscas (busca.json, videos.json, firmware/) são relativos, então o site funciona na raiz
do domínio próprio ou numa subpasta. `url` em `site.json` é o endereço público (canônico, Open Graph, sitemap);
a raiz no servidor (usada pela 404, que o GitHub serve em qualquer caminho) sai do caminho de `url`. Enquanto o DNS de
mini.moretes.com e uv32.moretes.com não existe, a chave `enderecos` troca esses domínios pelos endereços github.io em
todo o site (canônico, sitemap, links entre os dois sites) e esconde o link do hub. Com o DNS no ar, apague
`enderecos` do `site.json` e ponha o domínio nas configurações do Pages.

Visual: `static/css/site.css` e `static/js/site.js` são os mesmos nos dois sites da Hacked Edition (UV-5R Mini e
UV-32); só a cor (`accent`, `accent2`, `accent_light`) muda em `site.json`. Fontes Inter e JetBrains Mono em
`static/fonts/` (SIL OFL 1.1, licenças ao lado). Imagens 3D em `src/img/hero/` (AVIF, WebP e JPEG) e as de
compartilhamento por página em `src/img/og/og-<nav>.jpg`. Páginas aceitam no cabeçalho `banner:` (mini, uv32 ou duo),
`kicker:` e `layout: timeline`.

Cabeçalho das páginas:

```
---
title: Título
description: Uma frase para buscadores e para a busca do site.
group: Uso diário      # só no manual
order: 10              # só no manual
nav: versoes           # qual item do menu fica aceso
head: <script ...>     # opcional
---
```

Markdown aceito: títulos com `{#id}`, listas, tabelas, blocos de código, avisos (`> [!AVISO]`, `PERIGO`, `DICA`,
`NOTA`, `TESTE`) e linhas de HTML puro começando com `<`.

## Publicação

O workflow `.github/workflows/pages.yml` roda em todo push para `hacked-br`, a cada release publicada e à mão. Ele
monta a ferramenta web do projeto original (vai para `/ferramenta/`), gera este site na raiz, baixa os `.bin` das
releases para `/firmware/<tag>/` e copia os vídeos do ramo `site-media`.

**Releases.** Tags com prefixo `hx-` (o `release.yml` herdado dispara em `v*` e é do projeto original). O assistente
do navegador procura em cada release um `.bin` com `nrfb` (ou `nrf`) no nome, hoje
`uv5r-mini-hacked-edition-v0.4.1-nrfb.bin`. Nunca publique `.ufw` nem arquivo da Baofeng: o `.ufw` é montado no
navegador de cada um com o firmware de fábrica dele.

## Vídeos: o ramo `site-media`

Vídeos não entram no histórico principal. Eles ficam no ramo órfão `site-media`:

```
site-media/
  README.md
  mini/instalar.mp4   mini/instalar.jpg   mini/instalar.vtt
```

- MP4 H.264 + AAC, até 50 MB cada; capa em JPG; legenda WebVTT em português.
- O nome tem de bater com `src/videos.json` (`mp4`, `poster`, `vtt`, relativos a `media/videos/`).
- Um vídeo cujo arquivo não existe some da página sozinho; sem nenhum, aparece o aviso de "em produção".

Para mandar um vídeo novo:

```
git fetch origin site-media
git worktree add ../site-media site-media
cp instalar.mp4 instalar.jpg instalar.vtt ../site-media/mini/
cd ../site-media && git add mini && git commit -m "video: instalar" && git push origin site-media
```

Depois rode o workflow Pages (ou faça qualquer push em `hacked-br`).
