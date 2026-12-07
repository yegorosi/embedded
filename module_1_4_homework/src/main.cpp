#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

// #define BUTTON_PIN 15  // макрос
#define BUTTON_PIN 0  // макрос
#define RGB_LED_48 48 // макрос

#define LED2_OUT 15
#define BUTTON2_PIN 16



Adafruit_NeoPixel led(1, RGB_LED_48, NEO_GRB + NEO_KHZ800);

uint8_t colorIndex = 0;      // Індекс кольору (0 - зелений, 1 - червоний, 2 - синій)
bool lastButtonState = HIGH; // Змінна для збереження попереднього стану кнопки

void setup()
{
  // Ініціалізація послідовного інтерфейсу для відладки
  Serial.begin(115200);
  delay(1000); // Очікування стабілізації Serial

  pinMode(BUTTON_PIN, INPUT_PULLUP); // Вхід з внутрішнім pull-up резистором

  // Ініціалізація RGB світлодіода
  led.begin();
  led.setBrightness(30);
  led.clear();
  led.show();


  pinMode(LED2_OUT, OUTPUT_OPEN_DRAIN);
  pinMode(BUTTON2_PIN, INPUT);
}

void loop()
{

  digitalWrite(LED2_OUT, LOW);
  delay(10);

  digitalWrite(LED2_OUT, HIGH);
  delay(10);

  // Зчитування стану кнопки
  bool buttonState = digitalRead(BUTTON_PIN);

  // Логіка керування
  if (lastButtonState == HIGH && buttonState == LOW)
  {
    switch (colorIndex)
    {
    case 0:
      // Зміна кольору на зелений
      led.setPixelColor(0, led.Color(0, 255, 0));
      Serial.println("GREEN");
      break;

    case 1:
      // Зміна кольору на червоний
      led.setPixelColor(0, led.Color(255, 0, 0));
      Serial.println("RED");
      break;

    case 2:
      // Зміна кольору на синій
      led.setPixelColor(0, led.Color(0, 0, 255));
      Serial.println("BLUE");
      break;
    }

    led.show();

    colorIndex = (colorIndex + 1) % 3;

    // Антидребезг
    delay(50);
  }

  lastButtonState = buttonState;
}
