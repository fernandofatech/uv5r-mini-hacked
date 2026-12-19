#!/usr/bin/env python3
"""Hacked Edition 0.5: builds and runs tests/watch_host.c on the PC (with gcc).   python3 tests/watch_host.py"""
import os
import subprocess
import sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRCS = [s for s in 'radio/dualwatch.c,radio/scan.c'.split(',') if s]
out = os.path.join(ROOT, 'build', 'host')
os.makedirs(out, exist_ok=True)
exe = os.path.join(out, 'watch_host')
subprocess.run([os.environ.get('CC', 'gcc'), '-std=c11', '-O1', '-Wall', '-Wextra', '-Werror', '-I', os.path.join(ROOT, 'src'),
                '-I', os.path.join(ROOT, 'tests', 'stubs'), os.path.join(ROOT, 'tests', 'watch_host.c')]
               + [os.path.join(ROOT, 'src', s) for s in SRCS] + ['-o', exe], check=True)
sys.exit(subprocess.run([exe]).returncode)
