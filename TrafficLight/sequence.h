#pragma once
#include <stdint.h>

enum Lamp { RED, YELLOW, GREEN };
struct Phase {
  Lamp northSouth, eastWest;
  uint32_t duration;
};
constexpr Phase cycle[] = {
  {RED, RED, 1000}, {GREEN, RED, 5000}, {YELLOW, RED, 2000},
  {RED, RED, 1000}, {RED, GREEN, 5000}, {RED, YELLOW, 2000}
};

struct Controller {
  unsigned index = 0;
  uint32_t started = 0;
  const Phase& current() const { return cycle[index]; }

  bool tick(uint32_t now) {
    // Unsigned subtraction handles millis() rollover. Never skip clearance
    // when the main loop stalls, even if multiple phases would have elapsed.
    if (now - started < current().duration) return false;
    started = now;
    index = (index + 1) % (sizeof cycle / sizeof cycle[0]);
    return true;
  }
};
