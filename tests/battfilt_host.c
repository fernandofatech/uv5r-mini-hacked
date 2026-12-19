/* PC test of the steady battery percentage (Hacked Edition 0.5, app/battery.h BATTERY_Steady): a reading that moves
 * one ADC step back and forth no longer moves the percentage; a real fall follows in 10 s, a rise in 30 s (10 s on the
 * charger), a jump at once. tests/battfilt_host.py builds and runs it. */
#include <stdio.h>
#include "app/battery.h"
#include "store/calib.h"

/* no calibration on the PC: battery.c's own curve */
bool CALIB_Present(void) { return false; }
uint8_t CALIB_Byte(uint16_t off) { (void)off; return 0xFF; }

static int fails, passed;
#define OK(c, ...) do { if (c) passed++; else { fails++; printf("FAIL: " __VA_ARGS__); printf("\n"); } } while (0)

int main(void)
{
	BattSteady_t st = { 0 };
	unsigned changes = 0, last;

	OK(BATTERY_Steady(&st, 61, false) == 61, "the first reading is shown as it is");
	last = 61;
	for (int i = 0; i < 600; i++) {      /* 10 minutes of 61, 58, 61, 59, 63... (0.2.2 on the radio) */
		static const uint8_t R[] = { 61, 59, 63, 60, 62, 59, 61 };
		unsigned s = BATTERY_Steady(&st, R[i % 7], false);
		changes += s != last;
		last = s;
	}
	OK(changes == 0 && last == 61, "a reading a step either way: no change in 10 minutes (%u changes)", changes);
	{
		unsigned t = 0, s = 61;
		while (s == 61 && t < 100)
			s = BATTERY_Steady(&st, 55, false), t++;
		OK(s == 55 && t == BATT_DOWN_S, "a real fall: shown after %u s", t);
	}
	{
		unsigned t = 0, s = 55;
		while (s == 55 && t < 100)
			s = BATTERY_Steady(&st, 60, false), t++;
		OK(s == 60 && t == BATT_UP_S, "a rise off the charger (recovery after TX): shown after %u s", t);
	}
	{
		unsigned t = 0, s = 60;
		while (s == 60 && t < 100)
			s = BATTERY_Steady(&st, 64, true), t++;
		OK(s == 64 && t == BATT_DOWN_S, "on the charger it rises sooner: %u s", t);
	}
	OK(BATTERY_Steady(&st, 95, false) == 95, "a jump (another battery): at once");
	{
		unsigned s = 0;
		for (int i = 0; i < 9; i++)
			s = BATTERY_Steady(&st, 90, false);
		s = BATTERY_Steady(&st, 94, false);   /* back in the band */
		for (int i = 0; i < 9; i++)
			s = BATTERY_Steady(&st, 90, false);
		OK(s == 95, "the count starts again when the reading comes back");
		s = BATTERY_Steady(&st, 90, false);
		OK(s == 90, "then follows after 10 s on one side");
	}
	{
		BattSteady_t z = { 0 };
		OK(BATTERY_Steady(&z, 4, false) == 4 && BATTERY_Steady(&z, 3, false) == 4, "near empty: within the band it holds");
		unsigned s = 4;
		for (int i = 0; i < 10; i++)
			s = BATTERY_Steady(&z, 0, false);
		OK(s == 0, "empty is shown after 10 s (the 5 %% TX lock and the low warning follow it)");
	}
	printf("%d checks passed, %d failed\n", passed, fails);
	printf(fails ? "FAILED\n" : "ALL OK\n");
	return fails != 0;
}
