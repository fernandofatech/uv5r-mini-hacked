/* Open-UV5R-Mini: dual watch timing (stock setting 0x04). app/app.c does the tuning; this decides when.
 *
 * Active side without a signal for 300 ms: listen on the other side for 200 ms. The first 40 ms after the retune are
 * ignored (the RSSI and the chip's squelch still show the old side). A signal there holds the radio on that side
 * until it has been gone for 2 s; a signal on
 * the active side keeps it there for 2 s more, a transmission for 0.5 s (Sean: 2 s for both 2026-11-28, too long after
 * transmitting 2026-11-29). "Signal" is a carrier
 * (RADIO_Carrier), not the full squelch: the tone detector needs a couple of hundred ms to lock, and swapping sides
 * restarts it (radio, 2026-11-22: with the full squelch and a 100 ms peek, tones never opened and the other side never
 * received). The timing is our own choice; the stock app's is not traced yet.
 *
 * Hacked Edition 0.5, triple watch: the same receiver looks at up to two other slots (DW_SetWatch). With both watched
 * the cycle is active, other, active, third: TW_ACTIVE_MS on the active slot, TW_PEEK_MS on each watched one, of which
 * DW_SETTLE_MS are thrown away. The 40 ms come from radio/radio.c: RADIO_Apply sets s_settle = 4 (four 10 ms steps the
 * squelch is not believed after a retune), so 120 ms leave 80 ms of looking for a carrier. Each watched slot is then
 * looked at every 2 x (250 + 120) = 740 ms. With one slot watched the timing is the dual watch's above, unchanged.
 *
 * The priority channel (PRIO_*): while scanning or listening, every period it is looked at for PRIO_PEEK_MS (the same
 * 40 ms thrown away); a carrier there holds the radio on it until it has been gone for DW_HANG_MS. Pure logic, no
 * radio calls (tests/watch_host.py). */
#ifndef APP_DUALWATCH_H
#define APP_DUALWATCH_H

#include <stdbool.h>
#include <stdint.h>

#define DW_ACTIVE_MS 300u
#define DW_PEEK_MS   200u
#define DW_SETTLE_MS 40u
#define DW_HANG_MS   2000u
#define DW_AFTER_MS  2000u
#define DW_AFTER_TX_MS 500u
#define TW_ACTIVE_MS 250u
#define TW_PEEK_MS   120u

/* the watched slots, relative to the active one */
#define DW_OTHER 1u                      /* the other of A and B (A when C is the active one) */
#define DW_THIRD 2u                      /* the slot left */

typedef enum { DW_NONE = 0, DW_BEGIN, DW_END, DW_HELD } DwAction_t;

void       DW_Reset(void);                 /* back on the active side (after dual watch was ended) */
bool       DW_Peeking(void);
bool       DW_Held(void);                  /* peeking and the other side has a signal */
void       DW_Pause(void);                 /* transmitting on the active side: stay DW_AFTER_TX_MS once it ends */
void       DW_HoldOther(void);             /* transmitted on the other side, tuned to it by the caller: listen there DW_AFTER_TX_MS */
bool       DW_Waiting(void);               /* paused on the active side after a signal or a transmission */
/* Which slots are watched: DW_OTHER and/or DW_THIRD (0: none, the same as dual watch off). Starts as DW_OTHER. */
void       DW_SetWatch(uint8_t mask);
uint8_t    DW_Watch(void);
/* While peeking (from DW_BEGIN on): DW_OTHER or DW_THIRD, the slot to tune. */
uint8_t    DW_Target(void);
/* Every tick. busy: something needs the active side (PTT, scan, entry, menu). open: a carrier now. */
DwAction_t DW_Tick(bool enabled, bool busy, bool open, uint16_t tick_ms);

/* ---- the priority channel */
#define PRIO_PEEK_MS 120u
typedef enum { PRIO_NONE = 0, PRIO_BEGIN, PRIO_END, PRIO_HELD } PrioAction_t;
void         PRIO_Reset(void);             /* nothing pending: the period starts again */
bool         PRIO_Peeking(void);
bool         PRIO_Held(void);
/* Every tick. period_ms 0: off. busy: not now (PTT, a signal on the active side, a menu); a peek going on ends at
 * once and the period starts again. open: a carrier now (on the priority channel while peeking). */
PrioAction_t PRIO_Tick(uint32_t period_ms, bool busy, bool open, uint16_t tick_ms);

#endif
