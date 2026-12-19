void setup() {
  // put your setup code here, to run once:
  pinMode(7, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(11, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  //select the pin nr 13 and set it to open - HIGH
  digitalWrite(7, HIGH);
  delay(500);
  Serial.println("The device GREEN LED is ON");
  //select the pin nr 13 and set it to open - LOW
  digitalWrite(7, LOW);
  delay(250);
  Serial.println("The device GREEN LED is OFF");

    //select the pin nr 13 and set it to open - HIGH
  digitalWrite(9, HIGH);
  delay(500);
  Serial.println("The device BLUE LED is ON");
  //select the pin nr 13 and set it to open - LOW
  digitalWrite(9, LOW);
  delay(250);
  Serial.println("The device BLUE LED is OFF");

    //select the pin nr 13 and set it to open - HIGH
  digitalWrite(11, HIGH);
  delay(500);
  Serial.println("The device RED LED is ON");
  //select the pin nr 13 and set it to open - LOW
  digitalWrite(11, LOW);
  delay(250);
  Serial.println("The device RED LED is OFF");
}