# Wiring Reference (All Platforms)

This project supports both **ESP32** and **Raspberry Pi**.
Wiring differs slightly per platform.

--------------------------------------------------
ESP32-WROOM-32E (Final Design)
--------------------------------------------------

GPIO (IO labels on board):

| Function | GPIO |
|-------|------|
| PIR OUT | IO27 |
| LED | IO18 |
| Buzzer (+) | IO17 |
| Button | IO26 |
| GND | GND |

### PIR
- VCC → 5V (VIN)
- GND → GND
- OUT → IO27

> PIR needs 30–60s warm-up after power-on.

### LED
IO18 → LED (long leg)
LED (short leg) → 1kΩ → GND

### Active Buzzer (no transistor)
IO17 → Buzzer (+)
Buzzer (−) → GND

### Button
IO26 → Button → GND  
(INPUT_PULLUP enabled in code)

--------------------------------------------------
Raspberry Pi 5 / Raspberry Pi Zero (BCM numbering)
--------------------------------------------------

| Function | GPIO | Physical Pin |
|--------|------|--------------|
| PIR OUT | GPIO4 | Pin 7 |
| LED | GPIO18 | Pin 12 |
| Buzzer | GPIO17 | Pin 11 |
| Button | GPIO27 | Pin 13 |
| 5V | — | Pin 2 / 4 |
| GND | — | Pin 6 / 9 / 14 |

### PIR
- VCC → 5V
- GND → GND
- OUT → GPIO4

### LED
GPIO18 → 1kΩ → LED → GND

### Buzzer (with transistor – REQUIRED on Pi)
GPIO17 → 1kΩ → Transistor Base
Emitter → GND
Collector → Buzzer (−)
Buzzer (+) → 5V

### Button
GPIO27 → Button → GND  
(Internal pull-up enabled in software)
