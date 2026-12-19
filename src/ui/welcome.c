/* Hacked Edition: the start screen. See ui/welcome.h. */
#include "ui/welcome.h"
#include "driver/st7735s.h"
#include "ui/helper.h"
#include "ui/theme.h"

/* Beethoven's Fifth, the first four notes (G G G E flat, short short short long), a rest, then V in Morse at 20 WPM
 * on 700 Hz (dit 60 ms): the same rhythm twice. About two seconds in all. */
const unsigned short gWelcomeTune[WELCOME_NOTES][2] = {
	{ 392, 150 }, { 0, 40 }, { 392, 150 }, { 0, 40 }, { 392, 150 }, { 0, 40 }, { 311, 600 }, { 0, 260 },
	{ 700, 60 }, { 0, 60 }, { 700, 60 }, { 0, 60 }, { 700, 60 }, { 0, 60 }, { 700, 180 },
};

static unsigned len(const char *s)
{
	unsigned n = 0;

	while (s && s[n])
		n++;
	return n;
}

/* a filled rectangle with its four corner pixels in the colour around it */
static void rounded(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t fill, uint16_t around)
{
	ST7735S_FillRect(x, y, w, h, fill);
	ST7735S_FillRect(x, y, 1, 1, around);
	ST7735S_FillRect((uint8_t)(x + w - 1u), y, 1, 1, around);
	ST7735S_FillRect(x, (uint8_t)(y + h - 1u), 1, 1, around);
	ST7735S_FillRect((uint8_t)(x + w - 1u), (uint8_t)(y + h - 1u), 1, 1, around);
}

static void dot(uint8_t x, uint8_t y, uint16_t c, uint16_t around)
{
	rounded(x, y, 5, 5, c, around);
}

void UI_WelcomeDraw(const char *version, const char *name)
{
	unsigned n = len(name);

	ST7735S_FillRect(0, 0, LCD_WIDTH, LCD_HEIGHT, COLOR_BG);
	/* 0.4.1: the name the owner gave the radio (MENU, SYSTEM, NOME RADIO), or HACKED when there is none. Three times the
	 * font up to 6 characters (6 x 18 = 108 pixels), twice up to 10, else the plain font. */
	if (!n)
		UI_PrintString("HACKED", 10, 8, COLOR_TEXT, COLOR_BG, 3);
	else if (n <= 6u)
		UI_PrintString(name, 10, 8, COLOR_TEXT, COLOR_BG, 3);
	else if (n <= 10u)
		UI_PrintString(name, 4, 12, COLOR_TEXT, COLOR_BG, 2);
	else
		UI_PrintString(name, 4, 16, COLOR_TEXT, COLOR_BG, 1);
	/* the edition: a blue tag and the words */
	rounded(10, 36, 17, 11, COLOR_ACCENT, COLOR_BG);
	UI_PrintString("HX", 13, 38, COLOR_BG, COLOR_ACCENT, 1);   /* 0.3: dark on the accent, as a selected row */
	UI_PrintString(n ? "HACKED EDITION" : "EDITION", 32, 38, COLOR_DIM, COLOR_BG, 1);
	/* the tune as Morse: dit dit dit dah, then V large */
	rounded(6, 54, 116, 33, COLOR_BAR, COLOR_BG);
	for (unsigned i = 0; i < 3; i++)
		dot((uint8_t)(14 + 9 * i), 63, COLOR_ACCENT, COLOR_BAR);
	rounded(41, 63, 17, 5, COLOR_ACCENT, COLOR_BAR);
	UI_PrintString("V", 70, 58, COLOR_TEXT, COLOR_BAR, 2);
	UI_PrintString("CW", 92, 62, COLOR_DIM, COLOR_BAR, 1);
	UI_PrintString("5A DE BEETHOVEN", 14, 76, COLOR_DIM, COLOR_BAR, 1);
	/* the bands */
	dot(6, 96, COLOR_RX, COLOR_BG);
	UI_PrintString("TX 144-148/430-440", 14, 95, COLOR_TEXT, COLOR_BG, 1);
	dot(6, 107, COLOR_INFO, COLOR_BG);
	UI_PrintString("RX 18-660/840-1300", 14, 106, COLOR_DIM, COLOR_BG, 1);
	n = len(version);
	if (n && n <= 21u)
		UI_PrintString(version, (uint8_t)((LCD_WIDTH - 6u * n) / 2u), 119, COLOR_DIM, COLOR_BG, 1);
}
