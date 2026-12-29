/* Hacked Edition: the screens in Portuguese, English or Spanish. See ui/lang.h.
 *
 * Two tables of whole texts, English, Portuguese, Spanish:
 *   T, found by the English (the firmware's own names: menu rows, values, messages);
 *   P (0.5), found by the Portuguese: what the edition writes in Portuguese in its source (the 0.4 menu's pages, the
 *     help, the main screen's hints and the reasons PTT did not transmit).
 * Rules for a new row:
 *   - a row of capitals: capitals, digits and the font's signs (ui/font.h), and in Spanish N with tilde; a row in
 *     small letters (the hints, the reasons): Latin-1 letters ui/font_ext.h has;
 *   - a menu row's name at most 12 characters, a section's at most 9, the bottom line's at most 21, in all three;
 *   - the English of T exactly as the firmware draws it, the Portuguese of P exactly as the source has it.
 * tests/lang_host.py checks the rules. The tables are in flash; the choice is one byte (gLang). */
#include "ui/lang.h"

uint8_t gLang;                           /* LANG_PT: what every radio had before 0.5 */

typedef struct {
	const char *en, *pt, *es;
} Lang_t;

static const Lang_t T[] = {
	/* the menu's sections and first page */
	{ "MENU", "MENU", "MENU" }, { "CHANNEL", "CANAL", "CANAL" }, { "SCAN", "VARREDURA", "BARRIDO" },
	{ "TRANSMIT", "EMISSAO", "EMISION" },
	{ "APPS", "APPS", "APPS" }, { "SYSTEM", "SISTEMA", "SISTEMA" }, { "BUTTON MAP", "TECLAS", "TECLAS" },
	{ "ABOUT", "SOBRE", "ACERCA DE" },
	/* menu rows */
	{ "WATCH MODE", "MODO ESCUTA", "MODO ESCUCHA" }, { "MEMORY", "MEMORIA", "MEMORIA" },
	{ "SCAN MODE", "MODO VARRER", "MODO BARRIDO" },
	{ "SQUELCH", "SILENCIADOR", "SQUELCH" }, { "STEP", "PASSO", "PASO" }, { "BANDWIDTH", "LARGURA", "ANCHO BANDA" },
	{ "MODULATION", "MODULACAO", "MODULACION" },
	{ "RX TONE", "TOM RX", "TONO RX" }, { "TX TONE", "TOM TX", "TONO TX" }, { "SHIFT", "DESVIO", "DUPLEX" },
	{ "OFFSET", "VALOR DESVIO", "VALOR OFFSET" },
	{ "SCAN FROM", "VARRE DESDE", "BARRE DESDE" }, { "SCAN TO", "VARRE ATE", "BARRE HASTA" },
	/* 0.7: the FM radio's presets */
	{ "PRESETS", "MEMORIAS", "MEMORIAS" }, { "NO PRESETS YET", "SEM MEMORIAS", "SIN MEMORIAS" },
	{ "SAVED AS ", "GRAVADA NA ", "GUARDADA EN " }, { "0 AGAIN: DELETE", "0 DE NOVO: APAGA", "0 OTRA VEZ: BORRA" },
	{ "MENU PLAY =SAVE 0 DEL", "MENU TOCA =GRAVA 0APG", "MENU OIR =GUARDA 0BOR" },
	{ "MENU OR = SAVES HERE", "MENU OU = GRAVA AQUI", "MENU O = GUARDA AQUI" },
	{ "64-108 MHZ ONLY", "SO DE 64 A 108 MHZ", "SOLO 64-108 MHZ" },
	{ "TX POWER", "POTENCIA TX", "POTENCIA TX" }, { "TONE SCAN", "BUSCA TOM", "BUSCA TONO" },
	{ "TSCAN SAVE", "SALVAR TOM", "GUARDA TONO" },
	{ "SAVE CH", "SALVAR CANAL", "GUARDA CANAL" }, { "DEL CH", "APAGAR CANAL", "BORRA CANAL" },
	{ "SCAN ADD", "NA VARREDURA", "EN BARRIDO" },
	{ "CH NAME", "NOME CANAL", "NOMBRE CANAL" }, { "FREQUENCY", "FREQUENCIA", "FRECUENCIA" },
	{ "HOME APP", "APP INICIAL", "APP INICIAL" },
	{ "RADIO NAME", "NOME RADIO", "NOMBRE RADIO" }, { "ZONE", "ZONA", "ZONA" },
	{ "BACKLIGHT", "LUZ DA TELA", "LUZ PANTALLA" }, { "BEEP", "BIPE", "PITIDO" },
	{ "TX TIMEOUT", "LIMITE TX", "LIMITE TX" }, { "BUSY LOCK", "BLOQ OCUPADO", "BLOQ OCUPADO" },
	{ "TAIL ELIM", "SEM CAUDA", "SIN COLA" }, { "RPT TAIL", "CAUDA RPT", "COLA RPT" },
	{ "SIDETONE", "TOM LOCAL", "TONO LOCAL" },
	{ "VOX LEVEL", "NIVEL VOX", "NIVEL VOX" }, { "VOX DELAY", "ATRASO VOX", "RETARDO VOX" },
	{ "DTMF HOLD", "ESPERA DTMF", "ESPERA DTMF" },
	{ "AUTO LOCK", "TRAVA AUTO", "BLOQ AUTO" }, { "MENU EXIT", "SAIDA MENU", "SALIDA MENU" },
	{ "SHOW A AS", "MOSTRAR A", "MOSTRAR A" },
	{ "SHOW B AS", "MOSTRAR B", "MOSTRAR B" }, { "BATTERY", "BATERIA", "BATERIA" }, { "SLEEP", "DORMIR", "REPOSO" },
	{ "BAT SAVE", "ECONOMIA", "AHORRO" },
	{ "= PRESS", "= TOQUE", "= TOQUE" }, { "= DOUBLE", "= DUPLO", "= DOBLE" }, { "= HOLD", "= SEGURAR", "= LARGO" },
	{ "LOCK PTT", "TRAVA PTT", "BLOQ PTT" },
	{ "LAMP PRESS", "LANTERNA", "LINTERNA" }, { "A/B HOLD", "SEGURAR A/B", "A/B LARGO" },
	{ "V/M HOLD", "SEGURAR V/M", "V/M LARGO" },
	{ "MENU HOLD", "SEGURAR MENU", "MENU LARGO" }, { "AM FIX", "CORRIGE AM", "CORRIGE AM" },
	{ "CHG SLEEP", "DORME CARGA", "REPOSO CARGA" },
	{ "MIC GAIN", "GANHO MIC", "GANANCIA MIC" }, { "MIC METER", "MEDIDOR MIC", "MEDIDOR MIC" },
	{ "AWAKE LED", "LED ACORDADO", "LED ACTIVO" },
	{ "SKIP TIME", "TEMPO PULO", "TIEMPO SALTO" }, { "BRIGHTNESS", "BRILHO", "BRILLO" },
	{ "KEY TEST", "TESTE TECLAS", "TEST TECLAS" },
	{ "SLEEP NOW", "DORMIR AGORA", "REPOSO YA" }, { "TASK MANAGER", "TAREFAS", "TAREAS" },
	{ "REGION", "REGIAO", "REGION" }, { "TX LOCK", "TRAVA TX", "BLOQUEO TX" },
	{ "BRAZIL", "BRASIL", "BRASIL" }, { "R1 EUROPE/AFRICA", "R1 EUROPA/AFRICA", "R1 EUROPA/AFRICA" },   /* 0.6 */
	{ "PC INSTALL", "INSTALAR PC", "INSTALAR PC" }, { "BATT RESET", "ZERAR BAT", "REINICIA BAT" },
	{ "WELCOME", "ABERTURA", "BIENVENIDA" },
	{ "AUTO SHIFT", "DESVIO AUTO", "DUPLEX AUTO" }, { "SCREEN+TUNE", "TELA E SOM", "PANTALLA+SON" },
	{ "SCREEN ONLY", "SO TELA", "SOLO DISPLAY" },
	{ "BAND", "FAIXA", "BANDA" }, { "BAND SCAN", "VARRE FAIXA", "BARRE BANDA" }, { "THEME", "TEMA", "TEMA" },
	/* Hacked Edition 0.5 */
	{ "SLOT A", "LADO A", "LADO A" }, { "SLOT B", "LADO B", "LADO B" }, { "SLOT C", "LADO C", "LADO C" },
	{ "PRIO EVERY", "PRIO A CADA", "PRIO CADA" },
	{ "PRIO CH", "CANAL PRIO", "CANAL PRIO" }, { "SCAN LIST", "LISTA VARRER", "LISTA BARRER" },
	{ "LAYOUT", "DISPOSICAO", "DISPOSICION" },
	{ "LOW POWER", "TELA ECO", "PANTALLA ECO" }, { "CALLSIGN", "INDICATIVO", "INDICATIVO" },
	{ "CW ID EVERY", "INTERVALO", "INTERVALO" },
	/* the system's own apps */
	{ "FM RADIO", "RADIO FM", "RADIO FM" }, { "WEATHER", "METEOROLOGIA", "METEOROLOGIA" },
	{ "HEARD", "OUVIDOS", "ESCUCHADOS" },
	{ "SYSTEM INFO", "INFO SISTEMA", "INFO SISTEMA" },
	/* values */
	{ "OFF", "DESL", "APAG" }, { "ON", "LIG", "ENC" }, { "SINGLE VFO", "VFO UNICO", "VFO UNICO" },
	{ "SINGLE WATCH", "ESCUTA UNICA", "ESCUCHA UNICA" },
	{ "DUAL WATCH", "ESCUTA DUPLA", "ESCUCHA DOBLE" }, { "TRIPLE WATCH", "ESCUTA TRIPLA", "ESCUCHA TRIPLE" },
	{ "MUTE", "MUDO", "SILENCIO" },
	{ "LIST", "LISTA", "LISTA" }, { "ALL CH", "TODOS", "TODOS" }, { "CARDS", "CARTOES", "TARJETAS" },
	{ "AUTO 20%", "AUTO 20%", "AUTO 20%" }, { "SESSION", "SESSAO", "SESION" }, { "ALWAYS", "SEMPRE", "SIEMPRE" },
	{ "BOT", "INICIO", "INICIO" },
	{ "EOT", "FIM", "FIN" }, { "BOTH", "AMBOS", "AMBOS" }, { "NAME", "NOME", "NOMBRE" },
	{ "NUMBER", "NUMERO", "NUMERO" }, { "KEYS", "TECLAS", "TECLAS" },
	{ "NONE", "NENHUM", "NINGUNO" }, { "POWER", "POTENCIA", "POTENCIA" }, { "LAMP", "LANTERNA", "LINTERNA" },
	{ "KEY LOCK", "TRAVA TECLAS", "BLOQ TECLAS" },
	{ "SQUELCH +", "SILENC +", "SQUELCH +" }, { "SQUELCH -", "SILENC -", "SQUELCH -" },
	{ "REVERSE", "REVERSO", "REVERSO" }, { "CH TO VFO", "CANAL P/ VFO", "CANAL A VFO" },
	{ "TEMP SKIP", "PULO TEMP", "SALTO TEMP" }, { "ICON", "ICONE", "ICONO" }, { "PERCENT", "PORCENTO", "PORCENTAJE" },
	{ "1 HOUR", "1 HORA", "1 HORA" },
	{ "2 HOURS", "2 HORAS", "2 HORAS" }, { "TIME", "TEMPO", "TIEMPO" }, { "CARRIER", "PORTADORA", "PORTADORA" },
	{ "SEARCH", "BUSCA", "BUSCAR" },
	{ "CHANNELS", "CANAIS", "CANALES" }, { "WIDE", "LARGA", "ANCHA" }, { "NARROW", "ESTREITA", "ESTRECHA" },
	{ "BROADCAST", "RADIODIFUSAO", "RADIODIFUSION" },
	{ "HIGH", "ALTA", "ALTA" }, { "LOW", "BAIXA", "BAJA" }, { "START", "INICIAR", "INICIAR" },
	{ "RX ONLY", "SO RX", "SOLO RX" }, { "PICK", "ESCOLHA", "ELIJA" },
	{ "NO FLASH", "SEM FLASH", "SIN FLASH" }, { "NO SAVE", "SEM SALVAR", "SIN GUARDAR" },
	{ "PRESS MENU", "APERTE MENU", "PULSE MENU" },
	{ "NO ZONES", "SEM ZONAS", "SIN ZONAS" }, { "VFO: NONE", "VFO: NENHUMA", "VFO: NINGUNA" },
	{ "ALL", "TODAS", "TODAS" }, { "NO NAME", "SEM NOME", "SIN NOMBRE" },
	{ "ASK", "PERGUNTAR", "PREGUNTAR" }, { "OPEN", "ABRIR", "ABRIR" }, { "RESET?", "ZERAR?", "REINICIAR?" },
	{ "DELETE?", "APAGAR?", "BORRAR?" },
	{ "MENU YES   EXIT NO", "MENU SIM   EXIT NAO", "MENU SI   EXIT NO" },
	{ "NO SUCH APP", "APP AUSENTE", "APP AUSENTE" }, { "NORMAL", "NORMAL", "NORMAL" },
	{ "LOCKED", "BLOQUEADO", "BLOQUEADO" }, { "HAM", "RADIOAMADOR", "AFICIONADO" }, { "UNLOCKED", "LIVRE", "LIBRE" },
	{ "PRESS IT ON THE RADIO", "APERTE NO RADIO", "PULSE EN EL RADIO" }, { "DELETED", "APAGADO", "BORRADO" },
	{ "RESET", "ZERADO", "REINICIADO" },
	{ "NOT KEPT", "NAO GUARDADO", "NO GUARDADO" }, { "DEFAULT", "PADRAO", "POR DEFECTO" },
	/* the main screen's bottom line */
	{ "APP NOT INSTALLED", "APP NAO INSTALADO", "APP NO INSTALADA" },
	{ "BATTERY LOW", "BATERIA FRACA", "BATERIA BAJA" },
	{ "CHANNEL DELETED", "CANAL APAGADO", "CANAL BORRADO" },
	{ "CHANNEL SAVE FAILED", "FALHA AO SALVAR", "ERROR AL GUARDAR" },
	{ "CHANNEL SAVED", "CANAL SALVO", "CANAL GUARDADO" }, { "CHANNEL TO VFO", "CANAL PARA O VFO", "CANAL AL VFO" },
	{ "DELETE FAILED", "FALHA AO APAGAR", "ERROR AL BORRAR" },
	{ "EMPTY: KEY = 5 MIN", "VAZIO: TECLA = 5 MIN", "VACIO: TECLA = 5 MIN" },
	{ "FM RECEIVER FAILED", "FALHA NO RECEPTOR FM", "FALLO RECEPTOR FM" },
	{ "KEYS LOCKED", "TECLAS TRAVADAS", "TECLAS BLOQUEADAS" },
	{ "LOCKED: HOLD #", "TRAVADO: SEGURE #", "BLOQUEO: MANTENGA #" },
	{ "NAME SAVED", "NOME SALVO", "NOMBRE GUARDADO" },
	{ "NO SHIFT HERE", "SEM DESVIO AQUI", "SIN DUPLEX AQUI" },
	{ "ON FOR 5 MIN MORE", "LIGADO MAIS 5 MIN", "ENCENDIDO 5 MIN MAS" },
	{ "PAIR YOUR PHONE NOW", "PAREIE O CELULAR", "EMPAREJE EL CELULAR" },
	{ "PHONE PAIRED", "CELULAR PAREADO", "CELULAR EMPAREJADO" },
	{ "SAFE MODE", "MODO SEGURO", "MODO SEGURO" }, { "SAFE MODE: RX/TX OFF", "SEGURO: SEM RX/TX", "SEGURO: SIN RX/TX" },
	{ "SAFE START", "PARTIDA SEGURA", "INICIO SEGURO" }, { "SAVE FAILED", "FALHA AO SALVAR", "ERROR AL GUARDAR" },
	{ "SAVED", "SALVO", "GUARDADO" },
	{ "SCAN CANCELLED", "VARREDURA CANCELADA", "BARRIDO CANCELADO" },
	{ "SCAN NOT HOLDING", "VARREDURA NAO PAROU", "BARRIDO NO SE DETUVO" },
	{ "SKIP LIST FULL", "LISTA DE PULO CHEIA", "LISTA DE SALTO LLENA" },
	{ "SKIPPED (1 UNDOES)", "PULADO (1 DESFAZ)", "SALTADO (1 DESHACE)" },
	{ "SKIPS CLEARED", "PULOS LIMPOS", "SALTOS BORRADOS" }, { "TX BY VOX", "TX PELO VOX", "TX POR VOX" },
	{ "TONE OK", "TOM OK", "TONO OK" },
	{ "NO TONE MATCH", "TOM NAO CONFERE", "TONO NO COINCIDE" }, { "VOX ON", "VOX LIGADO", "VOX ENCENDIDO" },
	{ "NO EXT FLASH", "SEM FLASH EXTERNA", "SIN FLASH EXTERNA" },
	{ "KEYS UNLOCKED", "TECLAS LIBERADAS", "TECLAS LIBERADAS" }, { "POWER LOW", "POTENCIA BAIXA", "POTENCIA BAJA" },
	{ "POWER HIGH", "POTENCIA ALTA", "POTENCIA ALTA" },
	{ "MONITOR ON", "MONITOR LIGADO", "MONITOR ENCENDIDO" },
	{ "MONITOR OFF", "MONITOR DESLIGADO", "MONITOR APAGADO" }, { "VOX OFF", "VOX DESLIGADO", "VOX APAGADO" },
	{ "TX BY PTT-A", "TX PELO PTT-A", "TX POR PTT-A" }, { "TX BY PTT-B", "TX PELO PTT-B", "TX POR PTT-B" },
	{ "TX BY PTT-A+B", "TX PELO PTT-A+B", "TX POR PTT-A+B" },
	{ "MODE OFF: SCANNING", "MODO PARADO: VARRENDO", "MODO PARADO: BARRIDO" },
	{ "MODE OFF: FM RADIO", "MODO PARADO: RADIO FM", "MODO PARADO: RADIO FM" },
	{ "MODE APP NOT THERE", "APP DO MODO AUSENTE", "APP DEL MODO AUSENTE" },
	{ "MODE DID NOT START", "MODO NAO INICIOU", "EL MODO NO INICIO" },
	{ "TX TIME OUT", "TEMPO DE TX ESGOTADO", "TIEMPO DE TX AGOTADO" },
	{ "APP IS DAMAGED", "APP DANIFICADO", "APP DA\321ADA" }, { "STORAGE", "ARMAZENAGEM", "ALMACENAMIENTO" },
	{ "RUNNING", "EM EXECUCAO", "EN EJECUCION" },
	/* the system's apps and pages */
	{ "VERSION", "VERSAO", "VERSION" }, { "UPTIME", "LIGADO", "ENCENDIDO" }, { "LOCK", "TRAVA", "TRABA" },
	{ "STARTED", "INICIO", "INICIO" },
	{ "EXIT: BACK", "EXIT: VOLTAR", "EXIT: VOLVER" },
	{ "MISSING", "AUSENTE", "AUSENTE" }, { "NOT FOUND", "NAO ACHADA", "NO HALLADA" },
	{ "AFTER RESTART", "APOS REINICIO", "TRAS REINICIO" },
	{ "EXIT    LEAVE", "EXIT    SAIR", "EXIT    SALIR" },
	/* Hacked Edition 0.5: LANGUAGE, the task manager and SYSTEM INFO (modules, through the app interface) */
	{ "LANGUAGE", "IDIOMA", "IDIOMA" }, { "CPU", "CPU", "CPU" }, { "WAIT", "ESPERA", "ESPERA" },
	{ "CYCLE", "CICLO", "CICLO" }, { "RADIO", "RADIO", "RADIO" }, { "IN TX", "EM TX", "EN TX" },
	{ "RECEIVING", "RECEBENDO", "RECIBIENDO" }, { "LISTENING", "ESCUTANDO", "ESCUCHANDO" },
	{ "WATCH", "VIGIA", "VIGIA" }, { "CONNECTED", "CONECTADO", "CONECTADO" }, { "READY", "PRONTO", "LISTO" },
	{ "VARIABLES", "VARIAVEIS", "VARIABLES" }, { "BUFFERS", "BUFFERS", "BUFFERS" }, { "STACK", "PILHA", "PILA" },
	{ "CORE", "NUCLEO", "NUCLEO" }, { "FREE", "LIVRE", "LIBRE" }, { "EXTERNAL", "EXTERNA", "EXTERNA" },
	{ "NO APPS", "SEM APPS", "SIN APPS" }, { "= PAGE  MENU OPENS", "= PAGINA MENU ABRE", "= PAGINA MENU ABRE" },
	{ "= PAGE  EXIT BACK", "= PAGINA EXIT VOLTA", "= PAGINA EXIT VUELVE" },
	{ "UP/DN   PAGE OR\n        AN APP\n=       NEXT PAGE\nMENU    OPENS THE APP\nEXIT    LEAVE", "UP/DN   PAGINA OU\n        UM APP\n=       OUTRA PAGINA\nMENU    ABRE O APP\nEXIT    SAIR", "UP/DN   PAGINA O\n        UNA APP\n=       OTRA PAGINA\nMENU    ABRE LA APP\nEXIT    SALIR" },
	{ " IN USE", " USADOS", " EN USO" },
	/* APPS FROM THE SHELF (Hacked Edition 0.3.1): their names in the APPS list and their title bars, at most 12
	 * characters. tests/lang_host.py finds these in the apps' sources (../UV-5R-Mini-Apps) */
	{ "MARINE", "MARITIMO", "MARITIMO" }, { "SPECTRUM", "ESPECTRO", "ESPECTRO" },
	{ "ENH SPECTRUM", "ESPECTRO+", "ESPECTRO+" },
	{ "WATERFALL", "CASCATA", "CASCADA" }, { "FREQ LIST", "LISTA FREQ", "LISTA FREC" },
	{ "SIGNAL METER", "MEDIDOR", "MEDIDOR" },
	{ "ANTENNA", "ANTENA", "ANTENA" }, { "TIMER", "CRONOMETRO", "CRONOMETRO" },
	{ "HAM REF", "REF RADIOAM", "GUIA RADIO" }, { "LEVEL", "NIVEL", "NIVEL" },
	{ "BLE SCAN", "BUSCA BLE", "BUSCA BLE" }, { "BT INFO", "INFO BT", "INFO BT" },
	{ "NEAR RPTRS", "REPETIDORAS", "REPETIDORAS" },
	{ "CALC", "CALCULADORA", "CALCULADORA" }, { "METRONOME", "METRONOMO", "METRONOMO" },
	{ "ZONES", "ZONAS", "ZONAS" }, { "FREQ COPY", "COPIA FREQ", "COPIA FREC" },
	{ "FLASHMAP", "MAPA FLASH", "MAPA FLASH" }, { "FLASH MAP", "MAPA FLASH", "MAPA FLASH" },
	{ "TONECALL", "TOM CHAMADA", "TONO LLAMADA" },
	{ "RADIO ID", "ID DO RADIO", "ID DE RADIO" }, { "GLASS", "PANORAMA", "PANORAMA" },
	{ "SIDE A ZONE", "ZONA LADO A", "ZONA LADO A" },
	{ "SIDE B ZONE", "ZONA LADO B", "ZONA LADO B" }, { "APRS MESSAGE", "APRS MENSAGEM", "APRS MENSAJE" },
	{ "APRS SET", "APRS AJUSTES", "APRS AJUSTES" },
	{ "BLE DEVICE", "APARELHO BLE", "EQUIPO BLE" }, { "LAST", "ULTIMA", "ULTIMA" }, { "STILL", "PARADO", "DETENIDO" },
	{ "TUNE", "SINTONIA", "SINTONIA" },
	/* END OF THE APPS */
};

/* Hacked Edition 0.5: the texts the edition writes in Portuguese in its own source (the 0.4 menu's pages, the help,
 * the main screen's hints and reasons, its messages), found by their Portuguese, which must be the source's exactly. */
static const Lang_t P[] = {
	/* 0.7: the FM radio's bottom line */
	{ "MENU MEM =SEEK *# VOL", "MENU MEM =BUSCA *#VOL", "MENU MEM =BUSCA *#VOL" },
	{ "SEEKING...", "PROCURANDO...", "BUSCANDO..." }, { "FM CLOCK IS WRONG", "RELOGIO FM ERRADO", "RELOJ FM ERRONEO" },
	{ "FM DID NOT START", "FM NAO INICIOU", "FM NO INICIO" },
	{ "SETTINGS", "AJUSTES", "AJUSTES" }, { "SETTINGS A", "AJUSTES A", "AJUSTES A" },
	{ "SETTINGS B", "AJUSTES B", "AJUSTES B" }, { "MORE", "MAIS", "MAS" }, { "SCAN", "VARREDURA", "BARRIDO" },
	{ "CHANNELS", "CANAIS", "CANALES" }, { "UTILITIES", "UTILIDADES", "UTILIDADES" }, { "LISTEN", "ESCUTA", "ESCUCHA" },
	{ "SCREEN+AUDIO", "TELA E SOM", "PANTALLA+SON" }, { "TRANSMIT", "TRANSMITIR", "TRANSMITIR" },
	{ "SYSTEM", "SISTEMA", "SISTEMA" }, { "TONES", "TONS", "TONOS" }, { "SHIFT", "DESVIO", "DUPLEX" },
	{ "SCREEN", "TELA", "PANTALLA" }, { "SOUND", "SOM", "SONIDO" }, { "POWER", "ENERGIA", "ENERGIA" },
	{ "ADVANCED", "AVANCADO", "AVANZADO" }, { "KEYS", "TECLAS", "TECLAS" }, { "BUTTONS", "BOTOES", "BOTONES" },
	{ "WATCH", "VIGIA", "VIGIA" }, { "SPECTRUM", "ESPECTRO", "ESPECTRO" }, { "FREQ COPY", "COPIA FREQ", "COPIA FREC" },
	{ "FM RADIO", "RADIO FM", "RADIO FM" }, { "REVERSE", "REVERSO", "REVERSO" },
	{ "CH TO VFO", "CANAL P/ VFO", "CANAL A VFO" }, { "C = ACTIVE", "C = ATIVO", "C = ACTIVO" },
	{ "SWAP C", "TROCA C", "CAMBIA C" }, { "TOOLS", "FERRAMENTAS", "HERRAMIENTAS" }, { "SCN", "VAR", "BAR" },
	{ "LSN", "ESC", "ESC" }, { "TLS", "FER", "HER" }, { "SYS", "SIS", "SIS" }, { "DARK", "ESCURO", "OSCURO" },
	{ "DAY", "DIA", "DIA" }, { "NIGHT", "NOITE", "NOCHE" }, { "PHOSPHOR", "FOSFORO", "FOSFORO" },
	{ "AMBER", "AMBAR", "AMBAR" }, { "ICE", "GELO", "HIELO" }, { "XENON", "XENONIO", "XENON" },
	{ "SODIUM", "SODIO", "SODIO" }, { "ULTRAVIOLET", "ULTRAVIOLETA", "ULTRAVIOLETA" },
	{ "CUSTOM", "PROPRIO", "PROPIO" }, { "MAIN", "PRINCIPAL", "PRINCIPAL" }, { "HELP", "AJUDA", "AYUDA" },
	{ "FROM THE MAIN SCREEN:", "DA TELA PRINCIPAL:", "DESDE LA PANTALLA:" },
	{ "YOUR KEYS:", "SUAS TECLAS:", "SUS TECLAS:" },
	{ "ARROWS MORE EXIT BACK", "SETAS MAIS EXIT VOLTA", "FLECHAS MAS EXIT SALE" },
	{ "HOLD =  ", "SEGURE =  ", "MANTENGA =  " }, { "HOLD A/B  ", "SEGURE A/B  ", "MANTENGA A/B  " },
	{ "HOLD V/M  ", "SEGURE V/M  ", "MANTENGA V/M  " }, { "HOLD MENU  ", "SEGURE MENU  ", "MANTENGA MENU  " },
	{ "Low", "Baixa", "Baja" }, { "High", "Alta", "Alta" }, { "On", "Ligada", "Encendida" },
	{ "Off", "Desligada", "Apagada" }, { "On", "Ligado", "Encendido" }, { "Off", "Desligado", "Apagado" },
	{ "Swapped", "Trocado", "Invertido" }, { "Power", "Pot\352ncia", "Potencia" },
	{ "Dual watch", "Escuta dupla", "Escucha doble" }, { "Step", "Passo", "Paso" }, { "Hold", "Segure", "Mantenga" },
	{ "MENU  0-9 Freq  = Scan", "MENU  0-9 Freq  = Varre", "MENU  0-9 Frec  = Barre" },
	{ "MENU  0-9 No.  = Scan", "MENU  0-9 N\272  = Varre", "MENU  0-9 N\272  = Barre" },
	{ "MENU Ok  EXIT Clear", "MENU Ok  EXIT Apaga", "MENU Ok  EXIT Borra" },
	{ "\200\201 Way  0 Skip  = Stop",
	  "\200\201 Rumo  0 Pula  = Para",
	  "\200\201 Ir  0 Salta  = Para" },
	{ "# Hold to unlock", "# Segure p/ destravar", "# Mantenga: destraba" },
	{ "PTT Release to stop", "PTT Solte para parar", "PTT Suelte para parar" },
	{ "PTT Release the key", "PTT Solte o bot\343o", "PTT Suelte el bot\363n" },
	{ "\200\201  MENU Open  EXIT Quit",
	  "\200\201  MENU Abre  EXIT Sai",
	  "\200\201  MENU Abre  EXIT Sale" },
	{ "\200\201 Change  MENU Save", "\200\201 Muda  MENU Grava", "\200\201 Cambia  MENU Graba" },
	{ "0-9  \200\201  MENU  EXIT Back",
	  "0-9  \200\201  MENU  EXIT Volta",
	  "0-9  \200\201  MENU  EXIT Atr\341s" },
	{ "SCANNING", "VARRENDO", "BARRIENDO" }, { "NO TX", "SEM TX", "SIN TX" }, { "HITS ", "ACHADOS ", "HALLAZGOS " },
	{ "NOTHING YET", "NADA AINDA", "NADA AUN" }, { "TONE 1750 Hz", "TOM 1750 Hz", "TONO 1750 Hz" },
	{ "TRANSMITTING", "TRANSMITINDO", "TRANSMITIENDO" }, { "off", "desligado", "apagado" }, { "of", "de", "de" },
	{ "paused", "pausado", "en pausa" }, { "WILL NOT TRANSMIT", "N\303O TRANSMITE", "NO TRANSMITE" },
	{ "NO TX: OUT OF BAND", "SEM TX: FORA DA FAIXA", "SIN TX: FUERA BANDA" },
	{ "NO TX ON THIS FREQ", "SEM TX NESTA FREQ", "SIN TX EN ESTA FREC" },
	{ "NO TX: SAFE MODE", "SEM TX: MODO SEGURO", "SIN TX: MODO SEGURO" },
	{ "NO TX: LOCKED", "SEM TX: TRAVADO", "SIN TX: BLOQUEADO" },
	{ "RX ONLY CHANNEL", "CANAL SO RECEPCAO", "CANAL SOLO RX" },
	{ "NO TX IN AM/USB", "SEM TX EM AM/USB", "SIN TX EN AM/USB" },
	{ "NO TX: NO CALIB", "SEM TX: SEM CALIB", "SIN TX: SIN CALIB" },
	{ "NO TX: CALIBRATION 0", "SEM TX: CALIBRACAO 0", "SIN TX: CALIBRACION 0" },
	{ "NO TX IN FM RADIO", "SEM TX NO RADIO FM", "SIN TX EN RADIO FM" },
	{ "NO VOICE TX IN CW", "SEM TX DE VOZ EM CW", "SIN TX DE VOZ EN CW" },
	{ "NO TX IN THIS BUILD", "SEM TX NESTA VERSAO", "VERSION SOLO RX" },
	{ "NO TX: UPDATING", "SEM TX: ATUALIZANDO", "SIN TX: ACTUALIZANDO" },
	{ "NO TX: BUSY", "SEM TX: OCUPADO", "SIN TX: OCUPADO" },
	{ "NO TX: BATTERY LOW", "SEM TX: BATERIA FRACA", "SIN TX: BATERIA BAJA" },
	{ "\001 MHz is outside the amateur bands of the region chosen (SYSTEM, REGION).",
	  "\001 MHz est\341 fora das faixas de radioamador da regi\343o escolhida (SISTEMA, REGI\303O).",
	  "\001 MHz est\341 fuera de las bandas de radioaficionado de la regi\363n elegida (SISTEMA, REGI\323N)." },
	{ "\001 MHz is outside the bands this radio transmits on.",
	  "\001 MHz est\341 fora das faixas em que este r\341dio transmite.",
	  "\001 MHz est\341 fuera de las bandas en que este radio transmite." },
	{ "Transmitting is locked in the menu (TX LOCK). Receive only.",
	  "A transmiss\343o est\341 travada no menu (TX LOCK). S\363 recep\347\343o.",
	  "La transmisi\363n est\341 bloqueada en el men\372 (TX LOCK). Solo recepci\363n." },
	{ "This channel was saved as receive only.",
	  "Este canal foi gravado como s\363 recep\347\343o.",
	  "Este canal se guard\363 como solo recepci\363n." },
	{ "In AM and USB the radio only receives. Set the modulation to FM.",
	  "Em AM e USB o r\341dio s\363 recebe. Mude a modula\347\343o para FM.",
	  "En AM y USB el radio solo recibe. Cambie la modulaci\363n a FM." },
	{ "The radio has no factory calibration: without it the power would come out wrong.",
	  "O r\341dio est\341 sem a calibra\347\343o de f\341brica: sem ela a pot\352ncia sairia errada.",
	  "El radio no tiene la calibraci\363n de f\341brica: sin ella la potencia saldr\355a mal." },
	{ "The power calibration of this frequency is zero.",
	  "A calibra\347\343o de pot\352ncia desta frequ\352ncia est\341 zerada.",
	  "La calibraci\363n de potencia de esta frecuencia est\341 en cero." },
	{ "In the FM radio the set only listens. Leave it to transmit.",
	  "No r\341dio FM o aparelho s\363 escuta. Saia dele para transmitir.",
	  "En la radio FM el equipo solo escucha. Salga de ella para transmitir." },
	{ "In CW mode the voice does not go on the air. Transmit with the CW key.",
	  "No modo CW a voz n\343o vai ao ar. Transmita pela chave de CW.",
	  "En modo CW la voz no sale al aire. Transmita con el manipulador de CW." },
	{ "This firmware build is receive only.",
	  "Esta vers\343o do firmware \351 s\363 de recep\347\343o.",
	  "Esta versi\363n del firmware es solo de recepci\363n." },
	{ "An update is in progress. Wait for it to finish.",
	  "H\341 uma atualiza\347\343o em andamento. Espere ela terminar.",
	  "Hay una actualizaci\363n en curso. Espere a que termine." },
	{ "The channel is busy and busy channel lockout (BCL) is on.",
	  "O canal est\341 ocupado e o bloqueio de canal ocupado (BCL) est\341 ligado.",
	  "El canal est\341 ocupado y el bloqueo de canal ocupado (BCL) est\341 activado." },
	{ "Battery below 5%. Charge the radio to transmit.",
	  "Bateria abaixo de 5%. Carregue o r\341dio para transmitir.",
	  "Bater\355a por debajo del 5%. Cargue el radio para transmitir." },
	{ "The maximum transmit time (TOT) ran out. Release PTT and talk again.",
	  "Acabou o tempo m\341ximo de transmiss\343o (TOT). Solte o PTT e fale de novo.",
	  "Se agot\363 el tiempo m\341ximo de transmisi\363n (TOT). Suelte el PTT y hable de nuevo." },
	{ "BAND: VFO ONLY", "BANDA: SO NO VFO", "BANDA: SOLO EN VFO" }, { "CW ID SAVED", "CW ID SALVO", "CW ID GUARDADO" },
	{ "CW ID OFF", "CW ID DESLIGADO", "CW ID APAGADO" },
	{ "C EMPTY: C = ACTIVE", "C VAZIO: C = ATIVO", "C VACIO: C = ACTIVO" },
	{ "SWAPPED WITH C", "TROCOU COM C", "CAMBIADO CON C" },
	{ "10 LETTERS AT MOST", "10 LETRAS NO MAXIMO", "10 LETRAS COMO MAXIMO" },
	{ "INVALID CALLSIGN", "INDICATIVO INVALIDO", "INDICATIVO INVALIDO" },
	{ "DW PAUSED: ", "DW PAUSADO: ", "DW PAUSA: " }, { "OPENING...", "ABRINDO...", "ABRIENDO..." },
	{ "ANY KEY: BACK", "OUTRA TECLA: VOLTA", "OTRA TECLA: VUELVE" },
	{ "USE AT START?", "USAR AO LIGAR?", "USAR AL INICIO?" }, { ": SIGNAL", ": SINAL", ": SE\321AL" },
	{ " USED", " USADO", " USADO" }, { " NEW", " NOVO", " NUEVO" }, { " SURE?", " CERTO?", " LISTO?" },
	{ "TONE SCAN ", "BUSCA TOM ", "BUSCA TONO " }, { "STEP ", "PASSO ", "PASO " },
	{ "SQUELCH ", "SILENCIADOR ", "SQUELCH " }, { "FULL 0.0V", "CHEIA 0.0V", "LLENA 0.0V" }, { "HIGH", "ALTA", "ALTA" },
	{ "LOW", "BAIXA", "BAJA" }, { "EXIT: BACK", "EXIT: VOLTAR", "EXIT: VOLVER" },
	/* 0.6: the warning before a new amateur region (MENU sets it) */
	{ "OPERATE ONLY", "OPERE SO DENTRO", "OPERE SOLO DENTRO" },
	{ "WITHIN YOUR LICENCE", "DA SUA LICENCA", "DE SU LICENCIA" },
};

#define N  ((unsigned)(sizeof T / sizeof T[0]))
#define NP ((unsigned)(sizeof P / sizeof P[0]))

static int same(const char *a, const char *b)
{
	while (*a && *a == *b)
		a++, b++;
	return *a == *b;
}

static const char *pick(const Lang_t *r)
{
	return gLang == LANG_EN ? r->en : gLang == LANG_ES ? r->es : r->pt;
}

const char *LANG_Pt(const char *text)
{
	if (!text || !*text)
		return text;
	for (unsigned i = 0; i < N; i++)
		if (T[i].en[0] == text[0] && same(T[i].en, text))
			return pick(&T[i]);
	for (unsigned i = 0; i < NP; i++)
		if (P[i].pt[0] == text[0] && same(P[i].pt, text))
			return gLang == LANG_PT ? text : pick(&P[i]);
	return text;
}

unsigned LANG_Count(void) { return N + NP; }
const char *LANG_En(unsigned i) { return i < N ? T[i].en : i < N + NP ? P[i - N].en : 0; }
const char *LANG_PtAt(unsigned i) { return i < N ? T[i].pt : i < N + NP ? P[i - N].pt : 0; }
const char *LANG_EsAt(unsigned i) { return i < N ? T[i].es : i < N + NP ? P[i - N].es : 0; }
unsigned LANG_Native(void) { return N; }
