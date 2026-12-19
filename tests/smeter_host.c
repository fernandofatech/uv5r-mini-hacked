/* The top bar's S-meter (src/ui/smeter.c) on the PC: steady with dual watch and on noise, quick on a signal.
 * Run by tests/smeter_host.py. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ui/smeter.h"

static int bad;
#define CHECK(c, ...) do { if (!(c)) { bad++; printf("FAIL  " __VA_ARGS__); printf("\n"); } } while (0)

/* the S-units as v0.2 drew them (UI_FormatSUnits), for the same levels */
static const char *old_text(char *b, int dbm, int hf)
{
	int s9 = hf ? -73 : -93, over = dbm - s9;
	if (over <= 0) {
		int s = 9 + (over - 5) / 6;
		snprintf(b, 6, "S%d", s < 0 ? 0 : s);
		return b;
	}
	over = over / 10 * 10;
	if (!over)
		return strcpy(b, "S9");
	snprintf(b, 6, "S9+%d", over > 60 ? 60 : over);
	return b;
}

static unsigned rnd(void)
{
	static unsigned x = 12345u;
	x = x * 1103515245u + 12345u;
	return x >> 16;
}

typedef struct {
	SMeter_t m;
	char     text[6];
	unsigned changes, ms, last_change_ms, fastest;   /* fastest: least time between two changes */
} Run_t;

static void start(Run_t *r)
{
	memset(r, 0, sizeof *r);
	SMETER_Reset(&r->m);
	r->fastest = 1000000u;
}

static int step(Run_t *r, int dbm, int valid, int open, int quiet)
{
	char before[6];
	strcpy(before, r->text);
	int ch = SMETER_Step(&r->m, r->text, dbm, valid, open, quiet, 0, 10);
	r->ms += 10;
	CHECK(ch == (strcmp(before, r->text) != 0), "the return value says whether the text changed (%s -> %s)", before, r->text);
	if (ch) {
		if (r->changes && r->ms - r->last_change_ms < r->fastest)
			r->fastest = r->ms - r->last_change_ms;
		r->changes++;
		r->last_change_ms = r->ms;
	}
	return ch;
}

int main(void)
{
	Run_t r;
	char a[6], b[6];

	/* 1. the units and texts are v0.2's */
	for (int hf = 0; hf < 2; hf++)
		for (int d = -170; d <= 10; d++) {
			SMETER_Text(a, SMETER_Unit(d, hf));
			old_text(b, d, hf);
			CHECK(!strcmp(a, b), "%d dBm%s: %s, v0.2 drew %s", d, hf ? " HF" : "", a, b);
		}
	CHECK(!strcmp(SMETER_Text(a, 0xFF), ""), "no unit: no text");

	/* 2. the report: dual watch on, squelch closed, the reading jumping S6/S7 at every tick (the side switches and
	 * the reading after a retune is not settled). Nothing is shown and nothing changes. */
	start(&r);
	for (int t = 0; t < 1000; t++) {
		int peek = (t / 10) % 5 == 4;   /* 100 ms of every 500 ms on the other side */
		step(&r, peek ? -40 : (t & 1) ? -101 : -108, !peek, 0, 1);
	}
	CHECK(r.text[0] == 0, "dual watch, squelch closed: nothing shown, not the noise (%s)", r.text);
	CHECK(r.changes == 0, "dual watch, squelch closed: %u changes in 10 s, want 0", r.changes);

	/* 3. one side, squelch closed: the noise floor shows, dim, and does not swing between two units */
	start(&r);
	for (int t = 0; t < 2000; t++)
		step(&r, -105 + (int)(rnd() % 6) - 3, 1, 0, 0);   /* -108..-103: the mean is on the S6/S7 edge */
	CHECK(r.text[0] == 'S', "one side: the noise floor is shown (%s)", r.text);
	CHECK(r.changes <= 2, "one side, noise of +-3 dB on a unit's edge: %u changes in 20 s, want at most 2", r.changes);

	/* 4. a signal opens the squelch: shown at once, at its level */
	start(&r);
	for (int t = 0; t < 100; t++)
		step(&r, -110, 1, 0, 1);
	CHECK(step(&r, -78, 1, 1, 1) && !strcmp(r.text, "S9+10"), "the squelch opens on -78 dBm: S9+10 at once (%s)", r.text);
	CHECK(r.m.open, "open is kept");

	/* 5. a fading FM signal (+-6 dB every tick around -85 dBm): at most 4 changes a second, never under 250 ms apart */
	start(&r);
	for (int t = 0; t < 1000; t++)
		step(&r, -85 + (int)(rnd() % 13) - 6, 1, 1, 1);
	CHECK(r.fastest >= SMETER_WINDOW_MS, "fading signal: two changes %u ms apart, want at least %u", r.fastest, SMETER_WINDOW_MS);
	CHECK(r.changes <= 10, "fading signal: %u changes in 10 s, want at most 10", r.changes);

	/* 6. the signal goes from S9+30 to the noise with the squelch open: falls 3 dB a window (12 dB/s), not at once */
	start(&r);
	for (int t = 0; t < 50; t++)
		step(&r, -63, 1, 1, 0);
	CHECK(!strcmp(r.text, "S9+30"), "strong signal: S9+30 (%s)", r.text);
	for (int t = 0; t < 25; t++)
		step(&r, -125, 1, 1, 0);
	CHECK(r.m.level >= -63 - SMETER_FALL_DB, "one window after the drop the level fell %d dB, at most %d", -63 - r.m.level, SMETER_FALL_DB);
	for (int t = 0; t < 600; t++)
		step(&r, -125, 1, 1, 0);
	CHECK(!strcmp(r.text, "S4"), "after 6 s it reads the new level: S4 (%s)", r.text);

	/* 7. dual watch: the squelch closes; the last value stays, dim, for SMETER_HOLD_MS, then nothing */
	start(&r);
	for (int t = 0; t < 50; t++)
		step(&r, -80, 1, 1, 1);
	CHECK(!strcmp(r.text, "S9+10"), "receiving: S9+10 (%s)", r.text);
	step(&r, -115, 1, 0, 1);
	CHECK(!r.m.open && !strcmp(r.text, "S9+10"), "just closed: the value is kept (%s)", r.text);
	for (unsigned t = 0; t < SMETER_HOLD_MS / 10u - 30u; t++)
		step(&r, -115, 1, 0, 1);
	CHECK(!strcmp(r.text, "S9+10"), "closed for less than the hold: kept (%s)", r.text);
	for (int t = 0; t < 60; t++)
		step(&r, -115, 1, 0, 1);
	CHECK(r.text[0] == 0, "after the hold: nothing (%s)", r.text);

	/* 8. readings while dual watch looks at the other side are not used */
	start(&r);
	for (int t = 0; t < 50; t++)
		step(&r, -100, 1, 1, 1);
	strcpy(a, r.text);
	for (int t = 0; t < 300; t++)
		step(&r, -30, 0, 1, 1);
	CHECK(!strcmp(a, r.text), "other side's readings ignored (%s, then %s)", a, r.text);

	/* 9. after a reset nothing is shown until there is a reading */
	SMETER_Reset(&r.m);
	SMETER_Step(&r.m, r.text, -100, 0, 0, 0, 0, 10);
	CHECK(r.text[0] == 0, "after a reset: nothing (%s)", r.text);

	/* 10. Hacked Edition 0.3: the card's 20 segments follow the steady unit, the peak mark holds 2 s */
	CHECK(SMETER_Segs(0xFF) == 0 && SMETER_Segs(0) == 0 && SMETER_Segs(5) == 10 && SMETER_Segs(9) == 18
	      && SMETER_Segs(10) == 19 && SMETER_Segs(11) == 20 && SMETER_Segs(15) == 20, "segments of each unit");
	start(&r);
	for (int t = 0; t < 50; t++)
		step(&r, -73, 1, 1, 1);           /* S9+20: all 20 */
	CHECK(SMETER_Segs(r.m.unit) == 20 && r.m.peak == 20, "a strong signal: 20 segments and the mark at 20 (%u)", r.m.peak);
	for (int t = 0; t < 120; t++)
		step(&r, -121, 1, 1, 1);          /* S5 now, still open: the level falls 3 dB a window */
	CHECK(r.m.peak == 20, "1.2 s after the fall: the mark is still at 20 (%u)", r.m.peak);
	for (int t = 0; t < 250; t++)
		step(&r, -121, 1, 1, 1);
	CHECK(r.m.peak == SMETER_Segs(r.m.unit) && r.m.peak < 20, "later: the mark has come down to the level (%u, unit %u)",
	      r.m.peak, r.m.unit);
	for (int t = 0; t < 30; t++)
		step(&r, -115, 1, 0, 1);
	for (unsigned t = 0; t < SMETER_HOLD_MS / 10u + 60u; t++)
		step(&r, -115, 1, 0, 1);
	CHECK(r.text[0] == 0 && r.m.peak == 0, "dual watch, squelch closed: no text, no segments, no mark (%u)", r.m.peak);
	{
		/* a level on the edge of two units keeps its segments as it keeps its text: no flicker */
		unsigned seg_changes = 0;
		uint8_t was;
		start(&r);
		for (int t = 0; t < 50; t++)
			step(&r, -102, 1, 1, 0);
		was = SMETER_Segs(r.m.unit);
		for (int t = 0; t < 1000; t++) {
			step(&r, -102 + (int)(rnd() % 5u) - 2, 1, 1, 0);
			if (SMETER_Segs(r.m.unit) != was) {
				seg_changes++;
				was = SMETER_Segs(r.m.unit);
			}
		}
		CHECK(seg_changes <= 4, "on an edge: the segments changed %u times in 10 s", seg_changes);
	}

	printf(bad ? "smeter_host: %d FAILED\n" : "smeter_host: all passed\n", bad);
	return bad != 0;
}
