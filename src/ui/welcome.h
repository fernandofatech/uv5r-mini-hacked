/* Hacked Edition: the start screen (MENU, SYSTEM, ABERTURA).
 *
 *   y 8-28    PU2TQF, large
 *   y 36-46   an "HX" tag and HACKED EDITION
 *   y 54-86   a panel: dit dit dit dah and a large V (the start tune is V in Morse, as Beethoven's Fifth begins)
 *   y 94-112  the bands: TX 144-148 / 430-440 in green, RX 18-660 / 840-1300 in blue
 *   y 119     the version
 *
 * Drawn from the theme's colours only, so tests/ui_preview.py draws it on the PC. The tune itself is app/app.c's. */
#ifndef UI_WELCOME_H
#define UI_WELCOME_H

/* The whole screen. version is shown at the bottom ("" for none). */
void UI_WelcomeDraw(const char *version);

/* The start tune: WELCOME_NOTES pairs of hz and ms, 0 Hz a rest (app/app.c plays it). */
#define WELCOME_NOTES 15
extern const unsigned short gWelcomeTune[WELCOME_NOTES][2];

#endif
