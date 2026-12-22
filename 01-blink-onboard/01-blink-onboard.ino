// ============================================================
// 01 - Blink onboard LED + Serial
// ------------------------------------------------------------
// What it does:
//   Blinks the onboard LED "L" (pin 13): 500 ms on, 500 ms off,
//   and prints ON / OFF to the Serial Monitor (9600 baud).
// Wiring:
//   Nothing, uses the LED already on the board (pin 13).
// Concepts:
//   setup() runs once, loop() runs forever.
//   pinMode -> OUTPUT, digitalWrite -> HIGH (5 V) / LOW (0 V).
//   Serial.begin() is required before Serial.println() works.
// Note: rebuilt from memory (original was lost); logic is the same.
// ============================================================

void setup() {
  pinMode(13, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  digitalWrite(13, HIGH);
  Serial.println("The device is ON");
  delay(500);
  digitalWrite(13, LOW);
  Serial.println("The device is OFF");
  delay(500);
}
