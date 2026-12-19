/* PC test of the 0.5 settings records (app/hxrec.h): a radio coming from 0.4 has them blank and gets the defaults,
 * damaged ones are not believed, the values go round, and the two records sit in places nothing else uses, away
 * from the stock logs. tests/hxrec_host.py builds and runs it (it also checks the stock record is unchanged). */
#include <stdio.h>
#include <string.h>
#include "app/hxrec.h"

static int fails, passed;
#define OK(c, ...) do { if (c) passed++; else { fails++; printf("FAIL: " __VA_ARGS__); printf("\n"); } } while (0)

int main(void)
{
	uint8_t r[HXREC_LEN];
	HxRec_t h, d, g;
	char call[HXREC_CALL_MAX + 1];

	hxrec_defaults(&d);
	OK(d.slot[2] == HX_SLOT_ON && !d.triple && !d.active_c && d.layout == HX_LAYOUT_CARDS && d.lowpow == HX_LOWPOW_AUTO
	   && d.scan_list == 0 && !d.prio_ch && d.c_ch == -1 && !d.c_freq, "the defaults: as 0.4 (two slots, cards)");
	memset(r, 0xFF, sizeof r);
	OK(!hxrec_unpack(r, &h) && !memcmp(&h, &d, sizeof h), "blank flash (from 0.4): the defaults");
	memset(r, 0, sizeof r);
	OK(!hxrec_unpack(r, &h) && !memcmp(&h, &d, sizeof h), "zeros: the defaults");
	OK(!hxrec_unpack_call((memset(r, 0xFF, sizeof r), r), call) && !call[0], "blank: no callsign (CW ID sends nothing)");

	h = d;
	h.slot[1] = HX_SLOT_MUTE;
	h.slot[2] = HX_SLOT_OFF;
	h.triple = true;
	h.active_c = true;
	h.layout = HX_LAYOUT_SPECTRUM;
	h.lowpow = HX_LOWPOW_ON;
	h.scan_list = 2;
	h.prio_ch = 13;
	h.prio_every = 4;
	h.cwid_every = 5;
	h.c_mr = true;
	h.c_narrow = true;
	h.c_low = true;
	h.c_mod = 2;
	h.c_step = 7;
	h.c_squelch = 5;
	h.c_zone = 3;
	h.c_ch = 998;
	h.c_freq = 43950000u;
	h.c_tx = 43450000u;
	h.c_rxt = 885;
	h.c_txt = 0x8023;
	h.lang = 2;
	hxrec_pack(&h, r);
	OK(hxrec_unpack(r, &g) && !memcmp(&g, &h, sizeof g), "packed and read back: the same");
	OK(r[26] == 2, "LANGUAGE in byte 26");
	{
		/* a record written by a 0.5 build before LANGUAGE: byte 26 was 0, so Portuguese, and the rest is kept */
		uint8_t o[HXREC_LEN];
		HxRec_t k;
		memcpy(o, r, sizeof o);
		o[26] = 0;
		o[31] = hxrec_sum(o);
		OK(hxrec_unpack(o, &k) && k.lang == 0 && k.prio_ch == 13 && k.c_freq == 43950000u && k.triple,
		   "a record without LANGUAGE: Portuguese, every other setting kept");
		o[26] = 7;
		o[31] = hxrec_sum(o);
		OK(hxrec_unpack(o, &k) && k.lang == 0 && k.prio_ch == 13, "a language out of range: Portuguese");
	}
	OK(d.lang == 0, "the default language: Portuguese, as every radio before 0.5");
	r[14] ^= 1;
	OK(!hxrec_unpack(r, &g) && !memcmp(&g, &d, sizeof g), "a changed byte: the check fails, the defaults");
	hxrec_pack(&h, r);
	r[2] = 0xFF;
	r[3] = 0xFF;
	r[6] = r[7] = 0xFF;
	r[10] = 0xFF;
	r[31] = hxrec_sum(r);
	OK(hxrec_unpack(r, &g) && g.slot[0] == d.slot[0] && g.layout == d.layout && g.lowpow == d.lowpow
	   && g.scan_list == d.scan_list && g.prio_every == d.prio_every && g.cwid_every == d.cwid_every
	   && g.c_squelch == d.c_squelch && g.c_freq == h.c_freq, "values out of range: each its default");

	hxrec_pack_call("PY2ABC", r);
	OK(hxrec_unpack_call(r, call) && !strcmp(call, "PY2ABC"), "the callsign goes round");
	hxrec_pack_call("PY2ABCDEFGHIJ", r);
	OK(hxrec_unpack_call(r, call) && strlen(call) == HXREC_CALL_MAX, "cut at 10 characters");
	hxrec_pack_call("", r);
	OK(hxrec_unpack_call(r, call) && !call[0], "cleared: empty");
	r[5] = 0x07;
	r[31] = hxrec_sum(r);
	OK(hxrec_unpack_call(r, call) && !call[0], "an empty callsign with junk after its end stays empty");
	hxrec_pack_call("PY2ABC", r);
	r[2] = 0x01;
	r[31] = hxrec_sum(r);
	OK(!hxrec_unpack_call(r, call) && !call[0], "a control character: not believed");

	/* where: our block (0xA800-0xAFFF, 32 byte records), records 11 and 12, nothing else's */
	OK(HXREC_AT == 0xA960u && HXREC_CALL == 0xA980u, "records 11 and 12");
	OK(HXREC_AT % 32u == 0 && HXREC_CALL % 32u == 0 && HXREC_AT >= 0xA800u && HXREC_CALL + 32u <= 0xB000u, "inside STORE_LO-STORE_HI");
	OK(HXREC_AT >= 0xA960u, "after the name (0xA800), AES TEXT (0xA820-0xA8FF), MODE_REC (0xA900), the battery (0xA920), home (0xA940)");
	OK(HXREC_CALL + 32u <= 0xAF80u, "before POWER TEST's records (0xAF80)");
	printf("%d checks passed, %d failed\n", passed, fails);
	printf(fails ? "FAILED\n" : "ALL OK\n");
	return fails != 0;
}
