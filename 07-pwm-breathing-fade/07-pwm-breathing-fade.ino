int pinNr3 = 3;
int pinNr5 = 5;
int pinNr6 = 6;
int pinNr9 = 9;
int dimValueON = 255;
int dimValueOFF = 0;
int timer = 30;


void setup() {
  pinMode(pinNr3, OUTPUT);
  pinMode(pinNr5, OUTPUT);
  pinMode(pinNr6, OUTPUT);
  pinMode(pinNr9, OUTPUT);
}

void loop() {
  for(int i = dimValueOFF; i <= dimValueON; i+=10){
    setLevel(i);
  }

  for(int i = dimValueON; i >= dimValueOFF; i-=10){
    setLevel(i);
  }
}

void setLevel(int level){
    analogWrite(pinNr3, level);
    delay(timer);
    analogWrite(pinNr5, level/2);
    delay(timer);
    analogWrite(pinNr6, level/4);
    delay(timer);
    analogWrite(pinNr9, level/8);
    delay(timer);
}
