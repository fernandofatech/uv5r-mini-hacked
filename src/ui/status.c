/* Open-UV5R-Mini: the shared top bar. See ui/status.h. */
#include "ui/status.h"
#include "driver/st7735s.h"
#include "ui/helper.h"
#include "ui/icons.h"
#include "ui/lang.h"
#include "ui/theme.h"

UiStatus_t gUiStatus = { .battery = -1 };

static UiStatus_t s_drawn;
static bool       s_bar;                 /* a UI_TitleBar bar is on screen */
static uint8_t    s_title_end;           /* x after the title */
static char       s_title[15], s_right[16];   /* the screen's own, for after a call */
static uint16_t   s_right_color;

static unsigned text_len(const char *s)
{
	unsigned n = 0;
	while (s && s[n])
		n++;
	return n;
}

static int differ(const char *a, const char *b)
{
	while (*a && *a == *b)
		a++, b++;
	return *a != *b;
}

static void keep(char *d, const char *s, unsigned n)
{
	unsigned i = 0;

	for (; s && i + 1u < n && s[i]; i++)
		d[i] = s[i];
	d[i] = 0;
}

void UI_DrawFKey(uint8_t what)
{
	if (what != UI_F_KEY) {
		ST7735S_FillRect(1, 1, 9, 9, COLOR_BAR);
		if (what == UI_F_NEWS)
			UI_DrawIcon(&ICON_STATUS_NEWS, 1, 1, COLOR_WARN, COLOR_BAR);
		else if (what)
			UI_DrawIcon(&ICON_STATUS_BT, 3, 1, what == UI_F_BT ? COLOR_INFO : COLOR_DIM, COLOR_BAR);
		return;
	}
	ST7735S_FillRect(1, 1, 9, 9, COLOR_WARN);   /* "F" in a yellow tag, corners off */
	UI_PrintString("F", 3, 2, COLOR_BG, COLOR_WARN, 1);
	ST7735S_FillRect(1, 1, 1, 1, COLOR_BAR);
	ST7735S_FillRect(9, 1, 1, 1, COLOR_BAR);
	ST7735S_FillRect(1, 9, 1, 1, COLOR_BAR);
	ST7735S_FillRect(9, 9, 1, 1, COLOR_BAR);
}

static bool pct_text(const char *t)      /* "84%": digits and a percent sign */
{
	unsigned n = text_len(t);

	if (n < 2u || n > 4u || t[n - 1u] != '%')
		return false;
	for (unsigned i = 0; i + 1u < n; i++)
		if (t[i] < '0' || t[i] > '9')
			return false;
	return true;
}

void UI_DrawBattery(const UiStatus_t *v)
{
	const uint8_t x = 109;
	uint16_t c = v->battery_low ? COLOR_TX : COLOR_RX;
	bool charging = v->battery >= UI_CHARGING;
	int bars = charging ? v->battery - UI_CHARGING : v->battery;

	ST7735S_FillRect(101, 1, (uint8_t)(LCD_WIDTH - 101), 9, COLOR_BAR);   /* the text is wider than the icon */
	if (v->timer) {                         /* "12:34": the colon is 3 wide, so five characters fit */
		const char *s = v->battery_text;
		char c[2] = { 0, 0 };
		uint8_t w = 0, p;
		for (const char *q = s; *q; q++)
			w = (uint8_t)(w + (*q == ':' ? 3 : 6));
		p = (uint8_t)(LCD_WIDTH - w);
		for (; *s; s++) {
			if (*s == ':') {
				ST7735S_FillRect(p, 4, 2, 1, v->timer);
				ST7735S_FillRect(p, 7, 2, 1, v->timer);
				p = (uint8_t)(p + 3);
				continue;
			}
			c[0] = *s;
			UI_PrintString(c, p, 2, v->timer, COLOR_BAR, 1);
			p = (uint8_t)(p + 6);
		}
		return;
	}
	if (v->battery_hide)
		return;
	if (pct_text(v->battery_text)) {        /* Hacked Edition 0.3.1: the percentage in an outline, as on the main screen */
		const char *t = v->battery_text;
		unsigned n = text_len(t), pct = 0;
		uint16_t pc;

		for (unsigned i = 0; i + 1u < n; i++)
			pct = pct * 10u + (unsigned)(t[i] - '0');
		pc = charging || pct >= 80u ? COLOR_RX : pct > 30u ? COLOR_WARN : COLOR_TX;
		if (pct >= 100u)
			n--;                                /* "100", the sign left out, as the main screen */
		ST7735S_FillRect(101, 1, 24, 1, pc);
		ST7735S_FillRect(101, 9, 24, 1, pc);
		ST7735S_FillRect(101, 1, 1, 9, pc);
		ST7735S_FillRect(124, 1, 1, 9, pc);
		ST7735S_FillRect(125, 3, 2, 5, pc);
		for (unsigned i = 0; i < n; i++) {
			char c[2] = { t[i], 0 };
			UI_PrintString(c, (uint8_t)(102u + (22u - (6u * n - 1u)) / 2u + 6u * i), 2, pc, COLOR_BAR, 1);
		}
		return;
	}
	if (v->battery_text[0]) {               /* volts, right-aligned */
		UI_PrintString(v->battery_text, (uint8_t)(LCD_WIDTH - 1 - 6 * text_len(v->battery_text)), 2,
		               v->battery_low ? COLOR_TX : charging ? COLOR_RX : COLOR_TEXT, COLOR_BAR, 1);
		return;
	}
	UI_DrawIcon(charging ? &ICON_STATUS_CHARGE : &ICON_STATUS_BATTERY, x, 1, v->battery_low ? COLOR_TX : charging ? COLOR_RX : COLOR_DIM, COLOR_BAR);
	if (charging)                           /* a bolt in the frame */
		return;
	for (int i = 0; i < 4; i++)       /* four cells of 2 x 5 inside the frame */
		ST7735S_FillRect((uint8_t)(x + 2 + 3 * i), 3, 2, 5, i < bars ? c : COLOR_BAR);
}

/* the whole bar for a call; full = not only the bars */
static void draw_call(const UiStatus_t *v, bool full)
{
	uint16_t c = v->call_tx ? COLOR_TX : COLOR_RX, faint = v->call_tx ? RGB565(160, 20, 20) : RGB565(0, 140, 50);

	if (full) {
		ST7735S_FillRect(0, 0, LCD_WIDTH, UI_BAR_H, c);
		UI_PrintString(v->call, 3, 2, COLOR_BG, c, 1);
	}
	for (int i = 0; i < UI_CALL_BARS; i++) {
		uint8_t h = (uint8_t)(3 + i);
		ST7735S_FillRect((uint8_t)(105 + 3 * i), (uint8_t)(10 - h), 2, h, i < v->call_bars ? COLOR_BG : faint);
	}
}

void UI_TitleRight(const char *right, uint16_t color)
{
	unsigned n = text_len(right = LANG_Pt(right)), room;   /* Hacked Edition 0.3.1: in Portuguese, as the title */
	char b[16];

	if (right != s_right)
		keep(s_right, right, sizeof s_right);
	s_right_color = color;
	if (gUiStatus.call[0])
		return;
	ST7735S_FillRect(s_title_end, 0, (uint8_t)(UI_BAR_RIGHT_END + 2u - s_title_end), UI_BAR_H, COLOR_BAR);
	/* Hacked Edition: one character's gap after the title. A text that does not fit whole is left out, except
	 * "16/71", which becomes "16"; cut short it ran into the title ("VARREDURA16/71", "TECLASPRINCIPA", seen on the
	 * radio 2026-12-19). */
	room = s_title_end + 6u < UI_BAR_RIGHT_END ? (UI_BAR_RIGHT_END - s_title_end - 6u) / 6u : 0u;
	if (n > room) {
		unsigned k = 0;
		while (k < n && right[k] != '/')
			k++;
		n = k < n ? k : 0u;
	}
	if (!n || n > room)
		return;
	if (n > sizeof b - 1u)
		n = sizeof b - 1u;
	for (unsigned i = 0; i < n; i++)
		b[i] = right[i];
	b[n] = 0;
	UI_PrintString(b, (uint8_t)(UI_BAR_RIGHT_END - 6u * n), 2, color, COLOR_BAR, 1);
}

void UI_TitleBar(const char *title, const char *right)
{
	unsigned n;

	title = LANG_Pt(title);              /* Hacked Edition: the title in Portuguese (ui/lang.h) */
	right = LANG_Pt(right);              /* 0.3.1: and the text at its right ("RX ONLY" of the apps) */
	n = text_len(title);

	if (n > 14u)
		n = 14u;
	if (title != s_title)
		keep(s_title, title, sizeof s_title);
	if (right != s_right) {
		keep(s_right, right, sizeof s_right);
		s_right_color = COLOR_DIM;
	}
	s_bar = true;
	if (gUiStatus.call[0]) {
		s_drawn = gUiStatus;
		s_title_end = (uint8_t)(12u + 6u * n);
		draw_call(&s_drawn, true);
		return;
	}
	ST7735S_FillRect(0, 0, LCD_WIDTH, UI_BAR_H, COLOR_BAR);
	UI_PrintString(s_title, 12, 2, COLOR_TEXT, COLOR_BAR, 1);
	s_title_end = (uint8_t)(12u + 6u * n);
	if (s_title_end > UI_BAR_RIGHT_END)
		s_title_end = UI_BAR_RIGHT_END;
	if (s_right[0])
		UI_TitleRight(s_right, s_right_color);
	s_drawn = gUiStatus;
	UI_DrawFKey(s_drawn.fkey);
	UI_DrawBattery(&s_drawn);
	if (s_drawn.locked)                 /* where the main screen has it (ui/screen_main.c) */
		UI_DrawIcon(&ICON_STATUS_LOCK, 92, 1, COLOR_WARN, COLOR_BAR);
}

void UI_StatusRefresh(void)
{
	const UiStatus_t *v = &gUiStatus;

	if (!s_bar)
		return;
	if (v->call[0]) {
		bool full = differ(v->call, s_drawn.call) || v->call_tx != s_drawn.call_tx;
		if (full || v->call_bars != s_drawn.call_bars)
			draw_call(v, full);
		s_drawn = *v;
		return;
	}
	if (s_drawn.call[0]) {                  /* over: the screen's own bar again */
		UI_TitleBar(s_title, s_right);
		return;
	}
	if (v->fkey != s_drawn.fkey)
		UI_DrawFKey(v->fkey);
	if (v->battery != s_drawn.battery || v->battery_low != s_drawn.battery_low
	    || v->battery_hide != s_drawn.battery_hide || v->timer != s_drawn.timer || differ(v->battery_text, s_drawn.battery_text))
		UI_DrawBattery(v);
	if (v->locked != s_drawn.locked) {
		if (!v->locked) {                   /* the padlock may sit over the right text: the whole bar again */
			UI_TitleBar(s_title, s_right);
			return;
		}
		UI_DrawIcon(&ICON_STATUS_LOCK, 92, 1, COLOR_WARN, COLOR_BAR);
	}
	s_drawn = *v;
}

void UI_StatusHide(void)
{
	s_bar = false;
}

/* Hacked Edition 0.3: the hints bar (ui/status.h) */
void UI_HintBar(const char *t)
{
	char c[2] = { 0, 0 };
	uint8_t x = 1;
	bool key = true;

	ST7735S_FillRect(0, UI_HINT_LINE, LCD_WIDTH, 1, COLOR_BAR);
	ST7735S_FillRect(0, (uint8_t)(UI_HINT_LINE + 1u), LCD_WIDTH, (uint8_t)(LCD_HEIGHT - UI_HINT_LINE - 1u), COLOR_BG);
	for (; t && *t && x + 6u <= LCD_WIDTH; t++) {
		if (*t == ' ') {
			bool pair = t[1] == ' ';     /* two spaces: the next pair, its key first */
			key = pair;
			x = (uint8_t)(x + (pair ? 3u : 6u));
			if (pair)
				t++;
			continue;
		}
		c[0] = *t;
		x = UI_PrintString(c, x, (uint8_t)(UI_HINT_LINE + 2u), key ? COLOR_TEXT : COLOR_DIM, COLOR_BG, 1);
	}
}
