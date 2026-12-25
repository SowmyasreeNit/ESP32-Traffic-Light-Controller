#include "sequence.h"

const int pins[2][3] = {{18,19,21}, {22,23,25}};
Controller lights;

void displayPhase() {
  const Phase& p = lights.current();
  // Turn off previous outputs before enabling either new signal.
  for (const auto& side : pins)
    for (int pin : side) digitalWrite(pin, LOW);
  digitalWrite(pins[0][p.northSouth], HIGH);
  digitalWrite(pins[1][p.eastWest], HIGH);
  const char* names[] = {"red", "yellow", "green"};
  Serial.printf("%lu ms | NS %s | EW %s\n", (unsigned long)millis(),
                names[p.northSouth], names[p.eastWest]);
}

void setup() {
  Serial.begin(115200);
  for (const auto& side : pins)
    for (int pin : side) pinMode(pin, OUTPUT);
  displayPhase();
  lights.started = millis();
}

void loop() {
  if (lights.tick(millis())) displayPhase();
}
