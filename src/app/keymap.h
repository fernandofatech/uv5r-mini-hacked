/* Hacked Edition 0.4: what the keys do and where every setting lives in the menu, as tables.
 *
 * The scheme follows the one of Ferrite (ferritefw.dev), written again for this radio; none of its code is used:
 *   - MENU opens the quick settings of the active side: MENU 1-9 (squelch, power, mode, tones, shift, step, watch,
 *     save to a channel, battery save). MENU 0 is MAIS, the whole menu in nine groups. A path such as MENU 0 8 2 1
 *     always means the same item (VOX), on every page and in every build.
 *   - there is no F key any more. Its jobs are held digits (KM_MAIN), held keys, the = key and menu rows
 *     (KM_OLD_F lists each one and where it went).
 *   - # held locks the keys (in an app * held, as before: there # held is still F for UP/DOWN), = scans.
 *
 * Only data and small lookups, no radio calls: app/app.c includes it once, and tests/keymap_host.py builds it on the PC
 * to check that no key does two things on one screen, that every job of the old F is still reachable, and that every
 * row of the old menu is somewhere in the new one.
 *
 * Menu ids (M_*) are the same as before 0.4, so the settings link (app/remset.h), the web page and the apps that open
 * the menu (app/menu.h) see no change. */
#ifndef APP_KEYMAP_H
#define APP_KEYMAP_H

#include <stdbool.h>
#include <stdint.h>
#include "app/keys.h"
#include "ui/lang.h"                     /* 0.5: gLang, for KM_HELP_IN */

/* ------------------------------------------------------------------------------------------- menu ids */
enum { M_AB, M_DW, M_MEM, M_SCAN, M_SCANMODE, M_SQL, M_VOL, M_STEP, M_BW, M_MOD, M_RXTONE, M_TXTONE, M_SHIFT,
       M_OFFSET, M_POWER, M_TSCAN, M_TSCANSAVE, M_CHSAVE, M_CHDEL, M_SCANADD, M_CHNAME, M_FREQ, M_HOME, M_SCANLO /* SCAN FROM again (1.0.27), at its old id; M_HOME was SCAN FROM once; SCAN TO is new, after ZONE */, M_NAME, M_ZONE, M_SCANHI, M_SET0 };
#define MENU_SET_COUNT 50                /* rows of SET_ITEMS in app.c (checked there) */
#define SI(n)      (M_SET0 + (n))        /* SET_ITEMS row n */
#define M_SETEND   (M_SET0 + MENU_SET_COUNT)  /* first item after the setting bytes */
#define M_BATT     (M_SET0 + 17)
#define M_SLEEP    (M_SET0 + 18)
#define M_BSAVE    (M_SET0 + 19)
#define M_EQ_PRESS (M_SET0 + 20)
#define M_EQ_DBL   (M_SET0 + 21)
#define M_EQ_HOLD  (M_SET0 + 22)
#define M_LOCKPTT  (M_SET0 + 23)
#define M_SLEEPNOW M_SETEND             /* sleep at once */
#if KEYTEST_ENABLE
#define M_KEYTEST  (M_SLEEPNOW + 1)
#define M_TASKS    (M_KEYTEST + 1)
#else
#define M_TASKS    (M_SLEEPNOW + 1)     /* no KEY TEST in this build (features.mk ENABLE_KEYTEST) */
#endif
#define M_BTNMAP   (M_TASKS + 1)         /* the BUTTON MAP page */
#define M_ABOUT    (M_BTNMAP + 1)
#define M_PRIO     (M_ABOUT + 1)         /* 0.5: the priority channel (a channel, or OFF) */
#define M_CALL     (M_ABOUT + 2)         /* 0.5: CW ID's callsign (typed as RADIO NAME is) */
#define M_NORMAL   (M_ABOUT + 3)         /* the normal menu: items 1..M_NORMAL */
/* Hidden items: shown only when the radio was switched on with = held (the update mode's key without PTT-A), which
 * opens the menu at the first of them. They go again when the menu is left. Hacked Edition 0.6: REGION (the amateur
 * region, set with a warning to confirm) is a normal row of SISTEMA, just before them. */
#define M_REGION   M_NORMAL
#define M_TXLOCK   (M_NORMAL + 1)
#define M_PCINST   (M_NORMAL + 2)        /* PC INSTALL (app/updater.h): set by the radio's own keys only */
#define M_BATRST   (M_NORMAL + 3)        /* BATT RESET: forget the learned full voltage (a new battery) */
#define M_COUNT    (M_NORMAL + 4)
#define M_APP0     M_COUNT               /* the apps: M_APP0 + the loader's index */

/* The sections of the menu before 0.4. The radio no longer shows them as pages, but the settings link
 * (SETLIST_Sections), the apps' menu feature (app/menu.h) and APP_MenuOpen still list and name settings by them. */
static const uint8_t SEC_CH[] = { M_FREQ, M_CHNAME, M_RXTONE, M_TXTONE, M_SHIFT, M_OFFSET, SI(37), M_POWER, M_BW, M_MOD,
                                  M_STEP, M_SQL, M_SCANADD, M_CHSAVE, M_CHDEL };
static const uint8_t SEC_SCAN[] = { M_AB, M_MEM, M_DW, M_SCAN, M_SCANMODE, M_TSCAN, M_TSCANSAVE, M_ZONE, M_SCANLO, M_SCANHI, SI(34), SI(38), SI(39),
                                    SI(41), SI(42), SI(43), M_PRIO, SI(44), SI(45) };
static const uint8_t SEC_TX[] = { SI(2), SI(3), SI(4), SI(5), SI(6), SI(7), SI(8), SI(9), SI(10), SI(11), SI(12), SI(32),
                                  M_CALL, SI(48) };
static const uint8_t SEC_SYS[] = { M_VOL, SI(31), SI(1), SI(36), SI(0), SI(35), SI(15), SI(16), M_BATT, M_BSAVE, M_SLEEP, SI(30), SI(33), M_SLEEPNOW, SI(13), M_LOCKPTT, SI(28),
                                   SI(14), M_NAME, M_BTNMAP, M_TASKS, M_HOME,
#if KEYTEST_ENABLE
                                   M_KEYTEST,
#endif
                                   SI(40), SI(46), SI(47), SI(49), M_REGION, M_TXLOCK, M_PCINST, M_BATRST };
#define HIDDEN_N 3                       /* the hidden items at the end of SEC_SYS (and of the SISTEMA page); 0.6: REGION is shown */
static const uint8_t SEC_KEYS[] = { M_EQ_PRESS, M_EQ_DBL, M_EQ_HOLD, SI(24), SI(25), SI(26), SI(27) };

/* ------------------------------------------------------------------------------------------- the 0.4 menu */
/* A row of a page is a menu id (below KM_ACT0), an action (KM_ACT0 + KA_*: something done at once, MENU on it does
 * it) or another page (KM_PAGE(p)). Menu ids of apps (M_APP0 + n) are only on the app pages, which are lists made
 * when shown (PK_APPS, PK_LISTEN, PK_BT). */
#define KM_ACT0     0xC0
#define KM_PAGE0    0xE0
#define KM_PAGE(p)  ((uint8_t)(KM_PAGE0 + (p)))
#define KM_IS_PAGE(c) ((c) >= KM_PAGE0)
#define KM_IS_ACT(c)  ((c) >= KM_ACT0 && (c) < KM_PAGE0)

/* Actions: jobs that are not a setting. Also what a held key or digit does on the main screen (KM_MAIN). */
enum {
	KA0_NONE, KA0_STEP, KA0_POWER, KA0_VOX, KA0_DW, KA0_MONITOR, KA0_FMRADIO, KA0_SPECTRUM, KA0_FCOPY,
	KA0_SQUELCH,   /* opens MENU 1, the squelch, being changed (the old F + UP/DOWN) */
	KA0_TONES,     /* opens MENU 4, the tones */
	KA0_REVERSE, KA0_COPY /* a channel to the VFO; in the VFO, save it as a channel */, KA0_TSCAN, KA0_SCAN, KA0_LOCK,
	KA0_HELP, KA0_QUICK, KA0_MORE, KA0_AB, KA0_VM, KA0_BW, KA0_LAMP, KA0_TOVFO,
	KA0_CSET, KA0_CSWAP,   /* 0.5: C = ATIVO, TROCA C (the VIGIA page) */
	KA0_COUNT
};
#define KM_ACT(a) ((uint8_t)(KM_ACT0 + (a)))

enum {
	PG_QUICK, PG_MORE,
	PG_G1, PG_G2, PG_G3, PG_G4, PG_G5, PG_G6, PG_G7, PG_G8, PG_G9,   /* MENU 0 1 .. MENU 0 9 */
	PG_TONES, PG_SHIFT, PG_SCREEN, PG_SOUND, PG_POWER, PG_VOX, PG_DTMF, PG_TXADV, PG_KEYS, PG_MAP,
	PG_WATCH, PG_CWID,     /* 0.5: VIGIA (MENU 7), CW ID (MENU 0 8 9) */
	PG_COUNT
};
enum { PK_LIST, PK_APPS /* every radio app, in groups */, PK_LISTEN /* the apps of the ESCUTA group */,
       PK_BT /* BLUETOOTH ON/OFF and the Bluetooth apps */ };

typedef struct {
	const char    *name;                 /* the title, in Portuguese, at most 10 characters (room for the path) */
	const uint8_t *rows;
	uint8_t        n;
	uint8_t        parent;               /* EXIT goes there; PG_QUICK's is itself (EXIT goes to the main screen) */
	uint8_t        kind;                 /* PK_ */
	uint8_t        hidden;               /* how many rows at the end only the hidden menu shows */
} KmPage_t;

/* MENU: the active side's quick settings, 1-9, and 0 for the rest */
static const uint8_t KMR_QUICK[] = { M_SQL, M_POWER, M_MOD, KM_PAGE(PG_TONES), KM_PAGE(PG_SHIFT), M_STEP, KM_PAGE(PG_WATCH), M_CHSAVE,
                                     M_BSAVE, KM_PAGE(PG_MORE) };
static const uint8_t KMR_MORE[] = { KM_PAGE(PG_G1), KM_PAGE(PG_G2), KM_PAGE(PG_G3), KM_PAGE(PG_G4), KM_PAGE(PG_G5),
                                    KM_PAGE(PG_G6), KM_PAGE(PG_G7), KM_PAGE(PG_G8), KM_PAGE(PG_G9) };
static const uint8_t KMR_G1[] = { M_DW, M_SCAN, M_SCANMODE, SI(38), SI(39), SI(34), M_SCANADD, M_ZONE, SI(45), M_SCANLO, M_SCANHI };
static const uint8_t KMR_G2[] = { M_MEM, M_AB, M_FREQ, M_CHNAME, M_CHSAVE, M_CHDEL, M_BW, SI(15), SI(16) };
static const uint8_t KMR_G3[] = { KM_ACT(KA0_SPECTRUM), KM_ACT(KA0_FCOPY), KM_ACT(KA0_FMRADIO), M_TSCAN,
                                  KM_ACT(KA0_REVERSE), KM_ACT(KA0_TOVFO), KM_ACT(KA0_MONITOR) };
static const uint8_t KMR_G7[] = { KM_PAGE(PG_SCREEN), KM_PAGE(PG_SOUND), KM_PAGE(PG_POWER) };
static const uint8_t KMR_G8[] = { SI(2), KM_PAGE(PG_VOX), SI(31), SI(4), KM_PAGE(PG_DTMF), SI(32), SI(3), KM_PAGE(PG_TXADV),
                                  KM_PAGE(PG_CWID) };
static const uint8_t KMR_G9[] = { KM_PAGE(PG_KEYS), M_NAME, M_HOME, M_TASKS, SI(28), M_ABOUT, SI(49),
                                  M_REGION, M_TXLOCK, M_PCINST, M_BATRST };
static const uint8_t KMR_TONES[] = { M_RXTONE, M_TXTONE, M_TSCAN, M_TSCANSAVE };
static const uint8_t KMR_SHIFT[] = { M_SHIFT, M_OFFSET, SI(37), KM_ACT(KA0_REVERSE) };
static const uint8_t KMR_SCREEN[] = { SI(0), SI(35), SI(40), M_BATT, SI(36), SI(14), SI(46), SI(47) };
static const uint8_t KMR_SOUND[] = { M_VOL, SI(1) };
static const uint8_t KMR_POWER[] = { M_BSAVE, M_SLEEP, SI(30), SI(33), M_SLEEPNOW };
static const uint8_t KMR_VOX[] = { SI(9), SI(10), SI(11) };
static const uint8_t KMR_DTMF[] = { SI(7), SI(8), SI(12) };
static const uint8_t KMR_TXADV[] = { SI(5), SI(6) };
static const uint8_t KMR_KEYS[] = { SI(13), M_LOCKPTT, KM_PAGE(PG_MAP),
#if KEYTEST_ENABLE
                                    M_KEYTEST,
#endif
};

/* 0.5: VIGIA, the watch and the slots: the mode, each slot ON / MUDO / DESL, C = ATIVO, TROCA C, the priority */
static const uint8_t KMR_WATCH[] = { M_DW, SI(41), SI(42), SI(43), KM_ACT(KA0_CSET), KM_ACT(KA0_CSWAP), M_PRIO, SI(44) };
static const uint8_t KMR_CWID[] = { M_CALL, SI(48) };

#define KM_ROWS(a) a, (uint8_t)(sizeof a / sizeof a[0])
static const KmPage_t KM_PAGES[PG_COUNT] = {
	[PG_QUICK]  = { "AJUSTES",    KM_ROWS(KMR_QUICK),  PG_QUICK, PK_LIST, 0 },
	[PG_MORE]   = { "MAIS",       KM_ROWS(KMR_MORE),   PG_QUICK, PK_LIST, 0 },
	[PG_G1]     = { "VARREDURA",  KM_ROWS(KMR_G1),     PG_MORE,  PK_LIST, 0 },
	[PG_G2]     = { "CANAIS",     KM_ROWS(KMR_G2),     PG_MORE,  PK_LIST, 0 },
	[PG_G3]     = { "UTILIDADES", KM_ROWS(KMR_G3),     PG_MORE,  PK_LIST, 0 },
	[PG_G4]     = { "ESCUTA",     0, 0,                PG_MORE,  PK_LISTEN, 0 },
	[PG_G5]     = { "BLUETOOTH",  0, 0,                PG_MORE,  PK_BT, 0 },
	[PG_G6]     = { "APPS",       0, 0,                PG_MORE,  PK_APPS, 0 },
	[PG_G7]     = { "TELA E SOM", KM_ROWS(KMR_G7),     PG_MORE,  PK_LIST, 0 },
	[PG_G8]     = { "TRANSMITIR", KM_ROWS(KMR_G8),     PG_MORE,  PK_LIST, 0 },
	[PG_G9]     = { "SISTEMA",    KM_ROWS(KMR_G9),     PG_MORE,  PK_LIST, HIDDEN_N },
	[PG_TONES]  = { "TONS",       KM_ROWS(KMR_TONES),  PG_QUICK, PK_LIST, 0 },
	[PG_SHIFT]  = { "DESVIO",     KM_ROWS(KMR_SHIFT),  PG_QUICK, PK_LIST, 0 },
	[PG_SCREEN] = { "TELA",       KM_ROWS(KMR_SCREEN), PG_G7,    PK_LIST, 0 },
	[PG_SOUND]  = { "SOM",        KM_ROWS(KMR_SOUND),  PG_G7,    PK_LIST, 0 },
	[PG_POWER]  = { "ENERGIA",    KM_ROWS(KMR_POWER),  PG_G7,    PK_LIST, 0 },
	[PG_VOX]    = { "VOX",        KM_ROWS(KMR_VOX),    PG_G8,    PK_LIST, 0 },
	[PG_DTMF]   = { "DTMF",       KM_ROWS(KMR_DTMF),   PG_G8,    PK_LIST, 0 },
	[PG_TXADV]  = { "AVANCADO",   KM_ROWS(KMR_TXADV),  PG_G8,    PK_LIST, 0 },
	[PG_KEYS]   = { "TECLAS",     KM_ROWS(KMR_KEYS),   PG_G9,    PK_LIST, 0 },
	[PG_MAP]    = { "BOTOES",     KM_ROWS(SEC_KEYS),   PG_KEYS,  PK_LIST, 0 },
	[PG_WATCH]  = { "VIGIA",      KM_ROWS(KMR_WATCH),  PG_QUICK, PK_LIST, 0 },
	[PG_CWID]   = { "CW ID",      KM_ROWS(KMR_CWID),   PG_G8,    PK_LIST, 0 },
};
#undef KM_ROWS

/* What an action row is called (its name on the page) */
static const char *const KM_ACT_NAME[KA0_COUNT] = {
	[KA0_SPECTRUM] = "ESPECTRO", [KA0_FCOPY] = "COPIA FREQ", [KA0_FMRADIO] = "RADIO FM", [KA0_REVERSE] = "REVERSO",
	[KA0_TOVFO] = "CANAL P/ VFO", [KA0_MONITOR] = "MONITOR", [KA0_CSET] = "C = ATIVO", [KA0_CSWAP] = "TROCA C",
};

/* The digit for row r of a page: 1-9, and 0 for the tenth row of the quick page (MAIS) */
static inline int km_digit_of(int page, int r) { return page == PG_QUICK && r == 9 ? 0 : r + 1; }
/* The row a digit picks on a page, or -1 */
static inline int km_row_of(int page, int d)
{
	if (d == 0)
		return page == PG_QUICK ? 9 : -1;
	return d >= 1 && d <= 9 ? d - 1 : -1;
}

/* The row of a page that opens page p, or -1 */
static inline int km_link_row(int page, int p)
{
	const KmPage_t *g = &KM_PAGES[page];
	for (int r = 0; r < g->n; r++)
		if (g->rows[r] == KM_PAGE(p))
			return r;
	return -1;
}

/* The path of row r of a page as typed after MENU, "0821" (VOX): out has room for 8. Returns its length. */
static inline int km_path(int page, int r, char *out)
{
	char rev[8];
	int n = 0;

	if (r >= 0 && n < 7)
		rev[n++] = (char)('0' + km_digit_of(page, r));
	while (page != PG_QUICK && n < 7) {
		int up = KM_PAGES[page].parent, lr = km_link_row(up, page);
		if (lr < 0)
			break;
		rev[n++] = (char)('0' + km_digit_of(up, lr));
		page = up;
	}
	for (int i = 0; i < n; i++)
		out[i] = rev[n - 1 - i];
	out[n] = 0;
	return n;
}

/* The first page (in the order above) with code c on a fixed row; -1 if none. *row gets the row. */
static inline int km_find(uint8_t c, int *row)
{
	for (int p = 0; p < PG_COUNT; p++)
		for (int r = 0; r < KM_PAGES[p].n; r++)
			if (KM_PAGES[p].rows[r] == c) {
				if (row)
					*row = r;
				return p;
			}
	return -1;
}

/* Walk a typed path from the quick page: the page and the row it ends on, or -1 (a digit with no row, or a step into
 * an app page, which is not fixed). */
static inline int km_walk(const char *path, int *row)
{
	int page = PG_QUICK, r = -1;

	for (; *path; path++) {
		if (r >= 0) {                    /* the last row was a page: into it */
			uint8_t c = KM_PAGES[page].rows[r];
			if (!KM_IS_PAGE(c))
				return -1;
			page = c - KM_PAGE0;
			if (KM_PAGES[page].kind != PK_LIST)
				return -1;
		}
		r = km_row_of(page, *path - '0');
		if (r < 0 || r >= KM_PAGES[page].n)
			return -1;
	}
	if (row)
		*row = r;
	return page;
}

/* ------------------------------------------------------------------------------------------- the keys */
/* Where a key's job applies, how it is pressed, and the job. KS_MAIN is the main screen with nothing typed and no scan
 * (typing, the scan and the tone scan take the keys as before); KS_ALL every screen but an app; KS_APP an app. */
enum { KS_MAIN, KS_ALL, KS_APP };
enum { KG_TAP, KG_HOLD };
typedef struct {
	uint8_t screen, key, gesture, act;   /* key: KEY_Code_t; act: KA0_* */
} KmBind_t;

/* The main screen's keys. app.c does a held key's job from here (key_fn); the taps it does itself, as listed. The =
 * key's are BUTTON MAP's defaults (= PRESS: scan, = HOLD: monitor while held); a key set to something else there does
 * that instead. */
static const KmBind_t KM_MAIN[] = {
	{ KS_MAIN, KEY_0, KG_HOLD, KA0_FMRADIO },  { KS_MAIN, KEY_1, KG_HOLD, KA0_SPECTRUM },
	{ KS_MAIN, KEY_2, KG_HOLD, KA0_POWER },    { KS_MAIN, KEY_3, KG_HOLD, KA0_SQUELCH },
	{ KS_MAIN, KEY_4, KG_HOLD, KA0_DW },       { KS_MAIN, KEY_5, KG_HOLD, KA0_TONES },
	{ KS_MAIN, KEY_6, KG_HOLD, KA0_STEP },     { KS_MAIN, KEY_7, KG_HOLD, KA0_VOX },
	{ KS_MAIN, KEY_8, KG_HOLD, KA0_REVERSE },  { KS_MAIN, KEY_9, KG_HOLD, KA0_MONITOR },
	{ KS_MAIN, KEY_STAR, KG_HOLD, KA0_TSCAN }, { KS_MAIN, KEY_STAR, KG_TAP, KA0_BW },
	{ KS_MAIN, KEY_HASH, KG_TAP, KA0_HELP },
	{ KS_MAIN, KEY_MENU, KG_TAP, KA0_QUICK },  { KS_MAIN, KEY_MENU, KG_HOLD, KA0_MORE },
	{ KS_MAIN, KEY_AB, KG_TAP, KA0_AB },       { KS_MAIN, KEY_AB, KG_HOLD, KA0_QUICK },
	{ KS_MAIN, KEY_VM, KG_TAP, KA0_VM },       { KS_MAIN, KEY_VM, KG_HOLD, KA0_COPY },
	{ KS_MAIN, KEY_EQUALS, KG_TAP, KA0_SCAN }, { KS_MAIN, KEY_EQUALS, KG_HOLD, KA0_MONITOR },
	{ KS_ALL, KEY_HASH, KG_HOLD, KA0_LOCK },   { KS_ALL, KEY_LAMP, KG_TAP, KA0_LAMP },
	{ KS_ALL, KEY_LAMP, KG_HOLD, KA0_HELP },
	{ KS_APP, KEY_STAR, KG_HOLD, KA0_LOCK },   { KS_APP, KEY_LAMP, KG_TAP, KA0_LAMP },
	{ KS_APP, KEY_LAMP, KG_HOLD, KA0_HELP },
};
#define KM_MAIN_N ((int)(sizeof KM_MAIN / sizeof KM_MAIN[0]))

/* A held key's job on the main screen, or KA0_NONE */
static inline uint8_t km_hold(KEY_Code_t k)
{
	for (int i = 0; i < KM_MAIN_N; i++)
		if (KM_MAIN[i].screen == KS_MAIN && KM_MAIN[i].gesture == KG_HOLD && KM_MAIN[i].key == (uint8_t)k)
			return KM_MAIN[i].act;
	return KA0_NONE;
}

/* Every job the F key had up to 0.3.1 (F then the key, and the held digits that did the same), and where it is now:
 * its job (bound in KM_MAIN, or 0 when it is only in the menu) and its menu path (0: none). tests/keymap_host.py
 * checks each is reachable; docs/teclas-v0.4.md is the same list for people. */
typedef struct {
	const char *was;                     /* how it was reached */
	uint8_t     act;                     /* KA0_*: the job now bound to a key (KM_MAIN), or KA0_NONE */
	const char *path;                    /* MENU then these digits, or 0 */
	uint8_t     code;                    /* what that path ends on: a menu id, KM_ACT() or KM_PAGE() */
} KmOldF_t;

static const KmOldF_t KM_OLD_F[] = {
	{ "F 1 / SEGURE 1: PASSO",          KA0_STEP,     "6",    M_STEP },
	{ "F 2 / SEGURE 2: A/B",            KA0_AB,       "022",  M_AB },
	{ "F 3 / SEGURE 3: VFO/CANAL",      KA0_VM,       "021",  M_MEM },
	{ "F 4 / SEGURE 4: COPIA FREQ",     KA0_NONE,     "032",  KM_ACT(KA0_FCOPY) },
	{ "F 5 / SEGURE 5: ESPECTRO",       KA0_SPECTRUM, "031",  KM_ACT(KA0_SPECTRUM) },
	{ "F 6 / SEGURE 6: POTENCIA",       KA0_POWER,    "2",    M_POWER },
	{ "F 7: VOX",                       KA0_VOX,      "0821", SI(9) },
	{ "F 8 / SEGURE 8: ESCUTA DUPLA",   KA0_DW,       "71",   M_DW },
	{ "F 9 / SEGURE 9: MONITOR",        KA0_MONITOR,  "037",  KM_ACT(KA0_MONITOR) },
	{ "F 0 / SEGURE 0: RADIO FM",       KA0_FMRADIO,  "033",  KM_ACT(KA0_FMRADIO) },
	{ "F * : BUSCA TOM",                KA0_TSCAN,    "43",   M_TSCAN },
	{ "F A/B: REVERSO",                 KA0_REVERSE,  "54",   KM_ACT(KA0_REVERSE) },
	{ "F V/M: CANAL P/ VFO",            KA0_COPY,     "036",  KM_ACT(KA0_TOVFO) },
	{ "F SETAS: SILENCIADOR",           KA0_SQUELCH,  "1",    M_SQL },
	{ "SEGURE #: VARREDURA",            KA0_SCAN,     "012",  M_SCAN },
	{ "SEGURE *: TRAVA TECLAS",         KA0_LOCK,     0,      0 },
	{ "SEGURE A/B, V/M, MENU: MAPA DE BOTOES", KA0_NONE, "0913", KM_PAGE(PG_MAP) },
};
#define KM_OLD_F_N ((int)(sizeof KM_OLD_F / sizeof KM_OLD_F[0]))

/* ------------------------------------------------------------------------------------------- help */
/* The help (LAMP held, # on the main screen): the keys above in words. docs/teclas-v0.4.md says the same at length. */
static const char KM_HELP_MAIN[] =
	"SEGURE:\n"
	"1  ESPECTRO\n"
	"2  POTENCIA\n"
	"3  SILENCIADOR\n"
	"4  ESCUTA DUPLA/TRIPLA\n"
	"5  TONS\n"
	"6  PASSO\n"
	"7  VOX\n"
	"8  REVERSO\n"
	"9  MONITOR\n"
	"0  RADIO FM\n"
	"*  BUSCA TOM\n"
	"#  TRAVA TECLAS\n"
	"=  MONITOR\n"
	"MENU  MAIS\n"
	"A/B  AJUSTES\n"
	"V/M  CANAL P/ VFO, NO VFO SALVA CANAL\n"
	"LAMP  AJUDA\n"
	"TOQUE:\n"
	"MENU  AJUSTES\n"
	"=  VARREDURA\n"
	"#  AJUDA\n"
	"*  LARGURA\n"
	"A/B  LADO A/B\n"
	"V/M  VFO/CANAL\n"
	"0-9  FREQUENCIA\n"
	"LAMP  LUZ\n"
	"VARRENDO:\n"
	"SETAS  SEGUE NA DIRECAO\n"
	"0  PULAR\n"
	"1  LIMPA PULOS\n"
	"=  PARA\n"
	"EXIT  VOLTA AO INICIO";

static const char KM_HELP_MENU[] =
	"0-9  ESCOLHE E ABRE\n"
	"SETAS  MOVER / MUDAR\n"
	"MENU  ABRIR / GRAVAR\n"
	"EXIT  VOLTA UM NIVEL\n"
	"SEGURE EXIT  APAGA APP\n"
	"SEGURE #  TRAVA TECLAS\n"
	"LAMP  LUZ\n"
	"SEGURE LAMP  AJUDA\n"
	"AJUSTES (MENU):\n"
	"1  SILENCIADOR\n"
	"2  POTENCIA\n"
	"3  MODO\n"
	"4  TONS\n"
	"5  DESVIO\n"
	"6  PASSO\n"
	"7  VIGIA: ESCUTA, SLOTS A B C\n"
	"8  SALVA CANAL\n"
	"9  ECONOMIA\n"
	"0  MAIS\n"
	"MAIS (MENU 0):\n"
	"1  VARREDURA\n"
	"2  CANAIS\n"
	"3  UTILIDADES\n"
	"4  ESCUTA\n"
	"5  BLUETOOTH\n"
	"6  APPS\n"
	"7  TELA E SOM\n"
	"8  TRANSMITIR\n"
	"9  SISTEMA";

/* added under every app's own */
static const char KM_HELP_APP[] =
	"SEGURE #  F LIGA/DESL\n"
	"F SETAS  # E *\n"
	"SEGURE *  TRAVA TECLAS\n"
	"LAMP  LUZ";

/* Hacked Edition 0.5: the three helps in English and in Spanish (SYSTEM, LANGUAGE): the same lines as above, in the
 * same order. tests/help_host.py checks they keep step. */
static const char KM_HELP_MAIN_EN[] =
	"HOLD:\n"
	"1  SPECTRUM\n"
	"2  POWER\n"
	"3  SQUELCH\n"
	"4  DUAL/TRIPLE WATCH\n"
	"5  TONES\n"
	"6  STEP\n"
	"7  VOX\n"
	"8  REVERSE\n"
	"9  MONITOR\n"
	"0  FM RADIO\n"
	"*  TONE SCAN\n"
	"#  KEY LOCK\n"
	"=  MONITOR\n"
	"MENU  MORE\n"
	"A/B  SETTINGS\n"
	"V/M  CH TO VFO, IN VFO SAVES A CHANNEL\n"
	"LAMP  HELP\n"
	"TAP:\n"
	"MENU  SETTINGS\n"
	"=  SCAN\n"
	"#  HELP\n"
	"*  BANDWIDTH\n"
	"A/B  SIDE A/B\n"
	"V/M  VFO/CHANNEL\n"
	"0-9  FREQUENCY\n"
	"LAMP  LIGHT\n"
	"SCANNING:\n"
	"ARROWS  GO THAT WAY\n"
	"0  SKIP\n"
	"1  CLEAR SKIPS\n"
	"=  STOP\n"
	"EXIT  BACK TO START";

static const char KM_HELP_MAIN_ES[] =
	"MANTENGA:\n"
	"1  ESPECTRO\n"
	"2  POTENCIA\n"
	"3  SQUELCH\n"
	"4  ESCUCHA DOBLE/TRIPLE\n"
	"5  TONOS\n"
	"6  PASO\n"
	"7  VOX\n"
	"8  REVERSO\n"
	"9  MONITOR\n"
	"0  RADIO FM\n"
	"*  BUSCA TONO\n"
	"#  BLOQUEA TECLAS\n"
	"=  MONITOR\n"
	"MENU  MAS\n"
	"A/B  AJUSTES\n"
	"V/M  CANAL A VFO, EN VFO GUARDA CANAL\n"
	"LAMP  AYUDA\n"
	"PULSE:\n"
	"MENU  AJUSTES\n"
	"=  BARRIDO\n"
	"#  AYUDA\n"
	"*  ANCHO DE BANDA\n"
	"A/B  LADO A/B\n"
	"V/M  VFO/CANAL\n"
	"0-9  FRECUENCIA\n"
	"LAMP  LUZ\n"
	"BARRIENDO:\n"
	"FLECHAS  SIGUE EN ESA DIRECCION\n"
	"0  SALTAR\n"
	"1  BORRA SALTOS\n"
	"=  PARA\n"
	"EXIT  VUELVE AL INICIO";

static const char KM_HELP_MENU_EN[] =
	"0-9  PICK AND OPEN\n"
	"ARROWS  MOVE / CHANGE\n"
	"MENU  OPEN / SAVE\n"
	"EXIT  UP ONE LEVEL\n"
	"HOLD EXIT  DELETE APP\n"
	"HOLD #  KEY LOCK\n"
	"LAMP  LIGHT\n"
	"HOLD LAMP  HELP\n"
	"SETTINGS (MENU):\n"
	"1  SQUELCH\n"
	"2  POWER\n"
	"3  MODE\n"
	"4  TONES\n"
	"5  SHIFT\n"
	"6  STEP\n"
	"7  WATCH: LISTEN, SLOTS A B C\n"
	"8  SAVE CHANNEL\n"
	"9  BATTERY SAVE\n"
	"0  MORE\n"
	"MORE (MENU 0):\n"
	"1  SCAN\n"
	"2  CHANNELS\n"
	"3  UTILITIES\n"
	"4  LISTEN\n"
	"5  BLUETOOTH\n"
	"6  APPS\n"
	"7  SCREEN AND SOUND\n"
	"8  TRANSMIT\n"
	"9  SYSTEM";

static const char KM_HELP_MENU_ES[] =
	"0-9  ELIGE Y ABRE\n"
	"FLECHAS  MOVER / CAMBIAR\n"
	"MENU  ABRIR / GRABAR\n"
	"EXIT  SUBE UN NIVEL\n"
	"MANTENGA EXIT  BORRA APP\n"
	"MANTENGA #  BLOQUEA TECLAS\n"
	"LAMP  LUZ\n"
	"MANTENGA LAMP  AYUDA\n"
	"AJUSTES (MENU):\n"
	"1  SQUELCH\n"
	"2  POTENCIA\n"
	"3  MODO\n"
	"4  TONOS\n"
	"5  DUPLEX\n"
	"6  PASO\n"
	"7  VIGIA: ESCUCHA, LADOS A B C\n"
	"8  GUARDA CANAL\n"
	"9  AHORRO\n"
	"0  MAS\n"
	"MAS (MENU 0):\n"
	"1  BARRIDO\n"
	"2  CANALES\n"
	"3  UTILIDADES\n"
	"4  ESCUCHA\n"
	"5  BLUETOOTH\n"
	"6  APPS\n"
	"7  PANTALLA Y SONIDO\n"
	"8  TRANSMITIR\n"
	"9  SISTEMA";

static const char KM_HELP_APP_EN[] =
	"HOLD #  F ON/OFF\n"
	"F ARROWS  # AND *\n"
	"HOLD *  KEY LOCK\n"
	"LAMP  LIGHT";

static const char KM_HELP_APP_ES[] =
	"MANTENGA #  F SI/NO\n"
	"F FLECHAS  # Y *\n"
	"MANTENGA *  BLOQUEA TECLAS\n"
	"LAMP  LUZ";

/* the help of the language chosen (ui/lang.h gLang: Portuguese, English, Spanish) */
#define KM_HELP_IN(name) (gLang == LANG_EN ? name##_EN : gLang == LANG_ES ? name##_ES : name)

#endif
