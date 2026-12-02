#include <Arduino.h>

// Визначаємо цифровий пін, до якого підключимо зовнішній світлодіод.
// Суфікс _OUT одразу підказує, що цей пін працює на вихід.
#define LED1_OUT 15 // макрос green
#define LED2_OUT 16 // макрос yellow
#define LED3_OUT 17 // макрос red

void setup()
{
  Serial.begin(115200);
  // Налаштовуємо пін як вихід: OUTPUT-Push-Pull
  pinMode(LED1_OUT, OUTPUT);
  pinMode(LED2_OUT, OUTPUT);
  pinMode(LED3_OUT, OUTPUT);
}   

void loop()
{
  digitalWrite(LED1_OUT, LOW); // Вмикаємо світлодіод (подаємо 3.3 В)
  Serial.println("Green ON");
  delay(1000); // Чекаємо 1 секунду (1000 мілісекунд)

  digitalWrite(LED1_OUT, HIGH); // Вимикаємо світлодіод (подаємо 0 В)
  Serial.println("Green OFF");
  delay(1000); // Чекаємо 1 секунду

  digitalWrite(LED2_OUT, LOW); // Вмикаємо світлодіод (подаємо 3.3 В)
  Serial.println("Yellow ON");
  delay(1000); // Чекаємо 1 секунду (1000 мілісекунд)

  digitalWrite(LED2_OUT, HIGH); // Вимикаємо світлодіод (подаємо 0 В)
  Serial.println("Yellow OFF");
  delay(1000); // Чекаємо 1 секунду 

  digitalWrite(LED3_OUT, HIGH); // Вмикаємо світлодіод (подаємо 3.3 В)
  Serial.println("Red ON");
  delay(1000); // Чекаємо 1 секунду (1000 мілісекунд)

  digitalWrite(LED3_OUT, LOW); // Вимикаємо світлодіод (подаємо 0 В)
  Serial.println("Red OFF");
  delay(1000); // Чекаємо 1 секунду  
}