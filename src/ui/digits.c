/* Hacked Edition 0.3: drawing the smooth digits of ui/font4.h. Each pixel is the text's colour and the background's
 * mixed by the glyph's 4-bit level; the 16 mixes are worked out once a call. */
#include "ui/font4.h"
#include "driver/st7735s.h"

static const uint8_t *glyph(const Font4_t *f, char c, uint8_t *w)
{
	unsigned i, size = (unsigned)f->adv * f->h / 2u;

	*w = f->adv;
	if (c >= '0' && c <= '9')
		i = (unsigned)(c - '0');
	else if (c == '-')
		i = 10;
	else if (c == '.') {
		*w = f->dot_adv;
		i = 11;
	} else
		return 0;
	return f->bits + i * size;
}

uint8_t UI_DigitsWidth(const Font4_t *f, const char *s)
{
	unsigned x = 0;
	uint8_t w;

	for (; *s; s++)
		if (glyph(f, *s, &w) || *s == ' ')
			x += w;
	return (uint8_t)(x > 255u ? 255u : x);
}

uint8_t UI_Digits(const Font4_t *f, const char *s, uint8_t x, uint8_t y, uint16_t fg, uint16_t bg)
{
	uint16_t mix[16];
	int rf = fg >> 11, gf = fg >> 5 & 63, bf = fg & 31, rb = bg >> 11, gb = bg >> 5 & 63, bb = bg & 31;

	for (int a = 0; a < 16; a++)
		mix[a] = (uint16_t)(((rb + (rf - rb) * a / 15) << 11) | ((gb + (gf - gb) * a / 15) << 5) | (bb + (bf - bb) * a / 15));
	for (; *s; s++) {
		uint8_t w;
		const uint8_t *g = glyph(f, *s, &w);

		if (!g && *s != ' ')
			continue;
		if (x + w > LCD_WIDTH)
			break;
		if (!g) {
			ST7735S_FillRect(x, y, w, f->h, bg);
		} else {
			unsigned n = (unsigned)w * f->h;
			ST7735S_SetWindow(x, y, w, f->h);
			for (unsigned i = 0; i < n; i++)
				ST7735S_PushPixel(mix[i & 1u ? g[i / 2u] & 15u : g[i / 2u] >> 4]);
			ST7735S_End();
		}
		x = (uint8_t)(x + w);
	}
	return x;
}
