#include <Arduino.h>
#include <etl/vector.h> // Підключення бібліотеки ETL

class Config
{
public:
  // Пін LED
  static constexpr uint8_t LED_PIN_1 = 15; // зелений LED
  static constexpr uint8_t LED_PIN_2 = 17; // жовтий LED
  static constexpr uint8_t LED_PIN_3 = 8; // червоний LED

  // Період блимання (мс)
  static constexpr uint32_t BLINK_PERIOD_MS = 500;
};

enum class LedState
{
  Off,
  On
};

class Led
{
public:
  explicit Led(uint8_t pin) : pin_(pin) {}

  void init()
  {
    pinMode(pin_, OUTPUT);
    set(LedState::Off);
  }

  void set(LedState state)
  {
    state_ = state;

    digitalWrite(
        pin_,
        state == LedState::On ? HIGH : LOW);
  }

  LedState state() const
  {
    return state_;
  }

private:
  uint8_t pin_;
  LedState state_{LedState::Off};
};

// Константи часу компіляції
// constexpr uint8_t LED_PIN = LED_BUILTIN;
// constexpr uint32_t BLINK_PERIOD_MS = 500;

// Контейнер etl::vector з максимальною місткістю на 2 об'єкти Led
etl::vector<Led, 3> leds;

void toggleLed(Led &led);

void setup()
{
  // Додаємо два об'єкти Led у контейнер
  leds.emplace_back(Config::LED_PIN_1);
  leds.emplace_back(Config::LED_PIN_2);
  leds.emplace_back(Config::LED_PIN_3);
  
  // Ініціалізуємо обидва світлодіоди у контейнері
  leds[0].init();
  leds[1].init();
  leds[2].init();
}

void loop()
{
  static uint32_t lastToggleTime = 0;

   uint32_t currentTime = millis();

  if ((currentTime - lastToggleTime) >= Config::BLINK_PERIOD_MS)
  {
    lastToggleTime = currentTime;

    toggleLed(leds[0]);
    toggleLed(leds[1]);
    toggleLed(leds[2]);
  }
}

void toggleLed(Led &led)
{
    // Використовуємо переданий світлодіод
    if (led.state() == LedState::Off)
    {
      led.set(LedState::On);
    }
    else
    {
      led.set(LedState::Off);
    }
}