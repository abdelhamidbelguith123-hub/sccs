#pragma once
// ============================================================
// config.h - broches et paramètres du scénario S.C.C.S.
// Les seuils sont des paramètres du scénario simulé, pas des
// limites universelles valables pour tous les produits.
// ============================================================

// ---------- Broches (doivent correspondre à diagram.json) ----------
constexpr int PIN_DS18B20   = 4;   // 1-Wire, température de stockage
constexpr int PIN_DHT22     = 16;  // température/humidité ambiantes
constexpr int PIN_DOOR      = 14;  // bouton = contact de porte (INPUT_PULLUP)
constexpr int PIN_LDR_DO    = 34;  // sortie numérique du module LDR (entrée seule)
constexpr int PIN_LED_GREEN = 33;  // fonctionnement normal
constexpr int PIN_LED_RED   = 25;  // alarme
constexpr int PIN_LED_BLUE  = 26;  // compresseur simulé (refroidissement)
constexpr int PIN_BUZZER    = 27;  // buzzer
constexpr int PIN_SDA       = 21;
constexpr int PIN_SCL       = 22;

// ---------- Afficheur ----------
constexpr uint8_t LCD_ADDR = 0x27;
constexpr uint8_t LCD_COLS = 16;
constexpr uint8_t LCD_ROWS = 2;

// ---------- Seuils de température (°C) ----------
constexpr float TEMP_CRITICAL      = 8.0f;  // > : alarme température critique
constexpr float TEMP_CRITICAL_CLR  = 7.5f;  // <= : fin de l'alarme (hystérésis 0,5 °C)
constexpr float TEMP_COOL_ON       = 6.0f;  // >= : démarrage du refroidissement
constexpr float TEMP_COOL_OFF      = 4.0f;  // <= : arrêt du refroidissement
constexpr float TEMP_VALID_MIN     = -40.0f;
constexpr float TEMP_VALID_MAX     = 85.0f;

// ---------- Temporisations (ms) ----------
constexpr unsigned long DOOR_ALARM_MS        = 30000UL; // porte ouverte trop longtemps
constexpr unsigned long COMPRESSOR_MIN_OFF_MS = 5000UL; // anti-cycles courts (simulation)
constexpr unsigned long DEBOUNCE_MS          = 40UL;

constexpr unsigned long DS18B20_PERIOD_MS    = 1000UL;  // période de mesure
constexpr unsigned long DS18B20_CONV_MS      = 800UL;   // conversion 12 bits ~750 ms
constexpr unsigned long DHT22_PERIOD_MS      = 2500UL;  // >= 2 s imposé par le DHT22
constexpr unsigned long LDR_PERIOD_MS        = 200UL;
constexpr unsigned long DISPLAY_PERIOD_MS    = 400UL;
constexpr unsigned long BLINK_PERIOD_MS      = 300UL;   // clignotement alarme
constexpr unsigned long BEEP_PERIOD_MS       = 500UL;   // bip alarme
constexpr unsigned long SERIAL_PERIOD_MS     = 2000UL;  // trace périodique

// ---------- Buzzer ----------
constexpr int BUZZER_FREQ_HZ = 2000;