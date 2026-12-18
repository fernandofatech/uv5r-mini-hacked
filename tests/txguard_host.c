/* PC test of the Hacked Edition's transmit rules (tests/txguard_host.py builds it): the BR region of the TX lock with
 * no UNLOCKED and no local service, every way the radio starts a transmission (voice PTT, a channel's split or
 * repeater offset, CW), and the app interface's guards on the BK4819 (radio/txguard.c).
 *
 * It reuses tests/radio_host.c's stand-in drivers (its main is renamed and not run). Built with REGION=4 and
 * ENABLE_TX_UNLOCK=0, as features.mk has them. */
#define main radio_host_main
#include "radio_host.c"
#undef main

#include "radio/txguard.h"

#if TXLOCK_REGION != 4 || TXLOCK_UNLOCK != 0
#error "build this test as the Hacked Edition: TXLOCK_REGION=4, TXLOCK_UNLOCK=0"
#endif

static int passed;
#define OK(c, ...) do { if (c) passed++; else { fails++; printf("FAIL: " __VA_ARGS__); printf("\n"); } } while (0)

static const uint32_t ALLOWED[] = {
	14400000u, 14500000u, 14552000u, 14800000u,            /* 2 m: 144-148 MHz, both edges */
	43000000u, 43500000u, 43900000u, 44000000u,            /* 70 cm: 430-440 MHz, both edges */
};
static const uint32_t REFUSED[] = {
	14801250u,              /* 148.0125, just above 2 m */
	15000000u,              /* 150.000 */
	15680000u,              /* 156.800, marine 16 */
	16255000u,              /* 162.550, NOAA weather */
	40600000u,              /* 406.000, distress beacons */
	44600625u,              /* 446.00625, PMR446 1 */
	46256250u,              /* 462.5625, GMRS/FRS 1 */
	9800000u,               /* 98.000, FM broadcast */
	14399000u,              /* 143.990, just below 2 m */
	42999000u, 44001250u,   /* just outside 70 cm */
	12150000u,              /* 121.500, airband */
};
#define N(a) (sizeof (a) / sizeof (a)[0])

/* PTT at f: true if the radio keyed; checks the chip was tuned to f and the PA left off when refused */
static bool ptt(uint32_t rx, uint32_t tx)
{
	gVfo.freq = rx;
	gVfo.tx_freq = tx;
	RADIO_Apply();
	bool on = RADIO_StartTx();
	return on;
}

int main(void)
{
	RADIO_Init();
	make_cal();
	CALIB_Set(cal);
	gVfo.power = POWER_LOW;
	gVfo.mod = MOD_AUTO;

	/* 1. the lock itself: BR, fixed, HAM only */
	TXLOCK_Set(TXL_HAM, REGION_BR);
	OK(TXLOCK_Region() == REGION_BR && TXLOCK_Mode() == TXL_HAM && TXLOCK_RegionFixed(), "BR region, HAM mode, fixed");
	OK(!TXLOCK_Available(TXL_UNLOCKED, REGION_BR), "no UNLOCKED in the image");
	OK(!TXLOCK_Available(TXL_LOCAL, REGION_BR) && !TXLOCK_Available(TXL_HAM_LOCAL, REGION_BR), "no local service in BR");
	{
		static const struct { TxLock_t m; Region_t r; } ASK[] = {
			{ TXL_UNLOCKED, REGION_BR }, { TXL_UNLOCKED, REGION_US }, { TXL_LOCAL, REGION_US },
			{ TXL_HAM_LOCAL, REGION_EU }, { TXL_LOCAL, REGION_AU }, { TXL_HAM, REGION_US }, { TXL_HAM, REGION_COUNT },
		};
		for (unsigned i = 0; i < N(ASK); i++) {
			TXLOCK_Set(ASK[i].m, ASK[i].r);
			OK(TXLOCK_Region() == REGION_BR && TXLOCK_Mode() == TXL_HAM, "asked %s %s: got %s %s",
			   TXLOCK_ModeName(ASK[i].m, ASK[i].r), TXLOCK_RegionName(ASK[i].r),
			   TXLOCK_ModeName(TXLOCK_Mode(), TXLOCK_Region()), TXLOCK_RegionName(TXLOCK_Region()));
		}
	}
	for (unsigned i = 0; i < N(ALLOWED); i++)
		OK(TXLOCK_Check(ALLOWED[i], false, false) == 0, "lock allows %lu", (unsigned long)ALLOWED[i]);
	for (unsigned i = 0; i < N(REFUSED); i++)
		OK(TXLOCK_Check(REFUSED[i], true, true) != 0, "lock refuses %lu", (unsigned long)REFUSED[i]);

	/* 2. voice PTT through the radio: keyed and tuned to f inside, PA never on outside */
	for (unsigned i = 0; i < N(ALLOWED); i++) {
		bool on = ptt(ALLOWED[i], 0);
		OK(on && RADIO_State() == RADIO_TX && tuned_freq == ALLOWED[i] && reg30 == 0xC1FE && reg36 != 0x7F,
		   "PTT at %lu keys on %lu", (unsigned long)ALLOWED[i], (unsigned long)tuned_freq);
		RADIO_EndTx();
	}
	for (unsigned i = 0; i < N(REFUSED); i++) {
		bool on = ptt(REFUSED[i], 0);
		OK(!on && RADIO_State() != RADIO_TX && reg36 == 0x7F && reg30 != 0xC1FE && RADIO_TxRefusal(),
		   "PTT at %lu refused (%s)", (unsigned long)REFUSED[i], RADIO_TxRefusal() ? RADIO_TxRefusal() : "allowed!");
		if (on)
			RADIO_EndTx();
	}
	/* high power changes nothing */
	gVfo.power = POWER_HIGH;
	OK(!ptt(15000000u, 0) && ptt(14500000u, 0), "high power: same bands");
	RADIO_EndTx();
	gVfo.power = POWER_LOW;

	/* 3. the real TX frequency: a repeater offset or a split is checked where the radio transmits, not where it hears */
	{
		static const struct { uint32_t rx, tx; int ok; const char *what; } S[] = {
			{ 14700000u, 14760000u, 1, "147.000 +600 kHz" },
			{ 14720000u, 14660000u, 1, "147.200 -600 kHz" },
			{ 14780000u, 14840000u, 0, "147.800 +600 kHz: TX 148.400" },
			{ 14420000u, 14360000u, 0, "144.200 -600 kHz: TX 143.600" },
			{ 43900000u, 44400000u, 0, "439.000 +5 MHz: TX 444.000" },
			{ 43400000u, 42900000u, 0, "434.000 -5 MHz: TX 429.000" },
			{ 43900000u, 43400000u, 1, "439.000 -5 MHz: TX 434.000" },
			{ 14500000u, 16255000u, 0, "RX 145.000, split TX 162.550" },
			{ 14500000u, 44600625u, 0, "RX 145.000, split TX 446.00625" },
			{ 15000000u, 14500000u, 1, "RX 150.000, split TX 145.000" },
			{ 46256250u, 43900000u, 1, "RX 462.5625, split TX 439.000" },
		};
		for (unsigned i = 0; i < N(S); i++) {
			bool on = ptt(S[i].rx, S[i].tx);
			if (S[i].ok)
				OK(on && tuned_freq == S[i].tx && reg36 != 0x7F, "%s: transmits on %lu", S[i].what,
				   (unsigned long)tuned_freq);
			else
				OK(!on && reg36 == 0x7F && reg30 != 0xC1FE, "%s: refused", S[i].what);
			if (on)
				RADIO_EndTx();
		}
		gVfo.tx_freq = 0;
	}

	/* 4. CW (MORSE, CW BEACON through app/rf.c): the same checks on its own TX frequency */
	gVfo.freq = 14500000u;
	gVfo.tx_freq = 15000000u;
	RADIO_Apply();
	OK(!RADIO_CwPrepare() && !RADIO_CwActive() && reg36 == 0x7F, "CW: refused on a 150.000 TX frequency");
	OK(RADIO_CwTxRefusalAt(9800000u) && RADIO_CwTxRefusalAt(16255000u) && !RADIO_CwTxRefusalAt(14500000u),
	   "CW checks: 98.000 and 162.550 refused, 145.000 allowed");
	gVfo.tx_freq = 0;
	RADIO_Apply();
	OK(RADIO_CwPrepare() && tuned_freq == 14500000u, "CW: prepared on 145.000");
	RADIO_EndTx();
	OK(!RADIO_CwActive() && RADIO_State() != RADIO_TX, "CW: ended");

	/* 5. the app interface's guards (what modules.def gives an app as BK4819_WriteRegister / BK4819_SetFrequency) */
	at(14500000u);
	OK(!TXGUARD_Transmitting(), "receiving");
	regs[0x30] = 0x1234;
	TXGUARD_WriteRegister(0x30, 0xC1FE);           /* TX on */
	OK(regs[0x30] == 0x1234, "app: REG_30 TX on refused");
	TXGUARD_WriteRegister(0x30, BK4819_REG30_PA_GAIN);
	TXGUARD_WriteRegister(0x30, BK4819_REG30_MIC_ADC);
	TXGUARD_WriteRegister(0x30, 0x0002);
	OK(regs[0x30] == 0x1234, "app: REG_30 PA, mic ADC and TX DSP bits refused one by one");
	TXGUARD_WriteRegister(0x30, 0xBFF1);           /* receive on, as TEXT's rx_arm and SPECTRUM do */
	OK(regs[0x30] == 0xBFF1, "app: REG_30 receive value allowed");
	regs[0x36] = 0x007F;
	TXGUARD_WriteRegister(0x36, 0xD7FF);
	TXGUARD_WriteRegister(0x36, 0x0080);
	TXGUARD_WriteRegister(0x36, 0x0100);
	OK(regs[0x36] == 0x007F, "app: REG_36 PA bias or PA enable refused");
	regs[0x36] = 0;
	TXGUARD_WriteRegister(0x36, 0x007F);
	OK(regs[0x36] == 0x007F, "app: REG_36 PA off allowed");
	TXGUARD_WriteRegister(0x43, 0x3658);
	TXGUARD_WriteRegister(0x38, 0x5678);
	OK(regs[0x43] == 0x3658 && regs[0x38] == 0x5678, "app: receive registers and the synthesizer allowed on receive");
	TXGUARD_SetFrequency(16255000u);
	OK(tuned_freq == 16255000u, "app: receive anywhere (162.550)");
	TXGUARD_SetFrequency(9800000u);
	OK(tuned_freq == 9800000u, "app: receive anywhere (98.000)");

	at(14500000u);
	OK(RADIO_StartTx() && TXGUARD_Transmitting(), "keyed at 145.000 for the app tests");
	{
		static const uint8_t R[] = { 0x37, 0x38, 0x39, 0x3B, 0x3C };
		for (unsigned i = 0; i < N(R); i++) {
			regs[R[i]] = 0x4242;
			TXGUARD_WriteRegister(R[i], 0x1111);
			OK(regs[R[i]] == 0x4242, "app: REG_%02X refused while transmitting", R[i]);
		}
	}
	TXGUARD_WriteRegister(0x36, 0xFFFF);
	OK(reg36 != 0xFFFF && regs[0x36] != 0xFFFF, "app: REG_36 full power refused while transmitting");
	TXGUARD_WriteRegister(0x71, 0x2000);
	OK(regs[0x71] == 0x2000, "app: a tone register allowed while transmitting");
	{
		const uint32_t keep = tuned_freq;
		for (unsigned i = 0; i < N(REFUSED); i++) {
			TXGUARD_SetFrequency(REFUSED[i]);
			OK(tuned_freq == keep, "app: retune to %lu while transmitting refused", (unsigned long)REFUSED[i]);
		}
	}
	TXGUARD_SetFrequency(14600000u);
	OK(tuned_freq == 14600000u, "app: retune inside the band while transmitting allowed (Doppler)");
	TXGUARD_SetFrequency(43900000u);
	OK(tuned_freq == 43900000u, "app: retune to 439.000 while transmitting allowed");
	RADIO_EndTx();
	OK(!TXGUARD_Transmitting(), "receiving again");

	/* the same during a prepared CW transmission */
	at(14500000u);
	OK(RADIO_CwPrepare() && TXGUARD_Transmitting(), "CW prepared");
	regs[0x38] = 0x4242;
	TXGUARD_WriteRegister(0x38, 0x1111);
	TXGUARD_SetFrequency(15680000u);
	OK(regs[0x38] == 0x4242 && tuned_freq == 14500000u, "app: no synthesizer change during CW");
	RADIO_EndTx();

	printf("%d checks passed, %d failed\n", passed, fails);
	printf(fails ? "FAILED\n" : "ALL OK\n");
	return fails != 0;
}
