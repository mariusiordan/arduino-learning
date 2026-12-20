int readPin = A3;
float V2=0;
int delayTime = 500;
int readValue;

void setup() {
  pinMode(readPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  readValue=analogRead(readPin);
  V2=(5./1023.)*readValue;
  Serial.println(V2);
  delay(delayTime);
}
