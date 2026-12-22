// ============================================================
// 08 - Analog voltage readings (potentiometer)
// ------------------------------------------------------------
// What it does:
//   Reads the voltage on A3 from a potentiometer and prints it
//   in volts to the Serial Monitor every 500 ms.
// Wiring:
//   Potentiometer outer legs -> 5V and GND, middle leg -> A3
// Concepts:
//   analogRead() returns 0-1023 (10-bit ADC, ~4.9 mV per step).
//   Volts = (5 / 1023) * reading.
//   5. and 1023. (with dots) = float math. Without dots,
//   5 / 1023 is integer division = 0.
//   Try Tools -> Serial Plotter to see it as a graph.
// ============================================================

int readPin = A3;
float V2=0;
int delayTime = 500;
int readValue;

void setup() {
  pinMode(readPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  readValue=analogRead(readPin);
  V2=(5./1023.)*readValue;
  Serial.println(V2);
  delay(delayTime);
}
