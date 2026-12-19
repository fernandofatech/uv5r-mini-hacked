/* Open-UV5R-Mini: the screen's colors, in one place so every screen looks the same (RGB565).
 *
 * The system image draws with the COLOR_* macros, which read gTheme (ui/theme.c): an app changes them at run time
 * through SYS_FEATURE_THEME, and the record is kept in the external flash. A module is linked on its own and cannot
 * reach gTheme, so it is built without THEME_DYNAMIC (the Makefile passes it to the system's units only) and its
 * COLOR_* are the defaults below: an app keeps the colors it was written with.
 */
#ifndef UI_THEME_H
#define UI_THEME_H

#include <stdbool.h>
#include <stdint.h>
#include "driver/st7735s.h"

/* What every screen starts with, and what a module's COLOR_* are: the Escuro preset (THEME_PRESET_DARK). Hacked
 * Edition 0.3: a near-black screen, cards a shade lighter, off-white text, one bright blue for what is selected (with
 * the background's colour as the text on it), and colours only where they mean something (receive, transmit,
 * warning). The values are our own. */
#define THEME_DEFAULT_BG      RGB565(6, 7, 10)         /* screen background */
#define THEME_DEFAULT_BAR     RGB565(44, 50, 58)       /* lines: the status bar's rule, card borders not in use */
#define THEME_DEFAULT_TEXT    RGB565(240, 243, 246)    /* main text, the big digits */
#define THEME_DEFAULT_DIM     RGB565(152, 162, 174)    /* secondary text, labels, the side not in use */
#define THEME_DEFAULT_FAINT   RGB565(40, 46, 54)       /* unlit meter segments, the small "00" of a frequency */
#define THEME_DEFAULT_ACCENT  RGB565(80, 164, 255)     /* side A, the active card, selections */
#define THEME_DEFAULT_INFO    RGB565(140, 196, 255)    /* chips: modulation, tones, shift */
#define THEME_DEFAULT_RX      RGB565(120, 226, 140)    /* receiving, the S-meter */
#define THEME_DEFAULT_TX      RGB565(232, 74, 80)      /* transmitting, errors */
#define THEME_DEFAULT_WARN    RGB565(246, 196, 66)     /* side B, attention, the peak mark, "SEM TX" */
#define THEME_DEFAULT_SURFACE RGB565(12, 14, 19)       /* inside the cards */
#define THEME_DEFAULT_VIOLET  RGB565(180, 156, 255)    /* side C (later) */
#define THEME_DEFAULT_FOCUS   RGB565(16, 28, 44)       /* the background of a focused row or cell */
#define THEME_DEFAULT_TOAST   RGB565(28, 42, 62)       /* the 3 s message over the hints bar */

/* The roles, in the record's order and THEME_Get's: the names of the COLOR_* macros. The first ten are the ones of
 * the record versions 1 to 3 and of an app built before 0.3 (THEME_OLD_COUNT). */
enum {
	THEME_BG, THEME_BAR, THEME_TEXT, THEME_DIM, THEME_FAINT,
	THEME_ACCENT, THEME_INFO, THEME_RX, THEME_TX, THEME_WARN,
	THEME_SURFACE, THEME_VIOLET, THEME_FOCUS, THEME_TOAST,
	THEME_COUNT
};
#define THEME_OLD_COUNT 10u

/* The presets (THEME_Preset): Escuro, Dia, Noite vermelha, Cyber, then Cor, one colour over black in the tints
 * below. THEME_PRESETS is how many there are. */
enum {
	THEME_PRESET_DARK, THEME_PRESET_DAY, THEME_PRESET_NIGHT, THEME_PRESET_CYBER,
	THEME_PRESET_MONO0,                  /* the first of the THEME_MONO_COUNT single-colour ones */
};
#define THEME_MONO_COUNT 10u
#define THEME_PRESETS    (THEME_PRESET_MONO0 + THEME_MONO_COUNT)

/* The table's revision stays 3: its members did not change. get() answers the four new roles (10 to 13) too, and
 * set() takes THEME_OLD_COUNT colours (an older app) or THEME_COUNT. */
#define THEME_FEATURE_REV 3u

#ifdef THEME_DYNAMIC
extern uint16_t gTheme[THEME_COUNT];
#define COLOR_BG      gTheme[THEME_BG]
#define COLOR_BAR     gTheme[THEME_BAR]
#define COLOR_TEXT    gTheme[THEME_TEXT]
#define COLOR_DIM     gTheme[THEME_DIM]
#define COLOR_FAINT   gTheme[THEME_FAINT]
#define COLOR_ACCENT  gTheme[THEME_ACCENT]
#define COLOR_INFO    gTheme[THEME_INFO]
#define COLOR_RX      gTheme[THEME_RX]
#define COLOR_TX      gTheme[THEME_TX]
#define COLOR_WARN    gTheme[THEME_WARN]
#define COLOR_SURFACE gTheme[THEME_SURFACE]
#define COLOR_VIOLET  gTheme[THEME_VIOLET]
#define COLOR_FOCUS   gTheme[THEME_FOCUS]
#define COLOR_TOAST   gTheme[THEME_TOAST]
#else
#define COLOR_BG      THEME_DEFAULT_BG
#define COLOR_BAR     THEME_DEFAULT_BAR
#define COLOR_TEXT    THEME_DEFAULT_TEXT
#define COLOR_DIM     THEME_DEFAULT_DIM
#define COLOR_FAINT   THEME_DEFAULT_FAINT
#define COLOR_ACCENT  THEME_DEFAULT_ACCENT
#define COLOR_INFO    THEME_DEFAULT_INFO
#define COLOR_RX      THEME_DEFAULT_RX
#define COLOR_TX      THEME_DEFAULT_TX
#define COLOR_WARN    THEME_DEFAULT_WARN
#define COLOR_SURFACE THEME_DEFAULT_SURFACE
#define COLOR_VIOLET  THEME_DEFAULT_VIOLET
#define COLOR_FOCUS   THEME_DEFAULT_FOCUS
#define COLOR_TOAST   THEME_DEFAULT_TOAST
#endif

/* One role's color, or 0 for a role that is not there. */
uint16_t THEME_Get(unsigned role);
/* A whole theme: n is THEME_COUNT, or THEME_OLD_COUNT from an app built before 0.3 (the four new roles are then made
 * from its own: SURFACE = BG, FOCUS and TOAST = BAR, VIOLET = INFO), and the colors readable. false, and nothing
 * changed, when it is not, or when the flash refuses the record. */
bool     THEME_Set(const uint16_t *c, unsigned n);
/* The defaults, over the record. */
bool     THEME_Reset(void);
/* One of the presets (THEME_PRESET_*), into the record as THEME_Set does, under the same rules (not within a second
 * of the last write, not while transmitting, updating or programming). Our presets are not put through THEME_Set's
 * checks: Noite vermelha is red on black on purpose. false for a number past THEME_PRESETS. */
bool     THEME_Preset(unsigned preset);
/* The preset the colors are now, or THEME_PRESETS when they are none of them (an app's own). */
unsigned THEME_PresetNow(void);
/* Once at power-on: the defaults, then the record when read_flash and it is valid. */
void     THEME_Init(bool read_flash);

/* The channel name's font slot in the record: 0 is the built-in font, 1 and 2 are ui/userfont.h's slots. */
unsigned THEME_FontGet(void);
/* The slot into the record, with the current colors. The same rules as THEME_Set (a slot with a font, not within a
 * second of the last write, not while transmitting, updating or programming), and the new font is used at once. */
bool     THEME_FontSet(unsigned slot);

/* The SYSTEM font: the slot every string drawn through UI_PrintString uses, 0 for the built-in font. It is a setting
 * of its own, so the same slot may draw the channel name and the screens at once. Only a slot of at most 6 columns by
 * 8 rows (UFONT_SYS_W, UFONT_SYS_H) can be the system font: every screen's layout assumes that cell. The same rules
 * as THEME_FontSet, and the other font, the colors and the rest of the record stay as they are. */
unsigned THEME_SysFontGet(void);
bool     THEME_SysFontSet(unsigned slot);

/* After the remote link wrote or blanked a font (app/remset.c's 'font end'): both slots checked against the flash. An
 * empty slot, or one too big for the screens, is set back to 0 in one record write; a font that changed is read again;
 * and every screen is drawn again. False when the record had to change and the flash did not take it. */
bool     THEME_FontsReload(void);

/* app/app.c: the colors changed, so every screen is drawn again. */
void     APP_ThemeChanged(void);

/* The table an app reads through SYS_Feature (module/feature.h, SYS_FEATURE_THEME). */
typedef struct {
	uint16_t size, rev;
	uint16_t (*get)(unsigned role);
	bool     (*set)(const uint16_t *c, unsigned n);
	bool     (*reset)(void);
	/* revision 2: the channel name's font (ui/userfont.h) */
	unsigned (*font_get)(void);
	bool     (*font_set)(unsigned slot);
	bool     (*font_info)(unsigned slot, char name[17], uint8_t *w, uint8_t *h);
	/* revision 3: the system font, the one every screen is drawn in */
	unsigned (*sysfont_get)(void);
	bool     (*sysfont_set)(unsigned slot);
} ThemeFeature_t;

#endif
