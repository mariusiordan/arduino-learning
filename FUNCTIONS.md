# Reusable Functions

Functions I can copy into any sketch. Each one has: what it does, the code, and **how it works**.
Part 1 = functions already used in this repo. Part 2 = more advanced ones for upcoming projects.

Rule for every function here: it gets what it needs as **parameters** (or uses only its own `static` variables), so it can be moved to a `.h` / `.cpp` library without changes. Exceptions: `setColor()` and `setLevel()` have fixed pins, so pass the pins as parameters before moving them.

---

# Part 1: Functions from my sketches

## `blinkSignal()`: one on/off pulse
```cpp
void blinkSignal(int duration, int pin, int gap) {
  digitalWrite(pin, HIGH);
  delay(duration);
  digitalWrite(pin, LOW);
  delay(gap);
}
```
**How it works:** LED on for `duration` ms, then off for `gap` ms.
Used for Morse: `blinkSignal(dit, pin, dit)` = dot, `blinkSignal(3*dit, pin, dit)` = dash.
**Limit:** uses `delay()`, so the board does nothing else meanwhile (blocking).

## `setColor()`: RGB LED in one line
```cpp
const int redPin = 9, greenPin = 10, bluePin = 11;   // PWM pins (~)

void setColor(int r, int g, int b) {
  analogWrite(redPin, r);
  analogWrite(greenPin, g);
  analogWrite(bluePin, b);
}
```
**How it works:** each color channel gets a PWM value 0-255; mixing them gives any color.
`setColor(255,0,0)` red, `(0,255,0)` green, `(255,255,0)` yellow, `(0,0,0)` off.
**Common anode LED?** (long leg to 5V) write `255 - r`, `255 - g`, `255 - b`.

## `setLevel()`: several LEDs at proportional brightness
```cpp
void setLevel(int level) {          // level 0-255
  analogWrite(3, level);
  analogWrite(5, level / 2);
  analogWrite(6, level / 4);
  analogWrite(9, level / 8);
}
```
**How it works:** dividing keeps a fixed *ratio* between LEDs, which the eye sees as clear steps
(the eye is logarithmic). Never exceeds 255, so no overflow.

## `toVolts()`: ADC reading to volts
```cpp
float toVolts(int raw) {
  return (5.0 / 1023.0) * raw;
}
```
**How it works:** `analogRead()` gives 0-1023 (10-bit ADC). Each step is 5 V / 1023 ≈ 4.9 mV.
The `.0` forces float math; `5 / 1023` with ints would be **0**.

## `waitForInput()`: block until something arrives on Serial
```cpp
void waitForInput() {
  while (Serial.available() == 0) {
  }
}
```
**How it works:** `Serial.available()` = number of bytes waiting. 0 = nothing typed yet, so we loop.
Then read with `Serial.parseInt()`, `Serial.parseFloat()` or `Serial.readStringUntil('\n')`.

## `clearInput()`: empty the Serial buffer
```cpp
void clearInput() {
  delay(10);                         // let the last bytes arrive
  while (Serial.available() > 0) {
    Serial.read();                   // read one byte and throw it away
  }
}
```
**How it works:** `parseInt()` stops at the first non-digit and leaves `\n` / `\r` in the buffer.
Next time, the program sees "data waiting", finds no number, and reads **0**. Call this right after `parseInt()`.
`readStringUntil('\n')` consumes the `\n` itself, so you don't need it *after* that one.

**Security use:** also call it right *before* waiting for a PIN. Bytes that arrive during `delay()` stay in the
buffer, so a PIN sent during a lockout would be accepted the moment the lockout ends. `clearInput()` throws it away.

## `readLine()`: read a clean line of text
```cpp
String readLine() {
  while (Serial.available() == 0) {
  }
  String s = Serial.readStringUntil('\n');
  s.trim();                          // remove spaces, '\r', '\n' at the ends
  return s;
}
```
**How it works:** waits, reads until Enter, cleans the ends. Without `trim()`, `"red\r" == "red"` is false.
Add `s.toLowerCase();` if case shouldn't matter. Serial Monitor must be on **New Line**.

## `updateBlink()`: non-blocking blink with `millis()`
```cpp
void updateBlink(int pin, unsigned long interval) {
  static unsigned long lastChange = 0;   // keeps its value between calls
  static bool on = false;
  if (millis() - lastChange >= interval) {
    lastChange = millis();
    on = !on;                            // toggle
    digitalWrite(pin, on);
  }
}
```
**How it works:** instead of "on, wait, off", it asks on every call: *"has `interval` ms passed since the last change?"*
If yes, flip the LED; if not, return immediately. Call it very often (inside `loop()` or a wait loop) and the
rest of the program keeps running.
- `millis()` = ms since power-up (`unsigned long`). `now - last >= interval` stays correct even when millis() overflows (~49 days).
- `static` local variable = created once, keeps its value between calls (like a global, but private to the function).
- **One `static` set per function**: for two LEDs blinking independently, use the global-variable version or the `Blinker` struct in Part 2.

## State-change detection (pattern, not a function)
```cpp
int lastState = -1;              // -1 = "never checked", so the first loop always reports

void loop() {
  int state = (volts > 3) ? 1 : 0;
  if (state != lastState) {      // something changed
    // react ONCE: print, beep, send alert...
    lastState = state;           // remember
  }
}
```
**How it works:** compare *now* with *before*. React only on the change, not on every loop.
Basis for buttons, alarms and useful logs. `lastState` must be global (or `static`), or it resets every loop.

## `maskedEcho()`: show `****` instead of the PIN
```cpp
void maskedEcho(String input) {
  for (unsigned int i = 0; i < input.length(); i++) {
    Serial.print('*');
  }
  Serial.println();
}
```
**How it works:** `length()` = number of characters; print one `*` for each. The user sees how many digits they typed, nobody sees the PIN.

## `buzzTone()`: several beeps on an active buzzer
```cpp
void buzzTone(int pin, int times, int duration) {
  for (int i = 0; i < times; i++) {
    digitalWrite(pin, HIGH);
    delay(duration);
    digitalWrite(pin, LOW);
    delay(duration);
  }
}
// buzzTone(2, 2, 200);   access granted: 2 short beeps
// buzzTone(2, 1, 1000);  wrong PIN: 1 long beep
```
**How it works:** an **active** buzzer makes its own sound, so HIGH = sound, LOW = silence.
Total time is `times * 2 * duration` ms, and it is blocking. On a **passive** buzzer you only hear clicks: use `beep()` (Part 2).

## `loadCounter()` / `saveCounter()`: a counter that survives RESET
```cpp
#include <EEPROM.h>

// Read a saved counter; an invalid value means "never saved", so use maxValue
int loadCounter(int addr, int maxValue) {
  int value = EEPROM.read(addr);     // blank EEPROM reads 255
  if (value > maxValue) {
    value = maxValue;
  }
  return value;
}

void saveCounter(int addr, int value) {   // value 0-255 (one byte)
  EEPROM.update(addr, value);             // writes only if it changed
}

// setup():         attempts = loadCounter(0, 3);
// after wrong PIN: attempts--; saveCounter(0, attempts);
```
**How it works:** variables in RAM are lost at RESET, EEPROM is not. Save **right after** the counter changes,
before any beep or delay, or a quick RESET skips the save. `maxValue` must be below 255, or a blank cell looks valid.
General version of `saveAttempts()` from sketch 16.

## `sensorResistance()`: resistance from a voltage divider
```cpp
// Wiring: 5V -> sensor -> analog pin -> fixed resistor -> GND
float sensorResistance(int raw, float fixedR) {
  if (raw <= 0) {
    return -1;                       // no signal: avoid dividing by zero
  }
  return fixedR * (1023.0 / raw - 1.0);
}
// sensorResistance(685, 10000);  -> about 4900 ohm (light)
// sensorResistance(200, 10000);  -> about 41000 ohm (covered)
```
**How it works:** the pin can only measure voltage, so the unknown resistance is calculated from the known one.
Works for any resistive sensor (photoresistor, thermistor). If the sensor is on the GND side, the formula is different.

---

# Part 2: More advanced (for upcoming projects)

## `everyMs()`: "do this every N ms" without delay
```cpp
bool everyMs(unsigned long &last, unsigned long interval) {
  if (millis() - last >= interval) {
    last = millis();
    return true;
  }
  return false;
}

// usage: each task has its own timer variable
unsigned long tSensor = 0, tPrint = 0;
void loop() {
  if (everyMs(tSensor, 50))   { /* read sensor  */ }
  if (everyMs(tPrint, 1000))  { /* print status */ }
}
```
**How it works:** same `millis()` idea as `updateBlink`, but the timer variable is passed **by reference**
(`&last`), so the function can update *your* variable. Several independent timers = several variables.
This is how you run many things "at the same time" on a microcontroller.

## `Blinker` struct: many LEDs blinking independently
```cpp
struct Blinker {
  int pin;
  unsigned long interval;
  unsigned long last;
  bool on;
};

void updateBlinker(Blinker &b) {
  if (millis() - b.last >= b.interval) {
    b.last = millis();
    b.on = !b.on;
    digitalWrite(b.pin, b.on);
  }
}

Blinker red   = {6, 250, 0, false};
Blinker green = {5, 700, 0, false};

void loop() {
  updateBlinker(red);
  updateBlinker(green);
}
```
**How it works:** a `struct` groups the variables that belong together (pin, interval, timer, state).
Each LED has its own copy, so they don't share timers. Passed by reference (`&b`) so changes are saved.
Step toward classes (C++ objects) and real libraries.

## `readAverage()`: smoother analog readings
```cpp
int readAverage(int pin, int samples) {
  long sum = 0;                      // long: 64 * 1023 doesn't fit in int
  for (int i = 0; i < samples; i++) {
    sum += analogRead(pin);
  }
  return sum / samples;
}
```
**How it works:** sensors are noisy; averaging N readings cancels random jumps. `readAverage(A0, 16)`.
`sum` is `long` because 64 readings × 1023 = 65,472 > 32,767 (int overflow).

## `clampInput()`: keep a value inside a safe range
```cpp
int clampInput(int value, int minV, int maxV) {
  return constrain(value, minV, maxV);
}
// analogWrite(pin, constrain(userValue, 0, 255));
```
**How it works:** `constrain()` returns `minV` if below, `maxV` if above, otherwise the value.
Always validate input from Serial/network before using it: 300 in `analogWrite` wraps to 44, and -5 wraps to 251 (almost full brightness).
**Input validation = basic security habit.**

## `buttonPressed()`: clean button press (debounce)
```cpp
bool buttonPressed(int pin) {            // button between pin and GND, pinMode INPUT_PULLUP
  static int lastReading = HIGH;
  static int stableState = HIGH;
  static unsigned long lastChange = 0;

  int reading = digitalRead(pin);
  if (reading != lastReading) {
    lastChange = millis();               // it moved: restart the timer
  }
  lastReading = reading;

  if (millis() - lastChange > 30 && reading != stableState) {
    stableState = reading;
    return stableState == LOW;           // true only at the moment of pressing
  }
  return false;
}
```
**How it works:** a mechanical button "bounces" (flickers HIGH/LOW for a few ms when pressed).
The function waits until the reading stays the same for 30 ms, then reports **one** press (state-change detection again).
`INPUT_PULLUP` = pin is HIGH normally, LOW when the button connects it to GND.
(One button per function because of `static`; for several buttons use a struct like `Blinker`.)

## `beep()`: buzzer sound
```cpp
void beep(int pin, int freq, int ms) {
  tone(pin, freq, ms);     // passive buzzer: frequency in Hz
  delay(ms);
}
// beep(8, 1000, 100);  short alarm beep
```
**How it works:** `tone()` makes a square wave at `freq` Hz on the pin, so a **passive** buzzer plays a note.
An **active** buzzer only needs `digitalWrite(pin, HIGH)`. Note: `tone()` uses Timer2, which disables PWM on pins 3 and 11 while playing.

## `logEvent()`: timestamped log line
```cpp
void logEvent(const char *msg) {
  unsigned long s = millis() / 1000;
  Serial.print('[');
  Serial.print(s);
  Serial.print("s] ");
  Serial.println(msg);
}
// logEvent("Wrong PIN");   ->  [42s] Wrong PIN
```
**How it works:** `millis()/1000` = seconds since boot. `const char *` = a plain C string (no `String` object,
so no RAM fragmentation). Useful for security logs: *when* did someone try?

## Saving data across power-off (EEPROM)
```cpp
#include <EEPROM.h>

EEPROM.update(0, 42);          // address 0, one byte (0-255); writes only if different
byte value = EEPROM.read(0);

int big = 1234;
EEPROM.put(10, big);           // any type, starting at address 10
EEPROM.get(10, big);           // read it back
```
**How it works:** the UNO has 1 KB of EEPROM that keeps data without power.
Limited to ~100,000 writes per cell, so use `update()`/`put()` (they skip writing if the value is the same).
Used in sketch 16 for the failed-attempts counter: see `loadCounter()` / `saveCounter()` in Part 1.
**Security note:** EEPROM can be read by anyone with physical access + a programmer. Never treat it as secret storage.

---

## Moving functions into a library

```
mylib.h    -> declarations:  void setColor(int r, int g, int b);
mylib.cpp  -> #include "mylib.h" + the full functions
sketch.ino -> #include "mylib.h"
```
`mylib.h` needs `#include <Arduino.h>` and an include guard (`#ifndef MYLIB_H / #define MYLIB_H / #endif`).
Pin constants used inside the library should be parameters, or `#define`d in the header.

