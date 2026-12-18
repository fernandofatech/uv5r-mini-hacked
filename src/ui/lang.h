/* Hacked Edition: the screens in Brazilian Portuguese.
 *
 * The firmware keeps its English names inside: the settings link, the web page and the apps find menu rows and
 * sections by those names (app/menu.h, app/remset.c). Only what is drawn is translated, by a lookup of the whole text
 * in one table (ui/lang.c). A text that is not in the table is drawn as it is, so a channel name, a frequency or an
 * app from the Apps page comes out unchanged.
 *
 * The built-in font has capitals, digits and some signs only (ui/font.h), so the Portuguese has no accents. */
#ifndef UI_LANG_H
#define UI_LANG_H

/* The Portuguese for text, or text itself when there is none. Never 0 for a text that is not 0. */
const char *LANG_Pt(const char *text);

/* How many entries the table has (for the host test). */
unsigned LANG_Count(void);
/* Entry i's English and Portuguese, for the host test; 0 past the end. */
const char *LANG_En(unsigned i);
const char *LANG_PtAt(unsigned i);

#endif
