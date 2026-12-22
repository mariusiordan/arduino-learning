// morse.cpp - definitions (the "kitchen": how the functions work)
#include "morse.h"   // quotes = look in this sketch folder

void blinkSignal(int duration, int pin, int gap) {
  digitalWrite(pin, HIGH);
  delay(duration);
  digitalWrite(pin, LOW);
  delay(gap);
}
