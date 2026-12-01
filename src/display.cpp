#include "display.h"
#include "config.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

static LiquidCrystal_I2C lcd(LCD_ADDR, LCD_COLS, LCD_ROWS);
static unsigned long lastRefresh = 0;
static char lastLine[LCD_ROWS][LCD_COLS + 1] = {"", ""};

// Écrit une ligne complète (complétée par des espaces) seulement si elle a changé :
// pas de lcd.clear(), donc pas de scintillement.
static void writeLine(uint8_t row, const char *text) {
  char buf[LCD_COLS + 1];
  snprintf(buf, sizeof(buf), "%-16.16s", text);
  if (strcmp(buf, lastLine[row]) != 0) {
    lcd.setCursor(0, row);
    lcd.print(buf);
    strcpy(lastLine[row], buf);
  }
}

static const char *causeText(uint8_t causes) {
  if (causes & CAUSE_SENSOR_FAIL) return "CAPTEUR HS";
  if (causes & CAUSE_TEMP_HIGH)   return "T CRITIQUE";
  if (causes & CAUSE_DOOR_LONG)   return "PORTE >30s";
  return "";
}

void displayBegin() {
  Wire.begin(PIN_SDA, PIN_SCL);
  lcd.init();
  lcd.backlight();
  writeLine(0, "S.C.C.S.");
  writeLine(1, "Demarrage...");
}

void displayUpdate(const SensorData &d, const Outputs &out) {
  unsigned long now = millis();
  if (now - lastRefresh < DISPLAY_PERIOD_MS) return;
  lastRefresh = now;

  char l1[24], l2[24];

  // Ligne 1 : température de stockage + état
  const char *st = (out.state == SystemState::NORMAL)    ? "NORMAL"
                 : (out.state == SystemState::COOLING)   ? "COOL"
                 : (out.state == SystemState::DOOR_OPEN) ? "PORTE"
                                                         : "ALARM";
  if (d.storageValid) snprintf(l1, sizeof(l1), "T:%5.1fC %-6s", d.storageTemp, st);
  else                snprintf(l1, sizeof(l1), "T: --.-C %-6s", st);

  // Ligne 2 : cause de l'alarme, sinon humidité, porte et lumière
  if (out.state == SystemState::ALARM) {
    snprintf(l2, sizeof(l2), "!%s", causeText(out.causes));
  } else {
    if (d.ambientValid)
      snprintf(l2, sizeof(l2), "H%2.0f%% D:%c L:%c", d.humidity,
               d.doorOpen ? 'O' : 'F', d.lightDetected ? '*' : '-');
    else
      snprintf(l2, sizeof(l2), "H--%% D:%c L:%c",
               d.doorOpen ? 'O' : 'F', d.lightDetected ? '*' : '-');
  }

  writeLine(0, l1);
  writeLine(1, l2);
}