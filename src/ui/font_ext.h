/* Hacked Edition 0.3: the 5x7 font's lowercase, Portuguese accents and a few signs, outside the core image (the core
 * keeps ui/font.c, capitals only). Text is Latin-1: one byte a character, so every width counts as before.
 *
 *   0x60-0x7E   ` a-z { | } ~
 *   0x80-0x83   arrows: up, down, left, right (our own codes, for the hints bar)
 *   0xAA 0xB0 0xB7 0xBA   a, degree, middle dot, o (ordinals)
 *   0xC0-0xFC   the Portuguese and Spanish letters (0.5: N tilde, inverted ! and ?): A with grave, acute, circumflex and tilde, C cedilla, E acute and circumflex,
 *               I acute, O acute, circumflex and tilde, U acute, in capitals and small letters, and u with dieresis
 *
 * Made by tools/mkfont5x7.py from assets/fonts/hx5x7.txt. */
#ifndef UI_FONT_EXT_H
#define UI_FONT_EXT_H

#include <stdint.h>

/* The glyph of c, 5 columns, bit 0 the top row (row 7 for descenders), or 0 when it has none here. */
const uint8_t *FONT_ExtGlyph(uint8_t c);

/* The arrows' codes, for strings: "\x80\x81 Move" */
#define FONT_UP    "\x80"
#define FONT_DOWN  "\x81"
#define FONT_LEFT  "\x82"
#define FONT_RIGHT "\x83"
#define FONT_DOT   "\xB7"

#endif
