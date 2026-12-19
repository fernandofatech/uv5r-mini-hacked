/* Open-UV5R-Mini: the menu screen. See ui/screen_menu.h. */
#include "ui/screen_menu.h"
#include "driver/st7735s.h"
#include "ui/helper.h"
#include "ui/lang.h"
#include "ui/theme.h"
#include "ui/status.h"

/* Where the parts of the panel are. ui/screen_menu.h has the layout itself.
 * The screen is not cleared before it is drawn, so between them these parts have to cover every row of the panel.
 * tests/ui_preview.c checks that. */
#define MENU_ROW_Y(r)  (15 + 12 * (r))     /* the y of row r's text */
#define MENU_ROW_H     11                  /* a row's background: 2 rows above its text and 1 below */
#define MENU_GAP_Y(r)  (MENU_ROW_Y(r) + 9) /* the 1-pixel gap under row r: 24, 36, ... */
#define MENU_RULE_Y    98                  /* the line under the list */
#define MENU_VALUE_Y   99                  /* the value, with the note's line under it */
#define MENU_VALUE_H   19                  /* down to the hints bar (Hacked Edition 0.3, UI_HINT_LINE) */

/* Hacked Edition 0.3: the hints bar under the value, browsing and changing a value */
static const char HINT_MOVE[] = "\200\201  MENU Abre  EXIT Sai";
static const char HINT_EDIT[] = "\200\201 Muda  MENU Grava";
static const char HINT_DIGITS[] = "0-9  \200\201  MENU  EXIT Volta";   /* 0.4: a page whose rows a digit picks */

static unsigned text_len(const char *s)
{
	unsigned n = 0;
	while (s && s[n])
		n++;
	return n;
}

/* A 32-bit hash of a text, to tell whether what the app asks for is still what was drawn. hash_add goes on from a hash
 * already begun, which is how two texts are made into one hash.
 * The texts are not kept: .bss is full (the RAM region is 0x14000..0x22000), and the app's own buffer (draw_menu's
 * char b[14]) is overwritten by the next call anyway (2026-12-05). */
static uint32_t hash_add(uint32_t h, const char *s)
{
	for (; s && *s; s++)
		h = h * 31u + (uint8_t)*s;
	return h;
}

static uint32_t hash(const char *s) { return hash_add(0u, s); }

/* What was drawn last time. The rows of a page are the section's items starting at top, so the list is drawn again when
 * top moves or the highlight moves. The corner and the value line are drawn again when their text or colour changes. */
static struct {
	bool     ok;                           /* something has been drawn, so there is something to compare with */
	uint32_t value, corner;                /* hash of the value line (the value and its note), hash of the corner */
	uint8_t  top, sel, flags;
	int8_t   cursor;
} s_menu_drawn;
enum { F_WARN = 1, F_EDIT = 2, F_CORNER_WARN = 4 };   /* m->warn, m->edit, m->corner_warn */
#define F_VALUE (F_WARN | F_EDIT)         /* the flags that decide the colour of the value line */

uint8_t UI_MenuTop(uint8_t sel)
{
	return sel < UI_MENU_ROWS ? 0 : (uint8_t)(sel - UI_MENU_ROWS + 1);
}

void UI_MenuDraw(const UiMenu_t *m, bool full)
{
	const char *title = m->title ? LANG_Pt(m->title) : "MENU", *value = m->value ? m->value : "",
	           *note = m->note ? LANG_Pt(m->note) : "";
	uint8_t flags = (uint8_t)((m->warn ? F_WARN : 0u) | (m->edit ? F_EDIT : 0u) | (m->corner_warn ? F_CORNER_WARN : 0u));
	/* The value line is one part of the panel: the value, and the note under it, so both are hashed together. On the
	 * APPS page every row's value is the word OPEN and the note is that app's version, so the selection can move while
	 * the value stays the same (2026-12-05). */
	uint32_t vhash = hash_add(hash(value), note), chash = hash(m->corner);
	bool all, value_again, corner_again;
	char n[4];

	all = full || !s_menu_drawn.ok;        /* nothing has been drawn yet: draw everything */
	value_again = all || vhash != s_menu_drawn.value || (flags & F_VALUE) != (s_menu_drawn.flags & F_VALUE)
	              || m->cursor != s_menu_drawn.cursor;
	corner_again = all || chash != s_menu_drawn.corner
	               || (flags & F_CORNER_WARN) != (s_menu_drawn.flags & F_CORNER_WARN);

	if (all) {
		/* The screen is not cleared first: the bar, the seven rows with their gaps, the rule and the value area between
		 * them cover every row of the panel (0-10 the bar, 11-12 under it, 13-95 the rows and their gaps, 96-97 above
		 * the rule, 99-117 the value, 118-127 the hints), so a new page is drawn over the old one. Clearing first made the screen flicker
		 * (2026-12-05). */
		UI_TitleBar(title, 0);
		ST7735S_FillRect(0, (uint8_t)UI_BAR_H, 128, 2, COLOR_BG);            /* under the bar */
		for (int r = 0; r < UI_MENU_ROWS - 1; r++)              /* the gap under each row except the last */
			ST7735S_FillRect(0, (uint8_t)MENU_GAP_Y(r), 128, 1, COLOR_BG);
		ST7735S_FillRect(0, (uint8_t)(MENU_RULE_Y - 2), 128, 2, COLOR_BG);   /* above the rule */
		ST7735S_FillRect(0, (uint8_t)MENU_RULE_Y, 128, 1, COLOR_DIM);
	}
	if (corner_again)
		UI_TitleRight(m->corner, m->corner_warn ? COLOR_WARN : COLOR_DIM);

	if (all || m->top != s_menu_drawn.top || m->sel != s_menu_drawn.sel) {
		for (int r = 0; r < UI_MENU_ROWS; r++) {
			uint8_t y = (uint8_t)MENU_ROW_Y(r);
			bool sel = m->top + r == m->sel;
			uint16_t bg = sel ? COLOR_ACCENT : COLOR_BG, fg = sel ? COLOR_BG : COLOR_TEXT;   /* 0.3: dark on the accent */

			if (!all && m->top == s_menu_drawn.top && !sel && s_menu_drawn.top + r != s_menu_drawn.sel)
				continue;                  /* not a row that changed: neither the one selected now nor the one before */
			ST7735S_FillRect(0, (uint8_t)(y - 2), 128, MENU_ROW_H, bg);
			if (m->top + r >= m->count)
				continue;                  /* past the last item: only its background, so the rows of a longer page before it are cleared */
			if (m->num[r] >= UI_MENU_DIGIT(0) && m->num[r] <= UI_MENU_DIGIT(9)) {   /* 0.4: the digit that picks it */
				n[0] = (char)('0' + m->num[r] - UI_MENU_DIGIT(0));
				n[1] = 0;
				UI_PrintString(n, 9, y, sel ? fg : m->hidden[r] ? COLOR_WARN : COLOR_ACCENT, bg, 1);
			} else if (m->num[r])
				UI_PrintString(UI_FormatDec(n, m->num[r], 2), 3, y,
				               sel ? fg : m->hidden[r] ? COLOR_WARN : COLOR_DIM, bg, 1);
			UI_PrintString(m->name[r] ? LANG_Pt(m->name[r]) : "", m->num[r] ? 22 : 6, y, fg, bg, 1);   /* no number: from the left */
			if (m->right[r])
				UI_PrintString(m->right[r], (uint8_t)(125 - 6 * text_len(m->right[r])), y,
				               sel ? fg : COLOR_DIM, bg, 1);
		}
	}

	/* The value of the selected row, large if it fits, and the note under it */
	if (value_again) {
		unsigned len = text_len(value);
		uint16_t fg = m->warn ? COLOR_TX : m->edit ? COLOR_RX : COLOR_WARN;
		uint8_t up = *note ? 5 : 0;

		ST7735S_FillRect(0, (uint8_t)MENU_VALUE_Y, 128, MENU_VALUE_H, COLOR_BG);   /* everything below the rule */
		/* Hacked Edition 0.3: the value in 99-117 (large when it fits and there is no note), the hints bar under it */
		if (len <= 10 && !up) {
			uint8_t x = (uint8_t)((128 - 12 * len) / 2);
			UI_PrintString(value, x, 100, fg, COLOR_BG, 2);
			if (m->cursor >= 0)
				ST7735S_FillRect((uint8_t)(x + 12 * m->cursor), 115, 10, 2, COLOR_TEXT);
		} else {
			uint8_t x = (uint8_t)(len < 21 ? (128 - 6 * len) / 2 : 0);
			UI_PrintString(value, x, (uint8_t)(up ? 100 : 105), fg, COLOR_BG, 1);
			if (m->cursor >= 0)
				ST7735S_FillRect((uint8_t)(x + 6 * m->cursor), (uint8_t)(up ? 108 : 113), 5, 1, COLOR_TEXT);
		}
		if (up) {
			len = text_len(note);
			UI_PrintString(note, (uint8_t)(len < 21 ? (128 - 6 * len) / 2 : 0), 109, COLOR_DIM, COLOR_BG, 1);
		}
		UI_HintBar(LANG_Pt(m->edit ? HINT_EDIT : m->count && m->num[0] >= UI_MENU_DIGIT(0) ? HINT_DIGITS : HINT_MOVE));
	}

	s_menu_drawn.ok = true;
	s_menu_drawn.value = vhash;
	s_menu_drawn.corner = chash;
	s_menu_drawn.top = m->top;
	s_menu_drawn.sel = m->sel;
	s_menu_drawn.flags = flags;
	s_menu_drawn.cursor = m->cursor;
}
