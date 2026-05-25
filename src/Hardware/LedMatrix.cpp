#include "LedMatrix.h"

#include "../../config/PinConfig.h"
#include "../../config/MatrixConfig.h"

LedMatrix::LedMatrix()
  : _matrix(LED_MATRIX_COUNT, LED_MATRIX_PIN, NEO_GRB + NEO_KHZ800),
    _scrollOffset(0),
    _scrollColor(0xFFFFFF),
    _scrollActive(false),
    _lastScrollTime(0) {}

void LedMatrix::begin() {
  _matrix.begin();
  _matrix.clear();
  _matrix.setBrightness(MATRIX_BRIGHTNESS);
  _matrix.show();
}

void LedMatrix::clear() {
  _matrix.clear();
}

void LedMatrix::show() {
  _matrix.show();
}

void LedMatrix::setBrightness(uint8_t brightness) {
  _matrix.setBrightness(brightness);
}

void LedMatrix::setPixel(uint8_t x, uint8_t y, uint32_t color) {
  if (x >= LED_MATRIX_WIDTH || y >= LED_MATRIX_HEIGHT) {
    return;
  }

  _matrix.setPixelColor(getIndex(x, y), color);
}

uint32_t LedMatrix::getPixel(uint8_t x, uint8_t y) const {
  if (x >= LED_MATRIX_WIDTH || y >= LED_MATRIX_HEIGHT) {
    return 0;
  }

  return _matrix.getPixelColor(getIndex(x, y));
}

void LedMatrix::drawBlock(uint8_t slotColumn, uint8_t slotRow, SlotColor color) {
  if (slotColumn >= SLOT_COLUMN_COUNT || slotRow >= SLOT_ROW_COUNT) {
    return;
  }

  uint8_t startX = slotColumn * SLOT_BLOCK_SIZE;
  uint8_t startY;

  if (slotRow == 0) {
    startY = 0;
  } else if (slotRow == 1) {
    startY = SEPARATOR_ROW_1 + 1;
  } else {
    startY = SEPARATOR_ROW_2 + 1;
  }

  uint32_t ledColor = colorFromSlotColor(color);

  for (uint8_t y = startY; y < startY + SLOT_BLOCK_SIZE; y++) {
    for (uint8_t x = startX; x < startX + SLOT_BLOCK_SIZE; x++) {
      setPixel(x, y, ledColor);
    }
  }
}

void LedMatrix::drawSeparators(uint32_t color) {
  for (uint8_t x = 0; x < LED_MATRIX_WIDTH; x++) {
    setPixel(x, SEPARATOR_ROW_1, color);
    setPixel(x, SEPARATOR_ROW_2, color);
  }
}

void LedMatrix::showDefaultSeparators() {
  drawSeparators(_matrix.Color(
    SEPARATOR_DEFAULT_R,
    SEPARATOR_DEFAULT_G,
    SEPARATOR_DEFAULT_B
  ));
}

uint32_t LedMatrix::colorFromSlotColor(SlotColor color) const {
  switch (color) {
    case SlotColor::RED:
      return _matrix.Color(COLOR_RED_R, COLOR_RED_G, COLOR_RED_B);

    case SlotColor::GREEN:
      return _matrix.Color(COLOR_GREEN_R, COLOR_GREEN_G, COLOR_GREEN_B);

    case SlotColor::BLUE:
      return _matrix.Color(COLOR_BLUE_R, COLOR_BLUE_G, COLOR_BLUE_B);

    case SlotColor::YELLOW:
      return _matrix.Color(COLOR_YELLOW_R, COLOR_YELLOW_G, COLOR_YELLOW_B);

    case SlotColor::PURPLE:
      return _matrix.Color(COLOR_PURPLE_R, COLOR_PURPLE_G, COLOR_PURPLE_B);

    case SlotColor::EMPTY:
    default:
      return _matrix.Color(COLOR_EMPTY_R, COLOR_EMPTY_G, COLOR_EMPTY_B);
  }
}

uint16_t LedMatrix::getIndex(uint8_t x, uint8_t y) const {
  // X ve Y eksenini ters çevir (180 derece döndür)
  uint8_t flippedX = (LED_MATRIX_WIDTH - 1) - x;
  uint8_t flippedY = (LED_MATRIX_HEIGHT - 1) - y;

  if (MATRIX_SERPENTINE && (flippedY % 2 == 1)) {
    return flippedY * LED_MATRIX_WIDTH + (LED_MATRIX_WIDTH - 1 - flippedX);
  }
  return flippedY * LED_MATRIX_WIDTH + flippedX;
}

// 5x7 font tablosu — sadece büyük harf + rakam
static const uint8_t font5x7[][5] = {
  {0x00,0x00,0x00,0x00,0x00}, // ' ' (32)
  {0x7E,0x11,0x11,0x11,0x7E}, // A
  {0x7F,0x49,0x49,0x49,0x36}, // B
  {0x3E,0x41,0x41,0x41,0x22}, // C
  {0x7F,0x41,0x41,0x22,0x1C}, // D
  {0x7F,0x49,0x49,0x49,0x41}, // E
  {0x7F,0x09,0x09,0x09,0x01}, // F
  {0x3E,0x41,0x49,0x49,0x7A}, // G
  {0x7F,0x08,0x08,0x08,0x7F}, // H
  {0x00,0x41,0x7F,0x41,0x00}, // I
  {0x20,0x40,0x41,0x3F,0x01}, // J
  {0x7F,0x08,0x14,0x22,0x41}, // K
  {0x7F,0x40,0x40,0x40,0x40}, // L
  {0x7F,0x02,0x0C,0x02,0x7F}, // M
  {0x7F,0x04,0x08,0x10,0x7F}, // N
  {0x3E,0x41,0x41,0x41,0x3E}, // O
  {0x7F,0x09,0x09,0x09,0x06}, // P
  {0x3E,0x41,0x51,0x21,0x5E}, // Q
  {0x7F,0x09,0x19,0x29,0x46}, // R
  {0x46,0x49,0x49,0x49,0x31}, // S
  {0x01,0x01,0x7F,0x01,0x01}, // T
  {0x3F,0x40,0x40,0x40,0x3F}, // U
  {0x1F,0x20,0x40,0x20,0x1F}, // V
  {0x3F,0x40,0x38,0x40,0x3F}, // W
  {0x63,0x14,0x08,0x14,0x63}, // X
  {0x07,0x08,0x70,0x08,0x07}, // Y
  {0x61,0x51,0x49,0x45,0x43}, // Z
  {0x3E,0x51,0x49,0x45,0x3E}, // 0
  {0x00,0x42,0x7F,0x40,0x00}, // 1
  {0x42,0x61,0x51,0x49,0x46}, // 2
  {0x21,0x41,0x45,0x4B,0x31}, // 3
  {0x18,0x14,0x12,0x7F,0x10}, // 4
  {0x27,0x45,0x45,0x45,0x39}, // 5
  {0x3C,0x4A,0x49,0x49,0x30}, // 6
  {0x01,0x71,0x09,0x05,0x03}, // 7
  {0x36,0x49,0x49,0x49,0x36}, // 8
  {0x06,0x49,0x49,0x29,0x1E}, // 9
};

static uint8_t getFontIndex(char c) {
  c = toupper(c);
  if (c == ' ') return 0;
  if (c >= 'A' && c <= 'Z') return 1 + (c - 'A');
  if (c >= '0' && c <= '9') return 27 + (c - '0');
  return 0;
}

void LedMatrix::drawChar(int16_t startX, int16_t startY, char c, uint32_t color) {
  uint8_t idx = getFontIndex(c);
  for (uint8_t col = 0; col < 5; col++) {
    uint8_t colData = font5x7[idx][col];
    for (uint8_t row = 0; row < 7; row++) {
      if (colData & (1 << (6 - row))) {
        int16_t drawX = startX + (4 - col);
        int16_t drawY = startY + (6 - row);
        
        // EKRAN SINIRLARI İÇİNDEYSE uint8_t'YE ÇEVİRİP ÇİZ
        if (drawX >= 0 && drawX < LED_MATRIX_WIDTH && drawY >= 0 && drawY < LED_MATRIX_HEIGHT){
          setPixel((uint8_t)drawX, (uint8_t)drawY, color);
        }
      }
    }
  }
}

void LedMatrix::drawText(int16_t offsetX, const String& text, uint32_t color) {
  for (uint8_t i = 0; i < text.length(); i++) {
    // Metni sağdan sola kaydır: son harf önce gelsin
    uint8_t reverseI = (text.length() - 1) - i;
    int16_t charX = offsetX + reverseI * 6;
    
    drawChar(charX, 0, text[i], color);
  }
}

void LedMatrix::startScrollText(const String& text, uint32_t color) {
  _scrollText   = text;
  _scrollColor  = color;
  
  int16_t textWidth = text.length() * 6;
  
  _scrollOffset = -textWidth;  // sağdan başlamak için pozitif
  _scrollActive = true;
  _lastScrollTime = millis();
}

void LedMatrix::updateScroll() {
  if (!_scrollActive) return;
  
  if (millis() - _lastScrollTime < 80) return;
  _lastScrollTime = millis();

  clear();
  drawText(_scrollOffset, _scrollText, _scrollColor);
  show();

  _scrollOffset++;  

  int16_t textWidth = _scrollText.length() * 6;
  if (_scrollOffset > LED_MATRIX_WIDTH) { 
    _scrollActive = false;
    clear();
    showDefaultSeparators();
    show();
  }
}

bool LedMatrix::isScrolling() const { return _scrollActive; }

void LedMatrix::stopScroll() {
  _scrollActive = false;
}
