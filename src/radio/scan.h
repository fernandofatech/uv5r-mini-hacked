/* Open-UV5R-Mini: scanning, with the stock app's three resume modes (stock setting byte 0x0A).
 *
 *   TIME     stop on a signal, move on after 5 s even if it is still there
 *   CARRIER  stop on a signal, move on 2 s after it goes
 *   SEARCH   stop on the first signal and end the scan
 *
 * The VFO scans the stock scan range (setting bytes 0x2C-0x2F, whole MHz) in the VFO's step; channel mode scans the
 * channels with the scan flag. This file holds only the timing; app/app.c does the hops. The dwell per hop is our
 * own choice (the receiver needs a moment for the RSSI to settle), not taken from the stock app.
 */
#ifndef APP_SCAN_H
#define APP_SCAN_H

#include <stdbool.h>
#include <stdint.h>

typedef enum { SCAN_RESUME_TIME = 0, SCAN_RESUME_CARRIER = 1, SCAN_RESUME_SEARCH = 2 } ScanResume_t;
typedef enum { SCAN_IDLE = 0, SCAN_NONE, SCAN_HOP } ScanAction_t;

#define SCAN_DWELL_MS     60u
#define SCAN_PROBE_MS     120u   /* FM level hit with no hardware squelch opening yet; RF validation pending */
#define SCAN_CHECK_MS     300u   /* on a level hit: the chip's squelch and our debounce need more than a dwell to open */
#define SCAN_TIME_HOLD_MS 5000u
#define SCAN_CARRIER_MS   2000u

void         SCAN_Start(int dir, ScanResume_t mode, uint16_t tick_ms);
void         SCAN_SetTick(uint16_t tick_ms);   /* the time since the last SCAN_Tick, when ticks vary */
void         SCAN_Stop(void);
bool         SCAN_Active(void);
bool         SCAN_Holding(void);          /* stopped on a signal */
int          SCAN_Dir(void);
void SCAN_SetDir(int dir);     /* the way it goes, without a new start: a stop on a signal stays until SCAN_Skip */
void         SCAN_Skip(void);             /* not holding any more: the caller hops */
void         SCAN_Found(bool fm);         /* FM starts at SCAN_PROBE_MS; other modes keep SCAN_CHECK_MS */
void         SCAN_Carrier(void);          /* any hardware squelch opening preserves the full check, even if it fades */
/* Every tick, with the squelch state after the last hop: SCAN_HOP = move to the next frequency or channel now;
 * SCAN_IDLE = not scanning (also right after a SEARCH stop). */
ScanAction_t SCAN_Tick(bool open);

/* Hacked Edition 0.5: what the scan found, for its screen. Each stop on a signal is a hit: the same frequency again
 * counts up and moves to the top; a new one takes the place of the oldest. Most recent first. */
#define SCAN_HITS 4u
typedef struct {
	uint32_t freq;                        /* 10 Hz */
	int16_t  ch;                          /* the channel, 0-based, or -1 in the VFO */
	uint8_t  n;                           /* how many stops, up to 255 */
} ScanHit_t;
void             SCAN_HitsClear(void);
void             SCAN_Hit(uint32_t freq, int ch);
unsigned         SCAN_HitCount(void);
const ScanHit_t *SCAN_HitAt(unsigned i);   /* 0 = the latest; 0 past the end */
const ScanHit_t *SCAN_Hits(void);         /* all of them, SCAN_HitCount() in use */

/* Which channels a channel scan goes over (SCAN LIST): ZONA the side's zone (its channels with the scan flag, all of
 * them when none has it: scan_next's second pass), LISTA every channel with the scan flag in any zone, TODOS every
 * filled channel. pass: scan_next's 0 or 1 (1 only in ZONA). */
enum { SCAN_LIST_ZONE = 0, SCAN_LIST_FLAGGED, SCAN_LIST_ALL, SCAN_LIST_N };
bool SCAN_ListWants(uint8_t list, unsigned pass, bool in_zone, bool flagged);

#endif
