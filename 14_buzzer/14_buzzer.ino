long myNum;
int buzzPin = 8;
int delayTime = 200;
String msg = "Please enter your number between 1 - 20: ";

void setup() {
Serial.begin(9600);
pinMode(buzzPin, OUTPUT);
}

void loop() {
clearInput();

Serial.println(msg);
while(Serial.available() == 0){

}
myNum = Serial.parseInt();
if (!myNum){
  Serial.println("Please input a number!!!");
}else if(myNum < 0 || myNum >20){
    Serial.println("Please input a number between 1 - 20!!!");
}else{
  buzzTone(buzzPin, myNum, delayTime);
}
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

