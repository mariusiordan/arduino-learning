# Arduino Learning Log

My hands-on journey into embedded systems with the Arduino UNO R3
(ELEGOO Most Complete Starter Kit), following Paul McWhorter's
Arduino tutorial series.

**Goal:** build solid embedded fundamentals (GPIO, PWM, ADC, UART,
I2C, SPI, interrupts, memory constraints) as a foundation for
ESP32 projects and IoT security research.

## Lessons

| # | Topic | What I learned / changed |
|---|-------|--------------------------|
| 01 | Blink | digitalWrite, delay, Serial output |
| 04 | Variables | int is 16-bit on AVR, integer overflow test |

## Setup
- Arduino IDE 2.x on macOS (Apple Silicon, needs Rosetta for avr-gcc)
- Board: Arduino UNO R3 (ATmega328P)
