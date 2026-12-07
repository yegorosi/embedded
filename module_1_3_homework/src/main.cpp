#include <Arduino.h>

#define LED1_OUT 15 // макрос green
#define LED2_OUT 16 // макрос yellow
#define LED3_OUT 17 // макрос red

void setup()
{
  Serial.begin(115200);

  pinMode(LED1_OUT, OUTPUT);
  pinMode(LED2_OUT, OUTPUT);
  pinMode(LED3_OUT, OUTPUT);
}   

void blinkLed(uint8_t pin, uint8_t onLevel, const char *name)
{
  digitalWrite(pin, onLevel);
  Serial.println(String(name) + " ON");
  delay(1000);

  digitalWrite(pin, onLevel == LOW ? HIGH : LOW);
  Serial.println(String(name) + " OFF");
  delay(1000);
}

void loop()
{
  blinkLed(LED1_OUT, LOW, "Green");
  blinkLed(LED2_OUT, LOW, "Yellow");
  blinkLed(LED3_OUT, HIGH, "Red");
}