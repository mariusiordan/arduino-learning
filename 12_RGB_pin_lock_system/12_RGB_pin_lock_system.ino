const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
String userInput;
const String accessCode = "1234";
int attempts = 3;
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
}

void loop() {

while(attempts > 0){
  setColor(255, 0, 0);
  delay(2000);
  startMessage();

  while(Serial.available() == 0){
    updateRedLED();
  }
  userInput = Serial.readStringUntil('\n');
  userInput.trim();
  userInput.toLowerCase();
  //clearInput();
  if (userInput == accessCode){
    setColor(0, 255, 0);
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
