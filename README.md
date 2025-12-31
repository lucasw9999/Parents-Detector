# 👨‍👩‍👧 Parent Detector (Raspberry Pi)

A Raspberry Pi–based **Parent Detector** that detects human presence using a PIR motion sensor and provides **visual (LED)** and **audio (buzzer)** alerts, with a **mute toggle button**.

This project was built and tested on both **Raspberry Pi 5** and **Raspberry Pi Zero**, and this README documents the **full build journey**, including hardware wiring, software dependencies, and platform differences.

---

## 📌 Features

- 👀 Detects human motion using a PIR sensor  
- 💡 Turns LED ON when motion is detected  
- 🔔 Plays a short buzzer alert **once per detection session**  
- ⏱️ Keeps LED on for *N seconds* after last motion  
- 🔕 Physical button toggles sound ON/OFF (LED unaffected)  
- ♻️ Automatically re-arms after no motion  
- ✅ Single codebase works on **Pi 5 and Pi Zero**  

---

## 🧠 How It Works (Logic Overview)

1. PIR detects motion → GPIO goes HIGH  
2. System enters a **presence session**  
3. LED turns ON immediately  
4. Buzzer plays **once only**  
5. As long as motion continues, LED stays ON  
6. After `N` seconds of no motion:
   - LED turns OFF  
   - System resets  
7. Next motion starts a new session  

---

## 🧰 Hardware Components

- Raspberry Pi Zero / Raspberry Pi 5  
- PIR Motion Sensor (HC-SR501 style)  
- LED  
- 1kΩ resistor (LED)  
- Active 2-pin buzzer  
- 2N2222A NPN transistor  
- 1kΩ resistor (transistor base)  
- 4-pin tactile push button  
- Breadboard & jumper wires  

---

## 🔌 Wiring Diagram (Pin-by-Pin)

### Raspberry Pi GPIO (BCM numbering)

| Function | GPIO | Physical Pin |
|--------|------|--------------|
| PIR OUT | GPIO4 | Pin 7 |
| LED | GPIO18 | Pin 12 |
| Buzzer control | GPIO17 | Pin 11 |
| Button | GPIO27 | Pin 13 |
| 5V | — | Pin 2 / 4 |
| GND | — | Pin 6 / 9 / 14 |

---

### PIR Motion Sensor

| PIR Pin | Raspberry Pi |
|-------|--------------|
| VCC | 5V (Pin 2 or 4) |
| GND | GND |
| OUT | GPIO4 (Pin 7) |

> ⚠️ PIR needs **30–60 seconds warm-up** after power-on.

---

### LED Wiring

```
GPIO18 ──[1kΩ]──► LED (long leg)
LED (short leg) ──► GND
```

---

### Buzzer + Transistor

**2N2222A orientation (flat side facing you):**
- Left → Emitter
- Middle → Base
- Right → Collector

```
GPIO17 ──[1kΩ]──► Base
Emitter ─────────► GND
Collector ───────► Buzzer (-)
Buzzer (+) ──────► 5V
```

---

### Button (Mute Toggle)

```
GPIO27 ───► Button ───► GND
```

Internal pull-up resistor is enabled in software.

---

## 🗂 Project Structure

```
parent_detector/
├── parent_detector.py
├── README.md
├── docs/
└── venv/
```

---

## 🧑‍💻 Software Setup

### System Packages

```bash
sudo apt update
sudo apt install -y python3 python3-venv python3-rpi.gpio
```

### Python Setup

```bash
cd parent_detector
python3 -m venv venv --system-site-packages
source venv/bin/activate
pip install gpiozero
```

---

## ▶️ Run the Program

```bash
source venv/bin/activate
python parent_detector.py
```

---

## 🔁 Raspberry Pi 5 vs Raspberry Pi Zero

| Topic | Pi 5 | Pi Zero |
|----|-----|---------|
| GPIO backend | lgpio / PWM | sysfs disabled |
| PWM support | Yes | No |
| gpiozero default | Works | Fails without RPi.GPIO |
| Fix needed | None | Install python3-rpi.gpio |
| Buzzer control | PWM volume | ON/OFF only |

---

## 🧪 Troubleshooting

- PIR needs warm-up time
- Use 5V for PIR VCC
- Confirm BCM pin numbering
- Button must use opposite sides

---

## 🚀 Future Improvements

- Distance-based detection
- Camera detection
- Notifications
- Auto-start on boot

---

## 📝 License

MIT
