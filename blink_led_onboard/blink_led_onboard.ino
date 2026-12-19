int redLED=7;
int dit=100;
int dah=500;

void setup() {
  pinMode(redLED, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  //short blink 3 times
  for(int i = 0; i < 3; i++){
    blinkSignal(dit, redLED, dit);
  }
  Serial.println("S");
  delay(dah);

  //long blink 3 times
  for(int i = 0; i < 3; i++){
    blinkSignal(dah, redLED, dit);
  }
  Serial.println("O");
  delay(dah);

  //short blink 3 times
  for(int i = 0; i < 3; i++){
    blinkSignal(dit, redLED, dit);
  }
  Serial.println("S");
  delay(dah*4);
}

void blinkSignal(int duration, int pinNr, int shortBlink){
  digitalWrite(pinNr, HIGH);
  delay(duration);
  digitalWrite(pinNr, LOW);
  delay(shortBlink);
}

