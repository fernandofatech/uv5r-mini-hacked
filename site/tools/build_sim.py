#!/usr/bin/env python3
"""Compila o simulador do site: o código do firmware (src/app, src/ui, src/radio, src/store) para WebAssembly, com
site/sim/sim_hw.c no lugar do hardware. Sai em site/static/sim/mini.wasm.

    python3 site/tools/build_sim.py
    python3 site/tools/build_sim.py --llvm /opt/homebrew/opt/llvm/bin --lld /opt/homebrew/opt/lld/bin

Precisa só do clang com o alvo wasm32 e do wasm-ld (LLVM do Homebrew: brew install llvm lld). Sem emscripten e sem
biblioteca C: o firmware é compilado como no rádio (freestanding), e src/driver/mem.c dá memcpy e memset.

Ficam de fora os drivers (src/driver, menos mem.c), o Bluetooth, o rádio FM da JieLi e a atualização: no lugar deles,
sim_hw.c (tela, teclado, relógio, memórias) e, para o resto, importações a que a página responde 0 (static/js/sim.js).
"""
import argparse
import os
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
SITE = os.path.dirname(HERE)
ROOT = os.path.dirname(SITE)
OUT = os.path.join(SITE, 'static', 'sim', 'mini.wasm')

SRC = '''board.c variant/nrfb.c app/app.c app/apptx.c app/input.c app/serial.c app/serialguard.c app/io.c app/light.c
app/launch.c app/home.c app/rf.c app/appdata.c app/tot.c module/feature.c radio/radio.c radio/txlock.c radio/txguard.c
radio/brband.c store/calib.c store/channels.c store/zones.c radio/tones.c store/settings.c store/name.c app/battery.c
app/flat.c radio/scan.c radio/scanskip.c radio/dualwatch.c radio/vox.c radio/dtmfseq.c radio/morse.c app/program.c
app/version.c driver/mem.c ui/font.c ui/font_ext.c ui/font4.c ui/digits.c ui/helper.c ui/theme.c ui/userfont.c
ui/textentry.c ui/icons.c ui/screen_main.c ui/smeter.c ui/screen_menu.c ui/screen_help.c ui/lang.c ui/welcome.c
app/apps.c app/sysinfo.c ui/screen_apps.c ui/status.c app/monitor.c app/monpic.c app/remset.c app/weather.c app/heard.c
bt/bt_none.c app/scratch.c app/audiolink.c module/loader.c module/shelf.c app/updater.c app/taskman.c
app/tasksys.c'''.split()

# as chaves do features.mk do firmware publicado, menos FM, Bluetooth e imagem dividida (não existem aqui)
FLAGS = '''-DINPUT_ENABLE=1 -DPROGRAM_ENABLE=1 -DPROGRAM_SCREEN_TEST=0 -DSETTINGS_ENABLE_SAVE=1 -DRADIO_ENABLE_TX=1
-DLCD_HW_SPI=1 -DTXLOCK_REGIONS=1 -DTXLOCK_REGION=4 -DTXLOCK_UNLOCK=0 -DKEYTEST_ENABLE=0 -DAPP_SPECTRUM_ENABLE=0
-DAPP_METER_ENABLE=0 -DAPP_CHANNELS_ENABLE=0 -DAPP_SYSINFO_ENABLE=1 -DAPP_SNAKE_ENABLE=0 -DAPP_FM_ENABLE=0
-DAPP_FMTX_ENABLE=0 -DAPP_APRS_ENABLE=0 -DAPP_SUBGHZ_ENABLE=0 -DAPP_MORSE_ENABLE=0 -DAPP_FCOPY_ENABLE=0
-DAPP_WEATHER_ENABLE=1 -DAPP_HEARD_ENABLE=1 -DAPP_WATERFALL_ENABLE=0 -DAPP_FREQLIST_ENABLE=0 -DAPP_MARINE_ENABLE=0
-DAPP_TIMER_ENABLE=0 -DAPP_HAMREF_ENABLE=0 -DAPP_BTSCAN_ENABLE=0 -DAPP_BTINFO_ENABLE=0 -DAPP_BTBEACON_ENABLE=0
-DAPP_FINDHUB_ENABLE=0 -DAPP_TEXT_ENABLE=0 -DAPP_BTSERIAL_ENABLE=0 -DAPP_BTCHIRP_ENABLE=0 -DBT_LE_ENABLE=0
-DBT_PAIRED_ONLY=1 -DDEBUGGING=0 -DRX_PRIORITY=1 -DCW_DECODE=1 -DFAST_SCAN=1 -DREMOTE_ENABLE=1 -DSWAP_PTT=0
-DPROGRAM_BT=0 -DTHEME_DYNAMIC'''.split()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--llvm', default='/opt/homebrew/opt/llvm/bin')
    ap.add_argument('--lld', default='/opt/homebrew/opt/lld/bin')
    a = ap.parse_args()
    cc = os.path.join(a.llvm, 'clang')
    ld = os.path.join(a.lld, 'wasm-ld')
    version = subprocess.run(['git', '-C', ROOT, 'describe', '--tags', '--always'], capture_output=True,
                             text=True).stdout.strip() or 'sim'
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    with tempfile.TemporaryDirectory() as tmp:
        objs = []
        for f in SRC + ['../site/sim/sim_hw.c']:
            o = os.path.join(tmp, f.replace('/', '_').replace('.', '_') + '.o')
            subprocess.run([cc, '--target=wasm32', '-Oz', '-ffreestanding', '-fno-builtin', '-std=c11',
                            '-Wno-attributes', '-Wno-unknown-attributes', '-I', os.path.join(ROOT, 'src')] + FLAGS +
                           ['-DFW_BUILD="%s"' % version, '-DFW_SHOW="SIM"', '-c', os.path.join(ROOT, 'src', f), '-o', o],
                           check=True)
            objs.append(o)
        # dados acima de 2 MB: o que sobra embaixo cobre os registradores que o firmware toca direto (0x1E0000..)
        subprocess.run([ld, '--no-entry', '--allow-undefined', '--strip-all', '--global-base=2228224',
                        '--initial-memory=8388608', '-z', 'stack-size=262144', '-o', OUT] + objs, check=True)
    print('%s (%d KB)' % (os.path.relpath(OUT, ROOT), os.path.getsize(OUT) // 1024))


if __name__ == '__main__':
    sys.exit(main())
