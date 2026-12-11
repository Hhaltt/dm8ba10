#include <Arduino.h>
#include <DM8BA10.h>
#include <charset/latin_basic.h>

// ESP-01: CS=GPIO0, WR=GPIO2, DATA=GPIO3 (UART RX repurposed as GPIO).
constexpr int8_t LCD_CS_PIN = 0;
constexpr int8_t LCD_WR_PIN = 2;
constexpr int8_t LCD_DATA_PIN = 3;

constexpr float DEMO_TEMPERATURE_C = -18.6f;
constexpr uint8_t DEMO_HUMIDITY_PERCENT = 57;

// The bundled Latin font has no degree sign. Reuse '~' for a compact
// degree-like mark; adjust the bitmap if it differs on your LCD module.
class DemoCharset : public LatinBasicCharset {
 public:
  word Char(word index) override {
    if (index == static_cast<word>('~' - 0x20)) return 0x0060;
    return LatinBasicCharset::Char(index);
  }
};

DemoCharset charset;
DM8BA10 lcd(&charset, LCD_CS_PIN, LCD_WR_PIN, LCD_DATA_PIN);

void showReadings(float temperatureC, uint8_t humidityPercent) {
  // Ten characters: -18.6~ 57%
  lcd.println(String(temperatureC, 1) + "~ " + String(humidityPercent) + "%");
}

void setup() {
  lcd.systemOscillator(true);
  lcd.LCD(true);
  lcd.clearDisplay();
  showReadings(DEMO_TEMPERATURE_C, DEMO_HUMIDITY_PERCENT);
}

void loop() {
  // Static demo values until a live sensor/data source is connected.
  delay(1000);
}
