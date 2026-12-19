#!/usr/bin/env python3
"""The main screen's S-meter (src/ui/smeter.c) on the PC: tests/smeter_host.c."""
from pathlib import Path
import os
import subprocess
import sys
ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / 'build/host'
OUT.mkdir(parents=True, exist_ok=True)
exe = OUT / ('smeter_host.exe' if os.name == 'nt' else 'smeter_host')
flags = ['-fsanitize=address,undefined'] if '--sanitize' in sys.argv else []
subprocess.run([os.environ.get('CC', 'gcc'), '-std=c11', '-O1', '-g', '-Wall', '-Wextra', '-Werror', *flags,
                '-I', str(ROOT / 'src'), str(ROOT / 'tests/smeter_host.c'), str(ROOT / 'src/ui/smeter.c'), '-o', str(exe)],
               check=True)
sys.exit(subprocess.run([str(exe)]).returncode)
