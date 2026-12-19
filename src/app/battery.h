/* Open-UV5R-Mini: battery voltage and level, the stock way.
 *
 * Stock sub_01E46A30: the battery value is the ADC result of channel 6 (PB3) with its two low bits dropped (8 bits);
 * the voltage screen shows value * 435 / 10000 volts (" %d.%dV"). The level compares the value with the radio's six
 * calibrated thresholds at external flash 0xF200 (Codeplug Studio calibration.md; 0xFF = blank). The first threshold
 * counts as passed at >=, the others at > (stock sub_01E46D1C).
 */
#ifndef APP_BATTERY_H
#define APP_BATTERY_H

#include <stdbool.h>
#include <stdint.h>

void    BATTERY_Set(uint16_t adc10);       /* a 10-bit ADC result of channel 6 (0xFFFF: no reading) */
uint8_t BATTERY_Raw(void);                 /* the stock 8-bit value, 0 if none */
uint8_t BATTERY_Tenths(void);              /* volts * 10 */
uint8_t BATTERY_Level(void);               /* 0..6 thresholds passed; 0xFF without calibration */
/* Below the second threshold: stock makes its battery icon blink there (levels 0 and 1; stock codes 4 and 5,
 * 0x01E4F0B6). */
bool    BATTERY_Low(void);
uint16_t BATTERY_Millivolts(void);         /* smoothed, 0 if none */
/* Whether it is being charged. No pin tells (docs/RE-NOTES.md): only the voltage does, which jumps when the charger comes or
 * goes. Once a second: 32 results of the battery's channel added up, and what draws current now as a number of the
 * caller's: two voltages are only compared when it is the same. 0: too much is going on to compare */
void    BATTERY_Watch(uint32_t sum32, uint32_t load);
void    BATTERY_Sagged(void);              /* it transmits: the voltage recovers for minutes after that */
bool    BATTERY_Charging(void);
/* The same while the radio sleeps, where nearly nothing draws current: every 100 ms with the receiver off, 16 results added up.
 * Slept: it has just gone to sleep. true: the charger has just come */
void    BATTERY_Slept(void);
bool    BATTERY_WatchSleep(uint32_t sum16);
uint8_t BATTERY_Percent(void);            /* 0..100 from the calibrated thresholds (battery.c), steadied (below) */
/* Hacked Edition 0.5: the percentage shown, held steady. One ADC step is 43.5 mV, several percent, and the reading
 * moved by one step every few seconds (0.2.2 on the radio: 61, 58, 61...). The shown value stays while the reading is
 * within BATT_BAND of it; out of the band it follows once the reading has stayed on that side BATT_DOWN_S seconds
 * (down) or BATT_UP_S (up; BATT_DOWN_S on the charger, where it really rises), at once for a jump of BATT_JUMP or more
 * (another battery). Fed once a second (BATTERY_Set); pure, so tests/battfilt_host.py runs it on the PC. */
#define BATT_BAND   2u
#define BATT_DOWN_S 10u
#define BATT_UP_S   30u
#define BATT_JUMP   15u
typedef struct {
	uint8_t shown, secs;
	int8_t  side;                         /* -1 the reading is below, +1 above, 0 in the band */
	bool    set;
} BattSteady_t;
uint8_t BATTERY_Steady(BattSteady_t *st, uint8_t now, bool charging);
/* Full voltage starts at about 7.7 V and rises after 60 seconds above it at a steady awake load.
 * The lowest reading in that interval is kept. TX recovery and sleep do not count. app.c saves increases.
 * SetFull restores the saved eight-bit ADC value (177..202); 0 resets the default, invalid values return false. */
bool    BATTERY_SetFull(uint8_t raw);
uint8_t BATTERY_Full(void);

#endif
