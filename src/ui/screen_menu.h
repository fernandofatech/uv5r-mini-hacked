/* Open-UV5R-Mini: the menu screen, laid out like the UV-K5 open firmware's menu.
 *
 *   y 0-10    title bar: the page ("AJUSTES A", "MAIS", "CANAIS", ...) and, at the right, the path of the selected
 *             row as typed after MENU ("0821"; Hacked Edition 0.4), or an app's own text
 *   y 13-96   UI_MENU_ROWS rows: item number, name, and small text at the right (a section's number range); the
 *             selected row highlighted (dark text on the accent); hidden items' numbers in yellow
 *   y 98      rule
 *   y 99-117  the selected item's value, large if it fits (green while it is being changed), with a cursor under one
 *             character while a name is edited
 *   y 118-127 Hacked Edition 0.3: the hints bar (ui/status.h): the keys that work now
 *
 * The app fills a UiMenu_t and calls UI_MenuDraw; nothing here reads the radio, so the screen can be drawn on the
 * PC (tests/ui_preview.py). */
#ifndef UI_SCREEN_MENU_H
#define UI_SCREEN_MENU_H

#include <stdbool.h>
#include <stdint.h>

#define UI_MENU_ROWS 7
/* Hacked Edition 0.4: a row's number as one digit (0-9), the key that picks it (app/keymap.h); num[] below 200 is drawn
 * as before, two digits */
#define UI_MENU_DIGIT(d) (200u + (d))

typedef struct {
	const char *title;                 /* "MENU", or the section's name */
	char        corner[8];             /* top right: "05/43", or the number being typed ("1_") */
	bool        corner_warn;           /* corner in yellow (a hidden item, or typing) */
	uint8_t     count;                 /* rows in the list */
	uint8_t     sel;                   /* selected row, 0-based */
	uint8_t     top;                   /* first row on screen */
	bool        edit;                  /* the value is being changed */
	const char *name[UI_MENU_ROWS];    /* rows top .. top + UI_MENU_ROWS - 1 */
	uint8_t     num[UI_MENU_ROWS];     /* the item number at the left; 0 = none; UI_MENU_DIGIT(d) one digit */
	bool        hidden[UI_MENU_ROWS];  /* a hidden item: number in yellow */
	const char *right[UI_MENU_ROWS];   /* small text at the right, or 0 */
	const char *value;                 /* the selected row's value */
	const char *note;                  /* small text under it, or 0 */
	bool        warn;                  /* the value in red */
	int8_t      cursor;                /* the value's character with a cursor under it; -1 = none */
} UiMenu_t;

/* The first row to show so that sel is on screen. */
uint8_t UI_MenuTop(uint8_t sel);
/* Draw the menu. The panel is painted over rather than cleared, and only the parts that differ from the last call are
 * drawn. With full = false what is compared is the selected row, the value and its note, the corner, and their colours.
 * Draw it whole (full = true) when the title, the row texts or the number of rows change, and after another screen has
 * drawn over the panel. */
void    UI_MenuDraw(const UiMenu_t *m, bool full);

#endif
