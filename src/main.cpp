// S.C.C.S. - Smart Cold Chain & Storage Monitoring System
// Coordination des modules : sensors -> controller -> alarm / display.
// Aucun delay() : toute temporisation repose sur millis().

#include <Arduino.h>
#include "config.h"
#include "sensors.h"
#include "controller.h"
#include "alarm.h"
#include "display.h"

static SensorData data;
static Outputs    out;
static SystemState lastState = SystemState::NORMAL;
static uint8_t     lastCauses = CAUSE_NONE;
static unsigned long lastSerial = 0;

static void logStatus(const char *reason) {
  Serial.printf("[%lu ms] %s | etat=%s T=%.1fC%s Tamb=%.1fC H=%.0f%% porte=%s lum=%s froid=%s causes=0x%02X\n",
                millis(), reason, stateName(out.state),
                data.storageTemp, data.storageValid ? "" : "(invalide)",
                data.ambientTemp, data.humidity,
                data.doorOpen ? "OUVERTE" : "fermee",
                data.lightDetected ? "oui" : "non",
                out.compressorOn ? "ON" : "OFF", out.causes);
}

void setup() {
  Serial.begin(115200);
  sensorsBegin();
  controllerBegin();
  alarmBegin();
  displayBegin();
  Serial.println("S.C.C.S. demarre (bouton porte : un appui = ouverture/fermeture)");
}

void loop() {
  sensorsUpdate(data);
  controllerUpdate(data, out);
  alarmUpdate(out);
  displayUpdate(data, out);

  // Trace sur changement d'état ou de cause, puis périodiquement
  if (out.state != lastState || out.causes != lastCauses) {
    logStatus("CHANGEMENT");
    lastState = out.state;
    lastCauses = out.causes;
  } else if (millis() - lastSerial >= SERIAL_PERIOD_MS) {
    lastSerial = millis();
    logStatus("mesure");
  }
}