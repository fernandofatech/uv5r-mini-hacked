/* Simulador do site: o código de verdade do firmware (src/app, src/ui, src/radio, src/store) compilado para
 * WebAssembly, com estas peças no lugar do hardware. Não há rádio nenhum: o receptor devolve só ruído, o PTT nunca é
 * apertado e nada é transmitido. A tela é um quadro de 128x128 (RGB565) que a página desenha num canvas.
 *
 * Compilado por site/tools/build_sim.py. As funções de hardware que não estão aqui viram importações do módulo e a
 * página responde 0 para todas (sim.js). */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "app/app.h"
#include "driver/keyboard.h"
#include "driver/st7735s.h"

#define EXPORT(name) __attribute__((export_name(#name)))

/* ------------------------------------------------------------------ relógio virtual */
static uint32_t s_us;                     /* microssegundos desde que ligou */
uint32_t gSystemWaited;
bool gSystemRest;
void (*gSystemIdle)(void);
uint8_t gBacklightLevel;

void     SYSTEM_TimeInit(void) {}
uint32_t SYSTEM_Ms(void) { return s_us / 1000u; }
uint32_t SYSTEM_Raw(void) { return s_us / 8u * 3u; }          /* 375 kHz, como o timer do rádio */
uint32_t SYSTEM_TicksPerSec(void) { return 375000u; }
void     SYSTEM_SetTicksPerSec(uint32_t t) { (void)t; }
void     SYSTEM_DelayUs(uint32_t us) { s_us += us; gSystemWaited += us / 8u * 3u; }
void     SYSTEM_WaitUs(uint32_t us) { SYSTEM_DelayUs(us); }
void     SYSTEM_DelayMs(uint32_t ms) { SYSTEM_DelayUs(ms * 1000u); }
void     SYSTEM_WaitUntil(uint32_t ms) { if (ms > SYSTEM_Ms()) s_us = ms * 1000u; }
void     SYSTEM_WatchdogClear(void) {}

/* ------------------------------------------------------------------ tela */
static uint16_t s_fb[LCD_HEIGHT * LCD_WIDTH];
static uint8_t wx, wy, ww, wh;
static uint32_t wpos, s_frames;
static bool s_dark;

void ST7735S_Init(void) {}
void ST7735S_SetBacklight(bool on) { s_dark = !on; }
void ST7735S_KeepDark(bool on) { (void)on; }
void ST7735S_Sleep(bool on) { s_dark = on; }
bool ST7735S_HardwareSpi(void) { return true; }
void ST7735S_SetWindow(uint8_t x, uint8_t y, uint8_t w, uint8_t h) { wx = x; wy = y; ww = w ? w : 1; wh = h; wpos = 0; }
void ST7735S_PushPixel(uint16_t c)
{
	uint32_t x = wx + wpos % ww, y = wy + wpos / ww;
	if (x < LCD_WIDTH && y < LCD_HEIGHT)
		s_fb[y * LCD_WIDTH + x] = c;
	wpos++;
}
void ST7735S_End(void) { s_frames++; }
void ST7735S_FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t c)
{
	ST7735S_SetWindow(x, y, w, h);
	for (uint32_t n = (uint32_t)w * h; n; n--)
		ST7735S_PushPixel(c);
	s_frames++;
}

/* ------------------------------------------------------------------ teclado */
static KEY_Code_t s_key = KEY_INVALID;
static bool s_ptt;                        /* o botão PTT da página: mostra a tela de transmissão, mas não há rádio */
KEY_Code_t KEYBOARD_Poll(void) { return s_key; }
void       KEYBOARD_Init(void) {}
uint8_t    KEYBOARD_RawColumns(unsigned step) { (void)step; return 0xFF; }
bool       KEYBOARD_IsPttPressed(void) { return s_ptt; }      /* o BK4819 aqui é de mentira: nada sai */
bool       KEYBOARD_IsPtt2Pressed(void) { return false; }

/* ------------------------------------------------------------------ memórias (apagadas: 0xFF) */
#define EXT_SIZE 0x200000u
#define INT_SIZE 0x80000u
static uint8_t s_ext[EXT_SIZE], s_int[INT_SIZE];

static void copy(uint8_t *d, const uint8_t *s, uint32_t n) { while (n--) *d++ = *s++; }
void     EXTFLASH_Init(void) {}
uint32_t EXTFLASH_ReadId(void) { return 0xC46015u; }
void     EXTFLASH_Read(uint32_t a, uint8_t *b, uint32_t n)
{
	for (uint32_t i = 0; i < n; i++)
		b[i] = a + i < EXT_SIZE ? s_ext[a + i] : 0xFF;
}
int EXTFLASH_Erase4K(uint32_t a)
{
	a &= ~0xFFFu;
	if (a + 0x1000u > EXT_SIZE)
		return -1;
	for (uint32_t i = 0; i < 0x1000u; i++)
		s_ext[a + i] = 0xFF;
	return 0;
}
int EXTFLASH_Program(uint32_t a, const uint8_t *b, uint32_t n)
{
	for (uint32_t i = 0; i < n && a + i < EXT_SIZE; i++)
		s_ext[a + i] &= b[i];
	return 0;
}
uint8_t EXTFLASH_LastError(void) { return 0; }
uint8_t EXTFLASH_ReadStatus(void) { return 0; }

uint32_t FLASH_ReadId(void) { return 0x856014u; }
uint32_t FLASH_ReadStatus(void) { return 0; }
uint32_t FLASH_Unprotect(void) { return 0; }
uint32_t FLASH_Read(uint32_t a, uint8_t *b, uint32_t n)
{
	for (uint32_t i = 0; i < n; i++)
		b[i] = a + i < INT_SIZE ? s_int[a + i] : 0xFF;
	return 0;
}
uint32_t FLASH_Erase4K(uint32_t a)
{
	a &= ~0xFFFu;
	for (uint32_t i = 0; i < 0x1000u && a + i < INT_SIZE; i++)
		s_int[a + i] = 0xFF;
	return 0;
}
uint32_t FLASH_Program(uint32_t a, const uint8_t *b, uint32_t n)
{
	for (uint32_t i = 0; i < n && a + i < INT_SIZE; i++)
		s_int[a + i] &= b[i];
	return 0;
}
void FLASH_DropCache(uint32_t x, uint32_t n) { (void)x; (void)n; }

/* ------------------------------------------------------------------ receptor de mentira */
static uint32_t s_seed = 12345u;
static uint32_t rnd(void) { s_seed = s_seed * 1103515245u + 12345u; return s_seed >> 16; }
uint16_t BK4819_GetRSSI(void) { return (uint16_t)(70u + rnd() % 6u); }      /* só ruído */
uint8_t  BK4819_GetNoise(void) { return (uint8_t)(60u + rnd() % 10u); }
bool     BK4819_SquelchOpen(void) { return false; }
uint16_t ADC_Read(uint8_t ch, uint8_t n) { (void)ch; (void)n; return 2000u; }
uint32_t ADC_Sum(uint8_t ch, uint8_t n) { return (uint32_t)ADC_Read(ch, n) * n; }
const char *CRASH_Text(void) { return ""; }
uint32_t PATCH_Crc32(uint32_t crc, const uint8_t *p, uint32_t n)
{
	crc = ~crc;
	while (n--) {
		crc ^= *p++;
		for (int k = 0; k < 8; k++)
			crc = crc & 1u ? (crc >> 1) ^ 0xEDB88320u : crc >> 1;
	}
	return ~crc;
}

/* ------------------------------------------------------------------ canais de exemplo */
/* Registro de canal de 32 bytes (src/store/channels.c): RX e TX em BCD de 10 Hz, tons, potência, faixa estreita e
 * varredura (byte 15), nome em 20..31. Só frequências de exemplo, nada de uma estação de verdade. */
static void bcd(uint8_t *b, uint32_t v)
{
	for (int i = 0; i < 4; i++, v /= 100u)
		b[i] = (uint8_t)(((v % 100u) / 10u) << 4 | (v % 10u));
}
static void demo(unsigned n, uint32_t rx, int32_t shift, bool rx_only, uint16_t tone_tenths, const char *name)
{
	uint8_t *r = s_ext + n * 32u;
	for (int i = 0; i < 32; i++)
		r[i] = 0;
	bcd(r, rx);
	if (rx_only)
		r[4] = r[5] = r[6] = r[7] = 0xFF;
	else
		bcd(r + 4, (uint32_t)((int32_t)rx + shift));
	r[10] = (uint8_t)tone_tenths; r[11] = (uint8_t)(tone_tenths >> 8);   /* tom de TX (CTCSS em décimos de Hz) */
	r[15] = 0x04;                                                      /* entra na varredura */
	for (int i = 0; name[i] && i < 12; i++)
		r[20 + i] = (uint8_t)name[i];
}

/* ------------------------------------------------------------------ o que a página chama */
EXPORT(sim_init) void sim_init(void)
{
	for (uint32_t i = 0; i < EXT_SIZE; i++)
		s_ext[i] = 0xFF;
	for (uint32_t i = 0; i < INT_SIZE; i++)
		s_int[i] = 0xFF;
	for (uint32_t i = 0; i < 0x200u; i++)         /* uma calibração qualquer (sem ela aparece o triângulo) */
		s_ext[0xF000u + i] = 0x40;
	demo(0, 14652000u, 0, false, 0, "SIMPLEX 2M");
	demo(1, 14700000u, 60000, false, 0, "REPETIDORA");
	demo(2, 43350000u, 0, false, 0, "SIMPLEX 70CM");
	demo(3, 43900000u, -500000, false, 0, "REPET 70CM");
	demo(4, 14580000u, 0, true, 0, "ISS VOZ");
	demo(5, 12150000u, 0, true, 0, "AVIACAO");
	s_us = 0;
	APP_Init();
}

/* roda o laço principal (como src/main.c) até o relógio virtual andar ms milissegundos */
EXPORT(sim_run) void sim_run(uint32_t ms)
{
	uint32_t end = SYSTEM_Ms() + ms, guard = 0;
	while (SYSTEM_Ms() < end && guard++ < 2000u) {
		uint32_t last = SYSTEM_Ms();
		APP_Tick();
		SYSTEM_WaitUntil(last + (gSystemRest ? 20u : APP_TICK_MIN_MS));
		uint32_t d = SYSTEM_Ms() - last;
		gAppTickMs = (uint16_t)(d > 250u ? 250u : d);
	}
}

EXPORT(sim_key) void sim_key(int code) { s_key = code < 0 ? KEY_INVALID : (KEY_Code_t)code; }
EXPORT(sim_ptt) void sim_ptt(int on) { s_ptt = on != 0; }
EXPORT(sim_fb) uint16_t *sim_fb(void) { return s_fb; }
EXPORT(sim_frames) uint32_t sim_frames(void) { return s_frames; }
EXPORT(sim_dark) int sim_dark(void) { return s_dark; }
EXPORT(sim_ms) uint32_t sim_ms(void) { return SYSTEM_Ms(); }
EXPORT(sim_ext) uint8_t *sim_ext(void) { return s_ext; }
