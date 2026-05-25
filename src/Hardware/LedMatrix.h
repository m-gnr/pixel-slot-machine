#ifndef LED_MATRIX_H
#define LED_MATRIX_H

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#include "../../Types.h"

class LedMatrix {
public:
  LedMatrix();

  void begin();
  void clear();
  void show();

  void setBrightness(uint8_t brightness);
  
  void startScrollText(const String& text, uint32_t color = 0xFFFFFF);
  void updateScroll();
  void stopScroll();
  bool isScrolling() const;


  void setPixel(uint8_t x, uint8_t y, uint32_t color);
  uint32_t getPixel(uint8_t x, uint8_t y) const;

  void drawBlock(uint8_t slotColumn, uint8_t slotRow, SlotColor color);
  void drawSeparators(uint32_t color);

  void showDefaultSeparators();

  uint32_t colorFromSlotColor(SlotColor color) const;

private:
  void drawChar(int16_t x, int16_t y, char c, uint32_t color);
  void drawText(int16_t offsetX, const String& text, uint32_t color);

  uint16_t getIndex(uint8_t x, uint8_t y) const;

  String _scrollText;
  int16_t _scrollOffset;
  uint32_t _scrollColor;
  bool _scrollActive;
  unsigned long _lastScrollTime;

  Adafruit_NeoPixel _matrix;
};

#endif
