/* Hacked Edition: the screens in Brazilian Portuguese. See ui/lang.h.
 *
 * One table of whole texts, English then Portuguese. Rules for a new row:
 *   - capitals, digits and the font's signs only, no accents (ui/font.h);
 *   - a menu row's name at most 12 characters, a section's at most 12, the bottom line's at most 21;
 *   - the English exactly as the firmware draws it.
 * tests/lang_host.py checks the rules. */
#include "ui/lang.h"

typedef struct {
	const char *en, *pt;
} Lang_t;

static const Lang_t T[] = {
	/* the menu's sections and first page */
	{ "MENU", "MENU" }, { "CHANNEL", "CANAL" }, { "SCAN", "VARREDURA" }, { "TRANSMIT", "EMISSAO" },
	{ "APPS", "APPS" }, { "SYSTEM", "SISTEMA" }, { "BUTTON MAP", "TECLAS" }, { "ABOUT", "SOBRE" },
	/* menu rows */
	{ "WATCH MODE", "MODO ESCUTA" }, { "MEMORY", "MEMORIA" }, { "SCAN MODE", "MODO VARRER" },
	{ "SQUELCH", "SILENCIADOR" }, { "STEP", "PASSO" }, { "BANDWIDTH", "LARGURA" }, { "MODULATION", "MODULACAO" },
	{ "RX TONE", "TOM RX" }, { "TX TONE", "TOM TX" }, { "SHIFT", "DESVIO" }, { "OFFSET", "VALOR DESVIO" },
	{ "TX POWER", "POTENCIA TX" }, { "TONE SCAN", "BUSCA TOM" }, { "TSCAN SAVE", "SALVAR TOM" },
	{ "SAVE CH", "SALVAR CANAL" }, { "DEL CH", "APAGAR CANAL" }, { "SCAN ADD", "NA VARREDURA" },
	{ "CH NAME", "NOME CANAL" }, { "FREQUENCY", "FREQUENCIA" }, { "HOME APP", "APP INICIAL" },
	{ "RADIO NAME", "NOME RADIO" }, { "ZONE", "ZONA" },
	{ "BACKLIGHT", "LUZ DA TELA" }, { "BEEP", "BIPE" }, { "TX TIMEOUT", "LIMITE TX" }, { "BUSY LOCK", "BLOQ OCUPADO" },
	{ "TAIL ELIM", "SEM CAUDA" }, { "RPT TAIL", "CAUDA RPT" }, { "SIDETONE", "TOM LOCAL" },
	{ "VOX LEVEL", "NIVEL VOX" }, { "VOX DELAY", "ATRASO VOX" }, { "DTMF HOLD", "ESPERA DTMF" },
	{ "AUTO LOCK", "TRAVA AUTO" }, { "MENU EXIT", "SAIDA MENU" }, { "SHOW A AS", "MOSTRAR A" },
	{ "SHOW B AS", "MOSTRAR B" }, { "BATTERY", "BATERIA" }, { "SLEEP", "DORMIR" }, { "BAT SAVE", "ECONOMIA" },
	{ "= PRESS", "= TOQUE" }, { "= DOUBLE", "= DUPLO" }, { "= HOLD", "= SEGURAR" }, { "LOCK PTT", "TRAVA PTT" },
	{ "LAMP PRESS", "LANTERNA" }, { "A/B HOLD", "SEGURAR A/B" }, { "V/M HOLD", "SEGURAR V/M" },
	{ "MENU HOLD", "SEGURAR MENU" }, { "AM FIX", "CORRIGE AM" }, { "CHG SLEEP", "DORME CARGA" },
	{ "MIC GAIN", "GANHO MIC" }, { "MIC METER", "MEDIDOR MIC" }, { "AWAKE LED", "LED ACORDADO" },
	{ "SKIP TIME", "TEMPO PULO" }, { "BRIGHTNESS", "BRILHO" }, { "KEY TEST", "TESTE TECLAS" },
	{ "SLEEP NOW", "DORMIR AGORA" }, { "TASK MANAGER", "TAREFAS" }, { "REGION", "REGIAO" }, { "TX LOCK", "TRAVA TX" },
	{ "PC INSTALL", "INSTALAR PC" }, { "BATT RESET", "ZERAR BAT" }, { "WELCOME", "ABERTURA" },
	{ "AUTO SHIFT", "DESVIO AUTO" }, { "SCREEN+TUNE", "TELA E SOM" }, { "SCREEN ONLY", "SO TELA" },
	{ "BAND", "FAIXA" }, { "BAND SCAN", "VARRE FAIXA" }, { "THEME", "TEMA" },
	/* the system's own apps */
	{ "FM RADIO", "RADIO FM" }, { "WEATHER", "METEOROLOGIA" }, { "HEARD", "OUVIDOS" },
	{ "SYSTEM INFO", "INFO SISTEMA" },
	/* values */
	{ "OFF", "DESL" }, { "ON", "LIG" }, { "SINGLE VFO", "VFO UNICO" }, { "SINGLE WATCH", "ESCUTA UNICA" },
	{ "DUAL WATCH", "ESCUTA DUPLA" }, { "SESSION", "SESSAO" }, { "ALWAYS", "SEMPRE" }, { "BOT", "INICIO" },
	{ "EOT", "FIM" }, { "BOTH", "AMBOS" }, { "NAME", "NOME" }, { "NUMBER", "NUMERO" }, { "KEYS", "TECLAS" },
	{ "NONE", "NENHUM" }, { "POWER", "POTENCIA" }, { "LAMP", "LANTERNA" }, { "KEY LOCK", "TRAVA TECLAS" },
	{ "SQUELCH +", "SILENC +" }, { "SQUELCH -", "SILENC -" }, { "REVERSE", "REVERSO" }, { "CH TO VFO", "CANAL P/ VFO" },
	{ "TEMP SKIP", "PULO TEMP" }, { "ICON", "ICONE" }, { "PERCENT", "PORCENTO" }, { "1 HOUR", "1 HORA" },
	{ "2 HOURS", "2 HORAS" }, { "TIME", "TEMPO" }, { "CARRIER", "PORTADORA" }, { "SEARCH", "BUSCA" },
	{ "CHANNELS", "CANAIS" }, { "WIDE", "LARGA" }, { "NARROW", "ESTREITA" }, { "BROADCAST", "RADIODIFUSAO" },
	{ "HIGH", "ALTA" }, { "LOW", "BAIXA" }, { "START", "INICIAR" }, { "RX ONLY", "SO RX" }, { "PICK", "ESCOLHA" },
	{ "NO FLASH", "SEM FLASH" }, { "NO SAVE", "SEM SALVAR" }, { "PRESS MENU", "APERTE MENU" },
	{ "NO ZONES", "SEM ZONAS" }, { "VFO: NONE", "VFO: NENHUMA" }, { "ALL", "TODAS" }, { "NO NAME", "SEM NOME" },
	{ "ASK", "PERGUNTAR" }, { "OPEN", "ABRIR" }, { "RESET?", "ZERAR?" }, { "DELETE?", "APAGAR?" },
	{ "MENU YES   EXIT NO", "MENU SIM   EXIT NAO" }, { "NO SUCH APP", "APP AUSENTE" }, { "NORMAL", "NORMAL" },
	{ "LOCKED", "BLOQUEADO" }, { "HAM", "RADIOAMADOR" }, { "UNLOCKED", "LIVRE" },
	{ "PRESS IT ON THE RADIO", "APERTE NO RADIO" }, { "DELETED", "APAGADO" }, { "RESET", "ZERADO" },
	{ "NOT KEPT", "NAO GUARDADO" }, { "DEFAULT", "PADRAO" },
	/* the main screen's bottom line */
	{ "APP NOT INSTALLED", "APP NAO INSTALADO" }, { "BATTERY LOW", "BATERIA FRACA" },
	{ "CHANNEL DELETED", "CANAL APAGADO" }, { "CHANNEL SAVE FAILED", "FALHA AO SALVAR" },
	{ "CHANNEL SAVED", "CANAL SALVO" }, { "CHANNEL TO VFO", "CANAL PARA O VFO" }, { "DELETE FAILED", "FALHA AO APAGAR" },
	{ "EMPTY: KEY = 5 MIN", "VAZIO: TECLA = 5 MIN" }, { "FM RECEIVER FAILED", "FALHA NO RECEPTOR FM" },
	{ "KEYS LOCKED", "TECLAS TRAVADAS" }, { "LOCKED: HOLD #", "TRAVADO: SEGURE #" }, { "NAME SAVED", "NOME SALVO" },
	{ "NO SHIFT HERE", "SEM DESVIO AQUI" }, { "ON FOR 5 MIN MORE", "LIGADO MAIS 5 MIN" },
	{ "PAIR YOUR PHONE NOW", "PAREIE O CELULAR" }, { "PHONE PAIRED", "CELULAR PAREADO" },
	{ "SAFE START", "PARTIDA SEGURA" }, { "SAVE FAILED", "FALHA AO SALVAR" }, { "SAVED", "SALVO" },
	{ "SCAN CANCELLED", "VARREDURA CANCELADA" }, { "SCAN NOT HOLDING", "VARREDURA NAO PAROU" },
	{ "SKIP LIST FULL", "LISTA DE PULO CHEIA" }, { "SKIPPED (1 UNDOES)", "PULADO (1 DESFAZ)" },
	{ "SKIPS CLEARED", "PULOS LIMPOS" }, { "TX BY VOX", "TX PELO VOX" }, { "TONE OK", "TOM OK" },
	{ "NO TONE MATCH", "TOM NAO CONFERE" }, { "VOX ON", "VOX LIGADO" }, { "NO EXT FLASH", "SEM FLASH EXTERNA" },
	{ "KEYS UNLOCKED", "TECLAS LIBERADAS" }, { "POWER LOW", "POTENCIA BAIXA" }, { "POWER HIGH", "POTENCIA ALTA" },
	{ "MONITOR ON", "MONITOR LIGADO" }, { "MONITOR OFF", "MONITOR DESLIGADO" }, { "VOX OFF", "VOX DESLIGADO" },
	{ "TX BY PTT-A", "TX PELO PTT-A" }, { "TX BY PTT-B", "TX PELO PTT-B" }, { "TX BY PTT-A+B", "TX PELO PTT-A+B" },
	{ "MODE OFF: SCANNING", "MODO PARADO: VARRENDO" }, { "MODE OFF: FM RADIO", "MODO PARADO: RADIO FM" },
	{ "MODE APP NOT THERE", "APP DO MODO AUSENTE" }, { "MODE DID NOT START", "MODO NAO INICIOU" },
	{ "TX TIME OUT", "TEMPO DE TX ESGOTADO" },
	{ "APP IS DAMAGED", "APP DANIFICADO" }, { "STORAGE", "ARMAZENAGEM" }, { "RUNNING", "EM EXECUCAO" },
	/* the system's apps and pages */
	{ "VERSION", "VERSAO" }, { "UPTIME", "LIGADO" }, { "LOCK", "TRAVA" }, { "STARTED", "INICIO" },
	{ "EXIT: BACK", "EXIT: VOLTAR" },
	{ "MISSING", "AUSENTE" }, { "NOT FOUND", "NAO ACHADA" }, { "AFTER RESTART", "APOS REINICIO" },
	{ "EXIT    LEAVE", "EXIT    SAIR" },
	/* APPS FROM THE SHELF (Hacked Edition 0.3.1): their names in the APPS list and their title bars, at most 12
	 * characters. tests/lang_host.py finds these in the apps' sources (../UV-5R-Mini-Apps) */
	{ "MARINE", "MARITIMO" }, { "SPECTRUM", "ESPECTRO" }, { "ENH SPECTRUM", "ESPECTRO+" },
	{ "WATERFALL", "CASCATA" }, { "FREQ LIST", "LISTA FREQ" }, { "SIGNAL METER", "MEDIDOR" },
	{ "ANTENNA", "ANTENA" }, { "TIMER", "CRONOMETRO" }, { "HAM REF", "REF RADIOAM" }, { "LEVEL", "NIVEL" },
	{ "BLE SCAN", "BUSCA BLE" }, { "BT INFO", "INFO BT" }, { "NEAR RPTRS", "REPETIDORAS" },
	{ "CALC", "CALCULADORA" }, { "METRONOME", "METRONOMO" }, { "ZONES", "ZONAS" }, { "FREQ COPY", "COPIA FREQ" },
	{ "FLASHMAP", "MAPA FLASH" }, { "FLASH MAP", "MAPA FLASH" }, { "TONECALL", "TOM CHAMADA" },
	{ "RADIO ID", "ID DO RADIO" }, { "GLASS", "PANORAMA" }, { "SIDE A ZONE", "ZONA LADO A" },
	{ "SIDE B ZONE", "ZONA LADO B" }, { "APRS MESSAGE", "APRS MENSAGEM" }, { "APRS SET", "APRS AJUSTES" },
	{ "BLE DEVICE", "APARELHO BLE" }, { "LAST", "ULTIMA" }, { "STILL", "PARADO" }, { "TUNE", "SINTONIA" },
	/* END OF THE APPS */
};

#define N ((unsigned)(sizeof T / sizeof T[0]))

static int same(const char *a, const char *b)
{
	while (*a && *a == *b)
		a++, b++;
	return *a == *b;
}

const char *LANG_Pt(const char *text)
{
	if (!text || !*text)
		return text;
	for (unsigned i = 0; i < N; i++)
		if (T[i].en[0] == text[0] && same(T[i].en, text))
			return T[i].pt;
	return text;
}

unsigned LANG_Count(void) { return N; }
const char *LANG_En(unsigned i) { return i < N ? T[i].en : 0; }
const char *LANG_PtAt(unsigned i) { return i < N ? T[i].pt : 0; }
