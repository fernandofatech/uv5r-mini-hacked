/* Open-UV5R-Mini: the main screen. Hacked Edition 0.3 "Cara nova": cards instead of two equal panels.
 *
 *   y 0-9     status bar: F, dual watch, padlock, scan; the radio's name in the middle; lamp; the battery's percentage
 *             in its outline, coloured by the level (ui/status.h)
 *   y 10      a line
 *   y 13-66   the active side's card (big): badge, "VFO" and the band or the channel and its zone, RX and the S-units at
 *             the right; the frequency in smooth 20-pixel digits with the last two smaller ("146.520 00"), or the channel's name with
 *             the frequency small under it; chips in fixed places (mode, tone, shift, power, or "SEM TX" in amber
 *             outside 144-148 and 430-440 MHz); the 20-segment S-meter with its peak mark
 *   y 70-96   the other side's card (compact): badge, header, state; name and frequency on one line
 *   y 100     a line of what is going on (monitor, DTMF and Morse heard, a tone scan, VOX): the activity line
 *   y 118     a line, then y 120-127 the hints bar: the keys that work now; a message covers it for 3 s (toast)
 *
 * With `single` set only the active side's card is shown. Transmitting, the cards make way for the transmit screen
 * (timer, microphone, the time-out bar); a refused transmission shows why, spelled out. A digit held on the main
 * screen shows what it did in a box in the middle (popup).
 *
 * The app fills a UiMain_t with what should be on screen and calls UI_MainDraw; only what changed is drawn again
 * (the LCD is slow). Nothing here reads the radio: the screen can be drawn on the PC (tests/ui_preview.py). */
#ifndef UI_SCREEN_MAIN_H
#define UI_SCREEN_MAIN_H

#include <stdbool.h>
#include <stdint.h>
#include "radio/scan.h"                  /* ScanHit_t: plain data, no radio calls */

enum { UI_STATE_IDLE = 0, UI_STATE_RX = 1, UI_STATE_TX = 2 };
enum { UI_TONE_NONE = 0, UI_TONE_CTCSS = 1, UI_TONE_DCS = 2 };

#define UI_METER_BARS 7
#define UI_MIC_SEGS   12   /* segments of the microphone meter on the transmit screen */

/* What the line under the cards and the hints bar show (UiMain_t.kind) */
enum {
	UI_LINE_NONE,           /* nothing: the hints */
	UI_LINE_TOAST,          /* bottom is a message over the hints bar for its 3 s, in bottom_color */
	UI_LINE_ACTIVITY,       /* bottom is what is going on, on the activity line, in bottom_color */
	UI_LINE_REFUSED,        /* bottom is why PTT did not transmit: the refusal card (ui/screen_main.c spells it out) */
	UI_LINE_POPUP,          /* bottom is the new value of the shortcut in `popup`: the box in the middle */
};

/* The hints bar (UiMain_t.hint): which keys work now */
enum {
	UI_HINT_VFO, UI_HINT_MR, UI_HINT_ENTRY, UI_HINT_SCAN, UI_HINT_LOCKED, UI_HINT_TX, UI_HINT_PTT_HELD,
	UI_HINT_CLOSES,
};

typedef struct {
	uint32_t freq;          /* receive frequency, 10 Hz units */
	char     big[13];       /* the channel's name (or number) instead of the frequency when set; the frequency is then
	                         * small under it */
	char     label[13];     /* the card's header: "VFO", "012", "012 \xB7 ZONA" (Latin-1) */
	char     tone[14];      /* tone text ("88.5", "D023N", "88.5/D023N"); "" when none */
	uint8_t  tone_kind;     /* UI_TONE_* */
	int8_t   shift;         /* repeater shift: -1, 0, +1 */
	uint8_t  am;            /* 0 FM, 1 AM, 2 USB */
	bool     narrow, high_power;
	bool     rx_only;       /* a channel (or VFO) with no transmit: "SEM TX" */
	bool     notx;          /* the transmit lock refuses this frequency (radio/txlock.h): "SEM TX" in amber */
	bool     wfm;           /* broadcast FM on the MCU's FM receiver: one "WFM" chip and no power */
	char     mode[9];       /* an app's mode (MODULATION): its name instead of FM/AM; "" = none */
	uint8_t  state;         /* UI_STATE_IDLE, UI_STATE_RX, UI_STATE_TX */
	char     since[5];      /* how long ago something was heard there: "42S", "5M", "2H"; "" = not since power-on */
	bool     since_new;     /* less than a minute */
	int8_t   meter;         /* 0..UI_METER_BARS: this side's level (kept from before); -1 = not tuned now */
	char     band[5];       /* Hacked Edition: the band's tag after "VFO" ("2M", "70CM", "AER"); "" = none */
	uint16_t shift_khz;     /* the repeater shift's size, kHz, for its chip ("-600", "+5M") */
} UiSide_t;

typedef struct {
	UiSide_t side[2];       /* 0 = A, 1 = B */
	uint8_t  active;        /* the side keys act on: its card is the big one */
	bool     single;        /* WATCH MODE SINGLE VFO: only the active side's card */
	char     entry[10];     /* typed digits, shown large on the active card; "" when not typing */
	uint8_t  fkey;          /* UI_F_ (ui/status.h) */
	bool     dual_watch, scan, scan_hold, lamp, strobe, warning, locked;
	int8_t   battery;       /* 0..4 bars, -1 unknown */
	int8_t   pct;           /* the battery's percentage, -1 unknown */
	bool     battery_low, battery_hide;
	uint16_t timer;         /* as in UiStatus_t */
	char     battery_text[6];   /* "4.1V" or a timer's time instead of the percentage; "" = the percentage */
	uint8_t  mic;           /* microphone meter while transmitting: 0 = none, else 1 + the segments lit (0..UI_MIC_SEGS) */
	uint8_t  kind;          /* UI_LINE_: what bottom is */
	uint8_t  hint;          /* UI_HINT_ */
	uint8_t  popup;         /* the digit held (1-10, 10 for 0) whose shortcut bottom's value belongs to */
	char     bottom[22];
	uint16_t bottom_color;
	uint16_t scan_pos, scan_total;
	uint8_t  sunit;         /* the steady S-unit (ui/smeter.h), 0xFF = none */
	uint8_t  seg, peak;     /* the S-meter's lit segments (0-20) and its peak mark (0 = none) */
	bool     smeter_open;   /* the squelch is open: the S-units in green */
	uint16_t tx_s;          /* transmitting: for how long, seconds */
	uint16_t tot_s;         /* the transmit time-out, seconds, 0 = off */
	uint8_t  tot_left;      /* the last seconds before it, 0 = not yet */
	uint32_t txf;           /* transmitting or refused: the transmit frequency */
	/* Hacked Edition 0.5 */
	uint8_t  other_slot;    /* what the compact card shows: 0 A, 1 B, 2 C (triple watch, while C is heard) */
	bool     triple;        /* triple watch: "TW" in the status bar instead of "DW" */
	bool     lowpow;        /* the low power screen: an amber frame (the app draws less often) */
	uint8_t  layout;        /* 1: the mini spectrum under the active card instead of the compact card */
	uint8_t  spec_ver;      /* layout 1: changes with every new bar */
	const uint8_t *spec;    /* layout 1: UI_SPEC_BARS heights 0..UI_SPEC_H, the middle one the working frequency */
	uint8_t  hit_n, hits_ver;   /* scanning: how many hits, and a count that changes with them */
	const ScanHit_t *hits;  /* scanning: what the scan stopped on, the latest first (radio/scan.h) */
} UiMain_t;
#define UI_SPEC_BARS 30u
#define UI_SPEC_H    20u

/* Draw what differs from the last call; full = everything (after another screen was shown). */
void UI_MainDraw(const UiMain_t *v, bool full);

/* "145.52000" from 10 Hz units (9 characters, a leading space below 100 MHz). */
char *UI_FormatFreq(char *buf, uint32_t freq);

#endif
