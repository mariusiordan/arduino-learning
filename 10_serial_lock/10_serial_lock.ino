const int redLED = 6;
const int greenLED = 5;
int userInput;
const int accessCode = 1234;
int attempts = 3;
const int lockTime = 5000;
const int accessTime = 5000;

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
  }
  userInput = Serial.parseInt();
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
