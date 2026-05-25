#include "ReelManager.h"

#include "../../config/GameConfig.h"

ReelManager::ReelManager()
  : _spinning(false),
    _stoppedColumnCount(0),
    _lastSpinUpdateTime(0) {}

void ReelManager::begin() {
  _spinning = false;
  _stoppedColumnCount = 0;
  _lastSpinUpdateTime = 0;

  for (uint8_t col = 0; col < SLOT_COLUMN_COUNT; col++) {
    _columnStopped[col] = false;

    for (uint8_t row = 0; row < SLOT_ROW_COUNT; row++) {
      _grid[row][col] = SlotColor::EMPTY;
    }
  }
}

void ReelManager::startSpin() {
  _spinning = true;
  _stoppedColumnCount = 0;
  _lastSpinUpdateTime = millis();

  for (uint8_t col = 0; col < SLOT_COLUMN_COUNT; col++) {
    _columnStopped[col] = false;
  }

  for (uint8_t row = 0; row < SLOT_ROW_COUNT; row++) {
    for (uint8_t col = 0; col < SLOT_COLUMN_COUNT; col++) {
      _grid[row][col] = getRandomColor();
    }
  }
}

void ReelManager::update() {
  if (!_spinning) {
    return;
  }

  if (millis() - _lastSpinUpdateTime < SPIN_UPDATE_MS) {
    return;
  }

  _lastSpinUpdateTime = millis();

  for (uint8_t col = 0; col < SLOT_COLUMN_COUNT; col++) {
    if (_columnStopped[col]) {
      continue;
    }

    for (uint8_t row = 0; row < SLOT_ROW_COUNT; row++) {
      _grid[row][col] = getRandomColor();
    }
  }
}

void ReelManager::stopNextColumn() {
  if (!_spinning || _stoppedColumnCount >= SLOT_COLUMN_COUNT) {
    return;
  }

  _columnStopped[_stoppedColumnCount] = true;
  _stoppedColumnCount++;

  if (_stoppedColumnCount >= SLOT_COLUMN_COUNT) {
    _spinning = false;
  }
}

void ReelManager::setWeights(int red, int green, int blue) {
    _probRed = red;
    _probGreen = green;
    _probBlue = blue;
}

bool ReelManager::isSpinning() const {
  return _spinning;
}

bool ReelManager::isFinished() const {
  return !_spinning && _stoppedColumnCount >= SLOT_COLUMN_COUNT;
}

uint8_t ReelManager::getStoppedColumnCount() const {
  return _stoppedColumnCount;
}

SlotColor ReelManager::getGridColor(uint8_t row, uint8_t col) const {
  if (row >= SLOT_ROW_COUNT || col >= SLOT_COLUMN_COUNT) {
    return SlotColor::EMPTY;
  }

  return _grid[row][col];
}

SlotColor ReelManager::getRandomColor() const {
  int randomValue = random(100);

    if (randomValue < _probRed) return SlotColor::RED;
    randomValue -= _probRed;
    if (randomValue < _probGreen) return SlotColor::GREEN;
    randomValue -= _probGreen;
    if (randomValue < _probBlue) return SlotColor::BLUE;
    randomValue -= _probBlue;
    if (randomValue < PROB_YELLOW) return SlotColor::YELLOW;
    return SlotColor::PURPLE;
}

const SlotColor (*ReelManager::getGrid() const)[SLOT_COLUMN_COUNT] {
  return _grid;
}
