// ============================================================
// 07 - PWM breathing fade on 4 LEDs
// ------------------------------------------------------------
// What it does:
//   4 LEDs fade in, then fade out ("breathing"), forever.
//   Each LED is dimmer than the previous one (level, /2, /4, /8).
// Wiring (each: pin -> 220 ohm -> LED -> GND), PWM pins only (~):
//   pins 3, 5, 6, 9
// Concepts:
//   analogWrite(pin, 0-255) = PWM: % of time the pin is at 5 V.
//   Only ~ pins do PWM. Range is 8 bits: above 255 it wraps around.
//   Two loops one AFTER the other (sequential): up, then down.
//   Counting down: condition must be i >= END value (not <=).
//   Dividing (not adding) keeps a visible brightness ratio,
//   because the eye sees light logarithmically.
//   Integer division drops decimals: 10 / 8 = 1.
// ============================================================

int pinNr3 = 3;
int pinNr5 = 5;
int pinNr6 = 6;
int pinNr9 = 9;
int dimValueON = 255;
int dimValueOFF = 0;
int timer = 30;


void setup() {
  pinMode(pinNr3, OUTPUT);
  pinMode(pinNr5, OUTPUT);
  pinMode(pinNr6, OUTPUT);
  pinMode(pinNr9, OUTPUT);
}

void loop() {
  for(int i = dimValueOFF; i <= dimValueON; i+=10){
    setLevel(i);
  }

  for(int i = dimValueON; i >= dimValueOFF; i-=10){
    setLevel(i);
  }
}

void setLevel(int level){
    analogWrite(pinNr3, level);
    delay(timer);
    analogWrite(pinNr5, level/2);
    delay(timer);
    analogWrite(pinNr6, level/4);
    delay(timer);
    analogWrite(pinNr9, level/8);
    delay(timer);
}
