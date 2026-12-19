/* Open-UV5R-Mini: the radio's name: what it is called over Bluetooth and in the messages it sends. Made up of two words and a
 * number when the radio has none, changed with MENU -> SYSTEM -> RADIO NAME. In the external flash (store/channels.h). */
#ifndef STORE_NAME_H
#define STORE_NAME_H

#include <stdbool.h>

#define NAME_LEN 12u                     /* characters */
extern char gRadioName[16];              /* never empty */

void NAME_Load(void);                    /* at start-up: the one kept, or a new one, kept if the place is empty */
int  NAME_Set(const char *name);         /* cut at 12, no spaces around it. 0: kept */

/* Hacked Edition 0.4.1: true when the name is the one NAME_Load made up ("WOLF BEAR 12": four letters, a space, four
 * letters, a space, two digits), so the start screen and the bar show the edition, not words nobody chose. Inline, so
 * the PC previews that bring their own gRadioName need nothing more. */
static inline bool NAME_IsMadeUp(const char *s)
{
	for (unsigned i = 0; i < 12u; i++) {
		char c = s[i];
		bool ok = (i == 4u || i == 9u) ? c == ' ' : i < 9u ? (c >= 'A' && c <= 'Z') : (c >= '0' && c <= '9');
		if (!ok)
			return false;
	}
	return s[12] == 0;
}

#endif
