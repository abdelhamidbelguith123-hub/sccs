#pragma once
#include "controller.h"

void alarmBegin();
// Pilote LED, buzzer et compresseur simulé selon `out` ; clignotements via millis().
void alarmUpdate(const Outputs &out);