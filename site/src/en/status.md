---
title: Test status
description: What was tested on a real UV-5R Mini in each Hacked Edition version, what only passed the emulator and the CI status.
nav: versoes
banner: mini
kicker: Transparency
---
# Test status

What each version has been through. "On a radio" means a UV-5R Mini **NRFB V0.05, Hardware V1.7**, flashed over the K1 cable with Python. The other types were not tested here.

| Version | How it was tested |
| --- | --- |
| 0.6 | tested on the computer and in the emulator; not yet on a radio |
| 0.1, 0.2, 0.2.1, 0.3, 0.3.1, 0.5 | <span class="selo ok">yes, on a radio</span> |
| 0.2.2, 0.4, 0.4.1 | <span class="selo ok">tested on a radio</span> |

## Site tools {#ferramentas}

| Tool | State |
| --- | --- |
| Browser installer (backup, install, restore) | <span class="selo ok">tested on a radio</span> |
| Channel editor: read, edit, export | tested on a computer (Node tests) |
| Channel editor: write to the radio | <span class="selo ok">tested on a radio</span> (same code as the installer) |
| Simulator | the real 0.5 firmware, no radio |

## CI {#ci}

Every push to the `hacked-br` branch builds the firmware and runs the computer tests (transmit lock, keys, texts in the three languages). The badges below come straight from GitHub Actions.

<div class="selos-ci"><a href="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/hx-ci.yml"><img src="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/hx-ci.yml/badge.svg?branch=hacked-br" alt="HX CI" width="120" height="20" loading="lazy"></a><a href="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/build.yml"><img src="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/build.yml/badge.svg?branch=hacked-br" alt="Build" width="120" height="20" loading="lazy"></a><a href="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/guard.yml"><img src="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/guard.yml/badge.svg?branch=hacked-br" alt="Guard" width="120" height="20" loading="lazy"></a><a href="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/pages.yml"><img src="https://github.com/fernandofatech/uv5r-mini-hacked/actions/workflows/pages.yml/badge.svg?branch=hacked-br" alt="Pages" width="120" height="20" loading="lazy"></a></div>

Found a problem on a real radio? Open an [issue](https://github.com/fernandofatech/uv5r-mini-hacked/issues) with the radio type (hold 8 at power-on) and the version.
