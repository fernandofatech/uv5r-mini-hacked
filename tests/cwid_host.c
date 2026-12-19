/* PC test of CW ID (Hacked Edition 0.5, radio/morse.h MORSE_Id*): only inside 144-148 and 430-440 MHz, only with a
 * callsign, only on a transmission the TX lock allowed, once per interval. tests/cwid_host.py builds and runs it;
 * tests/txguard_host.c checks the same against the real TX lock. */
#include <stdio.h>
#include "radio/morse.h"

static int fails, passed;
#define OK(c, ...) do { if (c) passed++; else { fails++; printf("FAIL: " __VA_ARGS__); printf("\n"); } } while (0)

int main(void)
{
	static const uint32_t IN[] = { 14400000u, 14552000u, 14699000u, 14800000u, 43000000u, 43500000u, 43990000u, 44000000u };
	static const uint32_t OUT[] = { 14399999u, 14800001u, 42999999u, 44000001u, 14600000u * 0u + 15000000u, 44600625u,
	                                46256250u, 12150000u, 2700000u, 9800000u, 16255000u, 0u, 0xFFFFFFFFu };
	for (unsigned i = 0; i < sizeof IN / sizeof IN[0]; i++)
		OK(MORSE_IdBandOk(IN[i]), "%u in the bands", IN[i]);
	for (unsigned i = 0; i < sizeof OUT / sizeof OUT[0]; i++)
		OK(!MORSE_IdBandOk(OUT[i]), "%u out of the bands", OUT[i]);
	/* every 1.25 kHz from 100 to 500 MHz: in only inside the two bands */
	unsigned bad = 0;
	for (uint32_t f = 10000000u; f <= 50000000u; f += 125u) {
		bool want = (f >= 14400000u && f <= 14800000u) || (f >= 43000000u && f <= 44000000u);
		bad += MORSE_IdBandOk(f) != want;
	}
	OK(!bad, "100-500 MHz swept: %u wrong", bad);

	OK(!MORSE_IdCallOk("") && !MORSE_IdCallOk(0) && !MORSE_IdCallOk("AB") && !MORSE_IdCallOk("PY2ABCDEFGH"),
	   "no callsign, too short or too long: nothing sent");
	OK(MORSE_IdCallOk("PY2ABC") && MORSE_IdCallOk("PY2ABC/P") && !MORSE_IdCallOk("/PY2") && !MORSE_IdCallOk("py2abc")
	   && !MORSE_IdCallOk("PY2 ABC"), "the callsign's characters");

	OK(!MORSE_IdDue(0, 0, false, 0), "interval off: never");
	OK(MORSE_IdDue(5000, 0, false, 10), "nothing sent since power-on: due");
	OK(!MORSE_IdDue(599999u, 0, true, 10) && MORSE_IdDue(600000u, 0, true, 10), "10 minutes after the last");
	OK(MORSE_IdDue(5000u, 0xFFFFF000u, true, 5) == false, "the clock wrapping is counted right");

	OK(MORSE_IdMay("PY2ABC", 14552000u, 0, true, 1000, 0, false, 10), "all yes: sent");
	OK(!MORSE_IdMay("", 14552000u, 0, true, 1000, 0, false, 10), "empty callsign: nothing");
	OK(!MORSE_IdMay("PY2ABC", 14552000u, "SEM TX: FORA DA FAIXA", true, 1000, 0, false, 10), "the TX lock refused: nothing");
	OK(!MORSE_IdMay("PY2ABC", 14552000u, 0, false, 1000, 0, false, 10), "not transmitting: nothing");
	OK(!MORSE_IdMay("PY2ABC", 15000000u, 0, true, 1000, 0, false, 10), "150 MHz, even if a lock let it: nothing");
	OK(!MORSE_IdMay("PY2ABC", 44600625u, 0, true, 1000, 0, false, 10), "PMR446: nothing");
	OK(!MORSE_IdMay("PY2ABC", 43950000u, 0, true, 1000, 0, false, 0), "interval off: nothing");

	printf("%d checks passed, %d failed\n", passed, fails);
	printf(fails ? "FAILED\n" : "ALL OK\n");
	return fails != 0;
}
