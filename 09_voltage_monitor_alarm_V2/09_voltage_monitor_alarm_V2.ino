// Voltage monitor with 3 states
// Reads a potentiometer on A2 and converts it to volts (0-5 V).
//  - Level LED  (pin 9): brightness follows the voltage (PWM).
//  - Green LED  (pin 5): SAFE      -> above 3 V
//  - Yellow LED (pin 3): WARNING   -> above 1 V and up to 3 V
//  - Red LED    (pin 6): CRITICAL  -> 1 V or below
//  - Serial: prints only when the state changes (and once at startup).

// ---------- Pins ----------
int myVoltPin = A2;          // potentiometer wiper (middle pin)
const int greenLED = 5;      // PWM pin (~)
const int yellowLED = 3;     // PWM pin (~)
const int redLED = 6;        // PWM pin (~)
const int levelLED = 9;      // PWM pin (~)

// ---------- Values ----------
int readVal;                 // raw ADC reading (0-1023)
float V2;                    // reading converted to volts
int delayT = 50;             // loop delay in ms
const int OFF = 0;
const int FULL = 255;

// ---------- States ----------
const int SAFE = 0;
const int WARNING = 1;
const int CRITICAL = 2;

int state;                   // state NOW
int lastState = -1;          // state BEFORE. -1 = "never checked yet",
                             // so the first loop always sees a change and prints.

void setup() {
  Serial.begin(9600);
  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(levelLED, OUTPUT);
}

void loop() {
  // 1. Read and convert
  readVal = analogRead(myVoltPin);
  V2 = (5. / 1023.) * readVal;   // decimal points -> float math

  // 2. Level LED follows the voltage (0-1023 -> 0-255)
  analogWrite(levelLED, readVal / 4);

  // 3. Decide the state (checked top to bottom, first match wins)
  if (V2 > 3) {
    state = SAFE;
  } else if (V2 > 1 && V2 <= 3) {   // AND: both must be true
    state = WARNING;
  } else {
    state = CRITICAL;
  }

  // 4. Status LEDs: only the LED of the current state is on
  analogWrite(greenLED,  state == SAFE     ? FULL : OFF);
  analogWrite(yellowLED, state == WARNING  ? FULL : OFF);
  analogWrite(redLED,    state == CRITICAL ? FULL : OFF);

  // 5. Print only when the state changes
  if (state != lastState) {
    Serial.print("Voltage: ");
    Serial.print(V2);
    Serial.print(" V -> ");

    switch (state) {
      case SAFE:
        Serial.println("SAFE");
        break;
      case WARNING:
        Serial.println("WARNING, keep an eye on it");
        break;
      case CRITICAL:
        Serial.println("CRITICAL! Please analyse the system urgently!");
        break;
    }
    lastState = state;   // remember for the next loop
  }

  // 6. Extra check with OR: reading stuck at one end of the range
  //    (could mean the potentiometer is disconnected)
  if (V2 < 0.5 || V2 > 4.9) {
    // e.g. blink the red LED, or print a one-time warning
  }

  delay(delayT);
}