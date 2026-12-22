// ============================================================
// 08 - Potentiometer LED dimmer
// ------------------------------------------------------------
// What it does:
//   Turning the potentiometer changes the LED brightness.
//   Prints the voltage to the Serial Monitor.
// Wiring:
//   Potentiometer outer legs -> 5V and GND, middle leg -> A2
//   pin 6 (~) -> 220 ohm -> LED -> GND
// Concepts:
//   Combines analogRead (0-1023) + analogWrite PWM (0-255).
//   readVal / 4 scales 0-1023 to 0-255 (1023 / 4 = 255).
//   Use analogWrite, NOT digitalWrite (that one is only on/off).
//   "text" + String(number) + "text" to print text with variables.
// ============================================================

int myVoltPin = A2;
int readVal;
float V2;
int delayT = 50;
const int pinNr6 = 6;



void setup() {
  Serial.begin(9600);
  pinMode(pinNr6, OUTPUT);

}

void loop() {
  readVal = analogRead(myVoltPin);
  V2=(5./1023.) * readVal;
  Serial.println("The curent voltage on our circuit is: " + String(V2) + "V");
  analogWrite(pinNr6, readVal/4);
  delay(delayT);
}
