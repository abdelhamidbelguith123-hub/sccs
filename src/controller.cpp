#include "controller.h"
#include "config.h"

static bool          compressorOn = false;
static unsigned long compressorOffSince = 0;   // instant du dernier arrêt
static bool          tempAlarm = false;        // alarme température (avec hystérésis)

static bool          doorWasOpen = false;
static unsigned long doorOpenSince = 0;
static bool          doorAlarm = false;

void controllerBegin() {
  compressorOn = false;
  compressorOffSince = millis() - COMPRESSOR_MIN_OFF_MS;  // démarrage autorisé
  tempAlarm = false;
  doorAlarm = false;
  doorWasOpen = false;
}

const char *stateName(SystemState s) {
  switch (s) {
    case SystemState::NORMAL:    return "NORMAL";
    case SystemState::COOLING:   return "COOLING";
    case SystemState::DOOR_OPEN: return "DOOR_OPEN";
    case SystemState::ALARM:     return "ALARM";
  }
  return "?";
}

static void updateCompressor(const SensorData &d, unsigned long now) {
  if (!d.storageValid) {
    compressorOn = true;           // sécurité : sans mesure fiable, on refroidit
    return;
  }
  if (!compressorOn) {
    // Démarrage : seuil haut atteint ET temps minimal d'arrêt écoulé
    if (d.storageTemp >= TEMP_COOL_ON &&
        now - compressorOffSince >= COMPRESSOR_MIN_OFF_MS) {
      compressorOn = true;
    }
  } else if (d.storageTemp <= TEMP_COOL_OFF) {
    compressorOn = false;          // arrêt au seuil bas
    compressorOffSince = now;
  }
}

static void updateDoorTimer(const SensorData &d, unsigned long now) {
  if (d.doorOpen && !doorWasOpen) {
    doorOpenSince = now;           // ouverture : on démarre le chronomètre
  }
  if (!d.doorOpen) {
    doorAlarm = false;             // fermeture : chronomètre et alerte remis à zéro
  } else if (now - doorOpenSince >= DOOR_ALARM_MS) {
    doorAlarm = true;
  }
  doorWasOpen = d.doorOpen;
}

static void updateTempAlarm(const SensorData &d) {
  if (!d.storageValid) return;     // gérée par CAUSE_SENSOR_FAIL
  if (d.storageTemp > TEMP_CRITICAL) tempAlarm = true;
  else if (d.storageTemp <= TEMP_CRITICAL_CLR) tempAlarm = false;  // hystérésis
}

void controllerUpdate(const SensorData &d, Outputs &out) {
  unsigned long now = millis();

  updateCompressor(d, now);
  updateDoorTimer(d, now);
  updateTempAlarm(d);

  uint8_t causes = CAUSE_NONE;
  if (tempAlarm)       causes |= CAUSE_TEMP_HIGH;
  if (doorAlarm)       causes |= CAUSE_DOOR_LONG;
  if (!d.storageValid) causes |= CAUSE_SENSOR_FAIL;

  // Priorité : ALARM > DOOR_OPEN > COOLING > NORMAL.
  // L'alarme s'arrête automatiquement quand toutes les causes ont disparu.
  SystemState s;
  if (causes != CAUSE_NONE)  s = SystemState::ALARM;
  else if (d.doorOpen)       s = SystemState::DOOR_OPEN;
  else if (compressorOn)     s = SystemState::COOLING;
  else                       s = SystemState::NORMAL;

  out.state = s;
  out.compressorOn = compressorOn;
  out.causes = causes;
}