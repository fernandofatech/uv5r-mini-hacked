/* Hacked Edition: the bands heard in Brazil, and the repeater shift of the Brazilian band plan.
 *
 * One table (radio/brband.c) for the main screen's band tag, the BANDAS app and the band scan: where each band is,
 * its modulation and step, and whether the radio may transmit there. Only 144-148 and 430-440 MHz are marked for
 * transmit, and that mark is only a label: the TX lock (radio/txlock.c) decides, on its own, every time. Nothing
 * here keys the transmitter or sets a transmit frequency.
 *
 * The repeater shift is a suggestion for the VFO (app/app.c, SHIFT AUTO): what the transmit frequency would be on a
 * repeater at that output, by the band plan. The TX lock still checks that frequency when PTT is pressed. */
#ifndef RADIO_BRBAND_H
#define RADIO_BRBAND_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
	uint32_t    lo, hi;     /* 10 Hz units, both included */
	const char *tag;        /* up to 4 characters, for the main screen ("2M", "70CM", "AER") */
	const char *name;       /* up to 12 characters, for the list ("AEREA VHF") */
	uint8_t     mod;        /* Modulation_t: MOD_FM, MOD_AM, MOD_USB */
	uint8_t     step;       /* index into RADIO_Steps */
	uint8_t     group;      /* BRB_G_* */
	uint8_t     flags;      /* BRB_* */
} BrBand_t;

enum { BRB_G_HAM, BRB_G_AIR, BRB_G_SEA, BRB_G_WALKIE, BRB_G_SERVICE, BRB_G_OTHER, BRB_G_COUNT };
enum {
	BRB_TX   = 1,           /* inside the Brazilian amateur bands, where the TX lock may allow transmit */
	BRB_WFM  = 2,           /* broadcast FM: the MCU's FM receiver, wide */
	BRB_NARROW = 4,         /* narrow FM (12.5 kHz channels) */
	BRB_WEAK = 8,           /* the receiver hears little there (above 660 MHz the front end is not tuned) */
};

/* How many bands (BRBAND_N, fixed), their names in order for a menu's list, and band i (0 past the end). */
#define BRBAND_N 20
extern const char *const gBrBandNames[BRBAND_N];
unsigned        BRBAND_Count(void);
const BrBand_t *BRBAND_At(unsigned i);
/* The band f is in, the most specific first (2 M before VHF services), or 0. */
const BrBand_t *BRBAND_Find(uint32_t f);
/* The band group's name ("RADIOAMADOR", "AEREA", ...). */
const char     *BRBAND_GroupName(unsigned g);

/* The repeater shift the band plan has for an output on f: +1 (transmit higher), -1 (lower) or 0 (simplex, or not a
 * repeater segment), and the offset in 10 Hz units in *offset when not 0.
 *   2 m:   146.000-146.995 MHz -600 kHz, 147.000-147.400 MHz +600 kHz (the input never leaves 2 m)
 *   70 cm: 438.000-439.995 MHz -5 MHz
 * Anything else: 0. The transmit frequency it gives is still checked by the TX lock. */
int             BRBAND_RepeaterShift(uint32_t f, uint32_t *offset);

#endif
