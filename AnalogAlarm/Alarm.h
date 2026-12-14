#pragma once
#include <stdint.h>

// Smooth eight samples. Separate thresholds keep the LED steady near the boundary.
class Alarm {
  uint16_t values[8] = {};
  uint16_t sum = 0;
  uint8_t index = 0, count = 0;
  bool high = false;

public:
  uint16_t average() const { return count ? sum / count : 0; }
  bool active() const { return high; }
  bool ready() const { return count == 8; }

  bool push(uint16_t adc) {
    if (adc > 1023) return false;
    sum -= values[index];
    values[index] = adc;
    sum += adc;
    index = (index + 1) % 8;
    if (!ready()) ++count;
    if (ready()) {
      if (average() >= 700) high = true;
      else if (average() <= 620) high = false;
    }
    return true;
  }
};
