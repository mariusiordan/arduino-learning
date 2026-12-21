# Arduino UNO Cheat Sheet

Quick reference for everything used in this repo. Each section: what it is, then a tiny example.

---

## 1. Sketch structure

```cpp
void setup() {
  // runs ONCE at power-up / reset
}

void loop() {
  // runs FOREVER, over and over
}
```

---

## 2. The UNO board

| Thing | Value |
|-------|-------|
| Chip | ATmega328P, 16 MHz, **5 V logic** |
| Flash (code) | 32 KB |
| SRAM (variables) | **2 KB** (tiny!) |
| Max current per pin | 20 mA recommended (40 mA = damage) |

| Pins | Use |
|------|-----|
| D0, D1 | UART (USB serial). Keep free while uploading |
| D2, D3 | External interrupts |
| D3, D5, D6, D9, D10, D11 (`~`) | **PWM** (`analogWrite`) |
| D10-D13 | SPI |
| A0-A5 | Analog input (0-1023) |
| A4 (SDA), A5 (SCL) | I2C |
| D13 | Onboard LED "L" (`LED_BUILTIN`) |

---

## 3. Digital output (on / off)

```cpp
const int ledPin = 7;

pinMode(ledPin, OUTPUT);       // in setup()
digitalWrite(ledPin, HIGH);    // 5 V -> LED on
digitalWrite(ledPin, LOW);     // 0 V -> LED off
```
Wiring: `pin -> 220 Ω resistor -> LED long leg (+) -> short leg (-) -> GND`.
**Every LED needs its own resistor.**

## 4. Digital input (button)

```cpp
pinMode(buttonPin, INPUT_PULLUP);   // no external resistor needed
int state = digitalRead(buttonPin); // pressed = LOW (button wired to GND)
```

## 5. PWM, "fake analog" output

```cpp
analogWrite(9, 0);     // 0%   -> off
analogWrite(9, 127);   // ~50% -> half brightness
analogWrite(9, 255);   // 100% -> full
```
- Only on `~` pins. On other pins: < 128 = LOW, >= 128 = HIGH.
- Range is **0-255 (8 bits)**. 300 wraps around to 44 (300 % 256).
- The eye is logarithmic: 10 -> 40 looks like a big change, 200 -> 230 doesn't.

## 6. Analog input (potentiometer, sensors)

```cpp
int raw = analogRead(A2);          // 0-1023 (10-bit ADC)
float volts = (5.0 / 1023.0) * raw; // convert to 0-5 V
int pwm = raw / 4;                  // scale 0-1023 -> 0-255
int pwm2 = map(raw, 0, 1023, 0, 255); // same, with map()
```
Potentiometer: outer legs to 5 V and GND, **middle leg to A0-A5**.

---

## 7. Serial (printing / debugging)

```cpp
Serial.begin(9600);          // in setup(); Serial Monitor must use the same baud

Serial.print("Volts: ");     // no new line
Serial.print(volts, 2);      // float with 2 decimals
Serial.println(" V");        // ends with a new line
```
Concatenation with `+` needs a `String` at the start:
```cpp
Serial.println("Volts: " + String(volts) + " V");   // OK
Serial.println(String("Age: ") + age);              // OK
Serial.println("Age: " + age);                       // BUG: pointer arithmetic
```
Avoid `String` in fast loops on the UNO (fragments the 2 KB of RAM).
`\n` = new line inside a text.

---

## 8. Variables and types (UNO sizes!)

| Type | Size | Range / use |
|------|------|-------------|
| `bool` | 1 byte | `true` / `false` |
| `byte` / `uint8_t` | 1 byte | 0 to 255 |
| `int` | **2 bytes** | -32768 to 32767 (not 2 billion like on PC!) |
| `unsigned long` | 4 bytes | 0 to ~4.29 billion, use for `millis()` |
| `float` | 4 bytes | decimals, slow (no hardware FPU) |
| `char[]` | n bytes | text: `char name[] = "Marius";` |

```cpp
const int ledPin = 9;   // const = never changes (use for pins)
int x = 32767;
x = x + 1;              // OVERFLOW -> x is now -32768
```
**Integer division drops decimals:** `5 / 1023` = 0, `5. / 1023.` = 0.00489.

---

## 9. Operators

| Math | Compare | Logic | Bits |
|------|---------|-------|------|
| `+ - * /` | `==` equal | `&&` and | `&` and |
| `%` remainder | `!=` not equal | `\|\|` or | `\|` or |
| `++` / `--` | `< > <= >=` | `!` not | `^` xor, `~` not |
| `+=` `-=` | | | `<<` `>>` shift |

```cpp
int bit3 = (number >> 3) & 1;   // read bit 3 (same as bitRead(number, 3))
```
Careful: `=` assigns, `==` compares.

---

## 10. Control flow

**if / else**
```cpp
if (volts > 3) {
  // safe
} else if (volts > 1) {
  // warning
} else {
  // alarm
}
```

**for**: repeat a known number of times
```cpp
for (int i = 0; i < 3; i++) { ... }        // i = 0, 1, 2  (3 times)
for (int i = 255; i >= 0; i -= 5) { ... }  // count DOWN: use >= with the END value
```
`for (start; keep-going-while; step)`.
Sequential loops = one after another. Nested = one inside the other (inner runs fully for each outer step).

**while**: repeat while a condition is true
```cpp
while (digitalRead(buttonPin) == HIGH) { }  // wait until pressed
```

**switch**: many fixed choices
```cpp
switch (state) {
  case 0: /* ... */ break;
  case 1: /* ... */ break;
  default: /* ... */ break;
}
```

---

## 11. Functions

```cpp
void blinkSignal(int duration, int pin, int gap) {   // void = returns nothing
  digitalWrite(pin, HIGH);
  delay(duration);
  digitalWrite(pin, LOW);
  delay(gap);
}

int doubleIt(int x) {   // returns an int
  return x * 2;
}
```
- Pass everything the function needs as **parameters** -> reusable anywhere.
- Don't give parameters the same name as globals (shadowing = confusion).

## 12. Splitting into .h / .cpp (your own library)

`morse.h`: **what** exists (declarations)
```cpp
#ifndef MORSE_H
#define MORSE_H
#include <Arduino.h>

void blinkSignal(int duration, int pin, int gap);

#endif
```
`morse.cpp`: **how** it works (definitions)
```cpp
#include "morse.h"
void blinkSignal(int duration, int pin, int gap) { /* code */ }
```
`sketch.ino`: uses it
```cpp
#include "morse.h"
```
Change a function's parameters? Change it in **both** `.h` and `.cpp`.

---

## 13. Remember the previous state (state-change detection)

```cpp
bool wasSafe = false;          // GLOBAL: keeps its value between loops

void loop() {
  bool isSafe = (volts > 3);   // state NOW
  if (isSafe != wasSafe) {     // changed?
    // react once
    wasSafe = isSafe;          // remember
  }
}
```

## 14. Timing without blocking (`millis`)

```cpp
unsigned long lastTime = 0;
const unsigned long interval = 500;

void loop() {
  if (millis() - lastTime >= interval) {
    lastTime = millis();
    // do something every 500 ms, other code keeps running
  }
}
```
`delay()` freezes everything; `millis()` doesn't.

---

## 15. Electronics basics

- **Ohm's law:** V = I × R
- **LED resistor:** R = (5 V - LED voltage) / current. Red LED (~2 V), 15 mA -> 200 Ω, use **220 Ω**.
- **Breadboard:** each 5-hole column (a-e, f-j) is connected; the side rails (+/-) are power.
- Always connect all GNDs together. Rewire with USB unplugged.

---

## 16. Common errors

| Message / symptom | Fix |
|-------------------|-----|
| `expected ';' before ...` | Missing `;` on the line **above** |
| `was not declared in this scope` | Typo or wrong case (`digitalwrite` vs `digitalWrite`) |
| `not in sync` / `programmer is not responding` | Select the port: Tools -> Port |
| `bad CPU type in executable` (Mac M1+) | Install Rosetta |
| Nothing in Serial Monitor | Missing `Serial.begin()` or wrong baud |
| Garbage characters | Baud rate mismatch |
| LED never lights | LED backwards, no GND, wrong breadboard column |
| Button reads random values | Use `INPUT_PULLUP` |

---

## 17. Git routine (after each sketch)

```bash
cd ~/Documents/Arduino/arduino-learning
git status                      # what changed?
git add .
git commit -m "What I did"
git push
```
Sketch rule: folder name = `.ino` name (`09-voltage-monitor-alarm/09-voltage-monitor-alarm.ino`).
Never commit passwords/keys: keep them in `secrets.h` (listed in `.gitignore`).

