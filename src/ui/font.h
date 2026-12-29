/* Open-UV5R-Mini: 5x7 font, ASCII 0x20..0x5F (lowercase is drawn as uppercase). */
#ifndef UI_FONT_H
#define UI_FONT_H

#include <stdint.h>

#define FONT_FIRST 0x20
#define FONT_LAST  0x5F

extern const uint8_t gFont5x7[FONT_LAST - FONT_FIRST + 1][5];

/* Hacked Edition: the texts are Latin-1 (ui/font_ext.h), one byte a character, so upstream's length is a plain count. */
static inline unsigned FONT_Length(const char *s)
{
	unsigned n = 0;

	while (s && s[n])
		n++;
	return n;
}

#endif
