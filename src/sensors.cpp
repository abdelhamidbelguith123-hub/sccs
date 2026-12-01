#include "sensors.h"
#include "config.h"
#include <OneWire.h>
#include <DallasTemperature.h>
#include <DHT.h>

static OneWire           oneWire(PIN_DS18B20);
static DallasTemperature ds18b20(&oneWire);
static DHT               dht(PIN_DHT22, DHT22);

// --- DS18B20 : requête puis lecture différée, sans attente bloquante ---
static bool          dsRequested = false;
static unsigned long dsLastRequest = 0;

// --- DHT22 ---
static unsigned long dhtLast = 0;

// --- Porte : bouton à bascule (chaque appui inverse l'état), avec anti-rebond ---
static bool          doorOpenState = false;
static bool          lastRawPressed = false;
static bool          stablePressed = false;
static unsigned long lastRawChange = 0;

// --- LDR ---
static unsigned long ldrLast = 0;

static bool tempPlausible(float t) {
  return !isnan(t) && t != DEVICE_DISCONNECTED_C &&
         t >= TEMP_VALID_MIN && t <= TEMP_VALID_MAX;
}

void sensorsBegin() {
  pinMode(PIN_DOOR, INPUT_PULLUP);
  pinMode(PIN_LDR_DO, INPUT);

  ds18b20.begin();
  ds18b20.setResolution(12);
  ds18b20.setWaitForConversion(false);  // clé de la lecture non bloquante

  dht.begin();
}

static void updateStorageTemp(SensorData &d, unsigned long now) {
  if (!dsRequested && now - dsLastRequest >= DS18B20_PERIOD_MS) {
    ds18b20.requestTemperatures();      // lance la conversion, rend la main
    dsRequested = true;
    dsLastRequest = now;
  } else if (dsRequested && now - dsLastRequest >= DS18B20_CONV_MS) {
    float t = ds18b20.getTempCByIndex(0);
    dsRequested = false;
    d.storageValid = tempPlausible(t);
    if (d.storageValid) d.storageTemp = t;   // sinon on garde la dernière valeur
  }
}

static void updateAmbient(SensorData &d, unsigned long now) {
  if (now - dhtLast < DHT22_PERIOD_MS) return;
  dhtLast = now;
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  d.ambientValid = !isnan(t) && !isnan(h);
  if (d.ambientValid) {
    d.ambientTemp = t;
    d.humidity = h;
  }
}

static void updateDoor(SensorData &d, unsigned long now) {
  bool rawPressed = (digitalRead(PIN_DOOR) == LOW);  // INPUT_PULLUP : appui = LOW
  if (rawPressed != lastRawPressed) {
    lastRawPressed = rawPressed;
    lastRawChange = now;                              // redémarre l'anti-rebond
  }
  if (now - lastRawChange >= DEBOUNCE_MS && rawPressed != stablePressed) {
    stablePressed = rawPressed;
    if (stablePressed) doorOpenState = !doorOpenState;  // front montant : bascule
  }
  d.doorOpen = doorOpenState;
}

static void updateLight(SensorData &d, unsigned long now) {
  if (now - ldrLast < LDR_PERIOD_MS) return;
  ldrLast = now;
  // Le module LDR met DO à LOW quand la lumière dépasse le seuil du potentiomètre.
  d.lightDetected = (digitalRead(PIN_LDR_DO) == LOW);
}

void sensorsUpdate(SensorData &data) {
  unsigned long now = millis();
  updateStorageTemp(data, now);
  updateAmbient(data, now);
  updateDoor(data, now);
  updateLight(data, now);
}