# Raspberry Pi Implementation (Pi 5 + Pi Zero)

This project was originally built on **Raspberry Pi** and fully supports:

- Raspberry Pi 5
- Raspberry Pi Zero / Zero W

This document records **all Raspberry Pi–specific wiring, software setup, fixes, and design decisions** used to make the project work reliably on both boards.

---

## Why Raspberry Pi Needs Extra Care

Compared to microcontrollers, Raspberry Pi boards:

- Run a full Linux OS
- Have GPIO pins directly connected to the SoC
- Do **not** tolerate over‑current well
- Can be permanently damaged by wiring mistakes

Because of this, the Raspberry Pi version intentionally uses:
- A **transistor** to drive the buzzer
- Conservative GPIO usage
- Explicit software fixes for Pi Zero

---

## GPIO Numbering

All Raspberry Pi references use **BCM numbering** (not physical pin numbers).

---

## Wiring (Raspberry Pi 5 / Raspberry Pi Zero)

### GPIO Mapping

| Function | GPIO (BCM) | Physical Pin |
|--------|------------|--------------|
| PIR OUT | GPIO4 | Pin 7 |
| LED | GPIO18 | Pin 12 |
| Buzzer control | GPIO17 | Pin 11 |
| Button | GPIO27 | Pin 13 |
| 5V | — | Pin 2 / 4 |
| GND | — | Pin 6 / 9 / 14 |

---

## PIR Motion Sensor

**Wiring**

- VCC → 5V
- GND → GND
- OUT → GPIO4

**Important Notes**
- PIR sensors require **30–60 seconds warm‑up** after power‑on
- Sensitivity and delay potentiometers were set low
- Presence hold logic is handled in software, not by PIR timing

---

## LED Wiring

```
GPIO18 ──[1kΩ]──► LED (long leg)
LED (short leg) ──► GND
```

- GPIO18 HIGH → LED ON
- GPIO18 LOW → LED OFF

---

## Buzzer Wiring (WITH TRANSISTOR – REQUIRED)

A transistor is used to:
- Protect Raspberry Pi GPIO
- Allow the buzzer to run at 5V
- Avoid long‑term GPIO damage

### Transistor
- Model: **2N2222A (NPN)**
- Orientation: flat side facing you

| Leg | Function |
|----|----------|
| Left | Emitter |
| Middle | Base |
| Right | Collector |

### Wiring

```
GPIO17 ──[1kΩ]──► Base
Emitter ─────────► GND
Collector ───────► Buzzer (−)
Buzzer (+) ──────► 5V
```

### Why Transistor Was Mandatory on Pi

- Raspberry Pi GPIO max current is very limited
- Active buzzers often exceed safe GPIO current
- Damage is silent and permanent
- Transistor provides isolation and current amplification

---

## Button (Mute / Mode Toggle)

```
GPIO27 ───► Button ───► GND
```

- Internal pull‑up resistor enabled in software
- Button pressed = LOW

---

## Software Setup (Raspberry Pi)

### System Packages

```bash
sudo apt update
sudo apt install -y python3 python3-venv python3-rpi.gpio
```

### Python Environment

```bash
python3 -m venv venv --system-site-packages
source venv/bin/activate
pip install gpiozero
```

---

## Raspberry Pi Zero Specific Fix

### Problem
- Default GPIO backend fails
- PWM not supported
- gpiozero appears broken

### Fix

```bash
sudo apt install python3-rpi.gpio
```

This restores GPIO functionality on Pi Zero.

---

## Raspberry Pi 5 vs Raspberry Pi Zero

| Topic | Pi 5 | Pi Zero |
|----|-----|---------|
| CPU | Very fast | Very slow |
| GPIO backend | lgpio | sysfs removed |
| PWM | Supported | Not supported |
| gpiozero | Works | Needs RPi.GPIO |
| Buzzer | PWM possible | ON/OFF only |

---

## Design Notes

- Session‑based logic prevents repeated buzzing
- Button toggles sound without affecting LED
- PWM was avoided on Pi Zero due to backend limitations
- Same logic works on Pi 5 with better performance

---

## Summary

- Raspberry Pi implementation is **fully supported**
- Transistor is **required** for electrical safety
- Pi Zero needs additional GPIO package
- ESP32 version is simpler, but Pi version remains valid and documented

This file intentionally preserves the full Raspberry Pi build knowledge
for reference, troubleshooting, and future reuse.
