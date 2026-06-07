#ifndef POTENTIOMETER_H
#define POTENTIOMETER_H

#include <Arduino.h>

class Potentiometer {
public:
  Potentiometer(uint8_t pin);

  void begin();
  void update();

  uint16_t getRawValue() const;
  uint8_t getLevelPercent() const;

private:
  uint8_t _pin;
  uint16_t _rawValue;
  uint16_t _smoothedValue;
  uint8_t _levelPercent;
  unsigned long _lastReadTime;
};

#endif
