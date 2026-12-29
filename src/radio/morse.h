/* Open-UV5R-Mini: Morse code, our own: the code table, a sender (the timing of the elements) and a decoder that
 * learns the speed from what it hears. Pure logic, no hardware: the callers key the radio or feed it the key
 * (tests/morse_host.py runs it on the PC).
 *
 * Used by CW BEACON (app/cwbeacon.c), MORSE (app/morseapp.c) and the main screen's live decoding (app.c,
 * ENABLE_CW_DECODE), which shows what it hears on the bottom line as it does DTMF. */
#ifndef RADIO_MORSE_H
#define RADIO_MORSE_H

#include <stdbool.h>
#include <stdint.h>

/* A character's code: dots (0) and dashes (1), most significant first, under a leading 1 ('A' .- = 0x05).
 * 0 for a space and anything without a code. */
uint8_t MORSE_Code(char c);
uint8_t MORSE_Len(uint8_t code);            /* elements in a code */
char    MORSE_Char(uint8_t code);           /* the character for a code, or 0 */
static inline uint16_t MORSE_DotMs(uint8_t wpm) { return (uint16_t)(1200u / (wpm ? wpm : 1u)); }

/* ---- sender: MORSE_SendTick every few ms says when the tone goes on and off */
typedef enum { MORSE_NONE = 0, MORSE_ON, MORSE_OFF, MORSE_DONE } MorseEvent_t;

typedef struct {
	const char *text;                       /* the character being sent */
	uint16_t    dot, left;                  /* ms: one dot; left of this element or gap */
	uint8_t     ch, el;                     /* its place in the message (mod 256), its element */
	bool        on, done;
} MorseSend_t;

void         MORSE_SendStart(MorseSend_t *s, const char *text, uint8_t wpm, uint16_t lead_ms);
/* ms since the last call; MORSE_ON: the tone on for s->left ms (the element's length) */
MorseEvent_t MORSE_SendTick(MorseSend_t *s, uint16_t ms);

/* ---- decoder: MORSE_DecTick every tick with the key (tone or carrier there) gives the characters heard.
 * The key is debounced: a change counts once it has lasted 15 ms. The lengths of the last 12 elements are split into dots and dashes where
 * they jump most (a dash is about three dots), so it follows 5-40 words a minute; each character is read when its
 * gap comes, with what is known by then. The first character or two of a sender far from 15 WPM can come out wrong.
 * A key held over 1.5 s (a voice call's carrier) is not Morse: that character is dropped. */
#define MORSE_HIST 12
typedef struct {
	uint16_t on_ms, off_ms;                 /* how long the key has been down / up */
	uint16_t dot, dash;                     /* ms, as learned */
	uint16_t hist[MORSE_HIST];              /* the last elements' lengths */
	uint16_t el[8];                         /* this character's elements */
	uint8_t  hn, hpos, n;
	bool     key, held, spaced;
	uint16_t same;                          /* ms the key given has differed from key */
} MorseDec_t;

void    MORSE_DecReset(MorseDec_t *d);
/* returns a character, ' ' after a word gap, '*' for a code it doesn't know, or 0 */
char    MORSE_DecTick(MorseDec_t *d, bool key, uint16_t ms);
uint8_t MORSE_DecWpm(const MorseDec_t *d);  /* the speed it has learned */

/* Where the receive key comes from (the MORSE app sets it; the main screen's decoder uses it too):
 * CARRIER the signal strength against the squelch's levels: CW keyed as a carrier (on/off keying);
 * TONE    the BK4819's audio level (REG_64) over gMorseToneLevel: a keyed tone on FM (MCW, as CW BEACON sends).
 *         Not proven on a radio: REG_64 is the VOX/mic level on transmit, what it reads on receive is unknown. */
enum { MORSE_SRC_CARRIER = 0, MORSE_SRC_TONE };
extern uint8_t  gMorseSource;
extern uint16_t gMorseToneLevel;

/* ---- CW ID (Hacked Edition 0.5): the station's callsign in Morse at the end of a voice transmission, once the
 * interval has gone by since the last one (the first transmission after power-on included). Sent as a tone (MCW) on
 * the transmission that is already on the air: app.c keeps the transmitter on through the existing tail and keys the
 * PTT-ID tone (RADIO_TxTone 17, 1000 Hz, as the PTT-ID code; not RADIO_TxPitch, which only RADIO_EndTx resets); no
 * new transmit path, and only where both checks below say yes: the band (here,
 * fixed to the Brazilian amateur bands) and the TX lock's own check of the frequency (RADIO_TxRefusal() == 0, that is
 * TXLOCK_Check). Nothing at all with no callsign. tests/cwid_host.py and tests/txguard_host.c check it. */
#define CWID_WPM     20u
#define CWID_HZ      1000u                /* RADIO_TxTone(17): the PTT-ID tone table's 1000 Hz */
#define CWID_CALL_MAX 10u
bool MORSE_IdBandOk(uint32_t freq);         /* 10 Hz units: 144.000-148.000 or 430.000-440.000 MHz */
/* a callsign it may send: 3 to CWID_CALL_MAX characters, letters, digits and '/', starting with a letter or digit */
bool MORSE_IdCallOk(const char *call);
/* the interval (minutes, 0 = off) has gone by since last_ms, or nothing was sent since power-on */
bool MORSE_IdDue(uint32_t now_ms, uint32_t last_ms, bool sent, uint8_t every_min);
/* All of it: may the ID go out now at the end of this transmission on tx_freq? refusal is the TX lock's answer for
 * tx_freq (0 = allowed); transmitting: the radio is on the air now (the voice transmission, before its tail). */
bool MORSE_IdMay(const char *call, uint32_t tx_freq, const char *refusal, bool transmitting, uint32_t now_ms,
                 uint32_t last_ms, bool sent, uint8_t every_min);

#endif
