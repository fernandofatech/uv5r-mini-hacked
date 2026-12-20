#!/usr/bin/env python3
r"""Hacked Edition 0.4: the keys and the menu tree of src/app/keymap.h, on the PC.

    python3 tests/keymap_host.py

Builds keymap.h with a small driver, with and without the key test (KEYTEST_ENABLE), and checks:
- no key does two things on one screen (KM_MAIN: screen, key and tap or hold once; the every-screen keys count on
  the main screen too);
- every job the F key had up to 0.3.1 (KM_OLD_F) is still reachable: bound to a key, or at the end of its menu path,
  and the path ends on that very row;
- every row of the menu before 0.4 (the old sections) is on a page of the new one, the hidden ones on SISTEMA;
- a page has at most 9 rows a digit can pick (the quick page 10, with 0 for MAIS), its title fits next to the path;
- every fixed row's path, typed after MENU, comes back to that row (km_path and km_walk agree), and every page is
  reached from MENU;
- the help (KM_HELP_MAIN) names every held digit's job, and app.c does the held keys from the table.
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
#include "app/keymap.h"
#define LIST(a) do { printf(#a); for (unsigned i = 0; i < sizeof a; i++) printf(" %u", a[i]); printf("\n"); } while (0)
int main(void)
{
	char p[8];
	printf("ids KEY_EQUALS=%u KEY_HASH=%u KEY_STAR=%u KEY_LAMP=%u KEY_MENU=%u KEY_AB=%u KEY_VM=%u M_BTNMAP=%u M_APP0=%u ACT0=%u PAGE0=%u PG_COUNT=%u PG_QUICK=%u PG_MAP=%u PG_G9=%u M_REGION=%u M_TXLOCK=%u\n",
	       KEY_EQUALS, KEY_HASH, KEY_STAR, KEY_LAMP, KEY_MENU, KEY_AB, KEY_VM, M_BTNMAP, M_APP0, KM_ACT0, KM_PAGE0,
	       PG_COUNT, PG_QUICK, PG_MAP, PG_G9, M_REGION, M_TXLOCK);
	for (int d = 0; d <= 9; d++)
		for (unsigned k = 0; k < 0x40u; k++)
			if (KEY_Digit((KEY_Code_t)k) == d)
				printf("digit %d %u\n", d, k);
	for (int i = 0; i < KM_MAIN_N; i++)
		printf("bind %u %u %u %u\n", KM_MAIN[i].screen, KM_MAIN[i].key, KM_MAIN[i].gesture, KM_MAIN[i].act);
	for (int i = 0; i < KM_OLD_F_N; i++) {
		int row = -1, pg = KM_OLD_F[i].path ? km_walk(KM_OLD_F[i].path, &row) : -1;
		unsigned at = pg >= 0 ? KM_PAGES[pg].rows[row] : 999u;
		printf("oldf %u %s %u %d|%s\n", KM_OLD_F[i].act, KM_OLD_F[i].path ? KM_OLD_F[i].path : "-", KM_OLD_F[i].code,
		       pg >= 0 ? (int)at : -1, KM_OLD_F[i].was);
	}
	for (int g = 0; g < PG_COUNT; g++) {
		const KmPage_t *k = &KM_PAGES[g];
		printf("page %d %u %u %u %u %s|", g, k->n, k->parent, k->kind, k->hidden, k->name);
		for (int r = 0; r < k->n; r++)
			printf(" %u", k->rows[r]);
		printf("\n");
		for (int r = 0; r < k->n; r++) {
			int back = -1, bp;
			km_path(g, r, p);
			bp = km_walk(p, &back);
			printf("path %d %d %s %d %d\n", g, r, p, bp, back);
		}
		km_path(g, -1, p);
		printf("pagepath %d %s\n", g, p);
	}
	for (int a = 0; a < KA0_COUNT; a++)
		printf("act %d %s\n", a, KM_ACT_NAME[a] ? KM_ACT_NAME[a] : "");
	LIST(SEC_CH); LIST(SEC_SCAN); LIST(SEC_TX); LIST(SEC_SYS); LIST(SEC_KEYS);
	printf("helpmain|%s\n", KM_HELP_MAIN);
	return 0;
}
'''


def run(keytest):
    os.makedirs(OUT, exist_ok=True)
    c = os.path.join(OUT, 'keymap_host.c')
    exe = os.path.join(OUT, 'keymap_host%d' % keytest + ('.exe' if os.name == 'nt' else ''))
    with open(c, 'w') as f:
        f.write(DRIVER)
    subprocess.run(['gcc', '-std=c11', '-Wall', '-Wextra', '-Werror', '-Wno-unused-function',
                    '-DKEYTEST_ENABLE=%d' % keytest, '-I', SRC, c, '-o', exe], check=True)
    return subprocess.run([exe], capture_output=True, text=True, check=True).stdout


def one(keytest):
    out = run(keytest)
    ids = dict(kv.split('=') for kv in re.search(r'^ids (.*)$', out, re.M).group(1).split())
    ids = {k: int(v) for k, v in ids.items()}
    digit_key = {int(d): int(k) for d, k in re.findall(r'^digit (\d) (\d+)$', out, re.M)}
    binds = [tuple(map(int, l.split()[1:])) for l in re.findall(r'^bind .*$', out, re.M)]
    KS_MAIN, KS_ALL, KS_APP = 0, 1, 2
    KG_TAP, KG_HOLD = 0, 1
    tag = '[keytest %d] ' % keytest

    # 1. one job per key, gesture and screen; the every-screen keys are on the main screen too
    for scr in (KS_MAIN, KS_APP):
        seen = {}
        for s, k, g, a in binds:
            if s == scr or (s == KS_ALL and scr == KS_MAIN):
                check((k, g) not in seen, tag + 'screen %d: key %d %s does one thing (%s and %s)'
                      % (scr, k, 'held' if g else 'tapped', seen.get((k, g)), a))
                seen[(k, g)] = a
    bound = {a for _, _, _, a in binds}
    held_digits = {k: a for s, k, g, a in binds if s == KS_MAIN and g == KG_HOLD and k in digit_key.values()}
    check(len(held_digits) == 10, tag + 'every digit held has a job on the main screen (%d)' % len(held_digits))
    check(any(s == KS_MAIN and k == ids['KEY_EQUALS'] and g == KG_TAP for s, k, g, _ in binds), tag + '= tapped scans')
    check(any(k == ids['KEY_HASH'] and g == KG_HOLD for s, k, g, _ in binds if s == KS_ALL), tag + '# held locks')

    # pages
    pages = {}
    for m in re.finditer(r'^page (\d+) (\d+) (\d+) (\d+) (\d+) ([^|]*)\|(.*)$', out, re.M):
        g, n, parent, kind, hidden = map(int, m.group(1, 2, 3, 4, 5))
        pages[g] = dict(n=n, parent=parent, kind=kind, hidden=hidden, name=m.group(6),
                        rows=[int(x) for x in m.group(7).split()])
    acts = dict((int(a), n) for a, n in re.findall(r'^act (\d+) (.*)$', out, re.M))
    act0, page0 = ids['ACT0'], ids['PAGE0']
    on_pages = set()
    for g, p in pages.items():
        on_pages.update(p['rows'])
        shown = p['n'] - p['hidden']
        check(shown <= (10 if g == ids['PG_QUICK'] else 9), tag + 'page %s: at most 9 rows a digit picks (%d)' % (p['name'], shown))
        check(len(p['name']) <= 10 and all(0x20 <= ord(c) <= 0x5F for c in p['name']),
              tag + 'page title %r fits beside its path and the font has it' % p['name'])
        check(p['kind'] != 0 or p['n'] > 0, tag + 'page %s has rows' % p['name'])
        for c in p['rows']:
            if act0 <= c < page0:
                check(acts.get(c - act0, '') != '', tag + 'action %d on %s has a name' % (c - act0, p['name']))
            if c >= page0:
                check(c - page0 < ids['PG_COUNT'], tag + 'page link %d on %s is a page' % (c, p['name']))
            if c < act0:
                check(c < ids['M_APP0'], tag + 'row %d on %s is a menu id' % (c, p['name']))
    check(pages[ids['PG_QUICK']]['rows'][9] == page0 + 1, tag + 'MENU 0 is MAIS')

    # every path comes back to its row; every page is reached from MENU
    for g, r, p, bp, back in re.findall(r'^path (\d+) (\d+) (\S+) (-?\d+) (-?\d+)$', out, re.M):
        g, r, bp, back = int(g), int(r), int(bp), int(back)
        if r < 9 or g == ids['PG_QUICK']:
            check((bp, back) == (g, r) or (g == ids['PG_G9'] and r >= pages[g]['n'] - pages[g]['hidden'] and bp == g),
                  tag + 'MENU %s comes back to %s row %d (got page %d row %d)' % (p, pages[g]['name'], r + 1, bp, back))
    for g, p in re.findall(r'^pagepath (\d+) (\S*)$', out, re.M):
        g = int(g)
        check(g == ids['PG_QUICK'] or len(p) > 0, tag + 'page %s is reached from MENU (%r)' % (pages[g]['name'], p))

    # 2. the old F's jobs
    for a, path, code, at, was in re.findall(r'^oldf (\d+) (\S+) (\d+) (-?\d+)\|(.*)$', out, re.M):
        a, code, at = int(a), int(code), int(at)
        ok_key = a != 0 and a in bound
        ok_path = path != '-' and at == code
        check(ok_key or ok_path, tag + '%s: still reachable (key %s, path %s)' % (was, ok_key, path))
        if path != '-':
            check(at == code, tag + '%s: MENU %s ends on its row (%d, want %d)' % (was, path, at, code))
        if a:
            check(a in bound, tag + '%s: its job %d is on a key' % (was, a))

    # 3. every row of the old sections is somewhere in the new menu
    for sec in ('SEC_CH', 'SEC_SCAN', 'SEC_TX', 'SEC_SYS', 'SEC_KEYS'):
        items = [int(x) for x in re.search(r'^%s (.*)$' % sec, out, re.M).group(1).split()]
        for it in items:
            if it == ids['M_BTNMAP']:
                check(page0 + ids['PG_MAP'] in on_pages, tag + 'BUTTON MAP is a page of the menu')
                continue
            check(it in on_pages, tag + '%s row %d is on a page of the 0.4 menu' % (sec, it))
    g9 = pages[ids['PG_G9']]
    # 0.6: REGION (the amateur region, with its warning) is a normal row just before the three hidden ones
    check(g9['hidden'] == 3 and g9['rows'][-3] == ids['M_TXLOCK'] and g9['rows'][-4] == ids['M_REGION'],
          tag + 'the hidden rows are the last of SISTEMA, REGION just before them')

    # the help names every held digit
    help_main = re.search(r'^helpmain\|(.*)', out, re.M | re.S).group(1)
    for d in range(10):
        check(re.search(r'^%d  \S' % d, help_main, re.M) is not None, tag + 'the help has digit %d held' % d)
    return out


def main():
    for kt in (0, 1):
        one(kt)
    app = open(os.path.join(SRC, 'app', 'app.c')).read()
    check('km_do(km_hold(k))' in app, 'app.c does a held key\'s job from KM_MAIN (key_fn)')
    check(re.search(r'a == KA_NONE && k == K_EQ\)\s*\n\s*a = KA_SCAN', app) is not None, 'app.c: = scans by default')
    check('s_fkey = !s_fkey;                    /* F; while typing' not in app, 'app.c: # tapped is not F any more')
    check('LOCKED: HOLD #' in app and 'LOCKED: HOLD *' not in app, 'app.c: the lock note says #')
    hints = open(os.path.join(SRC, 'ui', 'screen_main.c')).read()
    check('# F' not in hints, 'the main screen\'s hints no longer say # F')
    print('%d checks passed, %d failed' % (passed, fails))
    print('ALL OK' if not fails else 'FAILED')
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main())
