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
| 03 | [hacker-art](03-hacker-art) | TODO |
| 04 | [hacker-art-v2](04-hacker-art-v2) | TODO |
| 05 | [sos-morse-functions](05-sos-morse-functions) | Refactored 40 copy-pasted lines into `for` loops + a function with parameters; variable scope and shadowing; split into `morse.h` / `morse.cpp` (declaration vs definition) |
| 06 | [binary-counter](06-binary-counter) | Binary on 4 LEDs; `bitRead()` vs manual `(n >> i) & 1`; LSB / MSB |
| 07 | [pwm-breathing-fade](07-pwm-breathing-fade) | PWM with `analogWrite` (only `~` pins); 8-bit register overflow above 255; logarithmic brightness perception; integer division; nested vs sequential loops |
| 08 | [pot-led-dimmer](08-pot-led-dimmer) | `analogRead` (10-bit ADC, 0-1023); converting to volts with float math; scaling 0-1023 to 0-255 |
| 09 | [voltage-monitor-alarm](09-voltage-monitor-alarm) | `if / else` thresholds; state-change detection (print only when state changes); `String` concatenation vs chained `Serial.print` |

## Bugs I hit (and what they taught me)

- **`bad CPU type in executable`**: Arduino's avr-gcc is x86-only; on Apple Silicon it needs Rosetta.
- **`not in sync: resp=0x00`** on upload: no serial port selected in the IDE.
- **LED stayed on**: forgot `digitalWrite(LOW)`; **nothing printed**: forgot `Serial.begin()`.
- **`analogWrite` on pin 7** (no PWM): values < 128 give LOW, >= 128 give HIGH.
- **Brightness wrapped around** above 255: the PWM register is 8 bits, so 300 becomes 44.
- **Count-down loop ran for minutes**: wrong condition (`i <= 255` while decreasing) until `int` overflowed at -32768.
- **`5 / 1023` = 0**: integer division; fixed with `5. / 1023.`.
- **`"text" + number`** printed garbage: it is pointer arithmetic, not concatenation.

## Reusable code

- `05-sos-morse-functions/morse.h` + `morse.cpp`: `blinkSignal(duration, pin, gap)`

## Setup

- Arduino IDE 2.x on macOS (Apple Silicon, needs Rosetta for avr-gcc)
- Board: Arduino UNO R3 (ATmega328P, 16 MHz, 32 KB flash, 2 KB SRAM)

### Serial lock: one PIN was checked twice

**Symptom:** the program ran without errors but the input PIN was read as two inputs and the program count as try a second empty new line.

**Cause:** `Serial.parseInt()` - reads the digits but leaves the line ending ('\n') in the serial buffer, and on the next pass, the program saw the data waiting, found no digits and time out after 1 sec and returned 0, which counted as a wrong PIN.
**Fix:** I wrote `clearInput()`, which empties the buffer right after
each read.
**Lesson:** Wait for input, read it, then clean up, the leftover input can
change what a program does, so it matters for security too.

while(Serial.available() == 0){
    
  }
  userInput = Serial.parseInt();
  clearInput();

void clearInput() {
  delay(10);                        
  while (Serial.available() > 0) {  
    Serial.read();                  
  }
}