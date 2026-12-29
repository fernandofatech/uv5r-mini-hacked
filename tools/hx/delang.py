#!/usr/bin/env python3
"""Hacked Edition: puts the English words of an upstream version back in place of its TR_ macros (src/lang/en.h).

The edition has its own languages, chosen on the radio (src/ui/lang.h, by the English text), so it does not use
upstream's build-time ones. Run this in a checkout of the upstream version, commit, and merge that commit:
    python3 tools/hx/delang.py <checkout>"""
import pathlib, re, sys
root = pathlib.Path(sys.argv[1])
words = {}
for m in re.finditer(r'^#define (TR_\w+) (.*?)(?:\s*/\* max.*)?$', (root / 'src/lang/en.h').read_text(), re.M):
    words[m[1]] = m[2].strip()
n = 0
for f in sorted([*root.glob('src/**/*.[ch]'), *root.glob('tests/*.[ch]')]):
    if 'src/lang/' in f.as_posix():
        continue
    s = f.read_text()
    def sub(m):
        global n
        if m[0] not in words:
            sys.exit('%s: %s is not in en.h' % (f, m[0]))
        n += 1
        return words[m[0]]
    t = re.sub(r'\bTR_[A-Z0-9_]+\b', sub, s)
    t = re.sub(r'^#include "lang/lang\.h".*\n', '', t, flags=re.M)
    if t != s:
        f.write_text(t)
print(len(words), 'words,', n, 'places')
