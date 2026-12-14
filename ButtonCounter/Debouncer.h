#pragma once
#include <stdint.h>

// Pass the logical pressed state (LOW for INPUT_PULLUP).
class Debouncer {
  bool candidate = false;
  bool stable = false;
  uint32_t since = 0;

public:
  bool update(bool pressed, uint32_t now) {
    if (pressed != candidate) {
      candidate = pressed;
      since = now;
    }
    // Unsigned subtraction keeps working across a millis() rollover.
    if (candidate == stable || uint32_t(now - since) < 25)
      return false;
    stable = candidate;
    return stable;
  }
};
