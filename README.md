# 👨‍👩‍👧 Parent Detector

A **human presence detector** that alerts when someone approaches using
a **PIR motion sensor**, **LED**, and **buzzer**, with a **mode button**
to control sound behavior.

This project was built, tested, and debugged on:

- ✅ Raspberry Pi 5
- ✅ Raspberry Pi Zero / Zero W
- ✅ ESP32-WROOM-32E

The repository documents **the full engineering journey**:
hardware wiring, GPIO pitfalls, software fixes, and platform differences.

---

## ✨ Features

- 👀 PIR-based human detection
- 💡 LED turns ON when motion is detected
- 🔔 Buzzer plays **once per detection session**
- ⏱️ LED stays ON for a configurable hold time
- 🔘 Button cycles buzzer modes
- 🔕 Silent mode supported
- ♻️ Auto re-arm after inactivity

---

## 🧠 Core Design Concept

The system uses **presence sessions**:

- Motion starts a session
- LED turns ON immediately
- Sound plays **once**
- LED stays ON while motion continues
- After no motion for N seconds, session ends

This prevents repeated buzzing while someone is already present.

---

## 📁 Documentation

Detailed documentation is in `/docs`:

- `overview.md` – system logic
- `wiring.md` – full wiring for ESP32 + Raspberry Pi
- `raspberry-pi.md` – Pi 5 / Zero setup, fixes, GPIO issues
- `esp32.md` – ESP32 design and final implementation
- `build-log.md` – what was tried, what failed, why decisions were made
- `troubleshooting.md` – common issues and fixes
