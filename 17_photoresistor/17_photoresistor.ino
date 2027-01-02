int lightPin = A0;
int lightVal;
int dv = 250;
int redPin = 9;
int greenPin = 10;
const int LIGHT_THRESHOLD = 500;
const int DARK_THRESHOLD = 300;
bool isLight = false;   // global: keeps its value between loops


void setup() {
pinMode(lightPin, INPUT);
Serial.begin(9600);
pinMode(redPin, OUTPUT);
pinMode(greenPin, OUTPUT);
}

void loop() {
lightVal = analogRead(lightPin);
Serial.println(lightVal);

if (lightVal > LIGHT_THRESHOLD) {
    isLight = true;
  } else if (lightVal < DARK_THRESHOLD) {
    isLight = false;
  }


if (isLight) {
  digitalWrite(redPin, LOW);
  digitalWrite(greenPin, HIGH);
    
  } else {
    digitalWrite(greenPin, LOW);
    digitalWrite(redPin, HIGH);
  }
  delay(dv);
}

