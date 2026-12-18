/* Hacked Edition: the bands heard in Brazil and the repeater shift. See radio/brband.h. */
#include "radio/brband.h"
#include "radio/radio.h"

#define KHZ(x) ((uint32_t)(x) * 100u)     /* kHz to 10 Hz units */

/* The most specific first: BRBAND_Find returns the first band that holds f. Steps: RADIO_Steps index
 * (1 5 kHz, 3 10 kHz, 4 12.5 kHz, 6 25 kHz, 7 50 kHz, 8 100 kHz). */
static const BrBand_t B[] = {
	{ KHZ(26965),  KHZ(27405),  "PX",   "PX (CB)",      MOD_AM,  3, BRB_G_WALKIE,  0 },
	{ KHZ(28000),  KHZ(29700),  "10M",  "10 M",         MOD_USB, 1, BRB_G_HAM,     0 },
	{ KHZ(50000),  KHZ(54000),  "6M",   "6 M",          MOD_FM,  3, BRB_G_HAM,     0 },
	{ KHZ(76000),  KHZ(108000), "FM",   "RADIO FM",     MOD_FM,  8, BRB_G_OTHER,   BRB_WFM },
	{ KHZ(108000), KHZ(117975), "NAV",  "NAVEGACAO",    MOD_AM,  7, BRB_G_AIR,     0 },
	{ KHZ(118000), KHZ(136975), "AER",  "AEREA VHF",    MOD_AM,  6, BRB_G_AIR,     0 },
	{ KHZ(137000), KHZ(138000), "SAT",  "SAT METEO",    MOD_FM,  3, BRB_G_OTHER,   0 },
	{ KHZ(145800), KHZ(146000), "SAT",  "SAT 2 M",      MOD_FM,  1, BRB_G_HAM,     BRB_TX | BRB_NARROW },
	{ KHZ(144000), KHZ(148000), "2M",   "2 M",          MOD_FM,  4, BRB_G_HAM,     BRB_TX | BRB_NARROW },
	{ KHZ(156000), KHZ(162025), "MAR",  "MARITIMO",     MOD_FM,  6, BRB_G_SEA,     0 },
	{ KHZ(162400), KHZ(162550), "WX",   "NOAA",         MOD_FM,  6, BRB_G_OTHER,   0 },
	{ KHZ(148000), KHZ(174000), "SRV",  "SERVICOS VHF", MOD_FM,  4, BRB_G_SERVICE, BRB_NARROW },
	{ KHZ(225000), KHZ(399975), "MIL",  "AEREA MIL",    MOD_AM,  6, BRB_G_AIR,     0 },
	{ KHZ(400000), KHZ(406000), "SND",  "RADIOSSONDA",  MOD_FM,  3, BRB_G_OTHER,   0 },
	{ KHZ(435000), KHZ(438000), "SAT",  "SAT 70 CM",    MOD_FM,  1, BRB_G_HAM,     BRB_TX | BRB_NARROW },
	{ KHZ(430000), KHZ(440000), "70CM", "70 CM",        MOD_FM,  4, BRB_G_HAM,     BRB_TX | BRB_NARROW },
	{ KHZ(446000), KHZ(446200), "PMR",  "PMR446",       MOD_FM,  4, BRB_G_WALKIE,  BRB_NARROW },
	{ KHZ(462550), KHZ(467725), "FRS",  "FRS/GMRS",     MOD_FM,  4, BRB_G_WALKIE,  BRB_NARROW },
	{ KHZ(406000), KHZ(470000), "SRV",  "SERVICOS UHF", MOD_FM,  4, BRB_G_SERVICE, BRB_NARROW },
	{ KHZ(1240000), KHZ(1300000), "23CM", "23 CM",      MOD_FM,  6, BRB_G_HAM,     BRB_WEAK },
};

#define N ((unsigned)(sizeof B / sizeof B[0]))
_Static_assert(N == BRBAND_N, "BRBAND_N is the table's length");

/* the same order as B, for the BAND row's list (app/app.c) */
const char *const gBrBandNames[BRBAND_N] = {
	"PX (CB)", "10 M", "6 M", "RADIO FM", "NAVEGACAO", "AEREA VHF", "SAT METEO", "SAT 2 M", "2 M", "MARITIMO", "NOAA",
	"SERVICOS VHF", "AEREA MIL", "RADIOSSONDA", "SAT 70 CM", "70 CM", "PMR446", "FRS/GMRS", "SERVICOS UHF", "23 CM",
};

unsigned BRBAND_Count(void) { return N; }

const BrBand_t *BRBAND_At(unsigned i) { return i < N ? &B[i] : 0; }

const BrBand_t *BRBAND_Find(uint32_t f)
{
	for (unsigned i = 0; i < N; i++)
		if (f >= B[i].lo && f <= B[i].hi)
			return &B[i];
	return 0;
}

const char *BRBAND_GroupName(unsigned g)
{
	static const char *const G[BRB_G_COUNT] = { "RADIOAMADOR", "AEREA", "MARITIMO", "WALKIE", "SERVICOS", "OUTRAS" };
	return g < BRB_G_COUNT ? G[g] : "";
}

int BRBAND_RepeaterShift(uint32_t f, uint32_t *offset)
{
	int dir = 0;
	uint32_t o = 0;

	if (f >= KHZ(146000) && f < KHZ(147000)) {
		dir = -1;
		o = KHZ(600);
	} else if (f >= KHZ(147000) && f + KHZ(600) <= KHZ(148000)) {   /* up to 147.400: the input stays in 2 m */
		dir = +1;
		o = KHZ(600);
	} else if (f >= KHZ(438000) && f < KHZ(440000)) {
		dir = -1;
		o = KHZ(5000);
	}
	if (offset)
		*offset = o;
	return dir;
}
