#!/usr/bin/env python3
r"""The Hacked Edition's screens in Portuguese, English and Spanish (src/ui/lang.c), on the PC.

    python tests/lang_host.py

Builds lang.c with a small driver and checks the table:
- every text has only what the font draws (a row of capitals: ASCII 0x20-0x5F, and N with tilde in Spanish; a row in
  small letters, as the hints: the Latin-1 letters ui/font_ext.h has);
- no English text twice, so a lookup has one answer;
- a text that is not in the table comes back as the same pointer (a channel name stays as it is);
- the menu's row names (MENU_NAMES, SET_ITEMS, menu_name in app.c) fit in 12 characters, the sections in 9
  (a title with the corner's "05/43"), the bottom line's messages in 21, and the info page's labels in 9;
- every English text in the table is one the firmware has, so a renamed string is noticed.
0.5, the three languages (SYSTEM, LANGUAGE):
- each row has its Portuguese, English and Spanish, and the width rules hold in Spanish as in Portuguese;
- with each language chosen, a row's key gives that language's text, and a text already translated stays as it is;
- the rows found by their Portuguese (the edition's own texts) have that Portuguese in the source, character for
  character; the hints bars fit the screen in pixels; the reasons PTT refused fit their lines;
- the help in English and Spanish keeps step with the Portuguese, line for line (app/keymap.h).
"""
import json
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, 'src')
OUT = os.path.join(ROOT, 'build', 'host')
fails = 0
passed = 0
NATIVE = 0


def check(ok, what):
    global fails, passed
    if ok:
        passed += 1
    else:
        fails += 1
        print('FAIL: ' + what)


DRIVER = r'''
#include <stdio.h>
#include <string.h>
#include "ui/lang.h"
static void hex(const char *s) { for (; *s; s++) printf("%02x", (unsigned char)*s); printf("\t"); }
int main(void)
{
	static const char other[] = "MY REPEATER";
	printf("%d\n", LANG_Pt(other) == other);
	printf("%d\n", LANG_Pt("") != 0 && LANG_Pt("")[0] == 0);
	printf("%u\n", LANG_Native());
	for (unsigned i = 0; i < LANG_Count(); i++) {
		const char *col[3] = { LANG_PtAt(i), LANG_En(i), LANG_EsAt(i) };
		const char *key = i < LANG_Native() ? LANG_En(i) : LANG_PtAt(i);
		hex(col[1]); hex(col[0]); hex(col[2]);
		for (unsigned l = 0; l < LANG_N; l++) {
			const char *t;
			gLang = (uint8_t)l;
			t = LANG_Pt(key);
			/* found: the right text; again: the same (a translated text is not translated twice) */
			printf("%d%d", !strcmp(t, col[l]), !strcmp(LANG_Pt(t), t));
		}
		gLang = LANG_PT;
		printf("\t%d\n", i >= LANG_Native() || LANG_Pt(LANG_En(i)) == LANG_PtAt(i));
	}
	return 0;
}
'''

CAPS = set(range(0x20, 0x60)) | {0x0A}
EXT = set(range(0x20, 0x7F)) | {0x01, 0x0A, 0x80, 0x81, 0x82, 0x83, 0xA1, 0xAA, 0xB0, 0xB7, 0xBA, 0xBF, 0xC0, 0xC1, 0xC2,
                                 0xC3, 0xC7, 0xC9, 0xCA, 0xCD, 0xD1, 0xD3, 0xD4, 0xD5, 0xDA, 0xE0, 0xE1, 0xE2, 0xE3, 0xE7,
                                 0xE9, 0xEA, 0xED, 0xF1, 0xF3, 0xF4, 0xF5, 0xFA, 0xFC}


def table():
    global NATIVE
    os.makedirs(OUT, exist_ok=True)
    c = os.path.join(OUT, 'lang_host.c')
    exe = os.path.join(OUT, 'lang_host' + ('.exe' if os.name == 'nt' else ''))
    with open(c, 'w') as f:
        f.write(DRIVER)
    subprocess.run(['gcc', '-std=c11', '-Wall', '-Wextra', '-Werror', '-I', SRC, c, os.path.join(SRC, 'ui', 'lang.c'),
                    '-o', exe], check=True)
    out = subprocess.run([exe], capture_output=True, check=True).stdout.decode('ascii').splitlines()
    check(out[0] == '1', 'a text not in the table comes back unchanged (same pointer)')
    check(out[1] == '1', 'an empty text stays empty')
    NATIVE = int(out[2])
    rows = []
    for line in out[3:]:
        e, p, x, flags, first = line.split('\t')
        rows.append((bytes.fromhex(e).decode('latin-1'), bytes.fromhex(p).decode('latin-1'),
                     bytes.fromhex(x).decode('latin-1'), flags, first))
    return rows


def strings_of(src, pattern):
    m = re.search(pattern, src, re.S)
    return re.findall(r'"([^"]*)"', m.group(1)) if m else []


def hint_px(t):
    """ui/status.c UI_HintBar: 6 px a character and a single space, 3 px for two spaces, from x 1"""
    x, i = 1, 0
    while i < len(t):
        if t[i] == ' ':
            pair = i + 1 < len(t) and t[i + 1] == ' '
            x += 3 if pair else 6
            i += 2 if pair else 1
            continue
        x += 6
        i += 1
    return x


def unescape(lit):
    b, i = b'', 0
    while i < len(lit):
        c = lit[i]
        if c == '\\':
            n = lit[i + 1]
            if n in '01234567':
                j = i + 1
                while j < len(lit) and j < i + 4 and lit[j] in '01234567':
                    j += 1
                b += bytes([int(lit[i + 1:j], 8)])
                i = j
                continue
            b += {'n': b'\n', 't': b'\t', '"': b'"', '\\': b'\\', "'": b"'"}.get(n, n.encode())
            i += 2
            continue
        b += c.encode('latin-1')
        i += 1
    return b.decode('latin-1')


LIT = r'"(?:[^"\\\n]|\\.)*"'


def c_strings(src):
    """the string literals of a C source, escapes decoded (Latin-1), literals next to each other joined"""
    src = re.sub(r'/\*.*?\*/', '', src, flags=re.S)
    src = re.sub(r'//[^\n]*', '', src)
    return [''.join(unescape(x[1:-1]) for x in re.findall(LIT, m.group(0)))
            for m in re.finditer(LIT + r'(?:\s*' + LIT + r')*', src)]


def main():
    rows5 = table()
    rows = [(e, p, n) for e, p, x, f, n in rows5[:NATIVE]]   # found by the English, as before 0.5
    en = [r[0] for r in rows]
    check(len(rows) > 100, 'the table has its rows (%d)' % len(rows))
    for e, p, x, flags, first in rows5:
        caps = all(ord(ch) in CAPS for ch in p)
        for name, t in (('Portuguese', p), ('English', e), ('Spanish', x)):
            if caps:
                ok = all(ord(ch) in (CAPS | {0xD1} if name == 'Spanish' else CAPS) for ch in t)
            else:
                ok = all(ord(ch) in EXT for ch in t)
            check(ok, 'the font has every character of the %s %r' % (name, t))
            check(t != '', 'the %s of %r is there' % (name, p))
        if caps and '\n' not in p:
            for t in (p, e, x):
                check(len(t) <= 21, '%r fits one line (21)' % t)
        check(flags == '11' * 3, '%r: found in each language, and a translated text stays (%s)' % (p, flags))
        check(first == '1', '%r is found as its own row' % e)
    dup = sorted({e for e in en if en.count(e) > 1})
    check(not dup, 'no English text twice: %r' % dup)
    nat = [(e, p, x) for e, p, x, f, n in rows5[NATIVE:]]
    npt = [p for e, p, x in nat]
    dup = sorted({p for p in npt if npt.count(p) > 1})
    check(not dup, 'no Portuguese found twice: %r' % dup)
    check(len(nat) > 100, 'the rows found by their Portuguese (%d)' % len(nat))
    pt = dict((r[0], r[1]) for r in rows)
    es = dict((r[0], r[2]) for r in rows5[:NATIVE])
    langs = [pt, es]                     # every width rule below, in Portuguese and in Spanish

    app = open(os.path.join(SRC, 'app', 'app.c'), encoding='latin-1').read()
    menu = strings_of(app, r'MENU_NAMES\[M_SET0\] = \{(.*?)\};')
    items = re.findall(r'(?:CHOICES|NUMBER|BUTTON)\("([^"]+)"', app)
    body = re.search(r'static const char \*menu_name\(int i\)(.*?)\n\}', app, re.S)
    named = re.findall(r'case M_\w+:\s+return "([^"]+)";', body.group(1)) if body else []
    sections = re.findall(r'\{ "([A-Z ]+)",\s+(?:SEC_\w+|0),', app)
    check(len(menu) > 20 and len(items) > 30 and len(sections) >= 6, 'menu names found in app.c')
    check('LANGUAGE' in items, 'LANGUAGE is a setting')
    for d in langs:
        for n in [x for x in menu + items + named + sections if x]:
            t = d.get(n, n)
            check(len(t) <= 12, 'menu row %r -> %r fits 12 characters' % (n, t))
        for n in sections:
            t = d.get(n, n)
            check(len(t) <= 9, 'section %r -> %r leaves room for the corner (9 characters)' % (n, t))
        for label in ['VERSION', 'BUILD', 'BATTERY', 'CHANNELS', 'UPTIME', 'LOCK', 'FLASH', 'STARTED']:
            check(len(d.get(label, label)) <= 9, 'info label %r -> %r fits 9 characters' % (label, d.get(label, label)))
        # SYSTEM INFO: the label, a space and the longest value on one line of 21 (a value is never cut or glued on)
        longest = {'BATTERY': len('7.42V 100%'), 'CHANNELS': len('999') + len(d.get(' IN USE', ' IN USE')),
                   'LOCK': len(d.get('HAM', 'HAM')[:11] + ' BR'), 'UPTIME': len('999:59:59'), 'VERSION': 12,
                   'BUILD': len('608a956-cbe1fbe'),
                   'STARTED': max(len(d.get(x, x)) for x in ('SAFE START', 'AFTER RESTART', 'NORMAL'))}
        for label, n in longest.items():
            t = d.get(label, label)
            check(len(t) + 1 + n <= 21, 'info row %r -> %r and a value of %d fit one line' % (label, t, n))
    info = open(os.path.join(SRC, 'app', 'sysinfo.c')).read()
    check('" USED"' not in info, 'SYSTEM INFO: channels in use in the language chosen')

    every = ''
    for d, _, fs in os.walk(SRC):
        for f in fs:
            if f.endswith('.c') and f != 'lang.c':
                every += open(os.path.join(d, f), errors='replace').read()
    # the apps' rows (0.3.1): between the markers in lang.c, found in the apps' sources (../UV-5R-Mini-Apps) if there
    lang = open(os.path.join(SRC, 'ui', 'lang.c'), encoding='latin-1').read()
    m = re.search(r'APPS FROM THE SHELF(.*?)END OF THE APPS', lang, re.S)
    apps_en = re.findall(r'\{ "([^"]+)", "[^"]+", "[^"]+" \}', m.group(1)) if m else []
    check(len(apps_en) >= 20, 'the apps\' rows are marked in lang.c (%d)' % len(apps_en))
    apps_dir = os.environ.get('UV5R_APPS', os.path.join(ROOT, '..', 'UV-5R-Mini-Apps'))
    apps_src, names = '', set()
    if os.path.isdir(apps_dir):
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
        for d in langs:
            t = d.get(e, e)
            if e in names:
                check(len(t) <= 12, 'app name %r -> %r fits the APPS list (12)' % (e, t))
            else:
                check(len(t) <= 14, 'app title %r -> %r fits the title bar (14)' % (e, t))
        if apps_src:
            check(e in names or '"%s"' % e in apps_src or composed.get(e, '\0') in apps_src,
                  'English %r is still in the apps' % e)
    check(pt.get('ENH SPECTRUM') != pt.get('SPECTRUM'), 'ENH SPECTRUM and SPECTRUM differ in Portuguese')
    check(es.get('ENH SPECTRUM') != es.get('SPECTRUM'), 'ENH SPECTRUM and SPECTRUM differ in Spanish')
    lits = set()
    for d, _, fs in os.walk(SRC):
        for f in fs:
            if (f.endswith('.c') or f.endswith('.h')) and f != 'lang.c':
                lits.update(c_strings(open(os.path.join(d, f), encoding='latin-1').read()))
    for e in en:
        if e in apps_en:
            continue
        check(e in lits or '"%s ' % e in every, 'English %r is still in the firmware' % e)

    native_checks(nat, rows5, lits)
    print('%d checks passed, %d failed' % (passed, fails))
    print('ALL OK' if not fails else 'FAILED')
    return 1 if fails else 0


def native_checks(nat, rows5, lits):
    """0.5: the rows found by their Portuguese, and the help in three languages"""
    for e, p, x in nat:
        check(p in lits, 'the Portuguese %r is in the source as it is' % p)
    main_c = open(os.path.join(SRC, 'ui', 'screen_main.c'), encoding='latin-1').read()
    menu_c = open(os.path.join(SRC, 'ui', 'screen_menu.c'), encoding='latin-1').read()
    hints = [t for t in c_strings(main_c[main_c.index('HINTS[] = {'):main_c.index('static void draw_hints')])
             + c_strings(menu_c[menu_c.index('HINT_MOVE[]'):menu_c.index('static unsigned text_len')]) if t]
    check(len(hints) >= 9, 'the hints bars found (%d)' % len(hints))
    byp = dict((p, (e, x)) for e, p, x in nat)
    for h in hints:
        check(h in byp, 'hints bar %r has its English and Spanish' % h)
        for t in (h,) + byp.get(h, ()):
            check(hint_px(t) <= 127, 'hints bar %r fits the screen (%d px)' % (t, hint_px(t)))
    why = main_c[main_c.index('static const Why_t WHY[]'):main_c.index('/* "450,000" */')]
    found = 0
    for code, text in re.findall(r'\{ (' + LIT + r'),\s*(' + LIT + r') \}', why):
        found += 1
        code, text = unescape(code[1:-1]), unescape(text[1:-1])
        for t in (code,) + byp.get(code, ()):
            check(len(t) <= 21, 'reason %r fits the bottom line (21)' % t)
        for t in (text,) + byp.get(text, ()):
            check(len(t.replace('\x01', '1300,000')) <= 116, 'reason %r... fits draw_refused\'s buffer' % t[:30])
        check(code == 'TX TIME OUT' or code in byp, 'reason code %r has its English and Spanish' % code)
        check(text in byp, 'reason %r... has its English and Spanish' % text[:30])
    check(found >= 14, 'the reasons PTT refused found (%d)' % found)
    km = open(os.path.join(SRC, 'app', 'keymap.h')).read()
    pages = re.findall(r'\[PG_\w+\]\s*=\s*\{ "([^"]+)"', km)
    t_en = set(r[0] for r in rows5[:NATIVE])
    check(len(pages) > 20, 'the menu pages found (%d)' % len(pages))
    for g in pages:
        for t in (g,) + byp.get(g, ()):
            check(len(t) <= 12, 'page %r -> %r fits the title (12)' % (g, t))
        check(g in byp or g in ('VOX', 'DTMF', 'APPS', 'BLUETOOTH', 'CW ID'), 'page %r has its English and Spanish' % g)
    acts = c_strings(km[km.index('KM_ACT_NAME[KA0_COUNT]'):km.index('static inline int km_digit_of')])
    for a in acts:
        check(a in byp or a in t_en or a == 'MONITOR', 'action row %r has its English and Spanish' % a)
    # the help: English and Spanish keep the Portuguese's lines (a key column where it has one, in the same order)
    for name in ('KM_HELP_MAIN', 'KM_HELP_MENU', 'KM_HELP_APP'):
        texts = {}
        for suf in ('', '_EN', '_ES'):
            m = re.search(r'static const char %s%s\[\] =(.*?);\n' % (name, suf), km, re.S)
            check(m is not None, '%s%s is there' % (name, suf))
            texts[suf] = ''.join(c_strings(m.group(1))) if m else ''
        lines = {k: v.split('\n') for k, v in texts.items()}
        check(len(lines['_EN']) == len(lines['']) == len(lines['_ES']),
              '%s: as many lines in English and Spanish as in Portuguese' % name)
        for a, b, c in zip(lines[''], lines['_EN'], lines['_ES']):
            arrows = {'SETAS': 'ARROWS', 'FLECHAS': 'ARROWS'}   # the arrow keys, named in each language
            ka = a.split('  ')[0].split()[-1] if '  ' in a else None
            ka = arrows.get(ka, ka)
            for o in (b, c):
                ko = o.split('  ')[0].split()[-1] if '  ' in o else None
                ko = arrows.get(ko, ko)
                check(ka == ko, '%s: %r and %r name the same key' % (name, a, o))
                check(all(ord(ch) in CAPS for ch in o), '%s: %r has only what the font draws' % (name, o))


if __name__ == '__main__':
    sys.exit(main())
