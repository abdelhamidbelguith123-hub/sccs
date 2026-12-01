#pragma once
#include <Arduino.h>

// Mesures regroupées dans une seule structure, produites par le module sensors
// et consommées par controller/display (le contrôleur ne lit jamais le matériel).
struct SensorData {
  float storageTemp   = NAN;    // DS18B20 : référence principale
  bool  storageValid  = false;  // false = capteur absent ou mesure incohérente
  float ambientTemp   = NAN;    // DHT22
  float humidity      = NAN;    // DHT22
  bool  ambientValid  = false;
  bool  doorOpen      = false;  // état filtré (anti-rebond) de la porte
  bool  lightDetected = false;  // module LDR : lumière présente dans la chambre
};

void sensorsBegin();
// Appel à chaque tour de boucle : non bloquant, met à jour `data`.
void sensorsUpdate(SensorData &data);