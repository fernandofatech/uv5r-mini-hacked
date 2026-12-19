/* Hacked Edition 0.3: the presets' colors (THEME_Preset, ui/theme.h), in a header of their own so the PC preview
 * (tests/ui_preview.c) draws the screens in each of them from the same tables. Only ui/theme.c and the preview
 * include it. */
#ifndef UI_THEME_PRESETS_H
#define UI_THEME_PRESETS_H

#include "ui/theme.h"

/* The presets with colors of their own, in THEME_* order. Escuro is the defaults. */
static const uint16_t s_presets[THEME_PRESET_MONO0][THEME_COUNT] = {
	[THEME_PRESET_DARK] = {
		THEME_DEFAULT_BG, THEME_DEFAULT_BAR, THEME_DEFAULT_TEXT, THEME_DEFAULT_DIM, THEME_DEFAULT_FAINT,
		THEME_DEFAULT_ACCENT, THEME_DEFAULT_INFO, THEME_DEFAULT_RX, THEME_DEFAULT_TX, THEME_DEFAULT_WARN,
		THEME_DEFAULT_SURFACE, THEME_DEFAULT_VIOLET, THEME_DEFAULT_FOCUS, THEME_DEFAULT_TOAST,
	},
	/* Dia: dark text on white, for the sun */
	[THEME_PRESET_DAY] = {
		RGB565(255, 255, 255), RGB565(176, 186, 198), RGB565(10, 12, 16), RGB565(60, 70, 82), RGB565(206, 212, 220),
		RGB565(0, 86, 196), RGB565(20, 84, 170), RGB565(12, 122, 44), RGB565(196, 26, 32), RGB565(156, 104, 0),
		RGB565(238, 241, 245), RGB565(106, 64, 208), RGB565(214, 228, 248), RGB565(222, 230, 240),
	},
	/* Noite vermelha: red and black only, to keep the eyes used to the dark; an unlit segment is a dark red */
	[THEME_PRESET_NIGHT] = {
		RGB565(0, 0, 0), RGB565(96, 0, 0), RGB565(255, 0, 0), RGB565(168, 0, 0), RGB565(64, 0, 0),
		RGB565(255, 0, 0), RGB565(208, 0, 0), RGB565(255, 0, 0), RGB565(255, 0, 0), RGB565(255, 0, 0),
		RGB565(0, 0, 0), RGB565(200, 0, 0), RGB565(48, 0, 0), RGB565(56, 0, 0),
	},
	/* Cyber: cyan figures, magenta signal, yellow for attention, on deep violet */
	[THEME_PRESET_CYBER] = {
		RGB565(10, 4, 20), RGB565(60, 36, 104), RGB565(242, 233, 255), RGB565(172, 150, 212), RGB565(50, 30, 86),
		RGB565(0, 236, 255), RGB565(120, 200, 255), RGB565(255, 44, 214), RGB565(255, 60, 92), RGB565(255, 230, 0),
		RGB565(18, 8, 38), RGB565(255, 230, 0), RGB565(32, 14, 62), RGB565(42, 20, 82),
	},
};

/* Cor: one colour over black, as an old terminal, each role at a brightness of its own (percent, THEME_* order) */
static const uint8_t s_mono[THEME_MONO_COUNT][3] = {
	{ 0, 255, 0 }, { 255, 176, 0 }, { 0, 255, 208 }, { 0, 160, 255 }, { 184, 80, 255 },
	{ 255, 0, 160 }, { 255, 255, 255 }, { 255, 132, 0 }, { 200, 255, 0 }, { 255, 0, 255 },
};
static const uint8_t s_mono_level[THEME_COUNT] = { 0, 26, 100, 62, 20, 100, 80, 100, 100, 92, 7, 72, 13, 16 };

/* preset p's color for role i */
static inline uint16_t THEME_PresetColor(unsigned p, unsigned i)
{
	const uint8_t *rgb;
	unsigned l;

	if (p < THEME_PRESET_MONO0)
		return s_presets[p][i];
	rgb = s_mono[p - THEME_PRESET_MONO0];
	l = s_mono_level[i];
	return RGB565(rgb[0] * l / 100u, rgb[1] * l / 100u, rgb[2] * l / 100u);
}

#endif
