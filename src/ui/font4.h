/* Hacked Edition 0.3: smooth digits for the main screen, 4 bits a pixel (16 levels between the text's colour and the
 * background, blended as they are drawn: there is no frame buffer). "HX Digitos", made by tools/mkfont4.py from
 * JetBrains Mono Bold (SIL Open Font License 1.1, docs/THIRD-PARTY.md).
 *
 *   gFont4_20   20 pixels high, a digit 13 across, the point 5: the active card's frequency
 *   gFont4_10   10 pixels high, a digit 7 across, the point 3: the small part of it, the other card's frequency
 *
 * The digits, '-' and '.' have glyphs; a space is a blank digit's width; anything else is left out. */
#ifndef UI_FONT4_H
#define UI_FONT4_H

#include <stdint.h>

typedef struct {
	uint8_t        h, adv, dot_adv;   /* height, a digit's width, the point's */
	const uint8_t *bits;              /* "0123456789-." in that order, then the point at dot_adv wide */
} Font4_t;

extern const Font4_t gFont4_20, gFont4_10;

/* Draw s at (x, y), fg over bg; returns the x after it. Stops at the screen's right edge. */
uint8_t UI_Digits(const Font4_t *f, const char *s, uint8_t x, uint8_t y, uint16_t fg, uint16_t bg);
/* How wide UI_Digits would draw s. */
uint8_t UI_DigitsWidth(const Font4_t *f, const char *s);

#endif
