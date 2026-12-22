// ============================================================
// 06 - Binary counter on 4 LEDs
// ------------------------------------------------------------
// What it does:
//   Counts 0 to 15 in binary, one number per second, on 4 LEDs.
// Wiring (each: pin -> 220 ohm -> LED -> GND):
//   pin 5 = bit 0 (LSB, value 1)
//   pin 6 = bit 1 (value 2)
//   pin 7 = bit 2 (value 4)
//   pin 8 = bit 3 (MSB, value 8)  -> put this LED on the LEFT
// Concepts:
//   (number >> n) & 1  = read bit n of number:
//     >>  shifts all bits n places to the right
//     & 1 keeps only the last bit (0 or 1)
//   Same as Arduino's bitRead(number, n).
//   Example: 11 = 1011 -> pins 8,7,6,5 = 1,0,1,1
// ============================================================

const int pinNr5 = 5;
const int pinNr6 = 6;
const int pinNr7 = 7;
const int pinNr8 = 8;

void setup() {
  pinMode(pinNr5, OUTPUT);
  pinMode(pinNr6, OUTPUT);
  pinMode(pinNr7, OUTPUT);
  pinMode(pinNr8, OUTPUT);
}

void loop() {

  for (int number = 0; number <= 15; number++) {

    digitalWrite(pinNr5, (number >> 0) & 1);
    digitalWrite(pinNr6, (number >> 1) & 1);
    digitalWrite(pinNr7, (number >> 2) & 1);
    digitalWrite(pinNr8, (number >> 3) & 1);

    delay(1000);
  }
}
