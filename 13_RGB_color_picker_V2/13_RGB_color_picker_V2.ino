// RGB color picker
// Type a color name in Serial Monitor and the RGB LED shows it.
// Extra commands: "custom" (your own R,G,B), "rainbow" (demo).

const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;

void setup() {
  Serial.begin(9600);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  delay(1000);                       // let Serial Monitor connect
  Serial.println("Colors: red, green, blue, yellow, cyan, purple, orange, white, off");
  Serial.println("Extra:  custom, rainbow");
}

void loop() {
  Serial.print("Color? ");
  String color = readLine();
  color.toLowerCase();               // "RED" and "Red" work too
  Serial.println(color);             // echo what was typed

  if (color == "red")          setColor(255, 0, 0);
  else if (color == "green")   setColor(0, 255, 0);
  else if (color == "blue")    setColor(0, 0, 255);
  else if (color == "yellow")  setColor(255, 255, 0);    // red + green
  else if (color == "cyan")    setColor(0, 255, 255);    // green + blue
  else if (color == "purple")  setColor(255, 0, 255);    // red + blue
  else if (color == "orange")  setColor(255, 40, 0);     // lots of red, a bit of green
  else if (color == "white")   setColor(255, 255, 255);  // all three
  else if (color == "off")     setColor(0, 0, 0);
  else if (color == "custom")  customColor();
  else if (color == "rainbow") rainbow();
  else Serial.println("Unknown color!");
}

// ---------- Functions ----------

// Set all three channels at once (0-255 each)
void setColor(int r, int g, int b) {
  analogWrite(redPin, r);
  analogWrite(greenPin, g);
  analogWrite(bluePin, b);
}

// Wait for a line of text, return it without spaces/'\r'/'\n'
String readLine() {
  while (Serial.available() == 0) {
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

// Ask for one value 0-255; out-of-range input is clamped
int askValue(const char *name) {
  Serial.print(name);
  Serial.print(" (0-255)? ");
  int v = readLine().toInt();        // text -> number ("abc" gives 0)
  v = constrain(v, 0, 255);          // input validation: 300 -> 255, -5 -> 0
  Serial.println(v);
  return v;
}

// Let the user mix any color
void customColor() {
  int r = askValue("Red");
  int g = askValue("Green");
  int b = askValue("Blue");
  setColor(r, g, b);
}

// Smooth demo: red -> green -> blue -> red
void rainbow() {
  for (int i = 0; i <= 255; i += 5) { setColor(255 - i, i, 0); delay(20); }
  for (int i = 0; i <= 255; i += 5) { setColor(0, 255 - i, i); delay(20); }
  for (int i = 0; i <= 255; i += 5) { setColor(i, 0, 255 - i); delay(20); }
  setColor(0, 0, 0);
}