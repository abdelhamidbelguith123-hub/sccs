#include "alarm.h"
#include "config.h"
#include <Arduino.h>

// Buzzer : API LEDC différente entre les versions 2.x et 3.x du core Arduino-ESP32.
static const int BUZZER_CHANNEL = 0;

static void buzzerBegin() {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(PIN_BUZZER, BUZZER_FREQ_HZ, 8);
#else
  ledcSetup(BUZZER_CHANNEL, BUZZER_FREQ_HZ, 8);
  ledcAttachPin(PIN_BUZZER, BUZZER_CHANNEL);
#endif
}

static void buzzerTone(bool on) {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWriteTone(PIN_BUZZER, on ? BUZZER_FREQ_HZ : 0);
#else
  ledcWriteTone(BUZZER_CHANNEL, on ? BUZZER_FREQ_HZ : 0);
#endif
}

static unsigned long lastBlink = 0;
static unsigned long lastBeep = 0;
static bool blinkState = false;
static bool beepState = false;

void alarmBegin() {
  pinMode(PIN_LED_GREEN, OUTPUT);
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_LED_BLUE, OUTPUT);
  buzzerBegin();
  buzzerTone(false);
  digitalWrite(PIN_LED_GREEN, LOW);
  digitalWrite(PIN_LED_RED, LOW);
  digitalWrite(PIN_LED_BLUE, LOW);
}

void alarmUpdate(const Outputs &out) {
  unsigned long now = millis();
  bool alarm = (out.state == SystemState::ALARM);

  // LED bleue : compresseur simulé (la sortie n'est pas une commande de puissance réelle)
  digitalWrite(PIN_LED_BLUE, out.compressorOn ? HIGH : LOW);

  // LED verte : fonctionnement sans alarme
  digitalWrite(PIN_LED_GREEN, alarm ? LOW : HIGH);

  if (alarm) {
    // Clignotement de la LED rouge et bips intermittents, sans delay()
    if (now - lastBlink >= BLINK_PERIOD_MS) {
      lastBlink = now;
      blinkState = !blinkState;
    }
    if (now - lastBeep >= BEEP_PERIOD_MS) {
      lastBeep = now;
      beepState = !beepState;
    }
    digitalWrite(PIN_LED_RED, blinkState ? HIGH : LOW);
    buzzerTone(beepState);
  } else {
    blinkState = false;
    beepState = false;
    digitalWrite(PIN_LED_RED, LOW);
    buzzerTone(false);
  }
}