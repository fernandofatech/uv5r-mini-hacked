/* PC test of the Hacked Edition 0.5 watch (radio/dualwatch.c): dual watch as before, triple watch A, B, A, C with
 * 250 / 120 ms, the 40 ms after a retune ignored, a held slot, the priority channel's period and hold; and the scan's
 * hits and lists (radio/scan.c). tests/watch_host.py builds and runs it. */
#include <stdio.h>
#include "radio/dualwatch.h"
#include "radio/scan.h"

static int fails, passed;
#define OK(c, ...) do { if (c) passed++; else { fails++; printf("FAIL: " __VA_ARGS__); printf("\n"); } } while (0)

static unsigned run(unsigned ms, bool open, DwAction_t want, unsigned *at)   /* ticks of 10 ms until want */
{
	for (unsigned t = 10; t <= ms; t += 10)
		if (DW_Tick(true, false, open, 10) == want) {
			*at = t;
			return 1;
		}
	return 0;
}

int main(void)
{
	unsigned at = 0;

	/* dual watch: unchanged, 300 ms on the active side, 200 ms on the other */
	DW_Reset();
	DW_SetWatch(DW_OTHER);
	OK(run(1000, false, DW_BEGIN, &at) && at == DW_ACTIVE_MS && DW_Target() == DW_OTHER, "dual: peek at 300 ms (%u)", at);
	OK(run(1000, false, DW_END, &at) && at == DW_PEEK_MS, "dual: back after 200 ms (%u)", at);
	OK(run(1000, false, DW_BEGIN, &at) && DW_Target() == DW_OTHER, "dual: always the other slot");
	DW_Reset();

	/* triple watch: 250 ms active, 120 ms each watched, A B A C */
	DW_SetWatch(DW_OTHER | DW_THIRD);
	{
		uint8_t seq[6];
		unsigned t_act = 0, t_peek = 0, ok = 1;
		for (int i = 0; i < 6; i++) {
			ok &= run(2000, false, DW_BEGIN, &t_act);
			seq[i] = DW_Target();
			OK(t_act == TW_ACTIVE_MS, "triple: active slot 250 ms (%u)", t_act);
			ok &= run(2000, false, DW_END, &t_peek);
			OK(t_peek == TW_PEEK_MS, "triple: watched slot 120 ms (%u)", t_peek);
		}
		OK(ok, "triple: the cycle runs");
		OK(seq[0] != seq[1] && seq[0] == seq[2] && seq[1] == seq[3] && seq[4] == seq[0],
		   "triple: the watched slots in turn (A B A C): %u %u %u %u", seq[0], seq[1], seq[2], seq[3]);
		OK(TW_PEEK_MS > DW_SETTLE_MS + 60u, "triple: a peek looks for 80 ms after the 40 ms settle");
		OK(2u * (TW_ACTIVE_MS + TW_PEEK_MS) <= 750u, "triple: each watched slot looked at every 740 ms or less");
	}
	/* a carrier in the first 40 ms is the old slot's; after it, held, and back 2 s after it goes */
	DW_Reset();
	run(2000, false, DW_BEGIN, &at);
	{
		DwAction_t a = DW_NONE;
		for (int i = 0; i < 3; i++)
			a = DW_Tick(true, false, true, 10);
		OK(a == DW_NONE && !DW_Held(), "triple: a carrier in the first 40 ms is ignored");
		OK(DW_Tick(true, false, true, 10) == DW_HELD && DW_Held(), "triple: a carrier after it holds the slot");
		unsigned ends = 0;
		for (int i = 0; i < 199; i++)
			ends += DW_Tick(true, false, false, 10) == DW_END;
		OK(!ends && DW_Held() && DW_Tick(true, false, false, 10) == DW_END, "triple: held 2 s after the carrier goes");
	}
	/* busy and off */
	run(2000, false, DW_BEGIN, &at);
	OK(DW_Tick(true, true, false, 10) == DW_END && !DW_Peeking(), "busy: back on the active slot at once");
	DW_SetWatch(0);
	OK(!run(3000, false, DW_BEGIN, &at), "nothing watched: no peek");
	DW_SetWatch(DW_THIRD);
	OK(run(1000, false, DW_BEGIN, &at) && DW_Target() == DW_THIRD && at == DW_ACTIVE_MS, "only C watched: C at 300 ms");
	DW_Reset();
	DW_SetWatch(DW_OTHER);

	/* priority: every period, a 120 ms look, held while it has a carrier and 2 s after */
	PRIO_Reset();
	{
		unsigned t = 0, begin = 0, ends = 0;
		for (t = 10; t <= 3000 && !begin; t += 10)
			begin = PRIO_Tick(3000, false, false, 10) == PRIO_BEGIN ? t : 0;
		OK(begin == 3000 && PRIO_Peeking(), "priority: first look after the period (%u)", begin);
		for (t = 10; t <= 120; t += 10)
			ends += PRIO_Tick(3000, false, false, 10) == PRIO_END ? t : 0;
		OK(ends == PRIO_PEEK_MS && !PRIO_Peeking(), "priority: a quiet look lasts 120 ms (%u)", ends);
		for (t = 10; t <= 3000; t += 10)
			if (PRIO_Tick(3000, false, false, 10) == PRIO_BEGIN)
				break;
		OK(PRIO_Peeking(), "priority: looked at again a period later");
		OK(PRIO_Tick(3000, false, true, 10) == PRIO_NONE, "priority: a carrier in the first 40 ms is the old one's");
		PRIO_Tick(3000, false, true, 10);
		PRIO_Tick(3000, false, true, 10);
		OK(PRIO_Tick(3000, false, true, 10) == PRIO_HELD && PRIO_Held(), "priority: a carrier holds it");
		ends = 0;
		for (t = 10; t < 2000; t += 10)
			ends += PRIO_Tick(3000, false, false, 10) == PRIO_END;
		OK(!ends && PRIO_Tick(3000, false, false, 10) == PRIO_END, "priority: back 2 s after the carrier goes");
		for (t = 10; t <= 2990; t += 10)
			OK(PRIO_Tick(3000, t == 1000, false, 10) != PRIO_BEGIN, "priority: busy starts the period again");
		OK(PRIO_Tick(0, false, false, 10) == PRIO_NONE && !PRIO_Peeking(), "priority: period 0 is off");
	}

	/* scan hits: latest first, the same counted, the oldest dropped */
	SCAN_HitsClear();
	SCAN_Hit(14552000u, -1);
	SCAN_Hit(43950000u, 7);
	SCAN_Hit(14552000u, -1);
	OK(SCAN_HitCount() == 2 && SCAN_HitAt(0)->freq == 14552000u && SCAN_HitAt(0)->n == 2 && SCAN_HitAt(1)->ch == 7,
	   "hits: the same one counts and comes first");
	for (uint32_t f = 1; f <= 5; f++)
		SCAN_Hit(14500000u + f * 1250u, -1);
	OK(SCAN_HitCount() == SCAN_HITS && SCAN_HitAt(0)->freq == 14506250u && !SCAN_HitAt(SCAN_HITS), "hits: four kept, latest first");
	/* lists */
	OK(SCAN_ListWants(SCAN_LIST_ZONE, 0, true, true) && !SCAN_ListWants(SCAN_LIST_ZONE, 0, false, true)
	   && !SCAN_ListWants(SCAN_LIST_ZONE, 0, true, false) && SCAN_ListWants(SCAN_LIST_ZONE, 1, true, false),
	   "list ZONA: the zone's flagged channels, all of the zone on the second pass");
	OK(SCAN_ListWants(SCAN_LIST_FLAGGED, 0, false, true) && !SCAN_ListWants(SCAN_LIST_FLAGGED, 0, true, false)
	   && !SCAN_ListWants(SCAN_LIST_FLAGGED, 1, true, true), "list LISTA: flagged channels in any zone");
	OK(SCAN_ListWants(SCAN_LIST_ALL, 0, false, false) && !SCAN_ListWants(SCAN_LIST_ALL, 1, true, true),
	   "list TODOS: every filled channel");

	printf("%d checks passed, %d failed\n", passed, fails);
	printf(fails ? "FAILED\n" : "ALL OK\n");
	return fails != 0;
}
