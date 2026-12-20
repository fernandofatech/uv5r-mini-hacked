/* Open-UV5R-Mini: the main screen (layout in ui/screen_main.h). Hacked Edition 0.3: the card layout, the hints bar,
 * the transmit and refusal screens and the shortcut box. Text in Brazilian Portuguese, in Latin-1 (ui/font_ext.h). */
#include "ui/screen_main.h"
#include "driver/st7735s.h"
#include "store/name.h"
#include "ui/font4.h"
#include "ui/helper.h"
#include "ui/lang.h"                     /* 0.5: Portuguese, English or Spanish */
#include "ui/icons.h"
#include "ui/smeter.h"
#include "ui/status.h"
#include "ui/theme.h"
#include "ui/userfont.h"

#define BAR_H      11u
#define CARD_X     1u
#define CARD_W     126u
#define BIG_H      54u                  /* the active side's card */
#define SMALL_H    27u                  /* the other side's */
#define CARD_Y0    13u
#define ACT_Y      102u                 /* the activity line */
#define HINT_LINE  118u
#define HINT_Y     120u
/* the big card's rows, from its top */
#define R_HEAD     3u
#define R_DIGITS   13u
#define R_NAME     12u
#define R_SMALLF   29u
#define R_AREA     12u                  /* the band the frequency or the name may use */
#define AREA_H     27u
#define R_CHIPS    39u
#define R_METER    49u
#define HEAD_MAX   10u                  /* characters of a card's header */
#define RIGHT_X    78u                  /* where the header's right end may start */
/* the compact card's */
#define C_LINE     14u
/* the shortcut box */
#define POP_X      14u
#define POP_Y      34u
#define POP_W      100u
#define POP_H      46u

enum { SHOW_CARDS, SHOW_TX, SHOW_REFUSED };

static UiMain_t s_shown;
static bool     s_touched;               /* something under the shortcut box was drawn again */

/* the firmware has no C library: memcpy and memset only (driver/mem.c) */
static int differ(const char *a, const char *b)
{
	while (*a && *a == *b)
		a++, b++;
	return *a != *b;
}

static unsigned length(const char *s)
{
	unsigned n = 0;

	while (s[n])
		n++;
	return n;
}

char *UI_FormatFreq(char *b, uint32_t f)
{
	uint32_t mhz = f / 100000u, rest = f % 100000u;
	char *p = b;

	if (mhz >= 1000)                     /* "1296.5000": still 9 characters */
		*p++ = (char)('0' + mhz / 1000);
	*p++ = mhz >= 100 ? (char)('0' + mhz / 100 % 10) : ' ';
	*p++ = (char)('0' + mhz / 10 % 10);
	*p++ = (char)('0' + mhz % 10);
	*p++ = '.';
	for (uint32_t d = 10000u; d > (mhz >= 1000 ? 1u : 0u); d /= 10)
		*p++ = (char)('0' + rest / d % 10);
	*p = 0;
	return b;
}

/* The frequency in two parts: up to the kHz ("146.520") and the rest ("00"), with no leading space */
static void freq_parts(uint32_t f, char *big, char *small)
{
	char b[12], *p = b;
	unsigned n, i, cut;

	UI_FormatFreq(b, f);
	while (*p == ' ')
		p++;
	n = length(p);
	cut = f / 100000u >= 1000u ? n - 1u : n - 2u;
	for (i = 0; i < cut; i++)
		big[i] = p[i];
	big[i] = 0;
	for (i = 0; cut + i < n; i++)
		small[i] = p[cut + i];
	small[i] = 0;
}

/* ------------------------------------------------------------------------------------------- pieces */
static void frame(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t c)
{
	ST7735S_FillRect(x, y, w, 1, c);
	ST7735S_FillRect(x, (uint8_t)(y + h - 1u), w, 1, c);
	ST7735S_FillRect(x, (uint8_t)(y + 1u), 1, (uint8_t)(h - 2u), c);
	ST7735S_FillRect((uint8_t)(x + w - 1u), (uint8_t)(y + 1u), 1, (uint8_t)(h - 2u), c);
}

/* A chip: the text in an outline of its colour, 9 pixels high, 6 n + 3 wide */
static void chip(uint8_t x, uint8_t y, const char *t, uint16_t c, uint16_t bg)
{
	uint8_t w = (uint8_t)(6u * length(t) + 3u);

	if (!t[0] || x + w > LCD_WIDTH)
		return;
	UI_PrintString(t, (uint8_t)(x + 2u), (uint8_t)(y + 1u), c, bg, 1);
	ST7735S_FillRect((uint8_t)(x + 1u), (uint8_t)(y + 1u), 1, 7, bg);
	frame(x, y, w, 9, c);
}

/* the first n characters of t */
static uint8_t print_cut(const char *t, unsigned n, uint8_t x, uint8_t y, uint16_t fg, uint16_t bg, uint8_t scale)
{
	char b[22];
	unsigned i = 0;

	for (; i < n && i < sizeof b - 1u && t[i]; i++)
		b[i] = t[i];
	b[i] = 0;
	return UI_PrintString(b, x, y, fg, bg, scale);
}

/* A slot's badge, 9 x 9: its letter on its colour on the big card, in an outline of it on the compact one. n: the
 * slot, 0 A, 1 B, 2 C (Hacked Edition 0.5, violet) */
static void badge(uint8_t x, uint8_t y, uint8_t n, bool filled)
{
	uint16_t c = n == 2u ? COLOR_VIOLET : n ? COLOR_WARN : COLOR_ACCENT;
	const char *l = n == 2u ? "C" : n ? "B" : "A";

	if (filled) {
		ST7735S_FillRect(x, y, 9, 9, c);
		UI_PrintString(l, (uint8_t)(x + 2u), (uint8_t)(y + 1u), COLOR_SURFACE, c, 1);
		ST7735S_FillRect((uint8_t)(x + 1u), (uint8_t)(y + 1u), 1, 7, c);
	} else {
		ST7735S_FillRect((uint8_t)(x + 1u), (uint8_t)(y + 1u), 7, 7, COLOR_SURFACE);
		UI_PrintString(l, (uint8_t)(x + 2u), (uint8_t)(y + 1u), c, COLOR_SURFACE, 1);
		frame(x, y, 9, 9, c);
	}
}

/* "0:42", "12:05" */
static char *put_time(char *p, uint16_t s)
{
	uint16_t m = (uint16_t)(s / 60u);

	if (m >= 10u)
		*p++ = (char)('0' + m / 10u % 10u);
	*p++ = (char)('0' + m % 10u);
	*p++ = ':';
	*p++ = (char)('0' + s % 60u / 10u);
	*p++ = (char)('0' + s % 10u);
	*p = 0;
	return p;
}

/* ------------------------------------------------------------------------------------------- status bar */
static void flag_icon(const Icon_t *icon, uint8_t x, bool on, uint16_t color)
{
	if (on)
		UI_DrawIcon(icon, x, 1, color, COLOR_BAR);
	else
		ST7735S_FillRect(x, 1, icon->w, icon->h, COLOR_BAR);
}

/* The battery: its percentage inside an outline, green from 80, amber from 31, red below; "--" unknown. A timer's
 * time or the volts (BATTERY in the menu) go as on every other screen (ui/status.c). */
static void draw_battery(const UiMain_t *v)
{
	char t[5], *p = t;
	uint16_t c;
	unsigned n;

	if (v->timer || v->battery_text[0]) {
		UiStatus_t s = { .battery = v->battery, .battery_low = v->battery_low, .battery_hide = v->battery_hide,
		                 .timer = v->timer };
		for (unsigned i = 0; i < sizeof s.battery_text; i++)
			s.battery_text[i] = v->battery_text[i];
		UI_DrawBattery(&s);
		return;
	}
	ST7735S_FillRect(100, 1, (uint8_t)(LCD_WIDTH - 100u), 9, COLOR_BAR);
	if (v->battery_hide)
		return;
	c = v->pct < 0 ? COLOR_DIM : v->battery >= UI_CHARGING || v->pct >= 80 ? COLOR_RX : v->pct > 30 ? COLOR_WARN : COLOR_TX;
	if (v->pct < 0) {
		*p++ = '-';
		*p++ = '-';
	} else {
		if (v->pct >= 100)
			*p++ = '1';
		if (v->pct >= 10)
			*p++ = (char)('0' + v->pct / 10 % 10);
		*p++ = (char)('0' + v->pct % 10);
		if (v->pct < 100)
			*p++ = '%';
	}
	*p = 0;
	n = length(t);
	frame(101, 1, 24, 9, c);
	ST7735S_FillRect(125, 3, 2, 5, c);
	UI_PrintString(t, (uint8_t)(102u + (22u - (6u * n - 1u)) / 2u), 2, c, COLOR_BAR, 1);
}

/* the radio's name in the middle, 6 characters at most */
static void draw_call(void)
{
	const char *s = NAME_IsMadeUp(gRadioName) ? "HACKED" : gRadioName;   /* 0.4.1: no name chosen, the edition */
	unsigned n = length(s);

	if (n > 6u)
		n = 6u;
	ST7735S_FillRect(48, 1, 36, 9, COLOR_BAR);
	print_cut(s, n, (uint8_t)(48u + (36u - 6u * n) / 2u), 2, s == gRadioName ? COLOR_TEXT : COLOR_DIM, COLOR_BAR, 1);
}

static void draw_status(const UiMain_t *v, bool full)
{
	const UiMain_t *o = &s_shown;

	if (full) {
		ST7735S_FillRect(0, 0, LCD_WIDTH, BAR_H, COLOR_BAR);
		draw_call();
	}
	if (full || v->fkey != o->fkey)
		UI_DrawFKey(v->fkey);
	if (full || v->dual_watch != o->dual_watch || v->triple != o->triple) {
		ST7735S_FillRect(12, 1, 15, 9, COLOR_BAR);
		if (v->dual_watch)
			chip(12, 1, v->triple ? "TW" : "DW", v->triple ? COLOR_VIOLET : COLOR_INFO, COLOR_BAR);
	}
	if (full || v->locked != o->locked)
		flag_icon(&ICON_STATUS_LOCK, 29, v->locked, COLOR_WARN);
	if (full || v->scan != o->scan || v->scan_hold != o->scan_hold)
		flag_icon(&ICON_STATUS_SCAN, 38, v->scan, v->scan_hold ? COLOR_RX : COLOR_WARN);
	if (full || v->lamp != o->lamp || v->strobe != o->strobe || v->warning != o->warning) {
		if (v->lamp)
			flag_icon(&ICON_STATUS_LAMP, 88, true, v->strobe ? COLOR_TX : COLOR_WARN);
		else
			flag_icon(&ICON_STATUS_WARNING, 88, v->warning, COLOR_TX);
	}
	if (full || v->battery != o->battery || v->pct != o->pct || v->battery_low != o->battery_low
	    || v->battery_hide != o->battery_hide || v->timer != o->timer || differ(v->battery_text, o->battery_text))
		draw_battery(v);
}

/* ------------------------------------------------------------------------------------------- cards */
static uint8_t card_y(const UiMain_t *v, uint8_t n)
{
	if (v->single || n == v->active)
		return v->single || v->active == 0 ? CARD_Y0 : (uint8_t)(CARD_Y0 + SMALL_H + 3u);
	return v->active == 1 ? CARD_Y0 : (uint8_t)(CARD_Y0 + BIG_H + 3u);
}

/* the slot a card shows: its side, or C on the compact card (Hacked Edition 0.5) */
static uint8_t slot_of(const UiMain_t *v, uint8_t n)
{
	return n != v->active && v->other_slot == 2u ? 2u : n;
}

static bool scan_card(const UiMain_t *v, uint8_t n)
{
	return v->active == n && v->scan && !v->scan_hold && v->side[n].state == UI_STATE_IDLE && !v->entry[0];
}

/* the side the S-units are about: the other one while it alone is receiving (dual watch), else the active one */
static uint8_t meter_side(const UiMain_t *v)
{
	uint8_t o = (uint8_t)(v->active ^ 1u);

	return v->side[o].state == UI_STATE_RX && v->side[v->active].state != UI_STATE_RX ? o : v->active;
}

static uint16_t border_color(const UiMain_t *v, uint8_t n)
{
	uint8_t st = v->side[n].state;

	if (st == UI_STATE_TX)
		return COLOR_TX;
	if (st == UI_STATE_RX)
		return COLOR_RX;
	return v->active == n ? COLOR_ACCENT : COLOR_BAR;
}

static uint16_t freq_color(const UiSide_t *s, bool active)
{
	if (s->state == UI_STATE_TX)
		return COLOR_TX;
	if (s->state == UI_STATE_RX)
		return COLOR_RX;
	return active ? COLOR_TEXT : COLOR_DIM;
}

/* "VFO · 2M", "012 · ZONA", "VARRENDO" */
static void header_text(const UiMain_t *v, uint8_t n, char *b)
{
	const UiSide_t *s = &v->side[n];
	const char *l = scan_card(v, n) ? LANG_Pt("VARRENDO") : s->label[0] ? s->label : "VFO";
	unsigned i = 0;

	while (*l && i < HEAD_MAX)
		b[i++] = *l++;
	if (s->band[0] && !s->label[0] && !scan_card(v, n) && i + 3u + length(s->band) <= HEAD_MAX) {
		b[i++] = ' ';
		b[i++] = (char)0xB7;
		b[i++] = ' ';
		for (const char *q = s->band; *q; q++)
			b[i++] = *q;
	}
	b[i] = 0;
}

static void head_right_text(const UiMain_t *v, uint8_t n, char *su)
{
	SMETER_Text(su, meter_side(v) == n && v->side[n].state != UI_STATE_TX ? v->sunit : 0xFF);
}

static bool right_changed(const UiMain_t *v, const UiMain_t *o, uint8_t n)
{
	char a[6], b[6];

	head_right_text(v, n, a);
	head_right_text(o, n, b);
	return differ(a, b) || v->side[n].state != o->side[n].state || v->smeter_open != o->smeter_open
	       || differ(v->side[n].since, o->side[n].since) || v->side[n].since_new != o->side[n].since_new
	       || scan_card(v, n) != scan_card(o, n)
	       || (scan_card(v, n) && (v->scan_pos != o->scan_pos || v->scan_total != o->scan_total));
}

/* "12/71" */
static void scan_count(const UiMain_t *v, char *b)
{
	char t[6];
	unsigned i = 0;
	const char *p;

	b[0] = 0;
	if (!v->scan_total)
		return;
	for (p = UI_FormatDec(t, v->scan_pos, v->scan_pos >= 100 ? 3 : v->scan_pos >= 10 ? 2 : 1); *p; p++)
		b[i++] = *p;
	b[i++] = '/';
	for (p = UI_FormatDec(t, v->scan_total, v->scan_total >= 100 ? 3 : v->scan_total >= 10 ? 2 : 1); *p; p++)
		b[i++] = *p;
	b[i] = 0;
}

/* the header's right end: the S-units and "RX" of the side receiving, how long ago it was heard, the scan's count */
static void draw_right(const UiMain_t *v, uint8_t n, uint8_t y)
{
	const UiSide_t *s = &v->side[n];
	char su[8];
	uint8_t x = 124u;

	ST7735S_FillRect(RIGHT_X, y, (uint8_t)(125u - RIGHT_X), 9, COLOR_SURFACE);
	if (scan_card(v, n)) {
		scan_count(v, su);
		UI_PrintString(su, (uint8_t)(124u - 6u * length(su)), (uint8_t)(y + 1u), COLOR_INFO, COLOR_SURFACE, 1);
		return;
	}
	head_right_text(v, n, su);
	if (su[0]) {
		x = (uint8_t)(x - 6u * length(su));
		UI_PrintString(su, x, (uint8_t)(y + 1u), v->smeter_open ? COLOR_RX : COLOR_DIM, COLOR_SURFACE, 1);
		x = (uint8_t)(x - 2u);
	}
	if (s->state == UI_STATE_RX) {
		if (x >= RIGHT_X + 15u)
			chip((uint8_t)(x - 15u), y, "RX", COLOR_RX, COLOR_SURFACE);
	} else if (!su[0] && s->since[0])
		UI_PrintString(s->since, (uint8_t)(124u - 6u * length(s->since)), (uint8_t)(y + 1u),
		               s->since_new ? COLOR_RX : COLOR_DIM, COLOR_SURFACE, 1);
}

static void draw_header(const UiMain_t *v, uint8_t n, uint8_t y, bool big)
{
	char h[HEAD_MAX + 1u];

	header_text(v, n, h);
	badge(4, y, slot_of(v, n), big);
	ST7735S_FillRect(14, y, (uint8_t)(RIGHT_X - 14u), 9, COLOR_SURFACE);
	UI_PrintString(h, 16, (uint8_t)(y + 1u), scan_card(v, n) ? COLOR_WARN : big ? COLOR_TEXT : COLOR_DIM, COLOR_SURFACE, 1);
}

static bool header_changed(const UiMain_t *v, const UiMain_t *o, uint8_t n)
{
	char a[HEAD_MAX + 1u], b[HEAD_MAX + 1u];

	header_text(v, n, a);
	header_text(o, n, b);
	return differ(a, b) || scan_card(v, n) != scan_card(o, n) || slot_of(v, n) != slot_of(o, n);
}

/* the chips' texts */
static const char *mode_text(const UiSide_t *s)
{
	if (s->wfm)
		return "WFM";
	if (s->mode[0])
		return s->mode;
	if (s->am > 1)
		return "USB";
	if (s->am)
		return "AM";
	return s->narrow ? "NFM" : "FM";
}

/* the tone that goes out (the receive one when only it is set), 5 characters at most: "88.5", "123.0", "D023N" */
static void tone_text(const UiSide_t *s, char *b)
{
	const char *q = s->tone;
	unsigned i = 0;

	for (const char *r = q; *r; r++)
		if (*r == '/')
			q = r + 1;
	while (*q && i < 5u)
		b[i++] = *q++;
	b[i] = 0;
}

/* "-600" below a MHz, "+5M" or "+7.6" from it; the sign alone beside "SEM TX" */
static void shift_text(const UiSide_t *s, char *b, bool sign_only)
{
	unsigned k = s->shift_khz, i = 0;

	b[i++] = s->shift > 0 ? '+' : '-';
	if (!sign_only && k) {
		if (k < 1000u) {
			if (k >= 100u)
				b[i++] = (char)('0' + k / 100u);
			if (k >= 10u)
				b[i++] = (char)('0' + k / 10u % 10u);
			b[i++] = (char)('0' + k % 10u);
		} else {
			unsigned m = k / 1000u, d = k % 1000u / 100u;
			if (m >= 10u)
				b[i++] = (char)('0' + m / 10u % 10u);
			b[i++] = (char)('0' + m % 10u);
			if (d && m < 10u) {
				b[i++] = '.';
				b[i++] = (char)('0' + d);
			} else
				b[i++] = 'M';
		}
	}
	b[i] = 0;
}

/* mode at x 3, tone at x 26, shift at x 61, power ending at x 123, or "SEM TX" in amber in its place */
static void draw_chips(const UiSide_t *s, uint8_t y, bool active, uint16_t tone_color)
{
	uint16_t c = active ? COLOR_INFO : COLOR_DIM;
	bool notx = s->notx || s->rx_only;
	char t[8];
	const char *m = mode_text(s);

	ST7735S_FillRect(2, y, 124, 9, COLOR_SURFACE);
	{
		unsigned i = 0, max = s->tone_kind != UI_TONE_NONE ? 3u : 6u;
		while (m[i] && i < max) {
			t[i] = m[i];
			i++;
		}
		t[i] = 0;
		chip(3, y, t, c, COLOR_SURFACE);
	}
	if (s->tone_kind != UI_TONE_NONE) {
		tone_text(s, t);
		chip(26, y, t, tone_color ? tone_color : c, COLOR_SURFACE);
	}
	if (s->shift) {
		shift_text(s, t, notx);
		chip(61, y, t, c, COLOR_SURFACE);
	}
	if (notx)
		chip(85, y, LANG_Pt("SEM TX"), COLOR_WARN, COLOR_SURFACE);
	else if (!s->wfm) {
		const char *p = LANG_Pt(s->high_power ? "ALTA" : "BAIXA");   /* 0.5: ending at x 121 in any language */
		chip((uint8_t)(121u - 6u * length(p)), y, p, active && s->high_power ? COLOR_WARN : c, COLOR_SURFACE);
	}
}

static bool chips_changed(const UiSide_t *s, const UiSide_t *o)
{
	return s->am != o->am || s->narrow != o->narrow || s->wfm != o->wfm || s->high_power != o->high_power
	       || differ(s->mode, o->mode) || s->shift != o->shift || s->shift_khz != o->shift_khz
	       || s->tone_kind != o->tone_kind || differ(s->tone, o->tone) || s->notx != o->notx || s->rx_only != o->rx_only;
}

/* The 20 segments, 5 x 3 every 6 pixels: lit up to seg, the peak mark's segment in amber; or the scan's progress */
static void draw_meter(const UiMain_t *v, uint8_t n, uint8_t y)
{
	uint8_t seg = 0, peak = 0;
	uint16_t lit = COLOR_RX;

	if (scan_card(v, n)) {
		seg = v->scan_total ? (uint8_t)((unsigned)v->scan_pos * SMETER_SEGS / v->scan_total) : 0;
		lit = COLOR_ACCENT;
	} else if (meter_side(v) == n && v->side[n].state != UI_STATE_TX) {
		seg = v->seg;
		peak = v->peak;
		lit = v->smeter_open ? COLOR_RX : COLOR_DIM;
	}
	for (unsigned i = 0; i < SMETER_SEGS; i++)
		ST7735S_FillRect((uint8_t)(4u + 6u * i), y, 5, 3,
		                 i < seg ? lit : peak && i + 1u == peak && peak > seg ? COLOR_WARN : COLOR_FAINT);
}

static bool meter_changed(const UiMain_t *v, const UiMain_t *o, uint8_t n)
{
	bool a = meter_side(v) == n && v->side[n].state != UI_STATE_TX, b = meter_side(o) == n && o->side[n].state != UI_STATE_TX;

	return a != b || scan_card(v, n) != scan_card(o, n) || v->smeter_open != o->smeter_open
	       || (a && (v->seg != o->seg || v->peak != o->peak))
	       || (scan_card(v, n) && (v->scan_pos != o->scan_pos || v->scan_total != o->scan_total));
}

/* what is being typed: smooth digits when it is a frequency, else large text */
static void draw_entry(const char *e, uint8_t y0)
{
	bool digits = true;
	uint8_t x;

	for (const char *p = e; *p; p++)
		digits = digits && ((*p >= '0' && *p <= '9') || *p == '.' || *p == '-' || *p == ' ');
	ST7735S_FillRect(2, (uint8_t)(y0 + R_AREA), 124, AREA_H, COLOR_SURFACE);
	if (digits)
		x = UI_Digits(&gFont4_20, e, 5, (uint8_t)(y0 + R_DIGITS), COLOR_WARN, COLOR_SURFACE);
	else
		x = UI_PrintString(e, 5, (uint8_t)(y0 + R_DIGITS + 3u), COLOR_WARN, COLOR_SURFACE, 2);
	(void)x;
}

/* the frequency large ("146.520" and a smaller "00"), or the channel's name large with the frequency small under it */
static void draw_big(const UiSide_t *s, uint8_t y0, uint16_t c)
{
	char big[10], small[4];
	uint8_t x;
	unsigned len = length(s->big);

	ST7735S_FillRect(2, (uint8_t)(y0 + R_AREA), 124, AREA_H, COLOR_SURFACE);
	freq_parts(s->freq, big, small);
	if (len) {
		if (UFONT_Ready() && len * UFONT_Width() <= 120u)
			UFONT_Print(s->big, 4, (uint8_t)(y0 + R_NAME + (14u - UFONT_Height()) / 2u), c, COLOR_SURFACE, (uint8_t)len);
		else
			print_cut(s->big, 10, 4, (uint8_t)(y0 + R_NAME), c, COLOR_SURFACE, 2);
		x = UI_Digits(&gFont4_10, big, 5, (uint8_t)(y0 + R_SMALLF), COLOR_DIM, COLOR_SURFACE);
		UI_Digits(&gFont4_10, small, (uint8_t)(x + 1u), (uint8_t)(y0 + R_SMALLF), COLOR_FAINT, COLOR_SURFACE);
		return;
	}
	x = UI_Digits(&gFont4_20, big, 5, (uint8_t)(y0 + R_DIGITS), c, COLOR_SURFACE);
	UI_Digits(&gFont4_10, small, (uint8_t)(x + 2u), (uint8_t)(y0 + R_DIGITS + 10u), c == COLOR_TEXT ? COLOR_DIM : c,
	          COLOR_SURFACE);
}

static void draw_big_card(const UiMain_t *v, uint8_t n, bool full)
{
	const UiSide_t *s = &v->side[n], *o = &s_shown.side[n];
	uint8_t y = card_y(v, n);
	bool typing = v->entry[0] != 0, typed = s_shown.entry[0] != 0;

	if (full) {
		ST7735S_FillRect(CARD_X, y, CARD_W, BIG_H, COLOR_SURFACE);
		s_touched = true;
	}
	if (full || border_color(v, n) != border_color(&s_shown, n)) {
		frame(CARD_X, y, CARD_W, BIG_H, border_color(v, n));
		s_touched = true;
	}
	if (full || header_changed(v, &s_shown, n)) {
		draw_header(v, n, (uint8_t)(y + R_HEAD), true);
		s_touched = true;
	}
	if (full || right_changed(v, &s_shown, n)) {
		draw_right(v, n, (uint8_t)(y + R_HEAD));
		s_touched = true;
	}
	if (typing) {
		if (full || !typed || differ(v->entry, s_shown.entry)) {
			draw_entry(v->entry, y);
			s_touched = true;
		}
	} else if (full || typed || s->freq != o->freq || differ(s->big, o->big) || s->state != o->state) {
		draw_big(s, y, freq_color(s, true));
		s_touched = true;
	}
	if (full || chips_changed(s, o)) {
		draw_chips(s, (uint8_t)(y + R_CHIPS), true, 0);
		s_touched = true;
	}
	if (full || meter_changed(v, &s_shown, n)) {
		draw_meter(v, n, (uint8_t)(y + R_METER));
		s_touched = true;
	}
}

/* the compact card: header, then the name at the left and the frequency at the right on one line */
static void draw_small_card(const UiMain_t *v, uint8_t n, bool full)
{
	const UiSide_t *s = &v->side[n], *o = &s_shown.side[n];
	uint8_t y = card_y(v, n);

	if (full) {
		ST7735S_FillRect(CARD_X, y, CARD_W, SMALL_H, COLOR_SURFACE);
		s_touched = true;
	}
	if (full || border_color(v, n) != border_color(&s_shown, n)) {
		frame(CARD_X, y, CARD_W, SMALL_H, border_color(v, n));
		s_touched = true;
	}
	if (full || header_changed(v, &s_shown, n)) {
		draw_header(v, n, (uint8_t)(y + 3u), false);
		s_touched = true;
	}
	if (full || right_changed(v, &s_shown, n)) {
		draw_right(v, n, (uint8_t)(y + 3u));
		s_touched = true;
	}
	if (full || s->freq != o->freq || differ(s->big, o->big) || s->state != o->state) {
		char big[10], small[4];
		uint16_t c = freq_color(s, false);
		uint8_t w, x;
		freq_parts(s->freq, big, small);
		w = (uint8_t)(UI_DigitsWidth(&gFont4_10, big) + 1u + UI_DigitsWidth(&gFont4_10, small));
		ST7735S_FillRect(2, (uint8_t)(y + C_LINE - 1u), 124, 11, COLOR_SURFACE);
		if (s->big[0])
			print_cut(s->big, (unsigned)(124u - w - 8u) / 6u, 4, (uint8_t)(y + C_LINE + 1u), c, COLOR_SURFACE, 1);
		x = UI_Digits(&gFont4_10, big, (uint8_t)(124u - w), (uint8_t)(y + C_LINE), c, COLOR_SURFACE);
		UI_Digits(&gFont4_10, small, (uint8_t)(x + 1u), (uint8_t)(y + C_LINE), c == COLOR_DIM ? COLOR_FAINT : c, COLOR_SURFACE);
		s_touched = true;
	}
}

/* ------------------------------------------------------------------------------------------- 0.5 panes */
/* Hacked Edition 0.5: in the compact card's place, the scan's hits while scanning, or the mini spectrum (LAYOUT) */
enum { PANE_CARD, PANE_HITS, PANE_SPEC };

static uint8_t pane_of(const UiMain_t *v)
{
	if (v->scan && v->hits)
		return PANE_HITS;
	return v->layout == 1u && v->spec ? PANE_SPEC : PANE_CARD;
}

/* where a pane goes: the compact card's place, or with one side only (SINGLE VFO) the same place under the card */
static uint8_t pane_y(const UiMain_t *v)
{
	return v->single ? (uint8_t)(CARD_Y0 + BIG_H + 3u) : card_y(v, (uint8_t)(v->active ^ 1u));
}

/* "ACHADOS 3", then the latest two: "012 145.52000 3X" (a channel) or "145.52000 3X" */
static void draw_hits(const UiMain_t *v, bool full)
{
	uint8_t y = pane_y(v);
	char b[22];

	if (!full && v->hits_ver == s_shown.hits_ver && v->hit_n == s_shown.hit_n)
		return;
	if (full) {
		ST7735S_FillRect(CARD_X, y, CARD_W, SMALL_H, COLOR_SURFACE);
		frame(CARD_X, y, CARD_W, SMALL_H, COLOR_BAR);
	}
	{
		char *p = b;
		const char *t = LANG_Pt("ACHADOS ");
		while (*t && p < b + 18)
			*p++ = *t++;
		p[0] = (char)('0' + (v->hit_n % 10u));
		p[1] = 0;
		UI_PrintPadded(v->hit_n ? b : LANG_Pt("NADA AINDA"), 5, (uint8_t)(y + 3u), COLOR_WARN, COLOR_SURFACE, 19);
	}
	for (unsigned i = 0; i < 2u; i++) {
		const ScanHit_t *h = i < v->hit_n ? &v->hits[i] : 0;
		char f[10], *p = b;
		b[0] = 0;
		if (h) {
			if (h->ch >= 0) {
				unsigned c = (unsigned)h->ch + 1u;
				*p++ = (char)('0' + c / 100u % 10u);
				*p++ = (char)('0' + c / 10u % 10u);
				*p++ = (char)('0' + c % 10u);
				*p++ = ' ';
			}
			UI_FormatFreq(f, h->freq);
			for (const char *q = f[0] == ' ' ? f + 1 : f; *q; q++)
				*p++ = *q;
			*p++ = ' ';
			if (h->n >= 100u)
				*p++ = (char)('0' + h->n / 100u);
			if (h->n >= 10u)
				*p++ = (char)('0' + h->n / 10u % 10u);
			*p++ = (char)('0' + h->n % 10u);
			*p++ = 'X';
			*p = 0;
		}
		UI_PrintPadded(b, 5, (uint8_t)(y + 11u + 8u * i), i ? COLOR_DIM : COLOR_TEXT, COLOR_SURFACE, 19);
	}
}

/* the mini spectrum: UI_SPEC_BARS bars 3 pixels wide, the working frequency's in the middle in the accent */
static void draw_spec(const UiMain_t *v, bool full)
{
	uint8_t y = pane_y(v), base = (uint8_t)(y + SMALL_H - 3u);

	if (!full && v->spec_ver == s_shown.spec_ver)
		return;
	if (full) {
		ST7735S_FillRect(CARD_X, y, CARD_W, SMALL_H, COLOR_SURFACE);
		frame(CARD_X, y, CARD_W, SMALL_H, COLOR_BAR);
	}
	for (unsigned i = 0; i < UI_SPEC_BARS; i++) {
		uint8_t h = v->spec[i] > UI_SPEC_H ? UI_SPEC_H : v->spec[i], x = (uint8_t)(4u + 4u * i);
		ST7735S_FillRect(x, (uint8_t)(base - UI_SPEC_H), 3, (uint8_t)(UI_SPEC_H - h), COLOR_SURFACE);
		if (h)
			ST7735S_FillRect(x, (uint8_t)(base - h), 3, h, i == UI_SPEC_BARS / 2u ? COLOR_ACCENT : COLOR_INFO);
		else                                 /* the noise floor: a dim line, so the pane shows it is working */
			ST7735S_FillRect(x, (uint8_t)(base - 1u), 3, 1, i == UI_SPEC_BARS / 2u ? COLOR_ACCENT : COLOR_BAR);
	}
}

/* ------------------------------------------------------------------------------------------- bottom */
/* What each hints bar says: pairs split by two spaces, the key (to the first space) in the text's colour, what it
 * does dimmer. Arrows are ui/font_ext.h's 0x80-0x83. */
static const char *const HINTS[] = {
	[UI_HINT_VFO]      = "MENU  0-9 Freq  = Varre",      /* Hacked Edition 0.4: no F; = scans, # is the help */
	[UI_HINT_MR]       = "MENU  0-9 N\272  = Varre",
	[UI_HINT_ENTRY]    = "MENU Ok  EXIT Apaga",
	[UI_HINT_SCAN]     = "\200\201 Rumo  0 Pula  = Para",
	[UI_HINT_LOCKED]   = "# Segure p/ destravar",
	[UI_HINT_TX]       = "PTT Solte para parar",
	[UI_HINT_PTT_HELD] = "PTT Solte o bot\343o",
	[UI_HINT_CLOSES]   = "",
};

static void draw_hints(uint8_t hint)
{
	UI_HintBar(hint < sizeof HINTS / sizeof HINTS[0] ? LANG_Pt(HINTS[hint]) : "");
}

/* a message over the hints bar for its 3 s */
static void draw_toast(const char *t, uint16_t c)
{
	unsigned n = length(t);

	if (n > 21u)
		n = 21u;
	ST7735S_FillRect(0, (uint8_t)(HINT_LINE + 1u), LCD_WIDTH, (uint8_t)(LCD_HEIGHT - HINT_LINE - 1u), COLOR_TOAST);
	print_cut(t, n, (uint8_t)((LCD_WIDTH - 6u * n) / 2u), HINT_Y, c == COLOR_DIM ? COLOR_TEXT : c, COLOR_TOAST, 1);
}

static void draw_bottom(const UiMain_t *v, bool full)
{
	const UiMain_t *o = &s_shown;
	bool toast = v->kind == UI_LINE_TOAST, was = o->kind == UI_LINE_TOAST;

	if (full)
		ST7735S_FillRect(0, HINT_LINE, LCD_WIDTH, 1, COLOR_BAR);
	if (toast && (full || !was || differ(v->bottom, o->bottom) || v->bottom_color != o->bottom_color))
		draw_toast(v->bottom, v->bottom_color);
	else if (!toast && (full || was || v->hint != o->hint))
		draw_hints(v->hint);
}

/* the activity line under the cards: what is going on (monitor, DTMF, Morse, a tone scan, VOX, how long it was heard) */
static void draw_activity(const UiMain_t *v, bool full)
{
	const UiMain_t *o = &s_shown;
	const char *a = v->kind == UI_LINE_ACTIVITY ? v->bottom : "", *b = o->kind == UI_LINE_ACTIVITY ? o->bottom : "";

	if (full || differ(a, b) || (a[0] && v->bottom_color != o->bottom_color))
		UI_PrintPadded(a, 3, ACT_Y, v->bottom_color, COLOR_BG, 20);
}

/* ------------------------------------------------------------------------------------------- shortcut box */
/* what each digit held does (Hacked Edition 0.4, app/keymap.h KM_MAIN), shown with its new value in the box: 1-9,
 * then 0 as 10. The digits that open a screen (1 espectro, 3 silenciador, 5 tons, 0 radio FM) have no box. */
static const char *const POPUP_NAMES[11] = {
	"", "", "Pot\352ncia", "", "Escuta dupla", "", "Passo", "VOX", "Reverso", "Monitor", "",
};

static void draw_popup(const UiMain_t *v)
{
	const char *name = LANG_Pt(v->popup < 11u ? POPUP_NAMES[v->popup] : ""), *val = LANG_Pt(v->bottom);
	char k[14], *p = k;                  /* 0.4: the digit held (app/keymap.h KM_MAIN), "Segure 7" */
	unsigned n = length(val);

	for (const char *q = LANG_Pt("Segure"); *q && p < k + 11; )
		*p++ = *q++;
	*p++ = ' ';
	*p++ = (char)('0' + v->popup % 10u);
	*p = 0;
	ST7735S_FillRect(POP_X, POP_Y, POP_W, POP_H, COLOR_FOCUS);
	frame(POP_X, POP_Y, POP_W, POP_H, COLOR_ACCENT);
	UI_PrintString(k, (uint8_t)(POP_X + 5u), (uint8_t)(POP_Y + 5u), COLOR_DIM, COLOR_FOCUS, 1);
	UI_PrintString(name, (uint8_t)(POP_X + 5u), (uint8_t)(POP_Y + 15u), COLOR_TEXT, COLOR_FOCUS, 1);
	if (n <= 8u)
		print_cut(val, n, (uint8_t)(POP_X + (POP_W - 12u * n) / 2u), (uint8_t)(POP_Y + 27u), COLOR_ACCENT, COLOR_FOCUS, 2);
	else
		print_cut(val, 15, (uint8_t)(POP_X + 5u), (uint8_t)(POP_Y + 31u), COLOR_ACCENT, COLOR_FOCUS, 1);
}

/* ------------------------------------------------------------------------------------------- transmitting */
#define TX_BAND_Y 13u
#define TX_FREQ_Y 28u
#define TX_RX_Y   51u
#define TX_CHIP_Y 64u
#define TX_MIC_Y  78u
#define TX_TOT_Y  91u
#define TX_OTHER_Y 104u

static void band(const char *left, const char *right, uint16_t c)
{
	ST7735S_FillRect(0, TX_BAND_Y, LCD_WIDTH, 11, c);
	UI_PrintString(left, 4, (uint8_t)(TX_BAND_Y + 2u), COLOR_BG, c, 1);
	if (right[0])
		UI_PrintString(right, (uint8_t)(124u - 6u * length(right)), (uint8_t)(TX_BAND_Y + 2u), COLOR_BG, c, 1);
}

static void tx_band(const UiMain_t *v)
{
	char t[8];

	put_time(t, v->tx_s);
	band(LANG_Pt(v->bottom[0] ? "TOM 1750 Hz" : "TRANSMITINDO"), t, COLOR_TX);
}

static void draw_mic(const UiMain_t *v)
{
	int lit = v->mic ? v->mic - 1 : 0;

	for (int i = 0; i < UI_MIC_SEGS; i++) {
		uint16_t c = i >= lit ? COLOR_FAINT : i * 6 >= UI_MIC_SEGS * 5 ? COLOR_TX : i * 3 >= UI_MIC_SEGS * 2 ? COLOR_WARN : COLOR_RX;
		ST7735S_FillRect((uint8_t)(28u + 7u * (unsigned)i), TX_MIC_Y, 6, 7, c);
	}
}

/* the time-out: a bar of what is left, then "de 2:00", or the seconds left in red at the end; "desligado" */
static void draw_tot(const UiMain_t *v)
{
	char t[10], *p = t;
	unsigned w = 52u, left;

	ST7735S_FillRect(28, (uint8_t)(TX_TOT_Y - 1u), 100, 9, COLOR_BG);
	if (!v->tot_s) {
		UI_PrintString(LANG_Pt("desligado"), 28, TX_TOT_Y, COLOR_DIM, COLOR_BG, 1);
		return;
	}
	left = v->tx_s >= v->tot_s ? 0u : (unsigned)(v->tot_s - v->tx_s) * w / v->tot_s;
	ST7735S_FillRect(28, (uint8_t)(TX_TOT_Y + 1u), (uint8_t)w, 5, COLOR_FAINT);
	if (left)
		ST7735S_FillRect(28, (uint8_t)(TX_TOT_Y + 1u), (uint8_t)left, 5, v->tot_left ? COLOR_TX : COLOR_WARN);
	if (v->tot_left) {
		if (v->tot_left >= 10u)
			*p++ = (char)('0' + v->tot_left / 10u % 10u);
		*p++ = (char)('0' + v->tot_left % 10u);
		*p++ = 's';
		*p = 0;
		UI_PrintString(t, 84, TX_TOT_Y, COLOR_TX, COLOR_BG, 1);
	} else {
		const char *de = LANG_Pt("de");  /* 0.5: "of 2:00" in English */
		*p++ = de[0];
		*p++ = de[1];
		*p++ = ' ';
		put_time(p, v->tot_s);
		UI_PrintString(t, 84, TX_TOT_Y, COLOR_DIM, COLOR_BG, 1);
	}
}

static void draw_tx(const UiMain_t *v, bool full)
{
	const UiMain_t *o = &s_shown;
	const UiSide_t *s = &v->side[v->active];

	if (full || v->tx_s != o->tx_s || differ(v->bottom, o->bottom))
		tx_band(v);
	if (full || v->txf != o->txf) {
		char big[10], small[4];
		uint8_t x;
		freq_parts(v->txf, big, small);
		ST7735S_FillRect(0, TX_FREQ_Y, LCD_WIDTH, 20, COLOR_BG);
		x = UI_Digits(&gFont4_20, big, 5, TX_FREQ_Y, COLOR_TX, COLOR_BG);
		UI_Digits(&gFont4_10, small, (uint8_t)(x + 2u), (uint8_t)(TX_FREQ_Y + 10u), COLOR_TX, COLOR_BG);
	}
	if (full || s->freq != o->side[o->active].freq) {
		char big[10], small[4];
		uint8_t x;
		freq_parts(s->freq, big, small);
		ST7735S_FillRect(0, TX_RX_Y, LCD_WIDTH, 10, COLOR_BG);
		UI_PrintString("RX", 5, (uint8_t)(TX_RX_Y + 1u), COLOR_DIM, COLOR_BG, 1);
		x = UI_Digits(&gFont4_10, big, 20, TX_RX_Y, COLOR_DIM, COLOR_BG);
		UI_Digits(&gFont4_10, small, (uint8_t)(x + 1u), TX_RX_Y, COLOR_FAINT, COLOR_BG);
	}
	if (full) {
		/* the chips on the screen's background: a card's rows drawn on a band of SURFACE */
		ST7735S_FillRect(0, (uint8_t)(TX_CHIP_Y - 1u), LCD_WIDTH, 11, COLOR_SURFACE);
		draw_chips(s, TX_CHIP_Y, true, COLOR_TX);
		UI_PrintString("Mic", 4, TX_MIC_Y, COLOR_DIM, COLOR_BG, 1);
		UI_PrintString("TOT", 4, TX_TOT_Y, COLOR_DIM, COLOR_BG, 1);
	}
	if (full || v->mic != o->mic)
		draw_mic(v);
	if (full || v->tx_s != o->tx_s || v->tot_s != o->tot_s || v->tot_left != o->tot_left)
		draw_tot(v);
	if (full && !v->single) {
		uint8_t n = (uint8_t)(v->active ^ 1u);
		char big[10], small[4];
		uint8_t x;
		freq_parts(v->side[n].freq, big, small);
		UI_PrintString(v->other_slot == 2u ? "C" : n ? "B" : "A", 4, (uint8_t)(TX_OTHER_Y + 1u), COLOR_DIM, COLOR_BG, 1);
		x = UI_Digits(&gFont4_10, big, 14, TX_OTHER_Y, COLOR_DIM, COLOR_BG);
		UI_Digits(&gFont4_10, small, (uint8_t)(x + 1u), TX_OTHER_Y, COLOR_FAINT, COLOR_BG);
		const char *ps = LANG_Pt("pausado");
		UI_PrintString(ps, (uint8_t)(124u - 6u * length(ps)), (uint8_t)(TX_OTHER_Y + 1u), COLOR_FAINT, COLOR_BG, 1);
	}
}

/* ------------------------------------------------------------------------------------------- refused */
/* why PTT did not transmit, spelled out: the short text radio/txlock.c and app.c give, and what it means */
typedef struct {
	const char *code, *text;
} Why_t;

static const Why_t WHY[] = {
	{ "SEM TX: FORA DA FAIXA", "\001 MHz est\341 fora das faixas de radioamador da regi\343o escolhida (SISTEMA, REGI\303O)." },
	{ "SEM TX NESTA FREQ",     "\001 MHz est\341 fora das faixas em que este r\341dio transmite." },
	{ "SEM TX: TRAVADO",       "A transmiss\343o est\341 travada no menu (TX LOCK). S\363 recep\347\343o." },
	{ "CANAL SO RECEPCAO",     "Este canal foi gravado como s\363 recep\347\343o." },
	{ "SEM TX EM AM/USB",      "Em AM e USB o r\341dio s\363 recebe. Mude a modula\347\343o para FM." },
	{ "SEM TX: SEM CALIB",     "O r\341dio est\341 sem a calibra\347\343o de f\341brica: sem ela a pot\352ncia sairia errada." },
	{ "SEM TX: CALIBRACAO 0",  "A calibra\347\343o de pot\352ncia desta frequ\352ncia est\341 zerada." },
	{ "SEM TX NO RADIO FM",    "No r\341dio FM o aparelho s\363 escuta. Saia dele para transmitir." },
	{ "SEM TX DE VOZ EM CW",   "No modo CW a voz n\343o vai ao ar. Transmita pela chave de CW." },
	{ "SEM TX NESTA VERSAO",   "Esta vers\343o do firmware \351 s\363 de recep\347\343o." },
	{ "SEM TX: ATUALIZANDO",   "H\341 uma atualiza\347\343o em andamento. Espere ela terminar." },
	{ "SEM TX: OCUPADO",       "O canal est\341 ocupado e o bloqueio de canal ocupado (BCL) est\341 ligado." },
	{ "SEM TX: BATERIA FRACA", "Bateria abaixo de 5%. Carregue o r\341dio para transmitir." },
	{ "TX TIME OUT",           "Acabou o tempo m\341ximo de transmiss\343o (TOT). Solte o PTT e fale de novo." },
};

/* "450,000" */
static char *put_mhz(char *p, uint32_t f)
{
	uint32_t mhz = f / 100000u, khz = f % 100000u / 100u;
	char t[6], *q = t + sizeof t;

	*--q = 0;
	do {
		*--q = (char)('0' + mhz % 10u);
		mhz /= 10u;
	} while (mhz);
	while (*q)
		*p++ = *q++;
	*p++ = ',';
	*p++ = (char)('0' + khz / 100u);
	*p++ = (char)('0' + khz / 10u % 10u);
	*p++ = (char)('0' + khz % 10u);
	return p;
}

static void reason(const UiMain_t *v, char *out, unsigned max)
{
	const char *t = v->bottom;
	char *p = out;

	for (unsigned i = 0; i < sizeof WHY / sizeof WHY[0]; i++)
		if (!differ(WHY[i].code, v->bottom)) {
			t = LANG_Pt(WHY[i].text);   /* 0.5: in the language chosen */
			break;
		}
	for (; *t && p < out + max - 12u; t++) {
		if (*t == '\001')
			p = put_mhz(p, v->txf);
		else
			*p++ = *t;
	}
	*p = 0;
}

/* the text in lines of 21 characters, broken at spaces */
static void draw_wrapped(const char *t, uint8_t y, uint8_t lines)
{
	while (*t && lines--) {
		unsigned n = length(t), cut = n;
		if (n > 21u) {
			cut = 21u;
			while (cut && t[cut] != ' ')
				cut--;
			if (!cut)
				cut = 21u;
		}
		print_cut(t, cut, 1, y, COLOR_TEXT, COLOR_BG, 1);
		t += cut;
		while (*t == ' ')
			t++;
		y = (uint8_t)(y + 10u);
	}
}

static void draw_refused(const UiMain_t *v, bool full)
{
	char b[128];

	if (!full && !differ(v->bottom, s_shown.bottom) && v->txf == s_shown.txf)
		return;
	if (!full)
		ST7735S_FillRect(0, BAR_H, LCD_WIDTH, (uint8_t)(HINT_LINE - BAR_H), COLOR_BG);
	band(LANG_Pt("N\303O TRANSMITE"), "", COLOR_TX);
	reason(v, b, sizeof b);
	draw_wrapped(b, 30, 7);
	UI_PrintString(LANG_Pt(v->bottom), 1, 106, COLOR_DIM, COLOR_BG, 1);
}

/* ------------------------------------------------------------------------------------------- whole screen */
static uint8_t showing(const UiMain_t *v)
{
	if (v->kind == UI_LINE_REFUSED)
		return SHOW_REFUSED;
	return v->side[v->active].state == UI_STATE_TX ? SHOW_TX : SHOW_CARDS;
}

void UI_MainDraw(const UiMain_t *v, bool full)
{
	uint8_t show = showing(v);
	bool popup = show == SHOW_CARDS && v->kind == UI_LINE_POPUP && v->popup;
	bool popped = showing(&s_shown) == SHOW_CARDS && s_shown.kind == UI_LINE_POPUP && s_shown.popup;
	bool content = full;

	if (show != showing(&s_shown) || v->single != s_shown.single || v->active != s_shown.active || popup != popped
	    || pane_of(v) != pane_of(&s_shown) || v->lowpow != s_shown.lowpow)
		content = true;
	if (full)
		ST7735S_FillRect(0, 0, LCD_WIDTH, LCD_HEIGHT, COLOR_BG);
	else if (content)
		ST7735S_FillRect(0, BAR_H, LCD_WIDTH, (uint8_t)(HINT_LINE - BAR_H), COLOR_BG);
	draw_status(v, full);
	s_touched = false;
	switch (show) {
	case SHOW_TX:
		draw_tx(v, content);
		break;
	case SHOW_REFUSED:
		draw_refused(v, content);
		break;
	default:
		draw_big_card(v, v->active, content);
		switch (pane_of(v)) {
		case PANE_HITS: draw_hits(v, content); break;
		case PANE_SPEC: draw_spec(v, content); break;
		default:
			if (!v->single)
				draw_small_card(v, (uint8_t)(v->active ^ 1u), content);
			break;
		}
		if (content && v->lowpow) {      /* 0.5: the low power screen's amber frame */
			ST7735S_FillRect(0, BAR_H, LCD_WIDTH, 1, COLOR_WARN);
			ST7735S_FillRect(0, BAR_H, 1, (uint8_t)(HINT_LINE - BAR_H), COLOR_WARN);
			ST7735S_FillRect((uint8_t)(LCD_WIDTH - 1u), BAR_H, 1, (uint8_t)(HINT_LINE - BAR_H), COLOR_WARN);
		}
		draw_activity(v, content);
		if (popup && (content || s_touched || differ(v->bottom, s_shown.bottom) || v->popup != s_shown.popup))
			draw_popup(v);
		break;
	}
	draw_bottom(v, full);
	if (full || v->lowpow != s_shown.lowpow)
		ST7735S_FillRect(0, HINT_LINE, LCD_WIDTH, 1, v->lowpow ? COLOR_WARN : COLOR_BAR);
	s_shown = *v;
}
