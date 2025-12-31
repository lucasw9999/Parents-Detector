# Build Log & Engineering Decisions

This document records what was tried and why final decisions were made.

---

## Key Discoveries

- PIR retriggers constantly → session logic required
- Active vs passive buzzer behavior differs
- PWM cannot change pitch on active buzzers
- delay() blocks button input
- Non-blocking state machine fixed responsiveness
- ESP32 GPIO uses IO labels, not GPIO labels

---

## Transistor Debugging

- Multiple NPN transistors tested
- Pinout confusion (E/B/C)
- Breadboard ground rails caused silent failures
- Transistor removed on ESP32 after verification

---

## Lesson Learned

> The simplest design that is electrically safe and works
> is the correct design.
