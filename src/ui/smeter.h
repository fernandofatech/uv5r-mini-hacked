/* Hacked Edition: the S-meter on the main screen's top bar, steady enough to read.
 *
 * The raw RSSI changes on every read, and with dual watch the radio retunes to the other side several times a second,
 * so the reading right after a retune is not settled. Drawn as it comes, the text jumped between two S-units several
 * times a second. SMETER_Step takes each reading and gives a text that:
 *   - changes at most every SMETER_WINDOW_MS (4 a second), from the mean of the readings in that time;
 *   - rises at once and falls by at most SMETER_FALL_DB a window (a peak hold that decays, 12 dB a second);
 *   - drops one S-unit only 2 dB under the unit's edge, so a level on an edge does not swing between two units;
 *   - is the receiver that is receiving: while the squelch is closed it is shown only when quiet is set false (one
 *     side, no scan), else it is held for SMETER_HOLD_MS after the squelch closes and then cleared.
 * A reading taken while dual watch is tuned to the other side for a moment is not passed in (valid false).
 *
 * Hacked Edition 0.3: the same steady unit also lights the card's 20-segment meter (SMETER_Segs), and a peak mark
 * stays on the highest segment for SMETER_PEAK_MS before it follows the level down. Blank text, no segments and no
 * mark while the text is blank (dual watch or a scan with the squelch closed). */
#ifndef UI_SMETER_H
#define UI_SMETER_H

#include <stdbool.h>
#include <stdint.h>

#define SMETER_WINDOW_MS 250u
#define SMETER_FALL_DB   3
#define SMETER_HOLD_MS   1500u
#define SMETER_PEAK_MS   2000u
#define SMETER_SEGS      20u

typedef struct {
	int32_t  sum;      /* readings of this window, dBm */
	int16_t  level;    /* the level shown, dBm; SMETER_NONE = nothing yet */
	uint16_t ms;       /* time in this window */
	uint16_t hold;     /* ms left to keep the text after the squelch closed */
	uint8_t  n;        /* readings in this window */
	uint8_t  unit;     /* the S-unit shown: 0..9, then 10..15 for S9+10..S9+60; 0xFF = none */
	bool     open;     /* the squelch was open at the last step */
	uint8_t  peak;     /* the peak mark's segment, 0 = none */
	uint16_t peak_ms;  /* how long it stays there yet */
} SMeter_t;

#define SMETER_NONE (-32768)

/* Forget everything (after transmitting, on broadcast FM): the next step starts from its own reading. */
void SMETER_Reset(SMeter_t *m);

/* One step of ms milliseconds. valid: dbm is a reading of the receiver shown (false while dual watch looks at the
 * other side). open: its squelch is open. quiet: while the squelch is closed show nothing (dual watch or a scan).
 * hf: below 30 MHz (S9 is -73 dBm there, -93 above). text (6 bytes) gets "S0".."S9+60" or "". Returns true when the
 * text changed. */
bool SMETER_Step(SMeter_t *m, char *text, int dbm, bool valid, bool open, bool quiet, bool hf, uint16_t ms);

/* The S-unit of a level: 0..9 for S0..S9, 10..15 for S9+10..S9+60 (IARU: S9 -93 dBm above 30 MHz, -73 dBm below,
 * 6 dB a unit, rounded to the nearest; over S9 in whole 10 dB steps). */
uint8_t SMETER_Unit(int dbm, bool hf);

/* The segments a unit lights, of SMETER_SEGS: two a unit up to S9 (18), S9+10 19, S9+20 and over 20; none for 0xFF. */
uint8_t SMETER_Segs(uint8_t unit);

/* The text of a unit: "S0".."S9", "S9+10".."S9+60". b holds 6 characters. */
char *SMETER_Text(char *b, uint8_t unit);

#endif
