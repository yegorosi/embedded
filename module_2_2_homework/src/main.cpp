#include <Arduino.h>

// class Config
//{
// public:
//   static constexpr uint8_t POT_PIN = 4;            // GPIO 4 - ADC1
//   static constexpr uint8_t MOTOR_PIN = 15;         // GPIO 15 - PWM
//   static constexpr uint32_t PWM_PERIOD = 2000;     // 500 Гц
//   static constexpr uint32_t ADC_INTERVAL = 100000; // Інтервал опитування АЦП (0,1 с = 100 мс)
// };

namespace Config
{
  constexpr uint8_t POT_PIN = 4;               // GPIO 4 - ADC1
  constexpr uint8_t MOTOR_PIN = 15;            // GPIO 15 - PWM
  constexpr uint32_t PWM_PERIOD_US = 2000;     // 500 Гц (период 2000 мкс)
  constexpr uint32_t ADC_INTERVAL_US = 100000; // Интервал опроса АЦП (100 мс)
}

uint32_t lastSwitchTime = 0;
uint32_t lastAdcTime = 0; // Час останнього зчитування потенціометра

uint32_t highTime = 0;                    // Час високого рівня (мкс)
uint32_t lowTime = Config::PWM_PERIOD_US; // Час низького рівня (мкс)

bool pinState = LOW;

// Опитування потенціометра та розрахунок тривалості імпульсів
void updatePotentiometer(uint32_t currentTime)
{  
  Serial.println("Start updatePotentiometer");
  Serial.println("currentTime = " + String(currentTime));
  Serial.println("lastAdcTime = " + String(lastAdcTime));

  if (currentTime - lastAdcTime >= Config::ADC_INTERVAL_US)
  {
    lastAdcTime = currentTime;

    int adcValue = analogRead(Config::POT_PIN);
    Serial.println("adcValue = " + String(adcValue));
    highTime = map(adcValue, 0, 4095, 0, Config::PWM_PERIOD_US);
    lowTime = Config::PWM_PERIOD_US - highTime;
    Serial.println("highTime = " + String(highTime));
    Serial.println("lowTime = " + String(lowTime));
  }
}

// Формування програмного ШІМ-сигналу на піні
void updateSoftwarePWM(uint32_t currentTime)
{
  if (highTime == 0)
  {
    if (pinState != LOW)
    {
      pinState = LOW;
      digitalWrite(Config::MOTOR_PIN, LOW);
      Serial.println("Motor pin set to LOW");
    }
    return;
  }

  if (highTime >= Config::PWM_PERIOD_US)
  {
    if (pinState != HIGH)
    {
      pinState = HIGH;
      digitalWrite(Config::MOTOR_PIN, HIGH);
      Serial.println("Motor pin set to HIGH");
    }
    return;
  }

  if (pinState == HIGH && (currentTime - lastSwitchTime >= highTime))
  {
    pinState = LOW;
    digitalWrite(Config::MOTOR_PIN, LOW);
    Serial.println("Motor pin set to LOW");
    lastSwitchTime = currentTime;
  }
  else if (pinState == LOW && (currentTime - lastSwitchTime >= lowTime))
  {
    pinState = HIGH;
    digitalWrite(Config::MOTOR_PIN, HIGH);
    Serial.println("Motor pin set to HIGH");
    lastSwitchTime = currentTime;
  }
}

void setup()
{
  Serial.begin(115200);
  delay(1000); 
  analogReadResolution(12);
  Serial.print("Setup start\n");
  pinMode(Config::MOTOR_PIN, OUTPUT);
  digitalWrite(Config::MOTOR_PIN, LOW);
}

void loop()
{
  Serial.print("Loop start\n");
  uint32_t currentTime = micros();
  updatePotentiometer(currentTime);
  updateSoftwarePWM(currentTime);
  //delay(3000);
}