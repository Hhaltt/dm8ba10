# DM8BA10 on ESP-01

PlatformIO / Arduino demo for the 10-character DM8BA10 LCD. The sample screen
is **-18.6°C 57%** using placeholder readings.

## Wiring

| DM8BA10 | ESP-01 |
| --- | --- |
| CS | GPIO0 |
| WR | GPIO2 |
| DATA | GPIO3 / RX |
| GND | GND |
| VCC | Per the LCD module specification |

The display driver needs three GPIO lines. GPIO3 is UART RX, repurposed as a
normal GPIO here, so serial receive is unavailable. GPIO0 and GPIO2 are boot
strapping pins and must stay HIGH during reset/boot. Make sure the LCD does not
pull either LOW. Do not connect 5 V logic to ESP-01 pins. Connect the backlight
only according to your specific module's voltage/current requirements.

The decimal separator uses the LCD's dedicated point segment. The degree sign
uses a small closed-ring segment bitmap (0xF098), followed by the normal Latin
'C' glyph. The text occupies all 10 character cells: -186~C 57%.

## Build and flash

1. Install PlatformIO (VS Code extension or CLI).
2. Open this repository as a PlatformIO project and select esp01_1m.
3. Connect a 3.3 V USB-to-serial programmer and build/upload.
4. For bootloader mode, hold GPIO0 LOW while resetting; restore it HIGH for
   normal startup.

Change DEMO_TEMPERATURE_C and DEMO_HUMIDITY_PERCENT in src/main.cpp for a
different static display. These are not live measurements.
