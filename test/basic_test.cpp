#include <Arduino.h>

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("ALIVE");
}

void loop() {
  Serial.println("tick");
  delay(1000);
}