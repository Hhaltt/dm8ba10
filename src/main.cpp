#include <Arduino.h>
#include <DM8BA10.h>
#include <charset/latin_basic.h>
#include <math.h>

// ESP-01: CS=GPIO0, WR=GPIO2, DATA=GPIO3 (UART RX repurposed as GPIO).
constexpr int8_t LCD_CS_PIN = 0;
constexpr int8_t LCD_WR_PIN = 2;
constexpr int8_t LCD_DATA_PIN = 3;

constexpr float DEMO_TEMPERATURE_C = -18.6f;
constexpr uint8_t DEMO_HUMIDITY_PERCENT = 57;

// The DM8BA10 font has no degree symbol. Use the top 16-segment cells
// (top, diagonals, and middle) as a small closed ring; 'C' follows as text.
class DemoCharset : public LatinBasicCharset {
 public:
  word Char(word index) override {
    if (index == static_cast<word>('~' - 0x20)) return 0xF098;
    return LatinBasicCharset::Char(index);
  }
};

DemoCharset charset;
DM8BA10 lcd(&charset, LCD_CS_PIN, LCD_WR_PIN, LCD_DATA_PIN);

void showReadings(float temperatureC, uint8_t humidityPercent) {
  // Decimal point is a dedicated LCD segment, not a character.
  const int temperatureTenths = static_cast<int>(lroundf(temperatureC * 10.0f));
  const String temperatureDigits = String(temperatureTenths);
  const int8_t decimalPoint = temperatureDigits.length() - 2;

  lcd.resetPoints();
  // Ten character cells: -186~C 57%, displayed as -18.6°C 57%.
  lcd.println(temperatureDigits + "~C " + String(humidityPercent) + "%");
  if (decimalPoint >= 0 && decimalPoint <= 8) {
    lcd.point(static_cast<byte>(decimalPoint));
  }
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
