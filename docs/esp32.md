# ESP32 Implementation Notes

ESP32 is the **preferred platform** for this project.

---

## Why ESP32?

- Instant boot (no OS)
- Reliable GPIO timing
- No SD card corruption
- Better suited for embedded sensors
- PWM / timers available if needed

---

## Buzzer Design Decision

An **active buzzer** was used.

- Beeps with DC HIGH/LOW
- Fixed internal frequency
- Cannot play different pitches
- Can only do rhythm patterns

### Why no transistor?

After testing:
- Buzzer current was low
- GPIO IO17 handled it safely
- No resets or overheating observed

Transistor was intentionally removed to simplify the design.

---

## Button + Sound Modes

Button cycles through modes:

1. Short chirp
2. Long buzz (1s)
3. Christmas rhythm (timing only)
4. Silent

Sound playback is **non-blocking**, so:
- Button works during sound
- Mode changes interrupt current sound immediately
