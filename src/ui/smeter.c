/* Hacked Edition: the S-meter on the main screen's top bar (ui/smeter.h). No hardware here: tests/smeter_host.py runs it
 * on the PC. */
#include "ui/smeter.h"

void SMETER_Reset(SMeter_t *m)
{
	m->sum = 0;
	m->level = SMETER_NONE;
	m->ms = 0;
	m->hold = 0;
	m->n = 0;
	m->unit = 0xFF;
	m->open = false;
	m->peak = 0;
	m->peak_ms = 0;
}

uint8_t SMETER_Segs(uint8_t unit)
{
	if (unit == 0xFF)
		return 0;
	if (unit <= 9u)
		return (uint8_t)(2u * unit);
	return unit == 10u ? 19u : (uint8_t)SMETER_SEGS;
}

/* the peak mark: up at once with the level, down to it SMETER_PEAK_MS after the last rise */
static void peak_step(SMeter_t *m, uint16_t ms)
{
	uint8_t seg = SMETER_Segs(m->unit);

	if (m->unit == 0xFF) {
		m->peak = 0;
		m->peak_ms = 0;
	} else if (seg > m->peak || (seg == m->peak && m->peak_ms)) {
		m->peak = seg;                   /* a new peak, or the level still at it: held from now */
		m->peak_ms = SMETER_PEAK_MS;
	} else if (m->peak_ms > ms) {
		m->peak_ms = (uint16_t)(m->peak_ms - ms);
	} else {
		m->peak = seg;
		m->peak_ms = 0;
	}
}

uint8_t SMETER_Unit(int dbm, bool hf)
{
	int over = dbm - (hf ? -73 : -93);

	if (over <= 0) {
		int s = 9 + (over - 5) / 6;
		return (uint8_t)(s < 0 ? 0 : s);
	}
	over /= 10;
	return (uint8_t)(9 + (over > 6 ? 6 : over));
}

char *SMETER_Text(char *b, uint8_t unit)
{
	b[0] = 0;
	if (unit == 0xFF)
		return b;
	b[0] = 'S';
	b[1] = (char)('0' + (unit > 9 ? 9 : unit));
	b[2] = 0;
	if (unit > 9) {
		b[2] = '+';
		b[3] = (char)('0' + (unit - 9));
		b[4] = '0';
		b[5] = 0;
	}
	return b;
}

/* the unit for the level, one unit lower only 2 dB under that unit's edge */
static uint8_t settle(const SMeter_t *m, bool hf)
{
	uint8_t u = SMETER_Unit(m->level, hf);

	if (m->unit != 0xFF && u < m->unit && SMETER_Unit(m->level + 2, hf) >= m->unit)
		return m->unit;
	return u;
}

bool SMETER_Step(SMeter_t *m, char *text, int dbm, bool valid, bool open, bool quiet, bool hf, uint16_t ms)
{
	uint8_t was = m->unit;

	if (valid && open && !m->open) {    /* the squelch opened: show the signal now */
		m->level = (int16_t)dbm;
		m->sum = 0;
		m->n = 0;
		m->ms = 0;
		m->hold = 0;
		m->open = true;
		m->unit = SMETER_Unit(dbm, hf);
	} else {
		if (valid) {
			if (m->open && !open)
				m->hold = SMETER_HOLD_MS;
			m->open = open;
			if (m->n < 0xFFu) {
				m->sum += dbm;
				m->n++;
			}
		}
		m->hold = m->hold > ms ? (uint16_t)(m->hold - ms) : 0;
		m->ms = (uint16_t)(m->ms + ms);
		if (m->ms >= SMETER_WINDOW_MS) {
			m->ms = 0;
			if (m->n) {
				int avg = (int)(m->sum / m->n);
				if (m->level == SMETER_NONE || avg >= m->level)
					m->level = (int16_t)avg;
				else
					m->level = (int16_t)(avg > m->level - SMETER_FALL_DB ? avg : m->level - SMETER_FALL_DB);
				m->sum = 0;
				m->n = 0;
			}
			if (m->level != SMETER_NONE) {
				if (m->open || !quiet)
					m->unit = settle(m, hf);
				else if (!m->hold)
					m->unit = 0xFF;          /* closed in dual watch or a scan: nothing, not the noise */
			}
		}
	}
	peak_step(m, ms);
	SMETER_Text(text, m->unit);
	return m->unit != was;
}
