// Serial PIN lock v2
// Red LED = locked, green LED = unlocked.
// 3 wrong PINs -> lockout (red LED blinks).
// Serial Monitor: 9600 baud, any line ending.

const int redLED = 6;
const int greenLED = 5;

const int accessCode = 1234;
const int MAX_ATTEMPTS = 3;
const unsigned long accessTime = 5000;   // ms unlocked
const unsigned long lockTime = 10000;    // ms locked out

int attemptsLeft = MAX_ATTEMPTS;

void setup() {
  Serial.begin(9600);
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
}

void loop() {
  // one loop() = one attempt
  setLocked(true);
  Serial.println("Secure System. Please enter PIN:");

  while (Serial.available() == 0) {
  }                                      // wait for input
  int userInput = Serial.parseInt();
  clearInput();                          // drop leftover '\n' / '\r'

  if (userInput == accessCode) {
    Serial.println("Access granted! Welcome!");
    setLocked(false);
    delay(accessTime);
    attemptsLeft = MAX_ATTEMPTS;         // reset after success
  } else {
    attemptsLeft--;
    Serial.print("Wrong PIN! ");
    Serial.print(attemptsLeft);
    Serial.println(" attempts remaining.");

    if (attemptsLeft == 0) {
      Serial.println("System locked!");
      blinkRed(lockTime);
      attemptsLeft = MAX_ATTEMPTS;
    }
  }
}

// true = red on (locked), false = green on (unlocked)
void setLocked(bool locked) {
  digitalWrite(redLED, locked ? HIGH : LOW);
  digitalWrite(greenLED, locked ? LOW : HIGH);
}

// blink red LED for `duration` ms (250 ms on/off)
void blinkRed(unsigned long duration) {
  digitalWrite(greenLED, LOW);
  for (unsigned long t = 0; t < duration; t += 500) {
    digitalWrite(redLED, HIGH);
    delay(250);
    digitalWrite(redLED, LOW);
    delay(250);
  }
}

// read and discard anything left in the serial buffer
void clearInput() {
  delay(10);                             // let the last bytes arrive
  while (Serial.available() > 0) {
    Serial.read();
  }
}