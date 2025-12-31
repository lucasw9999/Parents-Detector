# System Overview

The Parent Detector responds to human presence using a PIR sensor and
provides visual and audible feedback.

The project evolved from a Raspberry Pi prototype into a cleaner,
more embedded-style ESP32 solution, while fully preserving the Pi implementation.

---

## Presence Session Logic

1. PIR output goes HIGH
2. System enters a new session
3. LED turns ON immediately
4. Sound plays ONCE
5. LED remains ON while motion continues
6. After HOLD time with no motion:
   - LED turns OFF
   - System re-arms

---

## Why Session-Based Logic Matters

PIR sensors retrigger constantly.
Without sessions:
- Buzzer repeats endlessly
- System becomes annoying

Session logic creates **human-friendly behavior**.
