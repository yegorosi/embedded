#include <Arduino.h>

unsigned long previousMillis = 0;
unsigned long adcIntervalMs = 2000;

void setup()
{
  Serial.begin(115200);
  delay(1000);
}

void loop()
{
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= adcIntervalMs)
  {
    previousMillis = currentMillis;
  }
}
