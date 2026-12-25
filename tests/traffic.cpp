#include "../TrafficLight/sequence.h"
#include <cassert>
#include <cstdio>

int main() {
  Controller c;
  const Lamp ns[] = {RED,GREEN,YELLOW,RED,RED,RED};
  const Lamp ew[] = {RED,RED,RED,RED,GREEN,YELLOW};
  const unsigned duration[] = {1000,5000,2000,1000,5000,2000};
  uint32_t now = UINT32_MAX - 500;
  c.started = now;
  for (unsigned i = 0; i < 600; ++i) {
    unsigned j = i % 6;
    assert(c.current().northSouth == ns[j] && c.current().eastWest == ew[j]);
    now += duration[j];
    assert(!c.tick(now - 1));
    assert(c.tick(now));
  }
  assert(c.tick(now += 30000) && c.index == 1);
  assert(c.tick(now += 30000) && c.index == 2);
  assert(c.tick(now += 30000) && c.index == 3);
  assert(!c.tick(now + 999));
  puts("Traffic: 100 cycles, rollover and late updates passed");
}
