#!/usr/bin/env python3
r"""The Hacked Edition's Portuguese screens (src/ui/lang.c), on the PC.

    python tests/lang_host.py

Builds lang.c with a small driver and checks the table:
- every Portuguese text has only what the built-in font draws (ASCII 0x20-0x5F: capitals, digits, signs; no accents);
- no English text twice, so a lookup has one answer;
- a text that is not in the table comes back as the same pointer (a channel name stays as it is);
- the menu's row names (MENU_NAMES, SET_ITEMS, menu_name in app.c) fit in 12 characters in Portuguese, the sections in 9
  (a title with the corner's "05/43"), the
  bottom line's messages in 21, and the info page's labels in 9;
- every English text in the table is one the firmware has, so a renamed string is noticed.
"""
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, 'src')
OUT = os.path.join(ROOT, 'build', 'host')
fails = 0
passed = 0


def check(ok, what):
    global fails, passed
    if ok:
        passed += 1
    else:
        fails += 1
        print('FAIL: ' + what)


DRIVER = r'''
#include <stdio.h>
#include "ui/lang.h"
int main(void)
{
	static const char other[] = "MY REPEATER";
	printf("%d\n", LANG_Pt(other) == other);
	printf("%d\n", LANG_Pt("") != 0 && LANG_Pt("")[0] == 0);
	for (unsigned i = 0; i < LANG_Count(); i++)
		printf("%s\t%s\t%d\n", LANG_En(i), LANG_PtAt(i), LANG_Pt(LANG_En(i)) == LANG_PtAt(i));
	return 0;
}
'''


def table():
    os.makedirs(OUT, exist_ok=True)
    c = os.path.join(OUT, 'lang_host.c')
    exe = os.path.join(OUT, 'lang_host' + ('.exe' if os.name == 'nt' else ''))
    with open(c, 'w') as f:
        f.write(DRIVER)
    subprocess.run(['gcc', '-std=c11', '-Wall', '-Wextra', '-Werror', '-I', SRC, c, os.path.join(SRC, 'ui', 'lang.c'),
                    '-o', exe], check=True)
    out = subprocess.run([exe], capture_output=True, text=True, check=True).stdout.splitlines()
    check(out[0] == '1', 'a text not in the table comes back unchanged (same pointer)')
    check(out[1] == '1', 'an empty text stays empty')
    rows = [l.split('\t') for l in out[2:]]
    return rows


def strings_of(src, pattern):
    m = re.search(pattern, src, re.S)
    return re.findall(r'"([^"]*)"', m.group(1)) if m else []


def main():
    rows = table()
    en = [r[0] for r in rows]
    check(len(rows) > 100, 'the table has its rows (%d)' % len(rows))
    for e, p, first in rows:
        check(all(0x20 <= ord(ch) <= 0x5F for ch in p), 'font has every character of %r' % p)
        check(all(0x20 <= ord(ch) <= 0x5F for ch in e), 'English key %r is as the firmware draws it' % e)
        check(len(p) <= 21, '%r fits one line (21)' % p)
        check(first == '1', '%r is found as its own row' % e)
    dup = sorted({e for e in en if en.count(e) > 1})
    check(not dup, 'no English text twice: %r' % dup)
    pt = dict((r[0], r[1]) for r in rows)

    app = open(os.path.join(SRC, 'app', 'app.c')).read()
    menu = strings_of(app, r'MENU_NAMES\[M_SET0\] = \{(.*?)\};')
    items = re.findall(r'(?:CHOICES|NUMBER|BUTTON)\("([^"]+)"', app)
    body = re.search(r'static const char \*menu_name\(int i\)(.*?)\n\}', app, re.S)
    named = re.findall(r'case M_\w+:\s+return "([^"]+)";', body.group(1)) if body else []
    sections = re.findall(r'\{ "([A-Z ]+)",\s+(?:SEC_\w+|0),', app)
    check(len(menu) > 20 and len(items) > 30 and len(sections) >= 6, 'menu names found in app.c')
    for n in [x for x in menu + items + named + sections if x]:
        t = pt.get(n, n)
        check(len(t) <= 12, 'menu row %r -> %r fits 12 characters' % (n, t))
    for n in sections:
        t = pt.get(n, n)
        check(len(t) <= 9, 'section %r -> %r leaves room for the corner (9 characters)' % (n, t))
    for label in ['VERSION', 'BUILD', 'BATTERY', 'CHANNELS', 'UPTIME', 'LOCK', 'FLASH', 'STARTED']:
        check(len(pt.get(label, label)) <= 9, 'info label %r -> %r fits 9 characters' % (label, pt.get(label, label)))
    # SYSTEM INFO: the label, a space and the longest value on one line of 21 (a value is never cut or glued on)
    longest = {'BATTERY': len('7.42V 100%'), 'CHANNELS': len('999 USADOS'), 'LOCK': len('RADIOAMADOR BR'),
               'UPTIME': len('999:59:59'), 'VERSION': 12, 'BUILD': len('608a956-cbe1fbe'),
               'STARTED': max(len(pt.get(x, x)) for x in ('SAFE START', 'AFTER RESTART', 'NORMAL'))}
    for label, n in longest.items():
        t = pt.get(label, label)
        check(len(t) + 1 + n <= 21, 'info row %r -> %r and a value of %d fit one line' % (label, t, n))
    info = open(os.path.join(SRC, 'app', 'sysinfo.c')).read()
    check('" USED"' not in info, 'SYSTEM INFO: channels in use in Portuguese')

    every = ''
    for d, _, fs in os.walk(SRC):
        for f in fs:
            if f.endswith('.c') and f != 'lang.c':
                every += open(os.path.join(d, f), errors='replace').read()
    # the apps' rows (0.3.1): between the markers in lang.c, found in the apps' sources (../UV-5R-Mini-Apps) if there
    lang = open(os.path.join(SRC, 'ui', 'lang.c')).read()
    m = re.search(r'APPS FROM THE SHELF(.*?)END OF THE APPS', lang, re.S)
    apps_en = re.findall(r'\{ "([^"]+)", "[^"]+" \}', m.group(1)) if m else []
    check(len(apps_en) >= 20, 'the apps\' rows are marked in lang.c (%d)' % len(apps_en))
    apps_dir = os.environ.get('UV5R_APPS', os.path.join(ROOT, '..', 'UV-5R-Mini-Apps'))
    apps_src, names = '', set()
    if os.path.isdir(apps_dir):
        import json
        for d, _, fs in os.walk(apps_dir):
            for f in fs:
                if f.endswith('.c'):
                    apps_src += open(os.path.join(d, f), errors='replace').read()
                elif f == 'manifest.json':
                    try:
                        names.add(json.load(open(os.path.join(d, f)))['name'])
                    except (ValueError, KeyError):
                        pass
    composed = {'SIDE A ZONE': '"A ZONE"', 'SIDE B ZONE': '"B ZONE"'}   # zones.c puts "SIDE " and "A ZONE" together
    for e in apps_en:
        t = pt.get(e, e)
        if e in names:
            check(len(t) <= 12, 'app name %r -> %r fits the APPS list (12)' % (e, t))
        else:
            check(len(t) <= 14, 'app title %r -> %r fits the title bar (14)' % (e, t))
        if apps_src:
            check(e in names or '"%s"' % e in apps_src or composed.get(e, '\0') in apps_src,
                  'English %r is still in the apps' % e)
    check(pt.get('ENH SPECTRUM') != pt.get('SPECTRUM'), 'ENH SPECTRUM and SPECTRUM differ in Portuguese')
    for e in en:
        if e in apps_en:
            continue
        check('"%s"' % e in every or '"%s ' % e in every, 'English %r is still in the firmware' % e)

    print('%d checks passed, %d failed' % (passed, fails))
    print('ALL OK' if not fails else 'FAILED')
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main())
