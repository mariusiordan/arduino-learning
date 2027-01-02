# Arduino Learning Log

My hands-on journey into embedded systems with the Arduino UNO R3
(ELEGOO Most Complete Starter Kit), following Paul McWhorter's
Arduino tutorial series.

**Goal:** build solid embedded fundamentals (GPIO, PWM, ADC, UART,
I2C, SPI, interrupts, memory constraints) as a foundation for
ESP32 projects and IoT security research.

## Sketches

| # | Sketch | What I learned |
|---|--------|----------------|
| 01 | [blink-onboard](01-blink-onboard) | `pinMode`, `digitalWrite`, `delay`, `Serial.begin` / `println` |
| 02 | [three-led-blink](02-three-led-blink) | Multiple outputs; one resistor per LED; ~20 mA per-pin current limit |
| 03 | [hacker-art](03-hacker-art) | **ESP32 sketch.** Multi-line text with a raw string literal `R"( ... )"`; `while` loop; `ESP.restart()` |
| 04 | [hacker-art-v2](04-hacker-art-v2) | **ESP32 sketch.** Array of strings printed line by line as an animation; counting elements with `sizeof(array) / sizeof(array[0])` |
| 05 | [sos-morse-functions](05-sos-morse-functions) | Refactored 40 copy-pasted lines into `for` loops + a function with parameters; variable scope and shadowing; split into `morse.h` / `morse.cpp` (declaration vs definition) |
| 06 | [binary-counter](06-binary-counter) | Binary on 4 LEDs; `bitRead()` vs manual `(n >> i) & 1`; LSB / MSB |
| 07 | [pwm-breathing-fade](07-pwm-breathing-fade) | PWM with `analogWrite` (only `~` pins); 8-bit register overflow above 255; logarithmic brightness perception; integer division; nested vs sequential loops |
| 08 | [analog_voltage_readings](08-analog_voltage_readings) | `analogRead` (10-bit ADC, 0-1023); converting to volts with float math |
| 08 | [pot_led_dimmer](08_pot_led_dimmer) | Potentiometer controls LED brightness; scaling 0-1023 to 0-255; printing text with variables |
| 09 | [voltage_monitor_alarm](09_voltage_monitor_alarm) | `if / else` thresholds; state-change detection (print only when the state changes); `String` concatenation vs chained `Serial.print` |
| 09 | [voltage_monitor_alarm_V2](09_voltage_monitor_alarm_V2) | Three states with named constants; `&&` and `||`; `switch`; ternary operator |
| 10 | [serial_lock](10_serial_lock) | PIN lock over Serial: `parseInt`, 3 attempts, lockout; clearing the input buffer; non-blocking blink with `millis()` |
| 11 | [pin_serial_lock_V2](11_pin_serial_lock_V2) | Cleaner structure: one `loop()` = one attempt; small functions (`setLocked`, `blinkRed`) |
| 12 | [RGB_pin_lock_system](12_RGB_pin_lock_system) | RGB LED with `setColor(r, g, b)`; PIN as text with `readStringUntil` + `trim` |
| 13 | [RGB_color_picker_V2](13_RGB_color_picker_V2) | Mixing colors by name or RGB value; limiting input with `constrain` |
| 14 | [buzzer](14_buzzer) | Active buzzer; `buzzTone(pin, times, duration)`; validating a number range |
| 15 | [passive_buzzer](15_passive_buzzer) | Passive buzzer: `tone()` / `noTone()`, frequency vs duty cycle. Melody code by [Robson Couto](https://github.com/robsoncouto/arduino-songs), not mine |
| 16 | [pin_lock_eeprom](16_pin_lock_eeprom) | RGB lock + buzzer; attempt counter kept in EEPROM, so RESET does not give the attempts back; input sent during the lockout is discarded |
| 17 | [photoresistor](17_photoresistor) | Voltage divider with a light sensor; thresholds chosen from measurements; hysteresis (two thresholds + a remembered state) |

Sketches ending in `V2` are improved versions written with the help of an AI
assistant (Claude), which I use to compare with my own version.

## Bugs I hit (and what they taught me)

- **`bad CPU type in executable`**: Arduino's avr-gcc is x86-only; on Apple Silicon it needs Rosetta.
- **`not in sync: resp=0x00`** on upload: no serial port selected in the IDE.
- **LED stayed on**: forgot `digitalWrite(LOW)`; **nothing printed**: forgot `Serial.begin()`.
- **`analogWrite` on pin 7** (no PWM): values < 128 give LOW, >= 128 give HIGH.
- **Brightness wrapped around** above 255: the PWM register is 8 bits, so 300 becomes 44.
- **Count-down loop ran for minutes**: wrong condition (`i <= 255` while decreasing) until `int` overflowed at -32768.
- **`5 / 1023` = 0**: integer division; fixed with `5. / 1023.`.
- **`"text" + number`** printed garbage: it is pointer arithmetic, not concatenation.
- **Number check never failed**: I used `&&` instead of `||`. A number cannot be below 1 *and* above 20 at the same time.
- **65541 was accepted as 5**: `int` is 16 bits on the UNO, so the value was cut. Fixed with `long`.

### Serial lock: one PIN was checked twice

**Symptom:** the program ran without errors, but one PIN was read as two
inputs, and the program counted the second, empty one as another attempt.

**Cause:** `Serial.parseInt()` reads the digits but leaves the line ending
(`'\n'`) in the serial buffer. On the next pass the program saw data waiting,
found no digits, timed out after 1 second and returned 0, which counted as a
wrong PIN.

**Fix:** I wrote `clearInput()`, which empties the buffer right after each read.

```cpp
while (Serial.available() == 0) {
}
userInput = Serial.parseInt();
clearInput();

void clearInput() {
  delay(10);                        // let the last bytes arrive
  while (Serial.available() > 0) {
    Serial.read();                  // read one byte and throw it away
  }
}
```

**Lesson:** wait for input, read it, then clean up. Leftover input can change
what a program does, so it matters for security too.

## Reusable code

- [FUNCTIONS.md](FUNCTIONS.md): reusable functions with explanations
- [CHEATSHEET.md](CHEATSHEET.md): Arduino syntax with short examples
- `05-sos-morse-functions/morse.h` + `morse.cpp`: `blinkSignal(duration, pin, gap)`

## Project ideas

- **Light tamper alarm**: a photoresistor inside a closed box detects when it is
  opened. The alarm stays on until the correct PIN is entered. Later: keypad,
  LCD and a Wi-Fi alert from an ESP32.

## Setup

- Arduino IDE 2.x on macOS (Apple Silicon, needs Rosetta for avr-gcc)
- Board: Arduino UNO R3 (ATmega328P, 16 MHz, 32 KB flash, 2 KB SRAM)
