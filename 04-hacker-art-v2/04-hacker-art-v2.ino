//#include <Arduino.h>

const char* hackerLines[] = {
  "          .-------.          ",
  "         /   _   _ \\         ",
  "        |   (o) (o) |        ",
  "        |     ___   |        ",
  "         \\   \\___/ /         ",
  "       ___'-._____.-'___     ",
  "      /   \\  _____  /   \\    ",
  "     /     \\/     \\/     \\   ",
  "    |   .--------------.  |  ",
  "    |   |  [ ROOT@# ]  |  |  ",
  "    |   |  > accessing |  |  ",
  "    |   '--------------'  |  ",
  "    '---'--------------'---' "
};

// Calculăm automat câte linii are desenul
const int totalLines = sizeof(hackerLines) / sizeof(hackerLines[0]);

void printHackerAnimated() {
  Serial.println();
  for (int i = 0; i < totalLines; i++) {
    Serial.println(hackerLines[i]);
    delay(80); // Viteza animației în milisecunde (scade valoarea pentru mai rapid)
  }
  Serial.println();
}

void setup()
{
  Serial.begin(115200);
  delay(2000); // Pauză pentru conectarea Serial Monitor din VS Code
  
  printHackerAnimated();
}

void loop()
{
  int i = 0;
  while (i < 25)
  {
    Serial.print("Nr. ");
    Serial.print(i);
    Serial.println(" - Hello from ESP32!");
    delay(1000);
    i++;
  }
  Serial.println("Code execution finished - ESP32 will restart in 5 seconds...");
  delay(5000);
 ESP.restart();
}
