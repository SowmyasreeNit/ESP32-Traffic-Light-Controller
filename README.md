# [ESP32 traffic lights](TrafficLight/TrafficLight.ino)

A tabletop intersection uses a six-phase state machine. Each direction gets five seconds of green and two of yellow, followed by one second of red in both directions. It boots with both sides red. The loop polls millis() instead of blocking, so it can service other tasks. A delayed loop extends a phase without skipping the next one.

### Board check (pending)

Use a classic ESP32 DevKit with six external LEDs. Connect each GPIO through its own 330 ohm resistor to the LED anode and the cathode to GND. Verify your board pinout before connecting.

| Direction | Red | Yellow | Green |
| --- | --- | --- | --- |
| North–south | GPIO18 | GPIO19 | GPIO21 |
| East–west | GPIO22 | GPIO23 | GPIO25 |

Open TrafficLight/TrafficLight.ino in Arduino IDE with ESP32 board support, select the board and port, upload and open Serial Monitor at 115200 baud. Compare the LEDs to this expected trace over a full cycle.

| Seconds from boot | North–south | East–west |
| --- | --- | --- |
| 0 | red | red |
| 1 | green | red |
| 6 | yellow | red |
| 8 | red | red |
| 9 | red | green |
| 14 | red | yellow |
| 16 | red | red |

[Host tests](tests/traffic.cpp) check phase boundaries over 100 cycles, including a 32-bit timer rollover and delayed polling. They exercise the controller logic only. This is an LED demonstration.


## Run the tests

Run `make test` with Make and a C++11 compiler. Keep assertions enabled. Run `make clean` to remove the executable.
