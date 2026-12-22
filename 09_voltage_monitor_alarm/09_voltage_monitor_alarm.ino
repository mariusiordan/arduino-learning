// ============================================================
// 09 - Voltage monitor with alarm (2 states)
// ------------------------------------------------------------
// What it does:
//   Reads a potentiometer on A2 and converts it to volts (0-5 V).
//    - Level LED (pin 9): brightness follows the voltage (PWM).
//    - Green LED (pin 5): ON when voltage is above 3 V (safe).
//    - Red LED   (pin 6): ON when voltage is 3 V or below (alarm).
//    - Serial: prints a message ONLY when the state changes.
// Wiring:
//   Potentiometer outer legs -> 5V and GND, middle leg -> A2
//   pins 5, 6, 9 (~) -> 220 ohm -> LED -> GND (one resistor each)
// How it works (state-change detection):
//   isSafe  = state NOW (this loop)
//   wasSafe = state BEFORE (previous loop), kept in a global variable
//   If isSafe != wasSafe -> something changed -> print message,
//   then save wasSafe = isSafe so the same state isn't printed again.
//   Nested if: outer = "did it change?", inner = "what is it now?"
// ============================================================

// ---------- Pins ----------
int myVoltPin = A2;         // potentiometer wiper (middle pin)
const int greenLED = 5;     // "safe" LED, PWM pin (~)
const int redLED = 6;       // "alarm" LED, PWM pin (~)
const int pinNr9 = 9;       // level LED, brightness follows voltage (~)

// ---------- Values ----------
int readVal;                // raw ADC reading (0-1023)
float V2;                   // reading converted to volts (0-5 V)
int delayT = 50;            // loop delay in ms
const int OFF = 0;          // PWM value for LED off
const int alarmLED = 255;   // red LED brightness (full)
const int safeLED = 255;    // green LED brightness (full)

// ---------- State ----------
bool isSafe;                // current state: true = above 3 V
bool wasSafe = false;       // state from the previous loop.
                            // Global so it keeps its value between loops
                            // (a local variable would be reset every loop).

void setup() {
  Serial.begin(9600);           // start serial at 9600 baud
  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(pinNr9, OUTPUT);
}

void loop() {
  // 1. Read the potentiometer (10-bit ADC: 0-1023)
  readVal = analogRead(myVoltPin);

  // 2. Convert ADC steps to volts: 5 V / 1023 steps * reading
  //    Decimal points force floating-point math (5/1023 as int = 0)
  V2 = (5. / 1023.) * readVal;

  //Serial.println("The current voltage on our circuit is: " + String(V2) + "V");

  // 3. Level LED: scale 0-1023 to the 0-255 PWM range (1023 / 4 = 255)
  analogWrite(pinNr9, readVal / 4);

  // 4. Decide the state and update green/red LEDs (every loop)
  if (V2 > 3) {
    analogWrite(redLED, OFF);
    analogWrite(greenLED, safeLED);
    isSafe = true;
  } else {
    analogWrite(greenLED, OFF);
    analogWrite(redLED, alarmLED);   // full brightness: an alarm must be clearly visible
    isSafe = false;
  }

  // 5. Print ONLY when the state changes (nested if)
  if (isSafe != wasSafe) {
    if (isSafe) {
      Serial.println("The current voltage on our circuit is: " + String(V2) + "V. This is a safe value!");
    } else {
      Serial.println("The current voltage on our circuit is: " + String(V2) + "V. Please analyse the system urgently!!!");
    }
    wasSafe = isSafe;   // remember the new state for the next loop
  }

  delay(delayT);
}

// TODO (ideas for next time):
//  - At startup below 3 V, no alarm message is printed (isSafe == wasSafe == false).
//  - Hysteresis: near exactly 3 V the state can flicker between safe/alarm.
