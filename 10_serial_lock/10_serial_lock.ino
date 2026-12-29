const int redLED = 6;
const int greenLED = 5;
int userInput;
const int accessCode = 1234;
int attempts = 3;
const int lockTime = 5000;
const int accessTime = 5000;

unsigned long lastBlink = 0;    // when the red LED last changed
bool redOn = true;              // current state of the red LED
const unsigned long blinkInterval = 250;

void setup() {
Serial.begin(9600);
pinMode(greenLED, OUTPUT);
pinMode(redLED, OUTPUT);
}

void loop() {

while(attempts > 0){
  digitalWrite(greenLED, LOW);
  digitalWrite(redLED, HIGH);

  Serial.println("Secure System!!!");
  Serial.println("Please enter PIN: ");


  while(Serial.available() == 0){
    updateRedLED();
  }
  userInput = Serial.parseInt();
  clearInput();
  digitalWrite(redLED,    userInput == accessCode ? LOW : HIGH);
  digitalWrite(greenLED,    userInput == accessCode ? HIGH : LOW);
  if (userInput == accessCode){
    Serial.println("Access granted!");
    Serial.println("Welcome!");
    delay(accessTime);
    break;
  }else{
    attempts--;
    Serial.println("Wrong password! ");
    Serial.print(attempts);
    Serial.println(" attempts remaining!");
    if (attempts == 0){
      Serial.println("System locked!");
      delay(lockTime);
    }
  }
}
  
  attempts = 3;
}

// Discard any characters left in the serial buffer.
// parseInt() leaves the line ending ('\n' or '\r') behind,
// and it would be read as a second, wrong PIN.
void clearInput() {
  delay(10);                        // let the last bytes arrive
  while (Serial.available() > 0) {  // while the buffer is not empty
    Serial.read();                  // remove one character and ignore it
  }
}

// Solid red while no wrong PIN was entered.
// Blinking red after at least one wrong PIN (attempts < 3).
// Non-blocking: call it as often as possible.
void updateRedLED() {
  if (attempts == 3) {                 // nobody failed yet
    digitalWrite(redLED, HIGH);
    return;                            // exit the function here
  }
  if (millis() - lastBlink >= blinkInterval) {
    lastBlink = millis();
    redOn = !redOn;                    // flip: true <-> false
    digitalWrite(redLED, redOn);
  }
}
