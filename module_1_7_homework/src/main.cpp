#include <Arduino.h>

#define ADC_PIN PA0
#define LED_PIN PB0

unsigned long previousMillis = 0;
const unsigned long adcIntervalMs = 1000;
const int ADC_THRESHOLD_ON = 4000;
const int ADC_THRESHOLD_OFF = 500;
bool ledState = false;

void setup()
{
  Serial.begin(115200);  
  delay(1000);

  analogReadResolution(12);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, HIGH);
  delay(1000);
  digitalWrite(LED_PIN, LOW);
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

     if (!ledState && adcValue >= ADC_THRESHOLD_ON)
     {
      ledState = true;
       digitalWrite(LED_PIN, HIGH);
     }     
     else if (ledState && adcValue < ADC_THRESHOLD_OFF)
     {
       ledState = false;
       digitalWrite(LED_PIN, LOW);
     }
  }
}