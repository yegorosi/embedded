#include <Arduino.h>

unsigned long previousMillis = 0;
unsigned long adcIntervalMs = 1000;

#define ADC_PIN PA0
#define LED_PIN PB0

void setup()
{
  Serial.begin(115200);
  delay(1000);
  pinMode(LED_PIN, OUTPUT);
}

void loop()
{
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= adcIntervalMs)
  {
    previousMillis = currentMillis;

    uint16_t adcValue = analogRead(ADC_PIN);

    Serial.print("Value: ");
    Serial.println(adcValue);

     if (adcValue > 4000)
     {
       digitalWrite(LED_PIN, HIGH);
     }
     else   
     {
       digitalWrite(LED_PIN, LOW);
     }
  }
}
