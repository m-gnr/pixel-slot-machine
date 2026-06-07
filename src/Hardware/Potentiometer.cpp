#include "Potentiometer.h"

#include "../../config/SoundConfig.h"

Potentiometer::Potentiometer(uint8_t pin)
  : _pin(pin),
    _rawValue(0),
    _smoothedValue(0),
    _levelPercent(0),
    _lastReadTime(0) {}

void Potentiometer::begin() {
  pinMode(_pin, INPUT);
  analogReadResolution(POTENTIOMETER_ADC_RESOLUTION_BITS);

  _rawValue = analogRead(_pin);
  _smoothedValue = _rawValue;
  _levelPercent = map(_smoothedValue, 0, POTENTIOMETER_ADC_MAX, 0, 100);
  _lastReadTime = millis();
}

void Potentiometer::update() {
  if (millis() - _lastReadTime < POTENTIOMETER_READ_INTERVAL_MS) {
    return;
  }

  _lastReadTime = millis();
  _rawValue = analogRead(_pin);

  // Simple low-pass filter to reduce small ADC jitter from the potentiometer.
  _smoothedValue =
    (_smoothedValue * (POTENTIOMETER_SMOOTHING_FACTOR - 1) + _rawValue) /
    POTENTIOMETER_SMOOTHING_FACTOR;

  _levelPercent = map(_smoothedValue, 0, POTENTIOMETER_ADC_MAX, 0, 100);
}

uint16_t Potentiometer::getRawValue() const {
  return _smoothedValue;
}

uint8_t Potentiometer::getLevelPercent() const {
  return _levelPercent;
}
