/* PC preview of the screens: src/ui/screen_main.c and screen_menu.c drawn into a framebuffer through a stand-in LCD, for a few
 * made-up scenes. tests/ui_preview.py builds it, checks the drawing stays on screen, and writes PNGs. */
#include <stdio.h>
#include <string.h>
#include "driver/extflash.h"
#include "driver/st7735s.h"
#include "ui/screen_main.h"
#include "ui/screen_menu.h"
#include "ui/screen_apps.h"
#include "ui/screen_help.h"
#include "ui/theme.h"
#include "ui/theme_presets.h"
#include "ui/font4.h"
#include "store/name.h"
#include "ui/status.h"
#include "ui/helper.h"
#include "ui/welcome.h"
#include "ui/smeter.h"
#include "ui/lang.h"
#include "app/apps.h"
#include "app/app.h"
#include "app/keys.h"
#include "app/keymap.h"
#include "app/version.h"
#include "driver/system.h"

/* no font installed: the previews draw channel names with the built-in font */
void EXTFLASH_Read(uint32_t addr, uint8_t *b, uint32_t n) { (void)addr; memset(b, 0xFF, n); }
unsigned THEME_FontGet(void) { return 0; }
unsigned THEME_SysFontGet(void) { return 0; }
/* built with THEME_DYNAMIC: the colors come from here, a preset at a time (ui/theme_presets.h) */
uint16_t gTheme[THEME_COUNT];
static void theme(unsigned p) { for (unsigned i = 0; i < THEME_COUNT; i++) gTheme[i] = THEME_PresetColor(p, i); }
char gRadioName[16] = "PY2ABC";          /* a made-up callsign in the middle of the bar */

bool test_pins[128];
static uint16_t fb[LCD_HEIGHT][LCD_WIDTH];
static uint8_t wx, wy, ww, wh;
static unsigned wpos, bad, drawn;        /* drawn: pixels written since it was last set to 0 */

void ST7735S_SetWindow(uint8_t x, uint8_t y, uint8_t w, uint8_t h)
{
	if (!w || !h || x + w > LCD_WIDTH || y + h > LCD_HEIGHT) {
		bad++;
		printf("off screen: window %u,%u %ux%u\n", x, y, w, h);
	}
	wx = x; wy = y; ww = w; wh = h; wpos = 0;
}

void ST7735S_PushPixel(uint16_t c)
{
	unsigned x = wx + wpos % ww, y = wy + wpos / ww;
	if (wpos >= (unsigned)ww * wh || x >= LCD_WIDTH || y >= LCD_HEIGHT)
		bad++;
	else
		fb[y][x] = c;
	drawn++;
	wpos++;
}

void ST7735S_End(void)
{
	if (wpos != (unsigned)ww * wh) {
		bad++;
		printf("window %u,%u %ux%u ended after %u pixels\n", wx, wy, ww, wh, wpos);
	}
}

void ST7735S_FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t c)
{
	ST7735S_SetWindow(x, y, w, h);
	for (unsigned n = (unsigned)w * h; n; n--)
		ST7735S_PushPixel(c);
}

/* the WEATHER and HEARD apps (the real files) with a made-up receiver and list */
uint16_t gAppTickMs = 10;
uint32_t gAppsUptimeMs = 400000u, gAppsTune;
int      gAppsChannel;
static uint32_t listening;
void     RADIO_ProbeBegin(void) {}
void     RADIO_ProbeEnd(void) {}
void     RADIO_ProbeListen(uint32_t f) { listening = f; }
uint16_t RADIO_ProbeLevel(void) { return 150; }
static unsigned probe_n;
uint16_t RADIO_ProbeRssi(uint32_t f, uint16_t us)
{
	(void)us;
	if (f >= 14600000u && f < 14700000u) {   /* for the WATERFALL: noise, a steady carrier, two that come and go */
		unsigned t = probe_n++ / 64u, x = (f - 14600000u) / 1250u;
		unsigned n = 60u + (probe_n * 2654435761u >> 28) / 2u;
		if (x == 60u || (x >= 37u && x <= 39u && t % 24u > 13u) || (x >= 70u && x <= 71u && t % 17u < 6u))
			return (uint16_t)(n + (x == 38u ? 56u : x == 37u || x == 39u ? 24u : 44u));
		return (uint16_t)n;
	}
	return f == 16247500u ? 150 : 60;
}
void     RADIO_Beep(uint16_t hz, uint16_t ms) { (void)hz; (void)ms; }
uint16_t RADIO_StepAt(uint8_t i) { (void)i; return 1250; }
uint8_t  RADIO_StepN(void) { return 8; }
Vfo_t    gVfo;
void     SYSTEM_WatchdogClear(void) {}
char *APPS_PutInt(char *b, int v) { return b + sprintf(b, "%d", v); }
char *APPS_FormatMhz(char *b, uint32_t f) { return b + sprintf(b, "%u.%03u", (unsigned)(f / 100000u), (unsigned)(f / 100u % 1000u)); }
static int n_heard = 4;
void APP_TimerSet(uint8_t which, const AppTimer_t *t) { (void)which; (void)t; }
bool APP_Heard(int i, Reception_t *h)
{
	static const Reception_t H[4] = { { 46256250u, 395000u, 4000u, -1, 0 }, { 14652000u, 370000u, 63000u, -1, 1 },
	                                  { 46271250u, 200000u, 12000u, 21, 0 }, { 14694000u, 20000u, 125000u, 998, 1 } };
	if (i < 0 || i >= n_heard)
		return false;
	*h = H[i];
	return true;
}
void APP_HeardClear(void) { n_heard = 0; }

static void dump(const char *path)
{
	FILE *f = fopen(path, "wb");
	fprintf(f, "P6\n%d %d\n255\n", LCD_WIDTH, LCD_HEIGHT);
	for (int y = 0; y < LCD_HEIGHT; y++)
		for (int x = 0; x < LCD_WIDTH; x++) {
			uint16_t c = fb[y][x];
			unsigned char px[3] = { (unsigned char)((c >> 11) << 3), (unsigned char)(((c >> 5) & 63) << 2),
			                        (unsigned char)((c & 31) << 3) };
			fwrite(px, 1, 3, f);
		}
	fclose(f);
}

static void side(UiSide_t *s, uint32_t f, const char *label, int tone_kind, const char *tone)
{
	memset(s, 0, sizeof *s);
	s->freq = f;
	strcpy(s->label, label);
	s->tone_kind = (uint8_t)tone_kind;
	strcpy(s->tone, tone);
	s->meter = -1;
}

/* ---------------------------------------------------------------- Hacked Edition 0.3: the card layout's screens */
static int same_as_full(const UiMain_t *v, const char *what)
{
	static uint16_t keep[LCD_HEIGHT][LCD_WIDTH];

	memcpy(keep, fb, sizeof fb);
	memset(fb, 0xAA, sizeof fb);
	UI_MainDraw(v, true);
	if (memcmp(keep, fb, sizeof fb)) {
		printf("FAIL: %s: drawn by changes, not the same as drawn whole\n", what);
		return 1;
	}
	return 0;
}

static void v03_home(UiMain_t *v)
{
	memset(v, 0, sizeof *v);
	side(&v->side[0], 14652000u, "", UI_TONE_CTCSS, "88.5");
	strcpy(v->side[0].band, "2M");
	v->side[0].high_power = true;
	side(&v->side[1], 43950000u, "012 \xB7 RPT", UI_TONE_NONE, "");
	strcpy(v->side[1].big, "RPT CLUBE");
	v->side[1].shift = -1;
	v->side[1].shift_khz = 5000;
	v->dual_watch = true;
	v->pct = 84;
	v->battery = 4;
	v->sunit = 0xFF;
	v->hint = UI_HINT_VFO;
	v->bottom_color = COLOR_DIM;
	v->tot_s = 120;
	v->txf = 14652000u;
}

/* Hacked Edition 0.3.1: the help with keys kept together and SETAS in its footer, an app's title bar in Portuguese
 * with the battery's percentage in its outline, and the APPS page with the shelf's apps in their groups */
static void v031_scenes(const char *dir)
{
	char path[512];
	UiStatus_t keep = gUiStatus;

	memset(&gUiStatus, 0, sizeof gUiStatus);
	gUiStatus.battery = 3;
	strcpy(gUiStatus.battery_text, "84%");
	UI_HelpBegin("MENU", 0);
	UI_HelpAdd("SETAS  MOVER\n0-9  NUMERO DO ITEM\nMENU  ABRIR / GRAVAR\nEXIT  VOLTAR\nSEGURE EXIT  APAGA APP\n"
	           "#  F LIGA/DESL\nSEGURE *  TRAVA TECLAS\nLAMP  LUZ\nSEGURE LAMP  AJUDA");
	UI_HelpEnd();
	snprintf(path, sizeof path, "%s/v031_ajuda.ppm", dir);
	dump(path);
	UI_HelpBegin("CALC", 0);
	UI_HelpAdd("0-9  DIGITOS\n#  LIMPA\n");
	UI_HelpAdd("SEGURE #  F LIGA/DESL\nF SETAS  # E *\nLAMP  LUZ");
	UI_HelpEnd();
	snprintf(path, sizeof path, "%s/v031_ajuda_app.ppm", dir);
	dump(path);
	ST7735S_FillRect(0, 0, LCD_WIDTH, LCD_HEIGHT, COLOR_BG);
	UI_TitleBar("MARINE", "RX ONLY");
	snprintf(path, sizeof path, "%s/v031_titulo_app.ppm", dir);
	dump(path);
	ST7735S_FillRect(0, 0, LCD_WIDTH, LCD_HEIGHT, COLOR_BG);
	UI_TitleBar("ENH SPECTRUM", "STILL");
	snprintf(path, sizeof path, "%s/v031_titulo_espectro.ppm", dir);
	dump(path);
	{
		static const char *const NAME[] = { "CHANNELS", "ZONES", "SPECTRUM", "ENH SPECTRUM", "SAT", "MPT 1327", "MDC ID" };
		static const char *const TAG[] = { "RAD", "RAD", "VAR", "VAR", "ESC", "ESC", "ESC" };
		UiMenu_t a;
		memset(&a, 0, sizeof a);
		a.title = "APPS";
		a.count = 7;
		a.sel = 3;
		a.cursor = -1;
		for (int r = 0; r < 7; r++) {
			a.name[r] = NAME[r];
			a.right[r] = TAG[r];
			a.num[r] = (uint8_t)(40 + r);
		}
		strcpy(a.corner, "44/62");
		a.value = "ABRIR";
		a.note = "VARREDURA  V0.7";
		UI_MenuDraw(&a, true);
		snprintf(path, sizeof path, "%s/v031_apps.ppm", dir);
		dump(path);
	}
	gUiStatus = keep;
}

static int v03_scenes(const char *dir)
{
	static const char *const THEMES[] = { "escuro", "dia", "noite", "cyber", "fosforo" };
	char path[512];
	int fails = 0;
	UiMain_t v, w;

	for (unsigned t = 0; t < 5; t++) {
		theme(t < 4 ? t : THEME_PRESET_MONO0);
		/* 1. home: A receiving S7 with the peak mark, B a repeater channel by name */
		v03_home(&v);
		v.side[0].state = UI_STATE_RX;
		v.sunit = 7;
		v.seg = SMETER_Segs(7);
		v.peak = 17;
		v.smeter_open = true;
		strcpy(v.bottom, "RX 0:12");
		v.kind = UI_LINE_ACTIVITY;
		v.bottom_color = COLOR_RX;
		UI_MainDraw(&v, true);
		snprintf(path, sizeof path, "%s/v03_home_%s.ppm", dir, THEMES[t]);
		dump(path);
		if (t)
			continue;
		/* by changes: the level falls, the mark stays; then quiet */
		w = v;
		w.sunit = 4;
		w.seg = SMETER_Segs(4);
		UI_MainDraw(&w, false);
		fails += same_as_full(&w, "the S-meter falling");
		w.side[0].state = UI_STATE_IDLE;
		w.sunit = 0xFF;
		w.seg = w.peak = 0;
		w.kind = UI_LINE_NONE;
		w.bottom[0] = 0;
		strcpy(w.side[0].since, "3S");
		w.side[0].since_new = true;
		UI_MainDraw(&w, false);
		fails += same_as_full(&w, "quiet again");
	}
	theme(THEME_PRESET_DARK);

	/* 2. outside 144-148 and 430-440: "SEM TX" in amber, the shift only its sign beside it */
	v03_home(&v);
	side(&v.side[0], 45000000u, "", UI_TONE_DCS, "D023N");
	v.side[0].notx = true;
	v.side[0].shift = 1;
	v.side[0].shift_khz = 5000;
	v.side[0].narrow = true;
	UI_MainDraw(&v, true);
	snprintf(path, sizeof path, "%s/v03_semtx.ppm", dir);
	dump(path);

	/* 3. single side, a channel by name: the name large with the frequency small under it */
	v03_home(&v);
	v.single = true;
	v.dual_watch = false;
	side(&v.side[0], 14673000u, "005 \xB7 RPT", UI_TONE_CTCSS, "88.5");
	strcpy(v.side[0].big, "PY2KJP");
	v.side[0].shift = -1;
	v.side[0].shift_khz = 600;
	v.side[0].high_power = true;
	v.hint = UI_HINT_MR;
	UI_MainDraw(&v, true);
	snprintf(path, sizeof path, "%s/v03_single_name.ppm", dir);
	dump(path);

	/* 4. a toast over the hints bar, then the hints again */
	v03_home(&v);
	UI_MainDraw(&v, true);
	w = v;
	w.kind = UI_LINE_TOAST;
	strcpy(w.bottom, "Canal salvo");
	w.bottom_color = COLOR_ACCENT;
	UI_MainDraw(&w, false);
	fails += same_as_full(&w, "a toast");
	snprintf(path, sizeof path, "%s/v03_toast.ppm", dir);
	dump(path);
	UI_MainDraw(&v, false);
	fails += same_as_full(&v, "the toast gone");

	/* 5. the shortcut box: 1 held, the step */
	w = v;
	w.kind = UI_LINE_POPUP;
	w.popup = 1;
	strcpy(w.bottom, "12.5K");
	UI_MainDraw(&w, false);
	fails += same_as_full(&w, "the shortcut box");
	snprintf(path, sizeof path, "%s/v03_atalho.ppm", dir);
	dump(path);
	w.sunit = 5;                         /* something under it changes: the box stays on top */
	w.seg = SMETER_Segs(5);
	w.side[1].state = UI_STATE_RX;
	UI_MainDraw(&w, false);
	fails += same_as_full(&w, "under the shortcut box");
	w.popup = 8;
	strcpy(w.bottom, "Desligada");
	UI_MainDraw(&w, false);
	fails += same_as_full(&w, "another shortcut");
	snprintf(path, sizeof path, "%s/v03_atalho_dw.ppm", dir);
	dump(path);
	UI_MainDraw(&v, false);
	fails += same_as_full(&v, "the box gone");

	/* 6. typing a frequency, and F on */
	w = v;
	strcpy(w.entry, "145.5--  ");
	w.hint = UI_HINT_ENTRY;
	UI_MainDraw(&w, false);
	fails += same_as_full(&w, "typing");
	snprintf(path, sizeof path, "%s/v03_digitando.ppm", dir);
	dump(path);

	/* 7. transmitting: the time, the microphone, the time-out of 2:00; then its last seconds */
	v03_home(&v);
	UI_MainDraw(&v, true);
	w = v;
	w.side[0].state = UI_STATE_TX;
	w.txf = 14652000u;
	w.tx_s = 2;
	w.mic = 1 + 8;
	w.hint = UI_HINT_TX;
	w.kind = UI_LINE_NONE;
	UI_MainDraw(&w, false);
	fails += same_as_full(&w, "transmitting");
	snprintf(path, sizeof path, "%s/v03_tx.ppm", dir);
	dump(path);
	w.tx_s = 3;
	w.mic = 1 + 3;
	UI_MainDraw(&w, false);
	fails += same_as_full(&w, "transmitting, a second later");
	w.tx_s = 112;
	w.tot_left = 8;
	w.mic = 1 + 11;
	UI_MainDraw(&w, false);
	fails += same_as_full(&w, "the time-out's last seconds");
	snprintf(path, sizeof path, "%s/v03_tx_tot.ppm", dir);
	dump(path);
	w.tx_s = 5;
	w.tot_left = 0;
	strcpy(w.bottom, "1750 HZ");
	UI_MainDraw(&w, false);
	fails += same_as_full(&w, "the 1750 Hz tone");
	snprintf(path, sizeof path, "%s/v03_tx_1750.ppm", dir);
	dump(path);
	UI_MainDraw(&v, false);
	fails += same_as_full(&v, "back from transmitting");

	/* 8. refused: why, spelled out, while PTT is held and 3 s after */
	w = v;
	side(&w.side[0], 45000000u, "", UI_TONE_NONE, "");
	w.side[0].notx = true;
	w.txf = 45000000u;
	w.kind = UI_LINE_REFUSED;
	strcpy(w.bottom, "SEM TX: FORA DA FAIXA");
	w.bottom_color = COLOR_TX;
	w.hint = UI_HINT_PTT_HELD;
	UI_MainDraw(&w, false);
	fails += same_as_full(&w, "refused");
	snprintf(path, sizeof path, "%s/v03_recusado.ppm", dir);
	dump(path);
	w.hint = UI_HINT_CLOSES;
	UI_MainDraw(&w, false);
	fails += same_as_full(&w, "refused, PTT let go");
	strcpy(w.bottom, "SEM TX: BATERIA FRACA");
	UI_MainDraw(&w, false);
	fails += same_as_full(&w, "another refusal");
	snprintf(path, sizeof path, "%s/v03_recusado_bateria.ppm", dir);
	dump(path);
	strcpy(w.bottom, "TX TIME OUT");
	w.txf = 14652000u;
	UI_MainDraw(&w, false);
	snprintf(path, sizeof path, "%s/v03_recusado_tot.ppm", dir);
	dump(path);
	UI_MainDraw(&v, false);
	fails += same_as_full(&v, "back from a refusal");

	/* 9. scanning, B active and the activity line */
	v03_home(&v);
	v.active = 1;
	v.scan = true;
	v.scan_pos = 37;
	v.scan_total = 71;
	v.hint = UI_HINT_SCAN;
	strcpy(v.side[1].label, "PY2 REPET");
	UI_MainDraw(&v, true);
	snprintf(path, sizeof path, "%s/v03_varredura.ppm", dir);
	dump(path);
	w = v;
	w.scan_pos = 38;
	UI_MainDraw(&w, false);
	fails += same_as_full(&w, "the scan moving on");

	/* 10. the battery: full, half, low, unknown, charging, volts */
	{
		static const int8_t PCT[] = { 100, 55, 18, -1 };
		v03_home(&v);
		for (unsigned i = 0; i < 4; i++) {
			w = v;
			w.pct = PCT[i];
			UI_MainDraw(&w, i == 0);
			fails += same_as_full(&w, "the battery");
			snprintf(path, sizeof path, "%s/v03_bateria_%u.ppm", dir, i);
			dump(path);
		}
	}
	return fails;
}

/* ---------------------------------------------------------------- Hacked Edition 0.4: menus and keys */
/* the English names the app gives the rows shown here (app.c MENU_NAMES, SET_ITEMS); UI_MenuDraw puts them in
 * Portuguese */
static const char *v04_name(uint8_t c)
{
	if (KM_IS_PAGE(c))
		return KM_PAGES[c - KM_PAGE0].name;
	if (KM_IS_ACT(c))
		return KM_ACT_NAME[c - KM_ACT0];
	switch (c) {
	case M_SQL: return "SQUELCH";        case M_POWER: return "TX POWER";   case M_MOD: return "MODULATION";
	case M_STEP: return "STEP";          case M_DW: return "WATCH MODE";    case M_CHSAVE: return "SAVE CH";
	case M_BSAVE: return "BAT SAVE";     case SI(2): return "TX TIMEOUT";   case SI(31): return "MIC GAIN";
	case SI(4): return "ROGER";          case SI(32): return "MIC METER";   case SI(3): return "BUSY LOCK";
	case SI(9): return "VOX";            case SI(10): return "VOX LEVEL";   case SI(11): return "VOX DELAY";
	case M_NAME: return "RADIO NAME";    case M_HOME: return "HOME APP";    case M_TASKS: return "TASK MANAGER";
	case SI(28): return "AM FIX";        case M_ABOUT: return "ABOUT";      case M_TSCAN: return "TONE SCAN";
	case M_RXTONE: return "RX TONE";     case M_TXTONE: return "TX TONE";   case M_TSCANSAVE: return "TSCAN SAVE";
	default: return "?";
	}
}

/* a page as app.c's draw_menu fills it: the digit of each row, ">" at a page's, the path in the corner */
static void v04_page(const char *dir, const char *file, int pg, const char *title, int sel, const char *value,
                     const char *note, bool edit)
{
	char path[512];
	UiMenu_t m;
	const KmPage_t *g = &KM_PAGES[pg];

	memset(&m, 0, sizeof m);
	m.title = title ? title : g->name;
	m.count = (uint8_t)(g->n - (g->hidden ? g->hidden : 0));
	m.sel = (uint8_t)sel;
	m.top = UI_MenuTop(m.sel);
	m.cursor = -1;
	m.edit = edit;
	for (int r = 0; r < UI_MENU_ROWS && m.top + r < m.count; r++) {
		uint8_t c = g->rows[m.top + r];
		m.name[r] = v04_name(c);
		m.num[r] = (uint8_t)UI_MENU_DIGIT(km_digit_of(pg, m.top + r));
		m.right[r] = KM_IS_PAGE(c) ? ">" : 0;
	}
	km_path(pg, sel, m.corner);
	m.value = value;
	m.note = note;
	UI_MenuDraw(&m, true);
	snprintf(path, sizeof path, "%s/%s.ppm", dir, file);
	dump(path);
}

static void v04_help(const char *dir, const char *file, const char *title, const char *text, const char *more, unsigned top)
{
	char path[512];

	UI_HelpBegin(title, top);
	UI_HelpAdd(text);
	UI_HelpAdd(more);
	UI_HelpEnd();
	snprintf(path, sizeof path, "%s/%s.ppm", dir, file);
	dump(path);
}

static int v04_scenes(const char *dir)
{
	static const struct { uint8_t digit; const char *value; const char *file; } POP[] = {
		{ 2, "Alta", "v04_atalho_2_potencia" }, { 4, "Ligada", "v04_atalho_4_escuta" },
		{ 6, "12.5K", "v04_atalho_6_passo" },   { 7, "Ligado", "v04_atalho_7_vox" },
		{ 8, "Trocado", "v04_atalho_8_reverso" }, { 9, "Ligado", "v04_atalho_9_monitor" },
	};
	static const struct { uint8_t hint; const char *file; } HINT[] = {
		{ UI_HINT_VFO, "v04_dicas_vfo" }, { UI_HINT_MR, "v04_dicas_canal" }, { UI_HINT_ENTRY, "v04_dicas_digitando" },
		{ UI_HINT_SCAN, "v04_dicas_varrendo" }, { UI_HINT_LOCKED, "v04_dicas_travado" },
	};
	char path[512];
	int fails = 0;
	UiMain_t v, w;
	UiStatus_t keep = gUiStatus;

	theme(THEME_PRESET_DARK);
	memset(&gUiStatus, 0, sizeof gUiStatus);
	gUiStatus.battery = 3;
	strcpy(gUiStatus.battery_text, "84%");

	/* MENU: the quick settings of side A; MENU 0 on its tenth row */
	v04_page(dir, "v04_menu_ajustes", PG_QUICK, "AJUSTES A", 0, "3", 0, false);
	v04_page(dir, "v04_menu_ajustes_mais", PG_QUICK, "AJUSTES A", 9, "ABRIR", 0, false);
	v04_page(dir, "v04_menu_ajustes_tons", PG_TONES, 0, 0, "88.5", 0, false);
	/* MENU 0: the nine groups; MENU 0 8, its rows; MENU 0 8 2 1, VOX being changed */
	v04_page(dir, "v04_menu_mais", PG_MORE, 0, 7, "ABRIR", 0, false);
	v04_page(dir, "v04_menu_grupo_8", PG_G8, 0, 1, "ABRIR", 0, false);
	v04_page(dir, "v04_menu_0821_vox", PG_VOX, 0, 0, "LIG", 0, true);
	v04_page(dir, "v04_menu_grupo_3", PG_G3, 0, 1, "ABRIR", 0, false);
	v04_page(dir, "v04_menu_grupo_9", PG_G9, 0, 0, "ABRIR", 0, false);

	/* the held digits' box, over the home screen */
	v03_home(&v);
	UI_MainDraw(&v, true);
	for (unsigned i = 0; i < sizeof POP / sizeof POP[0]; i++) {
		w = v;
		w.kind = UI_LINE_POPUP;
		w.popup = POP[i].digit;
		strcpy(w.bottom, POP[i].value);
		UI_MainDraw(&w, false);
		fails += same_as_full(&w, POP[i].file);
		snprintf(path, sizeof path, "%s/%s.ppm", dir, POP[i].file);
		dump(path);
	}
	/* the hints bar of each state of the main screen */
	for (unsigned i = 0; i < sizeof HINT / sizeof HINT[0]; i++) {
		v03_home(&v);
		v.hint = HINT[i].hint;
		if (HINT[i].hint == UI_HINT_ENTRY)
			strcpy(v.entry, "145.5--  ");
		if (HINT[i].hint == UI_HINT_SCAN)
			v.scan = true;
		if (HINT[i].hint == UI_HINT_LOCKED)
			v.locked = true;
		UI_MainDraw(&v, true);
		snprintf(path, sizeof path, "%s/%s.ppm", dir, HINT[i].file);
		dump(path);
	}
	/* the help: the main screen's (two pages), the menu's, an app's */
	v04_help(dir, "v04_ajuda_principal", "PRINCIPAL", KM_HELP_MAIN, 0, 0);
	v04_help(dir, "v04_ajuda_principal_2", "PRINCIPAL", KM_HELP_MAIN, 0, 9);
	v04_help(dir, "v04_ajuda_principal_3", "PRINCIPAL", KM_HELP_MAIN, 0, 18);
	v04_help(dir, "v04_ajuda_menu", "MENU", KM_HELP_MENU, 0, 0);
	v04_help(dir, "v04_ajuda_menu_2", "MENU", KM_HELP_MENU, 0, 9);
	v04_help(dir, "v04_ajuda_app", "CALC", "0-9  DIGITOS\n#  LIMPA\n", KM_HELP_APP, 0);
	gUiStatus = keep;
	return fails;
}

int main(int argc, char **argv)
{
	theme(THEME_PRESET_DARK);
	gUiStatus.battery = 3;                   /* the apps' bars: battery icon, F on in the FM radio */
	const char *dir = argc > 1 ? argv[1] : ".";
	char path[512];
	UiMain_t v;

	memset(&v, 0, sizeof v);
	v.sunit = 0xFF;
	v.pct = 84;
	side(&v.side[0], 14652000u, "", UI_TONE_NONE, "");
	side(&v.side[1], 44600625u, "CH-003 PMR3", UI_TONE_CTCSS, "88.5");
	v.side[0].high_power = true;
	v.side[1].narrow = true;
	v.side[0].meter = 1;
v.battery = 3;
	v.bottom[0] = 0;
	v.bottom_color = COLOR_DIM;
	UI_MainDraw(&v, true);
	snprintf(path, sizeof path, "%s/main_idle.ppm", dir);
	dump(path);
	{
		/* channel mode with names (DISPLAY: NAME), as app.c side_view fills it: the name large, number and frequency small */
		UiMain_t n;

		memset(&n, 0, sizeof n);
		n.sunit = 0xFF;
		n.pct = 84;
		side(&n.side[0], 14655000u, "005 146.550", UI_TONE_NONE, "");
		strcpy(n.side[0].big, "SIMPLEX");
		n.side[0].high_power = true;
		n.side[0].meter = 1;
		side(&n.side[1], 44200000u, "012 442.000", UI_TONE_CTCSS, "100.0");
		strcpy(n.side[1].big, "RPT 70CM");
		n.side[1].shift = 1;
		n.side[1].high_power = true;
n.battery = 4;
		n.bottom_color = COLOR_DIM;
		UI_MainDraw(&n, true);
		snprintf(path, sizeof path, "%s/main_names.ppm", dir);
		dump(path);
		/* receiving on a named channel, the other side a long name on two lines */
		n.side[0].state = UI_STATE_RX;
		n.side[0].meter = 5;
		side(&n.side[1], 46256250u, "001 462.5625", UI_TONE_NONE, "");
		strcpy(n.side[1].big, "FAMILY CH 1");
		n.side[1].narrow = true;
		n.dual_watch = true;
		n.side[0].rx_only = true;            /* the crossed-out "TX" icon on the big line */
		n.side[1].tone_kind = UI_TONE_CTCSS;
		n.side[1].shift = -1;
		strcpy(n.side[1].tone, "254.1/D023N");   /* a long pair: the squelch is only its digit */

		UI_MainDraw(&n, true);
		snprintf(path, sizeof path, "%s/main_names_rx.ppm", dir);
		dump(path);
		/* receive only on a frequency: all 9 large characters still fit beside the icon */
		side(&n.side[0], 44600625u, "VFO", UI_TONE_NONE, "");
		n.side[0].rx_only = true;
		UI_MainDraw(&n, false);
		snprintf(path, sizeof path, "%s/main_rxonly.ppm", dir);
		dump(path);
	}
	for (v.fkey = UI_F_NEWS; v.fkey <= UI_F_BT_WAITS; v.fkey++) {   /* the place on the left of the bar */
		UI_MainDraw(&v, false);
		snprintf(path, sizeof path, "%s/bar_%d.ppm", dir, v.fkey);
		dump(path);
	}
	v.fkey = UI_F_NONE;

	/* receiving on A, dual watch and lamp on, then B in channel mode with DCS and a shift */
	v.side[0].state = UI_STATE_RX;
	v.side[0].meter = 6;
	v.dual_watch = v.lamp = v.locked = v.scan = v.warning = true;
	v.fkey = UI_F_KEY;
	v.pct = 100;                             /* every status icon on */
	side(&v.side[1], 43950000u, "012 439.500", UI_TONE_DCS, "D023N");
	v.side[1].shift = -1;
	strcpy(v.side[1].big, "CITY RPTR 70");   /* too long for large: two small lines */
	strcpy(v.bottom, "DTMF 123*#");
	v.bottom_color = COLOR_WARN;
	UI_MainDraw(&v, false);
	snprintf(path, sizeof path, "%s/main_rx.ppm", dir);
	dump(path);

	/* transmitting: the microphone meter at the right end of the bottom line, at 0, 7 and 12 segments */
	{
		UiMain_t t = v;
		static const uint8_t lit[3] = { 0, 7, 12 };

		t.side[0].state = UI_STATE_TX;
		t.side[0].meter = 4;
		strcpy(t.bottom, "TX 0:42");
		t.bottom_color = COLOR_TX;
		for (int i = 0; i < 3; i++) {
			t.mic = (uint8_t)(1 + lit[i]);
			UI_MainDraw(&t, i == 0);
			snprintf(path, sizeof path, "%s/main_tx_mic%d.ppm", dir, i);
			dump(path);
		}
		t.mic = 0;
		UI_MainDraw(&t, false);   /* the meter goes when the transmission ends */
		snprintf(path, sizeof path, "%s/main_tx_mic_off.ppm", dir);
		dump(path);
		UI_MainDraw(&v, true);
	}

	/* B active, typing a frequency, scanning, low battery, airband AM on A */
	side(&v.side[0], 11850000u, "", UI_TONE_NONE, "");
	v.side[0].am = v.side[0].narrow = true;
	v.active = 1;
	strcpy(v.entry, "145.5--  ");
	v.scan = true;
	v.battery = 1;
	v.battery_low = true;
	v.warning = true;
	strcpy(v.bottom, "CHANNEL SAVED");
	v.bottom_color = COLOR_ACCENT;
	UI_MainDraw(&v, false);
	snprintf(path, sizeof path, "%s/main_entry.ppm", dir);
	dump(path);

	/* broadcast FM in the VFO (release 1.0.0): A on WFM at 101.1 MHz with its RDS name (a made-up station), playing */
	{
		UiMain_t w = v;
		side(&w.side[0], 10110000u, "WOPN-FM", UI_TONE_NONE, "");
		w.side[0].wfm = true;
		w.side[0].state = UI_STATE_RX;
		w.side[0].meter = 5;
		w.active = 0;
		w.entry[0] = 0;
		w.scan = w.battery_low = w.warning = false;
		w.battery = 3;
		w.bottom[0] = 0;
		UI_MainDraw(&w, true);
		snprintf(path, sizeof path, "%s/main_wfm.ppm", dir);
		dump(path);
		/* the time since the last reception on both sides, a countdown in the battery's place; by changes as whole */
		w = v;
		side(&w.side[0], 14652000u, "", UI_TONE_NONE, "");
		side(&w.side[1], 46256250u, "CH-003 OPEN", UI_TONE_CTCSS, "100.0");
		w.side[0].high_power = w.side[1].high_power = true;
		w.side[0].meter = 0;
		w.side[1].shift = 1;
		w.active = 0;
		w.entry[0] = 0;
		w.battery_low = false;
		UI_MainDraw(&w, false);
		strcpy(w.side[0].since, "42S");
		w.side[0].since_new = true;
		strcpy(w.side[1].since, "5M");
		strcpy(w.battery_text, "09:58");
		w.timer = COLOR_WARN;
		w.bottom[0] = 0;
		UI_MainDraw(&w, false);
		snprintf(path, sizeof path, "%s/main_since.ppm", dir);
		dump(path);
		{
			static uint16_t keep[LCD_HEIGHT][LCD_WIDTH];
			UiMain_t x = w;
			x.side[0].state = UI_STATE_RX;   /* heard again, then quiet with the time again */
			x.side[0].meter = 5;
			x.side[0].since[0] = 0;
			UI_MainDraw(&x, false);
			UI_MainDraw(&w, false);
			memcpy(keep, fb, sizeof fb);
			UI_MainDraw(&w, true);
			if (memcmp(keep, fb, sizeof fb)) {
				printf("FAIL: the time since a reception left something behind\n");
				return 1;
			}
		}
		UI_MainDraw(&v, true);           /* back to the scene the next checks expect */
	}

	/* the same scene drawn from scratch must look the same as the one drawn by changes */
	{
		static uint16_t keep[LCD_HEIGHT][LCD_WIDTH];
		memcpy(keep, fb, sizeof fb);
		memset(fb, 0xAA, sizeof fb);
		UI_MainDraw(&v, true);
		if (memcmp(keep, fb, sizeof fb)) {
			printf("FAIL: drawing only the changes left a different screen than a full redraw\n");
			return 1;
		}
	}
	/* the menu (src/ui/screen_menu.c): the first page (sections with their number ranges, ABOUT last), a section,
	 * a channel name being edited, and SYSTEM with the hidden items after a start with = held. Names and numbers
	 * as the app has them (ENABLE_KEYTEST on). */
	{
		static const char *const PAGE[] = { "CHANNEL", "SCAN", "TRANSMIT", "APPS", "BLUETOOTH", "SYSTEM", "ABOUT" };
		static const char *const PAGE_R[] = { "1-14", "15-21", "22-32", "33-40", "41-45", "46-59", 0 };
		static const char *const CH[] = { "SHIFT", "OFFSET", "TX POWER", "BANDWIDTH", "MODULATION", "STEP",
		                                  "SQUELCH" };
		static const char *const SYS[] = { "AUTO LOCK", "LOCK PTT", "MENU EXIT", "BUTTON MAP", "TASK MANAGER", "SLEEP NOW",
		                                   "KEY TEST", "REGION", "TX LOCK" };
		UiMenu_t m;
		memset(&m, 0, sizeof m);
		m.title = "MENU";
		m.count = 7;
		m.sel = 0;
		m.cursor = -1;
		for (int r = 0; r < 7; r++) {
			m.name[r] = PAGE[r];
			m.right[r] = PAGE_R[r];
		}
		m.value = "14 ITEMS";
		UI_MenuDraw(&m, true);
		snprintf(path, sizeof path, "%s/menu.ppm", dir);
		dump(path);
		{                                           /* What a key costs the panel, in pixels. This is what drawing by
		                                             * changes saves, and the last case must write nothing at all. */
			static uint16_t keep[LCD_HEIGHT][LCD_WIDTH];
			unsigned page, row, corner;
			UiMenu_t w = m;                         /* the first page, as it is on screen now */

			drawn = 0;
			UI_MenuDraw(&w, true);
			page = drawn;
			w.sel = 1;                              /* UP or DOWN: two rows move, and the value with them */
			w.value = "21 ITEMS";
			drawn = 0;
			UI_MenuDraw(&w, false);
			row = drawn;
			strcpy(w.corner, "02/07");              /* a number typed in the corner: the corner alone */
			drawn = 0;
			UI_MenuDraw(&w, false);
			corner = drawn;
			memcpy(keep, fb, sizeof fb);
			drawn = 0;
			UI_MenuDraw(&w, false);                 /* nothing changed */
			if (drawn || memcmp(keep, fb, sizeof fb)) {
				printf("FAIL: a menu drawn again with nothing changed wrote %u pixels\n", drawn);
				return 1;
			}
			printf("menu redraw in pixels: the page %u, a row %u, the corner %u, nothing %u\n", page, row, corner, drawn);
			UI_MenuDraw(&m, true);                  /* back to the scene the next checks expect */
		}
		{                                           /* a page is drawn over the page before it: the result must be the same as
		                                             * drawing that page into a blank panel */
			static uint16_t keep[LCD_HEIGHT][LCD_WIDTH];
			UiMenu_t u = m;
			u.title = "SYSTEM";
			u.count = 9;
			u.sel = 1;
			u.value = "ON";
			for (int r = 0; r < UI_MENU_ROWS; r++) {
				u.name[r] = SYS[r];
				u.num[r] = (uint8_t)(46 + r);
				u.right[r] = 0;
			}
			UI_MenuDraw(&u, true);
			memcpy(keep, fb, sizeof fb);
			memset(fb, 0xAA, sizeof fb);
			UI_MenuDraw(&u, true);
			if (memcmp(keep, fb, sizeof fb)) {
				printf("FAIL: a menu page leaves something of the page before it\n");
				return 1;
			}
			/* One row scrolled off the top. The rows move up one and nothing is cleared first, so each row paints over
			 * the one it replaces. Drawn by changes, the panel must match that page drawn whole. */
			u.top = 1;
			u.sel = 4;
			for (int r = 0; r < UI_MENU_ROWS; r++)
				u.num[r] = (uint8_t)(47 + r);
			UI_MenuDraw(&u, true);                  /* the page the radio shows */
			u.top = 2;                              /* DOWN: one row on, and the selection with it */
			u.sel = 5;
			for (int r = 0; r < UI_MENU_ROWS; r++)
				u.num[r] = (uint8_t)(48 + r);
			UI_MenuDraw(&u, false);                 /* only what changed */
			memcpy(keep, fb, sizeof fb);
			memset(fb, 0xAA, sizeof fb);
			UI_MenuDraw(&u, true);
			if (memcmp(keep, fb, sizeof fb)) {
				printf("FAIL: a menu scrolled a row is not that page drawn whole\n");
				return 1;
			}

			/* A page with fewer rows than the page before it, as APPS with three apps after a page of seven. The rows
			 * it hasn't got get their background, or the rows of the page before show through. */
			UI_MenuDraw(&m, true);                  /* the page of seven, as the next page finds it */
			u = m;
			u.count = 3;
			u.sel = 1;
			u.top = 0;
			u.value = "3 ITEMS";
			for (int r = 0; r < UI_MENU_ROWS; r++) {
				u.name[r] = r < 3 ? PAGE[r] : 0;
				u.right[r] = r < 3 ? PAGE_R[r] : 0;
			}
			UI_MenuDraw(&u, true);                  /* a page change is drawn whole (app.c sets s_redraw) */
			memcpy(keep, fb, sizeof fb);
			memset(fb, 0xAA, sizeof fb);
			UI_MenuDraw(&u, true);
			if (memcmp(keep, fb, sizeof fb)) {
				printf("FAIL: a shorter menu page keeps rows of the page before it\n");
				return 1;
			}
			UI_MenuDraw(&m, true);
		}

		memset(&m, 0, sizeof m);                    /* an app's row: its version, then asked whether to delete it */
		m.title = "APPS";
		m.count = 4;
		m.sel = 2;
		m.cursor = -1;
		m.name[0] = "FM RADIO"; m.name[1] = "WEATHER"; m.name[2] = "SPECTRUM"; m.name[3] = "SNAKE";
		for (int r = 0; r < 4; r++)
			m.num[r] = (uint8_t)(30 + r);
		strcpy(m.corner, "32/58");
		m.value = "OPEN";
		m.note = "V1.0";
		UI_MenuDraw(&m, true);
		snprintf(path, sizeof path, "%s/menu_apps.ppm", dir);
		dump(path);
		{                                           /* DOWN moves to the next app: the value is the same word, OPEN, but the
		                                             * version under it is another, so the value line must be drawn again
		                                             * (2026-12-05) */
			static uint16_t keep[LCD_HEIGHT][LCD_WIDTH];
			UiMenu_t a = m;
			a.sel = 3;                              /* SNAKE */
			strcpy(a.corner, "33/58");
			a.note = "V1.3";
			UI_MenuDraw(&a, false);
			memcpy(keep, fb, sizeof fb);
			memset(fb, 0xAA, sizeof fb);
			UI_MenuDraw(&a, true);
			if (memcmp(keep, fb, sizeof fb)) {
				printf("FAIL: the menu's value line keeps the note of the row before it\n");
				return 1;
			}
			UI_MenuDraw(&m, true);                  /* back to the scene the next checks expect */
		}
		m.value = "DELETE?";
		m.note = "MENU YES   EXIT NO";
		m.warn = true;
		UI_MenuDraw(&m, false);
		snprintf(path, sizeof path, "%s/menu_delete.ppm", dir);
		dump(path);

		memset(&m, 0, sizeof m);
		m.title = "CHANNEL";
		m.count = 14;
		m.sel = 10;                                 /* SQUELCH, item 11 */
		m.top = UI_MenuTop(m.sel);
		m.cursor = -1;
		for (int r = 0; r < UI_MENU_ROWS; r++) {
			m.name[r] = CH[r];
			m.num[r] = (uint8_t)(m.top + r + 1);
		}
		strcpy(m.corner, "11/51");
		m.value = "3";
		UI_MenuDraw(&m, true);
		snprintf(path, sizeof path, "%s/menu_channel.ppm", dir);
		dump(path);

		/* Hacked Edition: a long section name keeps a character's gap before the corner, which loses its "/71"
		 * ("VARREDURA16/71" on the radio, 2026-12-19); a text that does not fit whole is left out */
		{
			static const struct { const char *title, *corner; unsigned shown; } T[] = {
				{ "SCAN", "16/71", 2 }, { "BLUETOOTH", "42/71", 2 }, { "CHANNEL", "11/51", 5 }, { "MENU", "16_", 3 },
				{ "PRINCIPAL", "AJUDA", 0 }, { "MENU", "AJUDA", 5 }, { "FM RADIO", "STEREO", 0 }, { "FM RADIO", "ST", 2 },
			};
			for (unsigned t = 0; t < sizeof T / sizeof T[0]; t++) {
				unsigned end, used = 0, first = 99;
				strcpy(m.corner, T[t].corner);
				m.title = T[t].title;
				m.corner_warn = false;
				UI_MenuDraw(&m, true);
				end = 12u + 6u * (unsigned)strlen(LANG_Pt(T[t].title));
				for (unsigned x = end; x < 99u; x++)
					for (unsigned y = 2; y < 9; y++)
						if (fb[y][x] != fb[0][x]) {
							used = 1;
							first = x < first ? x : first;
						}
				if (T[t].shown ? !used || first < end + 6u || first < 99u - 6u * T[t].shown || first >= 99u - 6u * (T[t].shown - 1u)
				               : used) {
					printf("FAIL: title %s with %s: right text from x %u (title ends at %u)\n", T[t].title, T[t].corner, first, end);
					return 1;
				}
			}
			snprintf(path, sizeof path, "%s/hx_menu_corner.ppm", dir);
			strcpy(m.corner, "16/71");
			m.title = "SCAN";
			UI_MenuDraw(&m, true);
			dump(path);
			m.title = "CHANNEL";
			strcpy(m.corner, "11/51");
			UI_MenuDraw(&m, true);
		}

		m.sel = 1;                                  /* CH NAME, item 2, being edited */
		m.top = 0;
		{
			static const char *const TOP[] = { "FREQUENCY", "CH NAME", "RX TONE", "TX TONE", "SHIFT", "OFFSET",
			                                   "TX POWER" };
			for (int r = 0; r < UI_MENU_ROWS; r++) {
				m.name[r] = TOP[r];
				m.num[r] = (uint8_t)(r + 1);
			}
		}
		strcpy(m.corner, "ABC");             /* typing: letters (F: 123) */
		m.corner_warn = true;
		m.value = "CITY RPT";
		m.edit = true;
		m.cursor = 8;                                /* after the text: the next letter */
		UI_MenuDraw(&m, true);
		snprintf(path, sizeof path, "%s/menu_name.ppm", dir);
		dump(path);

		memset(&m, 0, sizeof m);
		m.title = "SYSTEM";
		m.count = 16;
		m.sel = 14;                                 /* REGION, item 52 */
		m.top = UI_MenuTop(m.sel);
		m.cursor = -1;
		for (int r = 0; r < UI_MENU_ROWS; r++) {
			m.name[r] = SYS[m.top + r - 7];
			m.num[r] = (uint8_t)(38 + m.top + r);
			m.hidden[r] = m.top + r >= 14;
		}
		strcpy(m.corner, "52/53");
		m.corner_warn = true;
		m.value = "US";
		m.edit = true;
		UI_MenuDraw(&m, true);
		snprintf(path, sizeof path, "%s/menu_hidden.ppm", dir);
		dump(path);
		{                                           /* a key draws only what changed, and that is the same screen */
			static uint16_t keep[LCD_HEIGHT][LCD_WIDTH];
			UiMenu_t n = m;
			UI_MenuDraw(&n, true);                  /* the page as it is, whole */
			n.sel = 12;                             /* the selection moved, its value with it */
			n.value = "OFF";
			UI_MenuDraw(&n, false);
			memcpy(keep, fb, sizeof fb);
			memset(fb, 0xAA, sizeof fb);
			UI_MenuDraw(&n, true);
			if (memcmp(keep, fb, sizeof fb)) {
				printf("FAIL: the menu's changes are not the same screen as the whole page\n");
				return 1;
			}
			UI_MenuDraw(&m, true);
		}
	}

	/* the apps (src/ui/screen_apps.c), with made-up readings */
	{
		/* spectrum: noise, a strong carrier left of centre, a weaker one right */
		UI_SpectrumFrame("12.5K 3.2MS", "-400K", "145.520", "+400K");
		for (int i = 0; i < UI_SPECTRUM_N; i++) {
			int h = 6 + (i * 7919) % 9;
			if (i >= 20 && i <= 22)
				h = i == 21 ? 70 : 38;
			if (i == 44)
				h = 30;
			UI_SpectrumBar((uint8_t)i, (uint8_t)h, i == 21);
		}
		UI_SpectrumPeak("PK 145.395 -76dBm", false);
		snprintf(path, sizeof path, "%s/app_spectrum.ppm", dir);
		dump(path);

		/* signal meter: a fox getting closer */
		static UiMeter_t m;
		memset(&m, 0, sizeof m);
		strcpy(m.left, "MR 012");
		strcpy(m.right, "FOX HUNT");
		m.dbm = -87;
		m.peak_dbm = -79;
		strcpy(m.sunits, "S9");
		m.hist_n = 90;
		for (int i = 0; i < m.hist_n; i++)
			m.hist[i] = (uint8_t)(8 + i * 30 / 90 + (i * 31) % 6);
		m.tick_sound = true;
		m.open = true;
		UI_MeterDraw(&m, true);
		snprintf(path, sizeof path, "%s/app_meter.ppm", dir);
		dump(path);

		/* system info */
		UiInfo_t p;
		memset(&p, 0, sizeof p);
		p.title = "SYSTEM INFO";
		p.label[0] = "BATTERY";  p.value[0] = "7.42V 63%";
		p.label[1] = "CALIB";    p.value[1] = "OK";
		p.label[2] = "FLASH";    p.value[2] = "OK";
		p.label[3] = "CHANNELS"; p.value[3] = "972 USADOS";
		p.label[4] = "LOCK";     p.value[4] = "RADIOAMADOR BR";
		p.label[5] = "UPTIME";   p.value[5] = "0:00:50";
		p.label[6] = "VERSION";  p.value[6] = "608a956";
		p.label[7] = "BUILD";    p.value[7] = "608a956-cbe1fbe";
		p.label[8] = "STARTED";  p.value[8] = "SAFE START";
		p.hint = "EXIT: BACK";
		UI_InfoDraw(&p, true);
		p.value[5] = "0:00:51";          /* a second later: only the values are drawn again */
		UI_InfoDraw(&p, false);
		snprintf(path, sizeof path, "%s/app_sysinfo.ppm", dir);
		dump(path);

		/* FM radio, with its diagnostic lines as they should read when it runs */
		static UiFm_t fm;
		memset(&fm, 0, sizeof fm);
		strcpy(fm.freq, "101.5");
		fm.stereo = true;
		fm.level = 72;
		fm.vol = 10;
		strcpy(fm.diag[0], "S9 CK0200/01C2 H10272");
		strcpy(fm.diag[1], "IRQ/S 1172 PK 9311");
		strcpy(fm.diag[2], "OUT/S 48000 DR 0 A0");
		strcpy(fm.bottom, "=BUSCA A/B RDS * F+UP");
		gUiStatus.fkey = UI_F_KEY;
		UI_FmDraw(&fm, true);
		gUiStatus.fkey = UI_F_NONE;
		snprintf(path, sizeof path, "%s/app_fm.ppm", dir);
		dump(path);

		/* a call over an app's bar, answering it, and the app's own bar after it, changed meanwhile */
		{
			static uint16_t keep[LCD_HEIGHT][LCD_WIDTH];
			UI_StatusRefresh();
			strcpy(gUiStatus.call, "B: CITY RPTR 70");
			gUiStatus.call_bars = 5;
			UI_StatusRefresh();
			snprintf(path, sizeof path, "%s/app_call.ppm", dir);
			dump(path);
			UI_TitleRight("MONO", COLOR_WARN);
			strcpy(gUiStatus.call, "A: 462.5625");
			gUiStatus.call_tx = true;
			gUiStatus.call_bars = 7;
			UI_StatusRefresh();
			snprintf(path, sizeof path, "%s/app_call_tx.ppm", dir);
			dump(path);
			gUiStatus.call[0] = 0;
			gUiStatus.call_tx = false;
			UI_StatusRefresh();
			memcpy(keep, fb, sizeof fb);
			UI_TitleBar("FM RADIO", "");
			UI_TitleRight("MONO", COLOR_WARN);
			if (memcmp(keep, fb, sizeof fb)) {
				printf("FAIL: the bar after a call\n");
				return 1;
			}
			strcpy(gUiStatus.battery_text, "1:05");
			gUiStatus.timer = COLOR_INFO;
			UI_StatusRefresh();
			snprintf(path, sizeof path, "%s/app_timerbar.ppm", dir);
			dump(path);
			gUiStatus.battery_text[0] = 0;
			gUiStatus.timer = 0;
			UI_StatusRefresh();
		}

		/* FM radio in a normal build: no diagnostics, RDS station name and radio text instead */
		memset(fm.diag, 0, sizeof fm.diag);
		strcpy(fm.freq, "101.1");
		strcpy(fm.ps, "WOPN    ");
		strcpy(fm.rt, "NOW PLAYING: SOME SON");
		UI_FmDraw(&fm, true);
		snprintf(path, sizeof path, "%s/app_fm_rds.ppm", dir);
		dump(path);

		/* the RDS page (A/B), as the FM app fills it */
		static UiRds_t rp;
		static const char *const RL[UI_RDS_LINES] = {
			"PI 7B33 WOPN", "PS  WOPN", "PTY 10 COUNTRY", "PTYN COUNTRY!", "TP1 TA0 MUSIC DI 0001",
			"UTC 2026-11-27 07:45", "LOCAL 02:45 -5.0H", "AF 101.1 103.3", "NOW PLAYING: SOME SON",
			"G BY SOMEONE ON WOPN ", "101.1                ", "S P 453/0 0 2 4 A" };
		memset(&rp, 0, sizeof rp);
		strcpy(rp.right, "101.1");
		for (int i = 0; i < UI_RDS_LINES; i++)
			strcpy(rp.line[i], RL[i]);
		UI_RdsDraw(&rp, true);
		snprintf(path, sizeof path, "%s/app_rds.ppm", dir);
		dump(path);

		/* channel book, drawn with the menu screen */
		static const char *const CH[] = { "001 CALLING", "002 145.500", "005 CITY RPTR", "012 W1AW",
		                                  "013 GMRS 20", "020 MARINE 16", "021 NOAA 1" };
		UiMenu_t c;
		memset(&c, 0, sizeof c);
		c.title = "CHANNELS";
		c.count = 7;
		c.sel = 2;
		c.cursor = -1;
		for (int r = 0; r < 7; r++)
			c.name[r] = CH[r];
		strcpy(c.corner, "CH 5");
		c.value = "146.94000";
		UI_MenuDraw(&c, true);
		snprintf(path, sizeof path, "%s/app_channels.ppm", dir);
		dump(path);

		/* snake */
		UI_GameFrame("SNAKE");
		UI_GameScore("SCORE 7");
		for (int i = 0; i < 9; i++)
			UI_GameCell((uint8_t)(6 + i), 9, i == 8 ? COLOR_ACCENT : COLOR_RX);
		for (int i = 0; i < 3; i++)
			UI_GameCell(5, (uint8_t)(9 - i), COLOR_RX);
		UI_GameCell(16, 4, COLOR_TX);
		snprintf(path, sizeof path, "%s/app_snake.ppm", dir);
		dump(path);

		/* WATERFALL, FREQ LIST, MARINE, TIMER and HAM REF are apps of UV-5R-Mini-Apps since 1.0.18 (commit 67eae4d took
		 * their sources out of this repo), so this preview has no scenes for them. */

		/* FREQ COPY, as app/fcopy.c lays it out, a radio caught */
		ST7735S_FillRect(0, 0, LCD_WIDTH, LCD_HEIGHT, COLOR_BG);
		UI_TitleBar("FREQ COPY", "");
		UI_PrintString("FREQ", 2, 14, COLOR_DIM, COLOR_BG, 1);
		UI_PrintString("TONE", 2, 46, COLOR_DIM, COLOR_BG, 1);
		UI_PrintString("146.52000 ", 2, 24, COLOR_ACCENT, COLOR_BG, 2);
		UI_PrintString("100.0HZ   ", 2, 56, COLOR_ACCENT, COLOR_BG, 2);
		UI_PrintString("SCAN CMP. ", 2, 80, COLOR_TEXT, COLOR_BG, 2);
		UI_PrintPadded("MENU SAVE  * AGAIN", 2, 118, COLOR_DIM, COLOR_BG, 21);
		snprintf(path, sizeof path, "%s/app_fcopy.ppm", dir);
		dump(path);

		/* MORSE, as app/morseapp.c lays it out: reading a CQ, then typing */
		for (int typing = 0; typing < 2; typing++) {
			static const char *const R[2][10] = {
				{ "HEARD  18 WPM", "", "CQ CQ CQ DE W1AW W1AW", "W1AW K", "SEND ON A 146.52000",
				  "CQ CQ DE N0CALL K", "SPEED 15 WPM (UP/DN)", "MENU TYPE A MESSAGE", "1 TRANSMIT IT",
				  "2 PLAY   3 PRACTICE" },
				{ "HEARD  18 WPM", "", "CQ CQ CQ DE W1AW W1AW", "W1AW K", "TYPE THE MESSAGE",
				  "CQ CQ DE N0C_     ABC", "2-9 LETTERS  0 SPACE", "SAME KEY: NEXT LETTER",
				  "* DELETE  # ABC/123", "MENU DONE" } };
			static const uint8_t Y[10] = { 13, 23, 33, 43, 66, 76, 86, 96, 106, 118 };
			ST7735S_FillRect(0, 0, LCD_WIDTH, LCD_HEIGHT, COLOR_BG);
			UI_TitleBar("MORSE", "");
			UI_TitleRight("RX", COLOR_RX);
			for (int r = 0; r < 10; r++)
				UI_PrintPadded(R[typing][r], 2, Y[r], r == 4 ? (typing ? COLOR_WARN : COLOR_ACCENT)
				               : (r >= 1 && r <= 3) || r == 5 ? COLOR_TEXT : typing && r == 9 ? COLOR_ACCENT
				               : COLOR_DIM, COLOR_BG, 21);
			UI_PrintPadded("CARRIER 172       KEY", 2, 53, COLOR_RX, COLOR_BG, 21);
			snprintf(path, sizeof path, "%s/app_morse%s.ppm", dir, typing ? "_type" : "");
			dump(path);
		}

		APP_WEATHER.enter();
		APP_WEATHER.tick(true);
		if (listening != 16247500u) {
			printf("WEATHER did not choose the strongest\n");
			bad++;
		}
		snprintf(path, sizeof path, "%s/app_weather.ppm", dir);
		dump(path);
		APP_WEATHER.key(KEY_ACT_DOWN);       /* WX2, then past the ends */
		if (listening != 16240000u || (APP_WEATHER.key(KEY_7), listening != 16252500u)
		    || (APP_WEATHER.key(KEY_ACT_UP), listening != 16255000u)) {
			printf("WEATHER keys\n");
			bad++;
		}
		APP_HEARD.enter();
		APP_HEARD.tick(true);
		APP_HEARD.key(KEY_ACT_DOWN);
		APP_HEARD.key(KEY_ACT_DOWN);
		snprintf(path, sizeof path, "%s/app_heard.ppm", dir);
		dump(path);
		if (APP_HEARD.key(KEY_ACT_MENU) != APPS_CHANNEL || gAppsChannel != 21 || (APP_HEARD.key(KEY_ACT_UP), APP_HEARD.key(KEY_ACT_MENU)) != APPS_TUNE
		    || gAppsTune != 14652000u || (APP_HEARD.key(KEY_0), APP_HEARD.key(KEY_ACT_MENU)) != APPS_STAY) {
			printf("HEARD keys\n");
			bad++;
		}

		/* the main screen reading Morse on the bottom line */
		{
			static UiMain_t m;
			memset(&m, 0, sizeof m);
			m.sunit = 0xFF;
			m.pct = 84;
			side(&m.side[0], 14405000u, "", UI_TONE_NONE, "");
			side(&m.side[1], 44600625u, "CH-003 PMR3", UI_TONE_CTCSS, "88.5");
			m.side[0].state = UI_STATE_RX;
			m.side[0].meter = 5;
m.battery = 3;
			strcpy(m.bottom, "CW CQ DE W1AW K");
			m.bottom_color = COLOR_ACCENT;
			UI_MainDraw(&m, true);
			snprintf(path, sizeof path, "%s/main_cw.ppm", dir);
			dump(path);
		}
	}

	/* Scan panel: both sides/layouts, all display choices, 12-character names and 999/999.
	 * Every incremental transition must exactly match a clean render, including RX/hold/stop/typing. */
	{
		UiMain_t n = {0};
		n.sunit = 0xFF;
		n.pct = 84;
		static uint16_t keep[128][128];
		side(&n.side[0], 44287500u, "LOCAL", UI_TONE_CTCSS, "107.2");
		side(&n.side[1], 14652000u, "001 LOCAL", UI_TONE_NONE, "");
		strcpy(n.side[1].big, "SIMPLEX");
		n.battery = 3; n.bottom_color = COLOR_DIM;
		for (unsigned single = 0; single < 2; single++) for (unsigned active = 0; active < 2; active++) {
			n.single = single; n.active = active; n.scan = true; n.scan_hold = false;
			UiSide_t *a = &n.side[active];
			strcpy(a->label, "LOCAL"); a->state = UI_STATE_IDLE;
			for (unsigned mode = 0; mode < 3; mode++) {
				strcpy(a->big, mode == 1 ? "CH-211" : mode == 2 ? "" : "KJ7IY COLTON");
				n.scan_pos = 37; n.scan_total = 100;
				UI_MainDraw(&n, true);
				if (!single && !active) {
					const char *names[] = {"name", "number", "freq"};
					snprintf(path, sizeof path, "%s/scan_%s.ppm", dir, names[mode]); dump(path);
				}
				for (unsigned change = 0; change < 13; change++) {
					UiMain_t next = n; UiSide_t *b = &next.side[active];
					if (change == 0) strcpy(b->big, "NORTH COUNTY");
					if (change == 1) strcpy(b->big, "X");
					if (change == 2) next.scan_pos = next.scan_total = 999;
					if (change == 3) next.scan_pos = next.scan_total = 1;
					if (change == 4) next.scan_pos = next.scan_total = 0;
					if (change == 5) {b->state = UI_STATE_RX; b->meter = 5;}
					if (change == 6) next.scan_hold = true;
					if (change == 7) next.scan = false;
					if (change == 8) b->state = UI_STATE_TX;
					if (change == 9) strcpy(next.entry, "146.52000");
					if (change == 10) next.active ^= 1;
					if (change == 11) next.single = !single;
					if (change == 12) strcpy(b->label, "ABCDEFGHIJKL");
					UI_MainDraw(&n, true); UI_MainDraw(&next, false); memcpy(keep, fb, sizeof fb);
					UI_MainDraw(&next, true);
					if (change == 2) { /* verify the rendered digits, not just incremental/full agreement */
						unsigned cy = single || !active ? 17 : 47;
						UI_PrintString("999/999", 82, cy, COLOR_INFO, COLOR_SURFACE, 1);

					}
					if (memcmp(keep, fb, sizeof fb)) {printf("scan transition %u mode %u single %u active %u\n", change, mode, single, active);bad++;}
					UI_MainDraw(&n, false); memcpy(keep, fb, sizeof fb); UI_MainDraw(&n, true);
					if (memcmp(keep, fb, sizeof fb)) {printf("scan return %u mode %u single %u active %u\n", change, mode, single, active);bad++;}
					if (!active && mode == 0 && change == 0) {
						UI_MainDraw(&next, true); snprintf(path, sizeof path, "%s/scan_%s.ppm", dir, single ? "single" : "long_name"); dump(path);
					}
					if (!single && !active && mode == 0 && change == 5) {
						UI_MainDraw(&next, true); snprintf(path, sizeof path, "%s/scan_receiving.ppm", dir); dump(path);
					}
				}
				UI_MainDraw(&n, true); drawn = 0; UI_MainDraw(&n, false);
				if (drawn) {printf("unchanged scan redrew %u pixels\n", drawn);bad++;}
			}
		}
	}
	{
		/* Hacked Edition: the start screen, and the main screen with the band tags, S-units and the battery in % */
		UiMain_t h;
		char b[6];

		/* S-units: S9 at -93 dBm (VHF/UHF) and -73 dBm (HF), 6 dB a unit, then +10 dB steps up to +60 */
		static const struct { int dbm; bool hf; const char *want; } SU[] = {
			{ -93, false, "S9" }, { -99, false, "S8" }, { -141, false, "S1" }, { -160, false, "S0" },
			{ -83, false, "S9+10" }, { -74, false, "S9+10" }, { -40, false, "S9+50" }, { -10, false, "S9+60" },
			{ -73, true, "S9" }, { -79, true, "S8" }, { -53, true, "S9+20" },
		};
		for (unsigned i = 0; i < sizeof SU / sizeof SU[0]; i++)
			if (strcmp(SMETER_Text(b, SMETER_Unit(SU[i].dbm, SU[i].hf)), SU[i].want)) {
				printf("FAIL: %d dBm%s is %s, not %s\n", SU[i].dbm, SU[i].hf ? " (HF)" : "", b, SU[i].want);
				bad++;
			}
		/* 0.4.1: no name of its owner's (made up by NAME_Load) is HACKED; a chosen one goes on top */
		if (!NAME_IsMadeUp("WOLF BEAR 12") || NAME_IsMadeUp("PY2ABC") || NAME_IsMadeUp("WOLF BEAR 1")
		    || NAME_IsMadeUp("Wolf bear 12")) {
			printf("FAIL: NAME_IsMadeUp\n");
			bad++;
		}
		UI_WelcomeDraw(HX_VERSION, "");
		snprintf(path, sizeof path, "%s/hx_welcome.ppm", dir);
		dump(path);
		UI_WelcomeDraw(HX_VERSION, gRadioName);
		snprintf(path, sizeof path, "%s/hx_welcome_name.ppm", dir);
		dump(path);
		/* MENU -> SOBRE as app/app.c draw_about draws it in a release build (copied here: app.c is not on the PC) */
		ST7735S_FillRect(0, 0, 128, 128, COLOR_BG);
		UI_TitleBar("ABOUT", 0);
		UI_PrintString("OPEN UV5R MINI", 22, 16, COLOR_ACCENT, COLOR_BG, 1);
		UI_PrintString("HACKED EDITION", 22, 26, COLOR_DIM, COLOR_BG, 1);
		UI_PrintString("POR PU2TQF", 34, 36, COLOR_DIM, COLOR_BG, 1);
		UI_PrintString("VERSAO", 4, 48, COLOR_DIM, COLOR_BG, 1);
		UI_PrintString(HX_NUMBER, 58, 48, COLOR_TEXT, COLOR_BG, 1);
		UI_PrintString("BUILD", 4, 60, COLOR_DIM, COLOR_BG, 1);
		UI_PrintString("1.0.26-abc1234", 38, 60, COLOR_TEXT, COLOR_BG, 1);
		UI_PrintString("RADIO", 4, 72, COLOR_DIM, COLOR_BG, 1);
		UI_PrintString("NRF-B v0.05", 4, 82, COLOR_TEXT, COLOR_BG, 1);
		UI_PrintString("RESGATE", 4, 94, COLOR_DIM, COLOR_BG, 1);
		UI_PrintString("*", 76, 94, COLOR_TEXT, COLOR_BG, 1);
		UI_PrintString("INFO SISTEMA", 4, 105, COLOR_DIM, COLOR_BG, 1);
		UI_PrintString("1", 82, 105, COLOR_TEXT, COLOR_BG, 1);
		UI_PrintString("OUTRA TECLA: VOLTA", 0, 118, COLOR_DIM, COLOR_BG, 1);
		snprintf(path, sizeof path, "%s/hx_sobre.ppm", dir);
		dump(path);
		memset(&h, 0, sizeof h);
		h.sunit = 0xFF;
		h.pct = 84;
		side(&h.side[0], 14673000u, "", UI_TONE_CTCSS, "88.5");
		strcpy(h.side[0].band, "2M");
		h.side[0].shift = -1;
		h.side[0].high_power = true;
		h.side[0].state = UI_STATE_RX;
		h.side[0].meter = 6;

		side(&h.side[1], 12145000u, "", UI_TONE_NONE, "");
		strcpy(h.side[1].band, "AER");
		h.side[1].am = 1;
		h.side[1].narrow = true;

		h.pct = 87;
		h.battery = 4;
		h.sunit = SMETER_Unit(-78, false);
		h.seg = SMETER_Segs(h.sunit);
		h.peak = (uint8_t)(h.seg + 2u);
		h.smeter_open = true;
		h.bottom_color = COLOR_DIM;
		UI_MainDraw(&h, true);
		snprintf(path, sizeof path, "%s/hx_main.ppm", dir);
		dump(path);
		drawn = 0;                       /* the same view again: nothing is drawn (the S-meter did not flicker) */
		UI_MainDraw(&h, false);
		if (drawn) {
			printf("FAIL: the same main view drew %u pixels again\n", drawn);
			bad++;
		}
		h.sunit = 8;                     /* only the S-meter changes: the header's right end and the segments */
		h.seg = SMETER_Segs(8);
		drawn = 0;
		UI_MainDraw(&h, false);
		if (!drawn || drawn > 1100u) {
			printf("FAIL: a new S-meter reading drew %u pixels, more than its text and segments\n", drawn);
			bad++;
		}
		h.sunit = SMETER_Unit(-78, false);
		h.seg = SMETER_Segs(h.sunit);
		UI_MainDraw(&h, false);
		/* a refusal on the bottom line: PTT on PMR446, receive only here */
		side(&h.side[0], 44600625u, "", UI_TONE_NONE, "");
		strcpy(h.side[0].band, "PMR");
		h.side[0].shift = 0;

		h.sunit = SMETER_Unit(-120, false);
		h.seg = SMETER_Segs(h.sunit);
		h.smeter_open = false;
		h.txf = 44600625u;
		h.kind = UI_LINE_REFUSED;
		strcpy(h.bottom, "SEM TX: FORA DA FAIXA");
		h.bottom_color = COLOR_TX;
		UI_MainDraw(&h, true);
		snprintf(path, sizeof path, "%s/hx_main_refused.ppm", dir);
		dump(path);
		{
			/* the APPS page in groups, as app.c draws it: the group's tag at the right, its name over the version */
			static const char *const NAME[] = { "FM RADIO", "BANDAS", "SPECTRUM", "WATERFALL", "WEATHER", "HEARD",
			                                    "MORSE" };
			static const char *const TAG[] = { "RAD", "VAR", "VAR", "VAR", "ESC", "ESC", "ESC" };
			UiMenu_t a;
			memset(&a, 0, sizeof a);
			a.title = "APPS";
			a.count = 7;
			a.sel = 1;
			a.cursor = -1;
			for (int r = 0; r < 7; r++) {
				a.name[r] = NAME[r];
				a.right[r] = TAG[r];
				a.num[r] = (uint8_t)(34 + r);
			}
			strcpy(a.corner, "35/62");
			a.value = "ABRIR";
			a.note = "VARREDURA  V1.0";
			UI_MenuDraw(&a, true);
			snprintf(path, sizeof path, "%s/hx_menu_apps.ppm", dir);
			dump(path);
		}
	}
	if (v03_scenes(dir))
		return 1;
	v031_scenes(dir);
	if (v04_scenes(dir))
		return 1;
	if (bad) {
		printf("FAIL: %u pixels or windows off the screen\n", bad);
		return 1;
	}
	printf("ui_preview: all passed\n");
	return 0;
}
