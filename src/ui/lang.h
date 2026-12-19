/* Hacked Edition: the screens in Brazilian Portuguese, and since 0.5 in English or Spanish too (SYSTEM, LANGUAGE).
 *
 * The firmware keeps its English names inside: the settings link, the web page and the apps find menu rows and
 * sections by those names (app/menu.h, app/remset.c). Only what is drawn is translated, by a lookup of the whole text
 * in one table (ui/lang.c). A text that is not in the table is drawn as it is, so a channel name, a frequency or an
 * app from the Apps page comes out unchanged.
 *
 * The built-in font has capitals, digits and some signs only (ui/font.h), so the Portuguese has no accents.
 *
 * 0.5: the texts the edition writes in Portuguese (the menu's pages, the help, the hints) are found by their Portuguese
 * too, so one call gives the chosen language for both kinds. English is the firmware's own words. */
#ifndef UI_LANG_H
#define UI_LANG_H

#include <stdint.h>

enum { LANG_PT, LANG_EN, LANG_ES, LANG_N };
extern uint8_t gLang;                    /* one of those: app.c sets it from the 0.5 record (app/hxrec.h) */

/* text in the chosen language, or text itself when the table has no row for it. Never 0 for a text that is not 0.
 * (The name is from when there was only Portuguese; the apps call it through the app interface since 0.5.) */
const char *LANG_Pt(const char *text);

/* How many entries the table has (for the host test). */
unsigned LANG_Count(void);
/* Entry i's English and Portuguese, for the host test; 0 past the end. */
const char *LANG_En(unsigned i);
const char *LANG_PtAt(unsigned i);
const char *LANG_EsAt(unsigned i);
/* Rows before this one are found by their English, the rest by their Portuguese. */
unsigned LANG_Native(void);

#endif
