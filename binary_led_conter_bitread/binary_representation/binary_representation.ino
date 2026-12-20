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
  // version with the bitRead() function
  for (int number = 0; number <= 15; number++) {

    digitalWrite(pinNr5, bitRead(number, 0));
    digitalWrite(pinNr6, bitRead(number, 1));
    digitalWrite(pinNr7, bitRead(number, 2));
    digitalWrite(pinNr8, bitRead(number, 3));

    delay(1000);

    // version without bitRead function
    // for (int number = 0; number <= 15; number++) {

    // digitalWrite(pinNr5, (number >> 0) & 1);
    // digitalWrite(pinNr6, (number >> 1) & 1);
    // digitalWrite(pinNr7, (number >> 2) & 1);
    // digitalWrite(pinNr8, (number >> 3) & 1);

    // delay(1000);
  }
}
