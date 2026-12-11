#include <Arduino.h>

// ESP-01: MAX7219 DIN=GPIO0, CLK=GPIO2, CS=GPIO3 (UART RX repurposed).
constexpr uint8_t MAX_DIN_PIN = 0;
constexpr uint8_t MAX_CLK_PIN = 2;
constexpr uint8_t MAX_CS_PIN = 3;

constexpr float DEMO_TEMPERATURE_C = -23.2f;
constexpr uint8_t DEMO_HUMIDITY_PERCENT = 23;

// MAX7219 no-decode mode: D7=DP, then A, B, C, D, E, F, G.
constexpr uint8_t SEG_A = 0x40;
constexpr uint8_t SEG_B = 0x20;
constexpr uint8_t SEG_E = 0x04;
constexpr uint8_t SEG_F = 0x02;
constexpr uint8_t SEG_G = 0x01;
constexpr uint8_t SEG_MINUS = SEG_G;
constexpr uint8_t SEG_DEGREE = SEG_A | SEG_B | SEG_F | SEG_G;
constexpr uint8_t SEG_R = SEG_E | SEG_G;  // lowercase 'r' approximation

uint8_t encodeDigit(uint8_t digit) {
  static const uint8_t digits[] = {
      0x7E,  // 0
      0x30,  // 1
      0x6D,  // 2
      0x79,  // 3
      0x33,  // 4
      0x5B,  // 5
      0x5F,  // 6
      0x70,  // 7
      0x7F,  // 8
      0x7B   // 9
  };
  return digits[digit % 10];
}

void writeMax7219(uint8_t address, uint8_t data) {
  digitalWrite(MAX_CS_PIN, LOW);
  shiftOut(MAX_DIN_PIN, MAX_CLK_PIN, MSBFIRST, address);
  shiftOut(MAX_DIN_PIN, MAX_CLK_PIN, MSBFIRST, data);
  digitalWrite(MAX_CS_PIN, HIGH);
}

void showReadings(float temperatureC, uint8_t humidityPercent) {
  const int temperatureTenths = static_cast<int>(lroundf(temperatureC * 10.0f));
  const bool negative = temperatureTenths < 0;
  const uint16_t magnitude = negative
      ? static_cast<uint16_t>(-temperatureTenths)
      : static_cast<uint16_t>(temperatureTenths);

  const uint8_t wholeTens = (magnitude / 100) % 10;
  const uint8_t wholeOnes = (magnitude / 10) % 10;
  const uint8_t tenths = magnitude % 10;

  // Eight cells, left to right: -23.2°23r.
  // The decimal point is the DP LED on the '3'; it uses no extra cell.
  const uint8_t cells[8] = {
      negative ? SEG_MINUS : 0x00,
      encodeDigit(wholeTens),
      static_cast<uint8_t>(encodeDigit(wholeOnes) | 0x80),
      encodeDigit(tenths),
      SEG_DEGREE,
      encodeDigit((humidityPercent / 10) % 10),
      encodeDigit(humidityPercent % 10),
      SEG_R,
  };

  for (uint8_t leftIndex = 0; leftIndex < 8; ++leftIndex) {
    // MAX7219 digit register 8 is leftmost, register 1 is rightmost.
    writeMax7219(8 - leftIndex, cells[leftIndex]);
  }
}

void setup() {
  pinMode(MAX_DIN_PIN, OUTPUT);
  pinMode(MAX_CLK_PIN, OUTPUT);
  pinMode(MAX_CS_PIN, OUTPUT);
  digitalWrite(MAX_CS_PIN, HIGH);
  digitalWrite(MAX_CLK_PIN, LOW);

  writeMax7219(0x0F, 0x00);  // display test off
  writeMax7219(0x0C, 0x00);  // shutdown during configuration
  writeMax7219(0x0B, 0x07);  // scan all eight digits
  writeMax7219(0x09, 0x00);  // no BCD decode; use raw segment patterns
  writeMax7219(0x0A, 0x03);  // modest brightness
  for (uint8_t digitRegister = 1; digitRegister <= 8; ++digitRegister) {
    writeMax7219(digitRegister, 0x00);
  }
  writeMax7219(0x0C, 0x01);  // normal operation

  showReadings(DEMO_TEMPERATURE_C, DEMO_HUMIDITY_PERCENT);
}

void loop() {
  // Static demo values until a live sensor/data source is connected.
  delay(1000);
}
