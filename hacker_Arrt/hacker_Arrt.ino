//#include <Arduino.h>

const char *hackerArt = R"(
       .--------.
      / .------. \
     / /        \ \

     | |        | |
    _| |________| |_
  .' |_|        |_| '.
  '._____ ____ _____.'

  |     .'____'.     |
  '.__.'.'    '.'.__.'
  '.__  | HACK |  __.'

  |   '.'.____.'.'   |
  '.____'.____.'____.'
  '.________________.'
    /  [ 010101 ]  \
   /________________\
)";

void setup()
{
  Serial.begin(115200);

  // Așteptăm 2 secunde ca Serial Monitor să se conecteze după upload
  delay(2000);

  // Afișăm desenul o singură dată la pornire
  Serial.println(hackerArt);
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
  ESP.restart(); // Repornește efectiv placa ESP32
}