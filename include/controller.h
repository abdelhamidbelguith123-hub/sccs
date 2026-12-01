#pragma once
#include <Arduino.h>
#include "sensors.h"

enum class SystemState : uint8_t { NORMAL, COOLING, DOOR_OPEN, ALARM };

enum AlarmCause : uint8_t {
  CAUSE_NONE        = 0,
  CAUSE_TEMP_HIGH   = 1 << 0,  // température de stockage > seuil critique
  CAUSE_DOOR_LONG   = 1 << 1,  // porte ouverte trop longtemps
  CAUSE_SENSOR_FAIL = 1 << 2   // capteur de référence indisponible
};

// Sorties décidées par le contrôleur ; seul le module alarm agit sur les broches.
struct Outputs {
  SystemState state       = SystemState::NORMAL;
  bool        compressorOn = false;
  uint8_t     causes      = CAUSE_NONE;
};

void controllerBegin();
// Applique les règles de décision à partir des mesures, sans aucun appel bloquant.
void controllerUpdate(const SensorData &data, Outputs &out);
const char *stateName(SystemState s);