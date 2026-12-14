# Electronic Dice

Embedded Systems course project. An Arduino Uno electronic dice, simulated on Wokwi.

## Features
- ROLL button: short slowing animation, then a random number from 1 to 6
- MODE button: switches between one die and two dice
- Button debouncing and a randomly seeded generator

## Hardware (simulated)
- Arduino Uno
- 2 x 7-segment display (common cathode)
- 2 x push buttons

## Pin connections
| Signal | Arduino pin |
|---|---|
| Display 1 (a-g) | D2 - D8 |
| Display 2 (a-g) | D9 - D13, A0, A1 |
| ROLL button | A2 (to GND, internal pull-up) |
| MODE button | A3 (to GND, internal pull-up) |

## Files
- `sketch.ino`: main version (uses `delay()` for the animation)
- `sketch_v2.ino`: alternative version (classes, non-blocking with `millis()`)
- `diagram.json`: Wokwi circuit
- `wokwi-project.txt`: link to the Wokwi project

## How to run
1. Open a new Arduino Uno project on https://wokwi.com
2. Paste `sketch.ino` into the sketch tab and `diagram.json` into the diagram tab
3. Press Play

## Author
Mohraeel, Computer Science, EELU
