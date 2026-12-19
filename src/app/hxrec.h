/* Hacked Edition 0.5: the settings that came with the third slot, the scan list, the priority channel, the layout,
 * the low power screen and CW ID, in two records of our own part of the external flash (store/channels.h STORE_LO,
 * STORE_Put): nothing of the stock settings log changes, so a radio coming from 0.4 keeps its channels, settings and
 * BUTTON MAP as they are, and finds these places blank (0xFF): every value below then takes its default.
 *
 *   HXREC_AT    0xA960 (record 11): 'X' '5', the slots and the screen, the priority, CW ID's interval, slot C
 *   HXREC_CALL  0xA980 (record 12): 'C', the callsign for CW ID (up to 10 characters, zeros after), empty by default
 * Both end in a check byte: the sum of bytes 0-30, XOR 0xA5. Records 1-7 are AES TEXT's (apps repo), 8 MODE_REC, 9 the
 * learned full battery, 10 the home app's: 11 and 12 were free.
 *
 * Header only (static inline), so tests/hxrec_host.py packs and reads them on the PC as the radio does. */
#ifndef APP_HXREC_H
#define APP_HXREC_H

#include <stdbool.h>
#include <stdint.h>

#define HXREC_AT    (0xA800u + 11u * 32u)
#define HXREC_CALL  (0xA800u + 12u * 32u)
#define HXREC_LEN   32u
#define HXREC_CALL_MAX 10u

enum { HX_SLOT_ON = 0, HX_SLOT_MUTE, HX_SLOT_OFF, HX_SLOT_N };       /* a watched slot */
enum { HX_LAYOUT_CARDS = 0, HX_LAYOUT_SPECTRUM, HX_LAYOUT_N };        /* the main screen */
enum { HX_LOWPOW_AUTO = 0, HX_LOWPOW_ON, HX_LOWPOW_OFF, HX_LOWPOW_N }; /* AUTO: under 20 % */
#define HX_PRIO_N  5u                    /* PRIO EVERY: 2, 3, 5, 10, 15 s */
#define HX_CWID_N  6u                    /* CW ID: off, 5, 10, 15, 20, 30 min */
#define HX_SCANL_N 3u
#define HX_LANG_N  3u                    /* ui/lang.h LANG_N */                    /* radio/scan.h SCAN_LIST_N */

static const uint8_t HX_PRIO_S[HX_PRIO_N] = { 2, 3, 5, 10, 15 };
static const uint8_t HX_CWID_MIN[HX_CWID_N] = { 0, 5, 10, 15, 20, 30 };

typedef struct {
	uint8_t  slot[3];                     /* HX_SLOT_ of A, B, C (the active slot is always heard) */
	bool     triple;                      /* WATCH MODE TRIPLE: C is watched with A and B */
	bool     active_c;                    /* C was the slot the keys act on */
	uint8_t  layout, lowpow, scan_list;
	uint16_t prio_ch;                     /* the priority channel + 1; 0 = off */
	uint8_t  prio_every, cwid_every;      /* indexes of HX_PRIO_S, HX_CWID_MIN */
	/* slot C */
	bool     c_mr, c_narrow, c_low;
	uint8_t  c_mod, c_step, c_squelch, c_zone;
	int16_t  c_ch;                        /* -1: none */
	uint32_t c_freq, c_tx;                /* 10 Hz; c_freq 0 = never set (the app copies a side there) */
	uint16_t c_rxt, c_txt;
	uint8_t  lang;                        /* ui/lang.h LANG_PT, LANG_EN, LANG_ES; 0 (Portuguese) in a record without it */
} HxRec_t;

static inline uint8_t hxrec_sum(const uint8_t r[HXREC_LEN])
{
	uint8_t s = 0;
	for (unsigned i = 0; i < HXREC_LEN - 1u; i++)
		s = (uint8_t)(s + r[i]);
	return (uint8_t)(s ^ 0xA5u);
}

static inline void hxrec_defaults(HxRec_t *h)
{
	uint8_t *p = (uint8_t *)h;
	for (unsigned i = 0; i < sizeof *h; i++)
		p[i] = 0;
	h->slot[2] = HX_SLOT_ON;
	h->prio_every = 1;                   /* 3 s */
	h->cwid_every = 2;                   /* 10 min, sent only once a callsign is set */
	h->c_ch = -1;
	h->c_squelch = 3;
	h->c_step = 4;
}

static inline uint32_t hxrec_u32(const uint8_t *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }
static inline void hxrec_put32(uint8_t *p, uint32_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24); }

static inline void hxrec_pack(const HxRec_t *h, uint8_t r[HXREC_LEN])
{
	for (unsigned i = 0; i < HXREC_LEN; i++)
		r[i] = 0;
	r[0] = 'X';
	r[1] = '5';
	r[2] = (uint8_t)((h->slot[0] & 3u) | (h->slot[1] & 3u) << 2 | (h->slot[2] & 3u) << 4 | (h->triple ? 0x40u : 0u)
	                 | (h->active_c ? 0x80u : 0u));
	r[3] = (uint8_t)((h->layout & 3u) | (h->lowpow & 3u) << 2 | (h->scan_list & 3u) << 4);
	r[4] = (uint8_t)h->prio_ch;
	r[5] = (uint8_t)(h->prio_ch >> 8);
	r[6] = h->prio_every;
	r[7] = h->cwid_every;
	r[8] = (uint8_t)((h->c_mr ? 1u : 0u) | (h->c_narrow ? 2u : 0u) | (h->c_low ? 4u : 0u) | (h->c_mod & 7u) << 3);
	r[9] = h->c_step;
	r[10] = h->c_squelch;
	r[11] = h->c_zone;
	r[12] = (uint8_t)h->c_ch;
	r[13] = (uint8_t)((uint16_t)h->c_ch >> 8);
	hxrec_put32(r + 14, h->c_freq);
	hxrec_put32(r + 18, h->c_tx);
	r[22] = (uint8_t)h->c_rxt;
	r[23] = (uint8_t)(h->c_rxt >> 8);
	r[24] = (uint8_t)h->c_txt;
	r[25] = (uint8_t)(h->c_txt >> 8);
	r[26] = h->lang;                     /* byte 26 was 0 in every record written before LANGUAGE: Portuguese */
	r[31] = hxrec_sum(r);
}

/* false: not ours (blank, from before 0.5, damaged): the defaults are left in h */
static inline bool hxrec_unpack(const uint8_t r[HXREC_LEN], HxRec_t *h)
{
	HxRec_t v;

	hxrec_defaults(h);
	if (r[0] != 'X' || r[1] != '5' || r[31] != hxrec_sum(r))
		return false;
	v = *h;
	for (unsigned i = 0; i < 3u; i++)
		v.slot[i] = (uint8_t)(r[2] >> (2u * i) & 3u);
	v.triple = (r[2] & 0x40u) != 0;
	v.active_c = (r[2] & 0x80u) != 0;
	v.layout = r[3] & 3u;
	v.lowpow = r[3] >> 2 & 3u;
	v.scan_list = r[3] >> 4 & 3u;
	v.prio_ch = (uint16_t)(r[4] | r[5] << 8);
	v.prio_every = r[6];
	v.cwid_every = r[7];
	v.c_mr = r[8] & 1u;
	v.c_narrow = (r[8] & 2u) != 0;
	v.c_low = (r[8] & 4u) != 0;
	v.c_mod = r[8] >> 3 & 7u;
	v.c_step = r[9];
	v.c_squelch = r[10];
	v.c_zone = r[11];
	v.c_ch = (int16_t)(uint16_t)(r[12] | r[13] << 8);
	v.c_freq = hxrec_u32(r + 14);
	v.c_tx = hxrec_u32(r + 18);
	v.c_rxt = (uint16_t)(r[22] | r[23] << 8);
	v.c_txt = (uint16_t)(r[24] | r[25] << 8);
	v.lang = r[26];
	/* a value out of its range is the default, one by one */
	for (unsigned i = 0; i < 3u; i++)
		if (v.slot[i] >= HX_SLOT_N)
			v.slot[i] = h->slot[i];
	if (v.layout >= HX_LAYOUT_N) v.layout = h->layout;
	if (v.lowpow >= HX_LOWPOW_N) v.lowpow = h->lowpow;
	if (v.scan_list >= HX_SCANL_N) v.scan_list = h->scan_list;
	if (v.prio_every >= HX_PRIO_N) v.prio_every = h->prio_every;
	if (v.cwid_every >= HX_CWID_N) v.cwid_every = h->cwid_every;
	if (v.c_squelch > 9u) v.c_squelch = h->c_squelch;
	if (v.c_ch < -1) v.c_ch = -1;
	if (v.lang >= HX_LANG_N) v.lang = h->lang;
	*h = v;
	return true;
}

static inline void hxrec_pack_call(const char *call, uint8_t r[HXREC_LEN])
{
	unsigned i = 0;

	for (unsigned k = 0; k < HXREC_LEN; k++)
		r[k] = 0;
	r[0] = 'C';
	for (; call && call[i] && i < HXREC_CALL_MAX; i++)
		r[1 + i] = (uint8_t)call[i];
	r[31] = hxrec_sum(r);
}

/* the callsign into call (HXREC_CALL_MAX + 1 bytes); "" when blank or damaged */
static inline bool hxrec_unpack_call(const uint8_t r[HXREC_LEN], char *call)
{
	unsigned i = 0;

	call[0] = 0;
	if (r[0] != 'C' || r[31] != hxrec_sum(r))
		return false;
	for (; i < HXREC_CALL_MAX && r[1 + i]; i++) {
		char c = (char)r[1 + i];
		if (c < 32 || c > 126) {
			call[0] = 0;
			return false;
		}
		call[i] = c;
	}
	call[i] = 0;
	return true;
}

#endif
