#include "morse.h"

void blinkSignal(int duration, int pin, int gap) {
  digitalWrite(pin, HIGH);
  delay(duration);
  digitalWrite(pin, LOW);
  delay(gap);
}