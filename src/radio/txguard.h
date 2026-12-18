/* Open-UV5R-Mini, Hacked Edition: what an app may do to the transmitter through the app interface.
 *
 * The app interface (module/modules.def) hands apps two raw BK4819 calls, BK4819_WriteRegister and BK4819_SetFrequency.
 * The modules reach them through these guards instead (fn NAME=TARGET in modules.def), so an app keeps the same calls
 * and the same ABI but cannot key the transmitter or move it out of the TX lock's bands:
 *
 *  - REG_30 with the PA, the microphone ADC or the TX DSP bit set is refused, at any time. Transmitting is
 *    RADIO_StartTx's and RADIO_CwPrepare's only, which check the TX lock on the real TX frequency (radio.c tx_refusal).
 *  - REG_36 with a PA bias or the PA enable bit is refused, at any time. PA off (0x007F, BK4819_SetPa(0, 0)) is allowed.
 *  - While the radio transmits (RADIO_TX, or a CW transmission prepared), REG_37 (power), REG_38/39 (the synthesizer)
 *    and REG_3B/3C (the reference) are refused, and BK4819_SetFrequency only tunes a frequency the radio's own checks
 *    allow for a transmission (RADIO_TxRefusalAt / RADIO_CwTxRefusalAt, which ask TXLOCK_Check).
 *
 * Everything else, and every call the system makes itself, goes straight to the driver. The guards keep no state (the
 * image has no free .bss). */
#ifndef RADIO_TXGUARD_H
#define RADIO_TXGUARD_H

#include <stdbool.h>
#include <stdint.h>

/* true: an app may write v to register reg now; transmitting says whether the radio is transmitting */
bool TXGUARD_RegAllowed(uint8_t reg, uint16_t v, bool transmitting);
/* the radio is transmitting, or holds a prepared CW transmission */
bool TXGUARD_Transmitting(void);

/* the app interface's BK4819_WriteRegister and BK4819_SetFrequency (module/modules.def) */
void TXGUARD_WriteRegister(uint8_t reg, uint16_t value);
void TXGUARD_SetFrequency(uint32_t freq_10hz);

#endif
