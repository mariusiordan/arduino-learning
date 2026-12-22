// ============================================================
// 05 - SOS in Morse code, with functions + own library
// ------------------------------------------------------------
// What it does:
//   Blinks "SOS" in Morse on an LED: S = 3 short, O = 3 long, S = 3 short,
//   then waits and repeats. Prints each letter to Serial.
// Wiring:
//   pin 7 -> 220 ohm resistor -> LED (+ long leg) -> LED (-) -> GND
// Concepts:
//   dit = short signal, dah = long signal (Morse names).
//   for loop repeats a signal 3 times.
//   blinkSignal(duration, pin, gap) lives in morse.h / morse.cpp:
//     morse.h   = declaration (WHAT exists)
//     morse.cpp = definition  (HOW it works)
//   The function gets everything as parameters (no globals) -> reusable.
// ============================================================

#include "morse.h"

int redLED=7;
int dit=100;
int dah=500;

void setup() {
  pinMode(redLED, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  //short blink 3 times
  for(int i = 0; i < 3; i++){
    blinkSignal(dit, redLED, dit);
  }
  Serial.println("S");
  delay(dah);

  //long blink 3 times
  for(int i = 0; i < 3; i++){
    blinkSignal(dah, redLED, dit);
  }
  Serial.println("O");
  delay(dah);

  //short blink 3 times
  for(int i = 0; i < 3; i++){
    blinkSignal(dit, redLED, dit);
  }
  Serial.println("S");
  delay(dah*4);
}
