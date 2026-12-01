#pragma once
#include "sensors.h"
#include "controller.h"

void displayBegin();
// Rafraîchit l'écran LCD 16x2 périodiquement, en n'écrivant que ce qui change.
void displayUpdate(const SensorData &data, const Outputs &out);