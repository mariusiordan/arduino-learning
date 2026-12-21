// Potentiometer LED dimmer
// Reads a potentiometer on A2, prints the voltage
// and uses it to set the brightness of an LED via PWM.

int myVoltPin = A2;       // potentiometer wiper (middle pin)
int readVal;              // raw ADC reading (0-1023)
float V2;                 // reading converted to volts (0-5 V)
int delayT = 50;          // loop delay in ms
const int pinNr6 = 6;     // LED on a PWM-capable pin (~)

void setup() {
  Serial.begin(9600);         // start serial at 9600 baud
  pinMode(pinNr6, OUTPUT);    // LED pin as output
}

void loop() {
  readVal = analogRead(myVoltPin);    // read 10-bit value (0-1023)

  // Convert ADC steps to volts: 5 V / 1023 steps * reading
  // Decimal points force floating-point math (5/1023 as int = 0)
  V2 = (5. / 1023.) * readVal;

  Serial.println("The current voltage on our circuit is: " + String(V2) + "V");

  // Scale 0-1023 to the 0-255 PWM range (1023 / 4 = 255)
  analogWrite(pinNr6, readVal / 4);

  delay(delayT);
}