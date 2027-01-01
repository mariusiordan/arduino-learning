#include <EEPROM.h>

const int attemptsAddr = 0;    // EEPROM address of the counter
const int maxAttempts = 3;
int attempts;                  // loaded from EEPROM in setup()

const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
const int buzzPin = 2;
String userInput;
const String accessCode = "1234";
const int lockTime = 5000;
const int accessTime = 5000;

unsigned long lastBlink = 0;    // when the red LED last changed
bool redOn = true;              // current state of the red LED
const unsigned long blinkInterval = 250;

void setup() {
Serial.begin(9600);
pinMode(greenPin, OUTPUT);
pinMode(redPin, OUTPUT);
pinMode(bluePin, OUTPUT);
pinMode(buzzPin, OUTPUT);
attempts = EEPROM.read(attemptsAddr);
if (attempts > maxAttempts) {  // first run: empty EEPROM = 255
  saveAttempts(maxAttempts);
}
Serial.print("Attempts loaded from EEPROM: ");
Serial.println(attempts);

}

void loop() {

  if (attempts <= 0) {
  lockSystem();
}

while(attempts > 0){
  setColor(255, 0, 0);
  delay(2000);
  startMessage();
  clearInput();

  while(Serial.available() == 0){
    updateRedLED();
  }
  userInput = Serial.readStringUntil('\n');
  userInput.trim();
  //userInput.toLowerCase();

  if (userInput == accessCode){
    grantAccess();
    break;
  }else{
   
    saveAttempts(attempts - 1);    // replace it with this: RAM + EEPROM
    Serial.println("Wrong password! ");
    buzzTone(buzzPin, 1, 1000);
    Serial.print(attempts);
    Serial.println(" attempts remaining!");
    if (attempts <= 0) {
      lockSystem();
    }
   
  }
}
  
}


// Solid red while no wrong PIN was entered.
// Blinking red after at least one wrong PIN (attempts < 3).
// Non-blocking: call it as often as possible.
void updateRedLED() {
  if (attempts == 3) {                 // nobody failed yet
    setColor(255, 0, 0);
    return;                            // exit the function here
  }
  if (millis() - lastBlink >= blinkInterval) {
    lastBlink = millis();
    redOn = !redOn;                    // flip: true <-> false
    redOn ? setColor(255, 0, 0) : setColor(0, 0, 0);
  }
}

void setColor(int r, int g, int b) {
  analogWrite(redPin, r);
  analogWrite(greenPin, g);
  analogWrite(bluePin, b);
}

void startMessage(){
  Serial.println("================================");
  Serial.println("      SECURE ACCESS SYSTEM      ");
  Serial.println("================================");
  Serial.println("[SECURITY] System initialized.");
  Serial.println("[SECURITY] Access restricted.");
  Serial.println("[AUTH] PIN authentication required.");
  Serial.println("--------------------------------");
  Serial.print("Enter your PIN: ");
}

void buzzTone(int pin, int times, int duration) {
    for (int i = 0; i < times; i++) {
        digitalWrite(pin, HIGH);
        delay(duration);
        digitalWrite(pin, LOW);
        delay(duration);
    }
}
void clearInput() {
  delay(10);                         // let the last bytes arrive
  while (Serial.available() > 0) {
    Serial.read();                   // read one byte and throw it away
  }
}

// Change the counter in RAM and EEPROM together
void saveAttempts(int value) {
  attempts = value;
  EEPROM.update(attemptsAddr, value);
}

// Full lockout, then give the attempts back
void lockSystem() {
  Serial.println("================================");
  Serial.println("       SECURITY ALERT!");
  Serial.println("================================");
  Serial.println("Unauthorized access attempt detected!");
  Serial.println("Too many incorrect PIN attempts.");
  Serial.println("WARNING: System will be locked!");
  Serial.println("Please wait 5 seconds.");
  setColor(255, 0, 0);
  buzzTone(buzzPin, 5, 200);
  delay(lockTime);
  saveAttempts(maxAttempts);   // only AFTER the lockout
  Serial.println("System unlocked.");
  Serial.println("You may try again.");
}

void grantAccess() {
  setColor(0, 255, 0);

  buzzTone(buzzPin, 2, 200);

  Serial.println("Access granted!");
  Serial.println("Welcome!");

  delay(accessTime);

  saveAttempts(maxAttempts);
}
