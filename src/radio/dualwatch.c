/* Open-UV5R-Mini: dual and triple watch timing, the priority channel. See radio/dualwatch.h. */
#include "radio/dualwatch.h"

static bool s_peek, s_held, s_after;       /* s_after: the active side had a signal or transmitted */
static uint32_t s_ms, s_wait, s_hang = DW_HANG_MS;   /* how long to stay: on the active side, on the other */
static uint8_t s_mask = DW_OTHER, s_target = DW_OTHER, s_last = DW_THIRD;

/* the pause after a signal outlives it: a key or a menu doesn't end it early */
void DW_Reset(void) { s_peek = s_held = false; s_ms = 0; }
void DW_Pause(void) { s_after = true; s_ms = 0; s_wait = DW_AFTER_TX_MS; }
void DW_HoldOther(void) { s_peek = s_held = true; s_after = false; s_ms = 0; s_hang = DW_AFTER_TX_MS; s_target = DW_OTHER; }
bool DW_Waiting(void) { return s_after; }
bool DW_Peeking(void) { return s_peek; }
bool DW_Held(void) { return s_peek && s_held; }
void DW_SetWatch(uint8_t mask) { s_mask = mask & (DW_OTHER | DW_THIRD); }
uint8_t DW_Watch(void) { return s_mask; }
uint8_t DW_Target(void) { return s_target; }

static bool triple(void) { return s_mask == (DW_OTHER | DW_THIRD); }

DwAction_t DW_Tick(bool enabled, bool busy, bool open, uint16_t tick_ms)
{
	if (!enabled || busy || !s_mask) {
		bool was = s_peek;
		DW_Reset();
		return was ? DW_END : DW_NONE;
	}
	s_ms += tick_ms;
	if (!s_peek) {
		if (open) {
			s_after = true;
			s_ms = 0;
			s_wait = DW_AFTER_MS;
		} else if (s_ms >= (s_after ? s_wait : triple() ? TW_ACTIVE_MS : DW_ACTIVE_MS)) {
			s_after = false;
			s_peek = true;
			s_held = false;
			s_ms = 0;
			s_hang = DW_HANG_MS;
			/* A, B, A, C: the watched slots in turn */
			s_target = triple() ? (s_last == DW_OTHER ? DW_THIRD : DW_OTHER) : s_mask;
			s_last = s_target;
			return DW_BEGIN;
		}
		return DW_NONE;
	}
	if (open && !s_held && s_ms < DW_SETTLE_MS)
		open = false;                    /* just retuned: the RSSI and squelch still show the old side */
	if (open) {
		bool first = !s_held;
		s_held = true;
		s_ms = 0;
		s_hang = DW_HANG_MS;
		return first ? DW_HELD : DW_NONE;
	}
	if (s_ms >= (s_held ? s_hang : triple() ? TW_PEEK_MS : DW_PEEK_MS)) {
		DW_Reset();
		return DW_END;
	}
	return DW_NONE;
}

/* ---- the priority channel */
static bool s_ppeek, s_pheld;
static uint32_t s_pms;

void PRIO_Reset(void) { s_ppeek = s_pheld = false; s_pms = 0; }
bool PRIO_Peeking(void) { return s_ppeek; }
bool PRIO_Held(void) { return s_ppeek && s_pheld; }

PrioAction_t PRIO_Tick(uint32_t period_ms, bool busy, bool open, uint16_t tick_ms)
{
	if (!period_ms || busy) {
		bool was = s_ppeek;
		s_ppeek = s_pheld = false;
		if (was || !period_ms)
			s_pms = 0;                   /* a whole period from here: no peek right after a signal */
		return was ? PRIO_END : PRIO_NONE;
	}
	s_pms += tick_ms;
	if (!s_ppeek) {
		if (s_pms < period_ms)
			return PRIO_NONE;
		s_ppeek = true;
		s_pheld = false;
		s_pms = 0;
		return PRIO_BEGIN;
	}
	if (open && !s_pheld && s_pms < DW_SETTLE_MS)
		open = false;                    /* the old frequency's RSSI and squelch for 40 ms */
	if (open) {
		bool first = !s_pheld;
		s_pheld = true;
		s_pms = 0;
		return first ? PRIO_HELD : PRIO_NONE;
	}
	if (s_pms >= (s_pheld ? DW_HANG_MS : PRIO_PEEK_MS)) {
		s_ppeek = s_pheld = false;
		s_pms = 0;
		return PRIO_END;
	}
	return PRIO_NONE;
}
