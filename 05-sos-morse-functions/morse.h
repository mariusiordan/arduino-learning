// morse.h - declarations (the "menu": what functions exist)
#ifndef MORSE_H      // include guard: only read this file once
#define MORSE_H

#include <Arduino.h> // needed outside .ino for digitalWrite, delay...

// Turn LED on for `duration` ms, then off for `gap` ms
void blinkSignal(int duration, int pin, int gap);

#endif
